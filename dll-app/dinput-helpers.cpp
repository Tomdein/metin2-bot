#include "dinput-helpers.hpp"

#include <winternl.h> // For NtQueryInformationThread's NTSTATUS
#include <winuser.h>  // For EnumThreadWndProc
#include <tlhelp32.h>
#include <psapi.h>
#include <tchar.h>
#include <iostream>

#pragma comment(lib, "psapi.lib")

std::vector<DWORD> FindDInput8ThreadId()
{
    std::vector<DWORD> threadIDs;
    // 1. Get handle to the current process
    DWORD pid = GetCurrentProcessId();
    HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pid);
    if (!hProcess)
        return threadIDs;

    // 2. Get module base and size for DINPUT8.dll
    HMODULE hMods[1024];
    DWORD cbNeeded;
    if (!EnumProcessModules(hProcess, hMods, sizeof(hMods), &cbNeeded))
    {
        CloseHandle(hProcess);
        return threadIDs;
    }

    LPVOID dinputBase = nullptr;
    DWORD dinputSize = 0;

    for (unsigned int i = 0; i < (cbNeeded / sizeof(HMODULE)); i++)
    {
        TCHAR szModName[MAX_PATH];
        if (GetModuleBaseName(hProcess, hMods[i], szModName, sizeof(szModName) / sizeof(TCHAR)))
        {
            if (_tcsicmp(szModName, _T("dinput8.dll")) == 0)
            {
                MODULEINFO modInfo;
                if (GetModuleInformation(hProcess, hMods[i], &modInfo, sizeof(modInfo)))
                {
                    dinputBase = modInfo.lpBaseOfDll;
                    dinputSize = modInfo.SizeOfImage;
                    break;
                }
            }
        }
    }

    if (!dinputBase)
    {
        CloseHandle(hProcess);
        return threadIDs; // DINPUT8 not loaded
    }

    // 3. Create snapshot of all threads
    HANDLE hThreadSnap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (hThreadSnap == INVALID_HANDLE_VALUE)
    {
        CloseHandle(hProcess);
        return threadIDs;
    }

    THREADENTRY32 te32;
    te32.dwSize = sizeof(THREADENTRY32);

    if (Thread32First(hThreadSnap, &te32))
    {
        do
        {
            if (te32.th32OwnerProcessID == pid)
            {
                // 4. Open thread with QUERY_INFORMATION and GET_CONTEXT privileges
                HANDLE hThread = OpenThread(THREAD_QUERY_INFORMATION, FALSE, te32.th32ThreadID);
                if (hThread)
                {
                    // 5. Use NtQueryInformationThread to get thread start address
                    typedef NTSTATUS(WINAPI * pNtQueryInformationThread)(HANDLE, ULONG, PVOID, ULONG, PULONG);

                    static pNtQueryInformationThread NtQueryInfoThread = (pNtQueryInformationThread)GetProcAddress(GetModuleHandle(TEXT("ntdll.dll")), "NtQueryInformationThread");

                    if (NtQueryInfoThread)
                    {
                        PVOID startAddress = nullptr;
                        NTSTATUS status = NtQueryInfoThread(hThread, 9 /*ThreadQuerySetWin32StartAddress*/, &startAddress, sizeof(PVOID), NULL);
                        if (status == 0 && startAddress)
                        {
                            BYTE *addr = static_cast<BYTE *>(startAddress);
                            BYTE *base = static_cast<BYTE *>(dinputBase);

                            if (addr >= base && addr < base + dinputSize)
                            {
                                threadIDs.push_back(te32.th32ThreadID);
                            }
                        }
                    }
                    CloseHandle(hThread);
                }
            }
        } while (Thread32Next(hThreadSnap, &te32));
    }

    CloseHandle(hThreadSnap);
    CloseHandle(hProcess);

    return threadIDs;
}

int count = 0;    // TODO: Definitely not thread-safe
int count_to = 0; // TODO: Definitely not thread-safe
HWND FindDInput8Window(DWORD ThreadId, int window_num)
{
    count = 0;
    count_to = window_num; // Set the target window number to find
    HWND hwnd = nullptr;

#ifdef VERBOSE_OUTPUT
    std::cout << "Finding DInput8 window for thread ID: " << ThreadId << ", window number: " << window_num << std::endl;
#endif

    BOOL status = EnumThreadWindows(ThreadId, [](HWND hWnd, LPARAM lParam) -> BOOL
                                    {
        HWND *h = reinterpret_cast<HWND *>(lParam);
#ifdef VERBOSE_OUTPUT
        std::cout << "count:" << count << ", count_to: " << count_to << ", hWnd: " << hWnd << std::endl;
#endif

        if (count == count_to)
        {
            *h = hWnd; // Store the current window handle
            return FALSE; // Stop enumeration
        }
        else
        {
            count += 1;
            return TRUE; // Continue enumeration
        } }, reinterpret_cast<LPARAM>(&hwnd));

#ifdef VERBOSE_OUTPUT
    std::cout << "EnumThreadWindows status: " << status << ", hwnd: " << hwnd << std::endl;
#endif

    if (status && !hwnd)
    {
        return nullptr; // No window found or enumeration failed
    }

    return hwnd; // Return the desired window for threadId
}
