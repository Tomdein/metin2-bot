// dllmain.cpp : Defines the entry point for the DLL application.
#define WIN32_LEAN_AND_MEAN // Exclude rarely-used stuff from Windows headers

// Windows Header Files
#include <Windows.h>

#include "app.hpp"

// Globals
HINSTANCE DllHandle;

DWORD WINAPI MainThread()
{
    // Set the thread description for better debugging
    HRESULT hr = SetThreadDescription(GetCurrentThread(), L"dll_injection_main_loop");
    if (FAILED(hr))
    {
        // Call failed.
    }

    App app(DllHandle); // Create an instance of the App class
    return app.run();   // Run the application
}

BOOL APIENTRY DllMain(HMODULE hModule,
                      DWORD ul_reason_for_call,
                      LPVOID lpReserved)
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        DllHandle = hModule;
        CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)MainThread, NULL, 0, NULL);
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}