#include "app.hpp"

#define WIN32_LEAN_AND_MEAN // Exclude rarely-used stuff from Windows headers

// Windows Header Files
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>
// #include <winuser.h>
#include <fstream>
#include <assert.h>

#include "rawInputTemplate.hpp"
#include "dinput-helpers.hpp"
#include "hooks.hpp"
#include "keySender.hpp"
#include "referenceStorage.hpp"

#define CHECK_QUEUE_TASK_NAME "CheckQueueTask"
#define AUTOHEAL_TASK_NAME "AutohealTask"
#define SKILL2_SPAM_TASK_NAME "Skill2SpamTask"
#define AUTOATTACK_TASK_NAME "AutoAttackTask"
#define HANDLE_INPUT_TASK_NAME "ExitKeyTask"

App::App(HINSTANCE DllHandle) : DllHandle(DllHandle)
{
}

// Runs the main loop of the application.
int App::run()
{
    if (!Init())
    {
        return 1; // Initialization failed, exit the thread
    }

    printHelp();

    while (true)
    {
        if (GetAsyncKeyState(VK_SPACE) & 1)
        {
            break;
        }
        else
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
    }

    // RAWINPUT rawInput = templateRAWINPUT(); // Get the template raw input data structure

    auto time_prev = Clock::now();

    taskManager.emplace_back(CHECK_QUEUE_TASK_NAME, 10000, [&]()
                             {
        // Check if there are any key messages in the queue
        auto &keyMessageQueue = ReferenceStorage::getInstance().keyMessageQueue;
        std::cout << std::format("Queue size: {}\n", keyMessageQueue.size());

        if (verbose_output)
        {
            std::cout << CHECK_QUEUE_TASK_NAME " executed" << std::endl;
        } });

    taskManager.emplace_back(AUTOHEAL_TASK_NAME, 1000, [&]()
                             {
        KeySender::sendKeyTap(0x0002, 0x31); // Simulate pressing Skill1 (Autoheal)

        if (verbose_output)
        {
            std::cout << AUTOHEAL_TASK_NAME " executed" << std::endl;
        } });

    taskManager.emplace_back(SKILL2_SPAM_TASK_NAME, 3000, [&]()
                             {
        KeySender::sendKeyTap(0x0003, 0x32); // Simulate pressing Skill2
        if (verbose_output)
        {
            std::cout << SKILL2_SPAM_TASK_NAME " executed" << std::endl;
        } });

    taskManager.emplace_back(AUTOATTACK_TASK_NAME, 1000, [&]()
                             {
        KeySender::sendKeyTap(0x0039, VK_SPACE); // Simulate pressing space (Attack)

        if (verbose_output)
        {
            std::cout << AUTOATTACK_TASK_NAME " executed" << std::endl;
        } });
    taskManager.disableTask(AUTOATTACK_TASK_NAME); // Disable the attack task by default

    taskManager.emplace_back(HANDLE_INPUT_TASK_NAME, 50, [&]()
                             {
        if (GetAsyncKeyState(VK_NUMPAD0) & 1)
        {
            taskManager.scheduleExit(); // Schedule exit
        }
        
        if (GetAsyncKeyState(VK_NUMPAD1) & 1)
        {
            taskManager.toggleTask(AUTOHEAL_TASK_NAME); // Toggle autoheal task
            std::cout << "AutoHeal task " << taskManager.getTaskEnabled(AUTOHEAL_TASK_NAME) << std::endl;
        }

        if (GetAsyncKeyState(VK_NUMPAD2) & 1)
        {
            taskManager.toggleTask(SKILL2_SPAM_TASK_NAME); // Toggle skill2 task
            std::cout << "Skill2 task " << taskManager.getTaskEnabled(SKILL2_SPAM_TASK_NAME) << std::endl;
        }

        if (GetAsyncKeyState(VK_NUMPAD3) & 1)
        {
            taskManager.toggleTask(AUTOATTACK_TASK_NAME); // Toggle attack task
            std::cout << "AutoAttack task " << taskManager.getTaskEnabled(AUTOATTACK_TASK_NAME) << std::endl;
        }
    
        if(GetAsyncKeyState('V') & 1)
        {
            setVerbosity(!verbose_output);
            std::cout << std::format("\033[33mVerbose output {}\033[0m\n", verbose_output);
        } 
        
        if( (GetAsyncKeyState('H') & 1) | (GetAsyncKeyState(VK_OEM_2) & 1))
        {
            printHelp();
        } });

    // taskManager.emplace_back("PostMessageTask", 1000, [&]()
    //                          {
    //     // Post a message to the DInput8 window to stimulate a new input readout
    //     // PostMessage(hwnd_dinput8, WM_INPUT, rawInputTemplate.header.wParam, 0); });
    //     if (verbose_output)
    //     {
    //         std::cout << "PostMessageTask executed" << std::endl;
    //     } });

    while (true)
    {
        // Compute delta time since last iteration
        auto now = Clock::now();
        double deltaMs = std::chrono::duration_cast<Duration>(now - time_prev).count();
        time_prev = now;

        // Update all tasks with the delta time
        if (taskManager.updateAll(deltaMs))
        {
            break; // If exit is scheduled, break the loop
        }

        // Sleep to reduce CPU usage (1ms target)
        std::this_thread::sleep_for(std::chrono::milliseconds(1));

        // Enable hooks on demand
        // if (GetAsyncKeyState(VK_NUMPAD1) & 1)
        // {
        //     enablePeekMessage = !enablePeekMessage;
        //     if (enablePeekMessage)
        //         MH_EnableHook(reinterpret_cast<void**>(pPeekMessageATarget));
        //     else
        //         MH_DisableHook(reinterpret_cast<void**>(pPeekMessageATarget));
        // }
    }

    DeInit(false, "Exiting normaly");
    return 0;
}

