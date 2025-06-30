#include <Windows.h>
#include <psapi.h>
#include <VersionHelpers.h>

#include <iostream>
#include <vector>
#include <string>
#include <filesystem>
#include <conio.h> // _getch()

#define CREATE_THREAD_ACCESS (PROCESS_CREATE_THREAD | PROCESS_QUERY_INFORMATION | PROCESS_VM_OPERATION | PROCESS_VM_WRITE | PROCESS_VM_READ)

void ClearScreen()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    DWORD count;
    DWORD cellCount;
    COORD homeCoords = {0, 0};

    if (hConsole == INVALID_HANDLE_VALUE)
        return;

    if (!GetConsoleScreenBufferInfo(hConsole, &csbi))
        return;
    cellCount = csbi.dwSize.X * csbi.dwSize.Y;

    FillConsoleOutputCharacter(hConsole, ' ', cellCount, homeCoords, &count);
    FillConsoleOutputAttribute(hConsole, csbi.wAttributes, cellCount, homeCoords, &count);
    SetConsoleCursorPosition(hConsole, homeCoords);
}

void DrawMenu(const std::vector<std::string> &dlls, int selected_index)
{
    ClearScreen();
    std::cout << "Select a DLL to inject:\n\n";

    for (size_t i = 0; i < dlls.size(); ++i)
    {
        if ((int)i == selected_index)
        {
            std::cout << " > \033[1;32m" << dlls[i] << "\033[0m\n"; // Highlight
        }
        else
        {
            std::cout << "   " << dlls[i] << "\n";
        }
    }

    std::cout << "\nUse W/S to move, Enter to select.\n";
}

BOOL InjectDLL(DWORD ProcessID, const std::filesystem::path &dll_path)
{
    if (!std::filesystem::exists(dll_path))
    {
        std::cout << "DLL not found: " << dll_path << std::endl;
        return false;
    }

    std::string dll_path_str = dll_path.string();
    LPCSTR DLL_PATH = dll_path_str.c_str();

    LPVOID LoadLibAddy, RemoteString;

    HANDLE Proc = OpenProcess(CREATE_THREAD_ACCESS, FALSE, ProcessID);
    if (!Proc)
    {
        std::cout << "OpenProcess() failed: " << GetLastError() << std::endl;
        return false;
    }

    LoadLibAddy = (LPVOID)GetProcAddress(GetModuleHandleA("kernel32.dll"), "LoadLibraryA");

    RemoteString = VirtualAllocEx(Proc, NULL, strlen(DLL_PATH) + 1, MEM_COMMIT, PAGE_READWRITE);
    if (!RemoteString)
    {
        std::cout << "VirtualAllocEx failed: " << GetLastError() << std::endl;
        CloseHandle(Proc);
        return false;
    }

    WriteProcessMemory(Proc, RemoteString, (LPVOID)DLL_PATH, strlen(DLL_PATH) + 1, NULL);
    HANDLE thread = CreateRemoteThread(Proc, NULL, NULL, (LPTHREAD_START_ROUTINE)LoadLibAddy, RemoteString, NULL, NULL);

    if (!thread)
    {
        std::cout << "CreateRemoteThread failed: " << GetLastError() << std::endl;
        VirtualFreeEx(Proc, RemoteString, 0, MEM_RELEASE);
        CloseHandle(Proc);
        return false;
    }

    std::cout << "DLL injected successfully!" << std::endl;
    CloseHandle(thread);
    CloseHandle(Proc);
    return true;
}

int main()
{
    if (!IsWindowsXPOrGreater())
    {
        std::cout << "This method is not supported by the OS. Terminating.\n";
        return 1;
    }

    std::vector<std::string> dll_files = {
        "metin2_dll.dll",
        // 🔧 Add your second DLL here
    };

    int selected_index = 0;
    while (true)
    {
        DrawMenu(dll_files, selected_index);
        char key = _getch();

        if (key == 'w' || key == 'W')
        {
            selected_index = (selected_index - 1 + dll_files.size()) % dll_files.size();
        }
        else if (key == 's' || key == 'S')
        {
            selected_index = (selected_index + 1) % dll_files.size();
        }
        else if (key == '\r')
        { // ENTER key
            break;
        }
    }

#if defined(BUILD_TYPE_DEBUG)
    std::filesystem::path selected_dll_path = std::filesystem::absolute("build\\bin\\Debug\\" + dll_files[selected_index]);
#elif defined(BUILD_TYPE_RELEASE)
    std::filesystem::path selected_dll_path = std::filesystem::absolute("build\\bin\\Release\\" + dll_files[selected_index]);
#elif defined(BUILD_TYPE_RELWITHDEBINFO)
    std::filesystem::path selected_dll_path = std::filesystem::absolute("build\\bin\\RelWithDebInfo\\" + dll_files[selected_index]);
#endif
    if (!std::filesystem::exists(selected_dll_path))
    {
        std::cout << "Selected DLL does not exist: " << selected_dll_path << "\n";
        return 1;
    }
    std::cout << "\nSelected DLL: " << selected_dll_path << "\n";

    std::cout << "\nWaiting for METIN2 window... (press Ctrl+C to quit)\n";
    HWND Find = NULL;
    while (!Find)
    {
        Find = FindWindowA(NULL, "METIN2");
        Sleep(100);
    }

    std::cout << "Found METIN2 window: " << Find << "\n";

    DWORD ProcessID = 0;
    GetWindowThreadProcessId(Find, &ProcessID);

    if (!ProcessID)
    {
        std::cout << "Failed to get ProcessID.\n";
        return 1;
    }

    std::cout << "ProcessID: " << ProcessID << "\n";

    InjectDLL(ProcessID, selected_dll_path);

    return 0;
}
