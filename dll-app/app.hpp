// app.hpp
// Author: [Tomas Deingruber]
// Date: [June 2025]
#pragma once

#include <Windows.h>
#include <iostream>
#include <functional>
#include <chrono>
#include <thread>
#include <vector>

#include <MinHook.h>

#include "dllCommon.hpp"
#include "taskManager.hpp"

#define IMPORT_BASE_METHODS(bClass, ...) using bClass::__VA_ARGS__;

class App
{
private:
    TaskManager taskManager; // Task manager for timed tasks

    HINSTANCE DllHandle;
    HWND hwnd_main_window = nullptr;
    HWND hwnd_dinput8 = nullptr;         // Global pointer to DirectInput8 window
    FILE *fpstdin, *fpstdout, *fpstderr; // File pointers for console redirection

public:
    App(HINSTANCE DllHandle);
    ~App() = default;

    // Runs the main loop of the application.
    int run();

    void printHelp();
    void setVerbosity(bool isVerbose) { verbose_output = isVerbose; }

private:
    bool Init();

    int deinit_counter = 0; // Counter to prevent multiple deinitializations
    void DeInit(bool errorDeinit, std::string reason);
    bool verbose_output = false;

    MH_STATUS CreateHookApiExWrapper(LPCWSTR pszModule, LPCSTR pszProcName, LPVOID pDetour, void **ppOriginal, void **ppTarget);
};