void App::printHelp()
{
    std::cout << "\033[36m";
    std::cout << R"(

==================== HELP ====================
[SPACE] Start
[0] Exit
[1] Toggle autoheal (Skill1 spammer)
[2] Toggle Skill2 spammer
[v] Verbose (detailed) output of running tasks
[?] or [h] Print this help
==============================================

)";
    std::cout << "\033[0m";
}

bool App::Init()
{
    // 1. Allocates a console for the application and redirects standard input/output/error streams to it.
    // 2. Gets the main window handle of the METIN2 game.
    // 3. Initializes the MinHook library for hooking functions.
    // 4. Gets the thread ID of the DInput8 thread and finds its window handle.

    // FILE *fpstdin = stdin, *fpstdout = stdout, *fpstderr = stderr;

    auto file_no = _fileno(stdout);
    if (AllocConsole())
    {
        SetConsoleTitle("Autoskill_METIN2");

        FILE *fpstdin = stdin, *fpstdout = stdout, *fpstderr = stderr;

        freopen_s(&fpstdin, "CONIN$", "r", stdin);
        freopen_s(&fpstdout, "CONOUT$", "w", stdout);
        freopen_s(&fpstderr, "CONOUT$", "w", stderr);
    }
    else
    {
        std::cerr << "AllocConsole failed!" << std::endl;
        return false; // Failed to allocate console
    }
    // freopen_s(&fp, "CONOUT$", "w", stdout); // sets cout to be used with our newly created console
    // GetStdHandle if you want to redirect output to a file or something else, but don't need asynchronous output

    // Set output mode to handle virtual terminal sequences
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE)
    {
        return false;
    }

    DWORD dwMode = 0;
    if (!GetConsoleMode(hOut, &dwMode))
    {
        return false;
    }

    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    if (!SetConsoleMode(hOut, dwMode))
    {
        return false;
    }

    std::cout << std::format(HEADER_FORMAT, " DLL injected successfully! ")
              << std::endl;

    std::cout << std::format("\033[31mfileno: {}\033[0m\n", file_no);
    std::cout << std::format("\033[31mfileno: {}\033[0m\n", _fileno(stdout));

    MH_STATUS status = MH_Initialize();
    if (status != MH_OK)
    {
        std::string sStatus = MH_StatusToString(status);
        DeInit(true, "Minhook init failed!\n" + sStatus);
        return false;
    }

    // SUCESS(CreateHookApiExWrapper(L"dinput8", "GetdfDIJoystick", &detourGetdfDIJoystick, reinterpret_cast<void **>(&pGetdfDIJoystick), reinterpret_cast<void **>(&pGetdfDIJoystickTarget)))
    // SUCESS(CreateHookApiExWrapper(L"dinput8", "DirectInput8Create", &detourDirectInput8Create, reinterpret_cast<void **>(&pDirectInput8Create), reinterpret_cast<void **>(&pDirectInput8CreateTarget)))
    SUCESS(CreateHookApiExWrapper(L"user32", "GetForegroundWindow", &detourGetForegroundWindow, reinterpret_cast<void **>(&pGetForegroundWindow), reinterpret_cast<void **>(&pGetForegroundWindowTarget)))
    // SUCESS(CreateHookApiExWrapper(L"user32", "GetRawInputDeviceList", &detourGetRawInputDeviceList, reinterpret_cast<void **>(&pGetRawInputDeviceList), reinterpret_cast<void **>(&pGetRawInputDeviceListTarget)))
    SUCESS(CreateHookApiExWrapper(L"user32", "GetRawInputData", &detourGetRawInputData, reinterpret_cast<void **>(&pGetRawInputData), reinterpret_cast<void **>(&pGetRawInputDataTarget)))
    // SUCESS(CreateHookApiExWrapper(L"user32", "GetKeyState", &detourGetKeyState, reinterpret_cast<void **>(&pGetKeyState), reinterpret_cast<void **>(&pGetKeyStateTarget)))
    // SUCESS(CreateHookApiExWrapper(L"user32", "GetAsyncKeyState", &detourGetAsyncKeyState, reinterpret_cast<void **>(&pGetAsyncKeyState), reinterpret_cast<void **>(&pGetAsyncKeyStateTarget))) // Gets called by this DLL quite often
    // SUCESS(CreateHookApiExWrapper(L"user32", "MsgWaitForMultipleObjectsEx", &detourMsgWaitForMultipleObjectsEx, reinterpret_cast<void **>(&pMsgWaitForMultipleObjectsEx), reinterpret_cast<void **>(&pMsgWaitForMultipleObjectsExTarget)))
    // SUCESS(CreateHookApiExWrapper(L"msvcr90", "fflush", &detourfflush, reinterpret_cast<void **>(&pfflush), reinterpret_cast<void **>(&pfflushTarget))) TODO: crashes? Did not help with output log location

    // status = MH_EnableHook(pGetdfDIJoystickTarget); // Enable the hook only for GetdfDIJoystick
    status = MH_EnableHook(MH_ALL_HOOKS);
    if (status != MH_OK)
    {
        std::string sStatus = MH_StatusToString(status);
        DeInit(true, "EnableHook failed!\n" + sStatus);
        return false;
    }
    else
    {
        std::cout << "EnableHook success!" << std::endl;
    }

    std::cout << std::format(HEADER_FORMAT, " Hooks initialized successfully! ")
              << std::endl;

    std::cout << "Waiting for METIN2 window..." << std::endl;
    while (!hwnd_main_window)
    {
        hwnd_main_window = FindWindow(NULL, "METIN2");
        if (!hwnd_main_window)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(100)); // Check every 100 milliseconds
        }
    }
    ReferenceStorage::getInstance().setHwndMainWindow(hwnd_main_window); // Store the main window handle in the reference storage for later use.
    std::cout << std::format("METIN2 window found: {:p}\n", static_cast<LPVOID>(hwnd_main_window));

    std::cout << "Waiting for DInput8 thread to start..." << std::endl;

    std::vector<DWORD> threadIDs;
    while (threadIDs.empty())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100)); // Wait for the DInput8 thread to start
        threadIDs = FindDInput8ThreadId();                           // Find the thread ID of the DInput8 thread so we can PostMessages to its window.
    }

    std::cout << "DInput8 thread IDs found: ";
    for (const auto &id : threadIDs)
    {
        std::cout << std::format("{:#0x}", id) << " ";
    }
    std::cout << std::endl;

    if (threadIDs.size() > 1)
    {
        DeInit(true, "Too many DInput8 threads found!");
        return false;
    }

    hwnd_dinput8 = FindDInput8Window(threadIDs[0], 0); // Find the window of the DInput8 thread so we can PostMessages to it.
    if (hwnd_dinput8 == NULL)
    {
        DeInit(true, "DInput8 window not found!");
        return false;
    }

    ReferenceStorage::getInstance().setHwndDInput8(hwnd_dinput8); // Store the DInput8 window handle in the reference storage for later use.

    std::cout << std::format("DInput8 window found: {:p}\n", static_cast<LPVOID>(hwnd_dinput8));

    std::cout << std::format(HEADER_FORMAT, " Handles found! ")
              << std::endl;

    return true;
}

