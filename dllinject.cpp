#include <Windows.h> //DWORD

#include <psapi.h> //EnumProcessModules
#include <VersionHelpers.h>

#include <iostream>
#include <string>
#include <filesystem>

#define CREATE_THREAD_ACCESS (PROCESS_CREATE_THREAD | PROCESS_QUERY_INFORMATION | PROCESS_VM_OPERATION | PROCESS_VM_WRITE | PROCESS_VM_READ)

BOOL InjectDLL(DWORD ProcessID)
{
    auto dll_path = std::filesystem::absolute("build\\bin\\Release\\metin2_dll_inject.dll");
    auto sdll_path = dll_path.string();
    LPCSTR DLL_PATH = sdll_path.c_str();
    // LPCSTR DLL_PATH = "C:\\Users\\deing\\Desktop\\git\\metin2-dll-inject\\build\\bin\\Release\\metin2_dll_inject.dll";
    if (!std::filesystem::exists(dll_path))
    {
        std::cout << "DLL not found: " << DLL_PATH << std::endl;
        return false;
    }

    LPVOID LoadLibAddy, RemoteString;

    if (!ProcessID)
        return false;

    HANDLE Proc = OpenProcess(CREATE_THREAD_ACCESS, FALSE, ProcessID);

    if (!Proc)
    {
        std::cout << "OpenProcess() failed: " << GetLastError() << std::endl;
        return false;
    }

    LoadLibAddy = (LPVOID)GetProcAddress(GetModuleHandle("kernel32.dll"), "LoadLibraryA");

    RemoteString = (LPVOID)VirtualAllocEx(Proc, NULL, strlen(DLL_PATH) + 1, MEM_COMMIT, PAGE_READWRITE);
    WriteProcessMemory(Proc, RemoteString, (LPVOID)DLL_PATH, strlen(DLL_PATH) + 1, NULL);
    CreateRemoteThread(Proc, NULL, NULL, (LPTHREAD_START_ROUTINE)LoadLibAddy, RemoteString, NULL, NULL);

    CloseHandle(Proc);

    return true;
}

int main()
{
    if (!IsWindowsXPOrGreater())
    {
        std::cout << "Method not supported by OS. Terminating" << std::endl;
        return 1;
    }

    HWND Find = NULL;
    std::cout << "Waiting for METIN2 window... (press 'ctrl + c' to quit)" << std::endl;

    while (!Find)
    {
        Find = FindWindow(NULL, "METIN2");
        if (!Find)
        {
            Sleep(100); // Check every 100 milliseconds
        }
    }

    std::cout << "Found METIN2 window: " << Find << std::endl;

    DWORD ProcessID;
    GetWindowThreadProcessId(Find, &ProcessID);
    if (!ProcessID)
    {
        std::cout << "Failed to get ProcessID from METIN2 window." << std::endl;
        return false;
    }
    else
    {
        std::cout << "ProcessID: " << ProcessID << std::endl;
    }

    InjectDLL(ProcessID);

    return 0;
}