DWORD __stdcall EjectThread(LPVOID lpParameter)
{
    FreeLibraryAndExitThread(*((HINSTANCE *)lpParameter), 0);
    return 0;
}

void App::DeInit(bool errorDeinit, std::string reason)
{
    // 1. Closes console file pointers.
    // 2. Uninitializes the MinHook library.
    // 3. Frees console.
    // 4. Frees the DLL and exits the thread.
    assert(deinit_counter == 0 && "DeInit called multiple times! This is not allowed!");
    deinit_counter++;

    std::cout << std::endl
              << std::format(HEADER_FORMAT, " " + reason + " ") << std::endl
              << std::flush;

    MH_Uninitialize();

    if (errorDeinit)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(3000)); // Wait for 1 second before exiting to allow any pending output to be flushed
    }

    if (fpstdin != nullptr)
    {
        fclose(fpstdin);
    }

    if (fpstdout != nullptr)
    {
        fclose(fpstdout);
    }

    if (fpstderr != nullptr)
    {
        fclose(fpstderr);
    }

    FreeConsole();

    FreeLibraryAndExitThread(DllHandle, 0); // Free the DLL and exit the thread
    // CreateThread(0, 0, EjectThread, (LPVOID)&DllHandle, 0, 0);

    return;
}

MH_STATUS App::CreateHookApiExWrapper(LPCWSTR pszModule, LPCSTR pszProcName, LPVOID pDetour, void **ppOriginal, void **ppTarget)
{
    MH_STATUS status = MH_CreateHookApiEx(pszModule, pszProcName, pDetour, ppOriginal, ppTarget);
    if (status != MH_OK)
    {
        std::string sStatus = MH_StatusToString(status);
        std::cout << pszProcName << " CreateHookApiEx failed: " << sStatus << std::endl;
        DeInit(true, "CreateHookApiEx failed: " + sStatus);
    }
    else
    {
        std::cout << pszProcName << " CreateHookApiEx success!" << std::endl;
    }
    return status;
}
