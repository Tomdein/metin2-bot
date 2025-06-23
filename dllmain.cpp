// dllmain.cpp : Defines the entry point for the DLL application.
#define WIN32_LEAN_AND_MEAN // Exclude rarely-used stuff from Windows headers
// Windows Header Files
#include <Windows.h>

#include <dinput.h>
// #include <winuser.h>

#include <iostream>
#include <fstream>

#include <MinHook.h>

#if _WIN64
#ifdef NDEBUG
// nondebug
#pragma comment(lib, "minhook.x64.lib")
#else
// debug code
#pragma comment(lib, "minhook.x64d.lib")
#endif
#else
#ifdef NDEBUG
// nondebug
#pragma comment(lib, "minhook.x32.lib")
#else
// debug code
#pragma comment(lib, "minhook.x32d.lib")
#endif
#endif

#define SUCESS(hook)         \
    {                        \
        if ((hook) != MH_OK) \
        {                    \
            return;          \
        }                    \
    }

// Defines
// #define VERBOSE_OUTPUT

// Globals
FILE *fp;
HINSTANCE DllHandle;

// Hooks
typedef LPCDIDATAFORMAT(WINAPI *GetdfDIJoystick_t)();
GetdfDIJoystick_t pGetdfDIJoystick = nullptr; // original function pointer after hook
GetdfDIJoystick_t pGetdfDIJoystickTarget;     // original function pointer BEFORE hook do not call this!
LPCDIDATAFORMAT WINAPI detourGetdfDIJoystick()
{
    LPCDIDATAFORMAT result = pGetdfDIJoystick();
    std::cout << "GetdfDIJoystick: \n";

    std::ofstream myfile("C:/Users/deing/Desktop/metin-dll-inject.txt");
    myfile << "GetdfDIJoystick\n";
    myfile.close();

    return result;
}
typedef HRESULT(WINAPI *CreateDevice_t)(THIS_ REFGUID, LPDIRECTINPUTDEVICE8A *, LPUNKNOWN);
typedef HRESULT(WINAPI *EnumDevices_t)(THIS_ DWORD, LPDIENUMDEVICESCALLBACKA, LPVOID, DWORD);
typedef HRESULT(WINAPI *GetDeviceStatus_t)(THIS_ REFGUID);
typedef HRESULT(WINAPI *RunControlPanel_t)(THIS_ HWND, DWORD);
typedef HRESULT(WINAPI *Initialize_t)(THIS_ HINSTANCE, DWORD);
typedef HRESULT(WINAPI *FindDevice_t)(THIS_ REFGUID, LPCSTR, LPGUID);
typedef HRESULT(WINAPI *EnumDevicesBySemantics_t)(THIS_ LPCSTR, LPDIACTIONFORMATA, LPDIENUMDEVICESBYSEMANTICSCBA, LPVOID, DWORD);
typedef HRESULT(WINAPI *ConfigureDevices_t)(THIS_ LPDICONFIGUREDEVICESCALLBACK, LPDICONFIGUREDEVICESPARAMSA, DWORD, LPVOID);

CreateDevice_t pCreateDevice = nullptr;                     // original function pointer after hook
EnumDevices_t pEnumDevices = nullptr;                       // original function pointer after hook
GetDeviceStatus_t pGetDeviceStatus = nullptr;               // original function pointer after hook
RunControlPanel_t pRunControlPanel = nullptr;               // original function pointer after hook
Initialize_t pInitialize = nullptr;                         // original function pointer after hook
FindDevice_t pFindDevice = nullptr;                         // original function pointer after hook
EnumDevicesBySemantics_t pEnumDevicesBySemantics = nullptr; // original function pointer after hook
ConfigureDevices_t pConfigureDevices = nullptr;             // original function pointer after hook

HRESULT WINAPI detourCreateDevice(THIS_ REFGUID rguid, LPDIRECTINPUTDEVICE8A *ppDevice, LPUNKNOWN pUnkOuter)
{
    HRESULT result = pCreateDevice(rguid, ppDevice, pUnkOuter);
    std::cout << "CreateDevice: intercepted\n";
    // std::cout << "CreateDevice: \n";
    // std::cout << "\tResult: " << std::hex << result << std::dec << std::endl;
    // std::cout << "\trguid: " << rguid.Data1 << "-" << rguid.Data2 << "-" << rguid.Data3 << "-"
    //           << static_cast<int>(rguid.Data4[0]) << static_cast<int>(rguid.Data4[1]) << "-"
    //           << static_cast<int>(rguid.Data4[2]) << static_cast<int>(rguid.Data4[3])
    //           << static_cast<int>(rguid.Data4[4]) << static_cast<int>(rguid.Data4[5])
    //           << static_cast<int>(rguid.Data4[6]) << static_cast<int>(rguid.Data4[7]) << std::endl;
    // std::cout << "\tppDevice: " << ppDevice << std::endl;

    return result;
}

HRESULT WINAPI detourEnumDevices(THIS_ DWORD dwDevType, LPDIENUMDEVICESCALLBACKA lpCallback, LPVOID pvRef, DWORD dwFlags)
{
    HRESULT result = pEnumDevices(dwDevType, lpCallback, pvRef, dwFlags);
    std::cout << "EnumDevices: intercepted\n";
    // std::cout << "EnumDevices: \n";
    // std::cout << "\tResult: " << std::hex << result << std::dec << std::endl;
    // std::cout << "\tdwDevType: " << dwDevType << std::endl;
    // std::cout << "\tlpCallback: " << lpCallback << std::endl;
    // std::cout << "\tpvRef: " << pvRef << std::endl;
    // std::cout << "\tdwFlags: " << dwFlags << std::endl;

    return result;
}

HRESULT WINAPI detourGetDeviceStatus(THIS_ REFGUID rguid)
{
    HRESULT result = pGetDeviceStatus(rguid);
    std::cout << "GetDeviceStatus: intercepted\n";
    // std::cout << "GetDeviceStatus: \n";
    // std::cout << "\tResult: " << std::hex << result << std::dec << std::endl;
    // std::cout << "\trguid: " << rguid.Data1 << "-" << rguid.Data2 << "-" << rguid.Data3 << "-"
    //           << static_cast<int>(rguid.Data4[0]) << static_cast<int>(rguid.Data4[1]) << "-"
    //           << static_cast<int>(rguid.Data4[2]) << static_cast<int>(rguid.Data4[3])
    //           << static_cast<int>(rguid.Data4[4]) << static_cast<int>(rguid.Data4[5])
    //           << static_cast<int>(rguid.Data4[6]) << static_cast<int>(rguid.Data4[7]) << std::endl;

    return result;
}

HRESULT WINAPI detourRunControlPanel(THIS_ HWND hwndOwner, DWORD dwFlags)
{
    HRESULT result = pRunControlPanel(hwndOwner, dwFlags);
    std::cout << "RunControlPanel: intercepted\n";
    // std::cout << "RunControlPanel: \n";
    // std::cout << "\tResult: " << std::hex << result << std::dec << std::endl;
    // std::cout << "\thwndOwner: " << hwndOwner << std::endl;
    // std::cout << "\tdwFlags: " << dwFlags << std::endl;

    return result;
}

HRESULT WINAPI detourInitialize(THIS_ HINSTANCE hinst, DWORD dwVersion)
{
    HRESULT result = pInitialize(hinst, dwVersion);
    std::cout << "Initialize: intercepted\n";
    // std::cout << "Initialize: \n";
    // std::cout << "\tResult: " << std::hex << result << std::dec << std::endl;
    // std::cout << "\thinst: " << hinst << std::endl;
    // std::cout << "\tdwVersion: " << dwVersion << std::endl;

    return result;
}

HRESULT WINAPI detourFindDevice(THIS_ REFGUID rguid, LPCSTR pszName, LPGUID pguidInstance)
{
    HRESULT result = pFindDevice(rguid, pszName, pguidInstance);
    std::cout << "FindDevice: intercepted\n";
    // std::cout << "FindDevice: \n";
    // std::cout << "\tResult: " << std::hex << result << std::dec << std::endl;
    // std::cout << "\trguid: " << rguid.Data1 << "-" << rguid.Data2 << "-" << rguid.Data3 << "-"
    //           << static_cast<int>(rguid.Data4[0]) << static_cast<int>(rguid.Data4[1]) << "-"
    //           << static_cast<int>(rguid.Data4[2]) << static_cast<int>(rguid.Data4[3])
    //           << static_cast<int>(rguid.Data4[4]) << static_cast<int>(rguid.Data4[5])
    //           << static_cast<int>(rguid.Data4[6]) << static_cast<int>(rguid.Data4[7]) << std::endl;
    // std::cout << "\tpszName: " << pszName << std::endl;
    // std::cout << "\tpguidInstance: " << pguidInstance << std::endl;

    return result;
}

HRESULT WINAPI detourEnumDevicesBySemantics(THIS_ LPCSTR lpszUserName, LPDIACTIONFORMATA lpActionFormat, LPDIENUMDEVICESBYSEMANTICSCBA lpCallback, LPVOID pvRef, DWORD dwFlags)
{
    HRESULT result = pEnumDevicesBySemantics(lpszUserName, lpActionFormat, lpCallback, pvRef, dwFlags);
    std::cout << "EnumDevicesBySemantics: intercepted\n";
    // std::cout << "EnumDevicesBySemantics: \n";
    // std::cout << "\tResult: " << std::hex << result << std::dec << std::endl;
    // std::cout << "\tlpszUserName: " << lpszUserName << std::endl;
    // std::cout << "\tlpActionFormat: " << lpActionFormat << std::endl;
    // std::cout << "\tlpCallback: " << lpCallback << std::endl;
    // std::cout << "\tpvRef: " << pvRef << std::endl;
    // std::cout << "\tdwFlags: " << dwFlags << std::endl;

    return result;
}

HRESULT WINAPI detourConfigureDevices(THIS_ LPDICONFIGUREDEVICESCALLBACK lpCallback, LPDICONFIGUREDEVICESPARAMSA lpdiConfigParams, DWORD dwFlags, LPVOID pvRef)
{
    HRESULT result = pConfigureDevices(lpCallback, lpdiConfigParams, dwFlags, pvRef);
    std::cout << "ConfigureDevices: intercepted\n";
    // std::cout << "ConfigureDevices: \n";
    // std::cout << "\tResult: " << std::hex << result << std::dec << std::endl;
    // std::cout << "\tlpCallback: " << lpCallback << std::endl;
    // std::cout << "\tlpdiConfigParams: " << lpdiConfigParams << std::endl;
    // std::cout << "\tdwFlags: " << dwFlags << std::endl;
    // std::cout << "\tpvRef: " << pvRef << std::endl;

    return result;
}

struct DirectInput8A_IMPL : IDirectInput8A
{
    // IUnknown methods
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppvObject)
    {
        std::cout << "QueryInterface called\n";
        return E_NOINTERFACE;
    };
    ULONG STDMETHODCALLTYPE AddRef()
    {
        std::cout << "AddRef called\n";
        return 1;
    };
    ULONG STDMETHODCALLTYPE Release()
    {
        std::cout << "Release called\n";
        return 1;
    };

    // IDirectInput8A methods
    HRESULT STDMETHODCALLTYPE CreateDevice(REFGUID rguid, LPDIRECTINPUTDEVICE8A *ppDevice, LPUNKNOWN pUnkOuter)
    {
        std::cout << "CreateDevice called\n";
        return pCreateDevice(rguid, ppDevice, pUnkOuter);
    };
    HRESULT STDMETHODCALLTYPE EnumDevices(DWORD dwDevType, LPDIENUMDEVICESCALLBACKA lpCallback, LPVOID pvRef, DWORD dwFlags)
    {
        std::cout << "EnumDevices called\n";
        return pEnumDevices(dwDevType, lpCallback, pvRef, dwFlags);
    };
    HRESULT STDMETHODCALLTYPE GetDeviceStatus(REFGUID rguid)
    {
        std::cout << "GetDeviceStatus called\n";
        return pGetDeviceStatus(rguid);
    };
    HRESULT STDMETHODCALLTYPE RunControlPanel(HWND hwndOwner, DWORD dwFlags)
    {
        std::cout << "RunControlPanel called\n";
        return pRunControlPanel(hwndOwner, dwFlags);
    };
    HRESULT STDMETHODCALLTYPE Initialize(HINSTANCE hinst, DWORD dwVersion)
    {
        std::cout << "Initialize called\n";
        return pInitialize(hinst, dwVersion);
    };
    HRESULT STDMETHODCALLTYPE FindDevice(REFGUID rguid, LPCSTR pszName, LPGUID pguidInstance)
    {
        std::cout << "FindDevice called\n";
        return pFindDevice(rguid, pszName, pguidInstance);
    };
    HRESULT STDMETHODCALLTYPE EnumDevicesBySemantics(LPCSTR lpszUserName, LPDIACTIONFORMATA lpActionFormat, LPDIENUMDEVICESBYSEMANTICSCBA lpCallback, LPVOID pvRef, DWORD dwFlags)
    {
        std::cout << "EnumDevicesBySemantics called\n";
        return pEnumDevicesBySemantics(lpszUserName, lpActionFormat, lpCallback, pvRef, dwFlags);
    };
    HRESULT STDMETHODCALLTYPE ConfigureDevices(LPDICONFIGUREDEVICESCALLBACK lpCallback, LPDICONFIGUREDEVICESPARAMSA lpdiConfigParams, DWORD dwFlags, LPVOID pvRef)
    {
        std::cout << "ConfigureDevices called\n";
        return pConfigureDevices(lpCallback, lpdiConfigParams, dwFlags, pvRef);
    };

    // Additional methods can be added here
};

LPDIRECTINPUT8 g_pDI = nullptr; // global pointer to DirectInput object
DirectInput8A_IMPL g_pDIImpl;   // global instance of DirectInput8A_IMPL

typedef HRESULT(WINAPI *DirectInput8Create_t)(HINSTANCE hinst, DWORD dwVersion, REFIID riidltf, LPVOID *ppvOut, LPUNKNOWN punkOuter);
DirectInput8Create_t pDirectInput8Create = nullptr; // original function pointer after hook
DirectInput8Create_t pDirectInput8CreateTarget;     // original function pointer BEFORE hook do not call this!
HRESULT WINAPI detourDirectInput8Create(HINSTANCE hinst, DWORD dwVersion, REFIID riidltf, LPVOID *ppvOut, LPUNKNOWN punkOuter)
{
    HRESULT result = pDirectInput8Create(hinst, dwVersion, riidltf, ppvOut, punkOuter);
    std::cout << "DirectInput8Create: \n";
    std::cout << "\tResult: " << std::hex << result << std::dec << std::endl;
    std::cout << "\triidltf: " << std::hex << riidltf.Data1 << "-" << riidltf.Data2 << "-" << riidltf.Data3 << "-"
              << static_cast<int>(riidltf.Data4[0]) << static_cast<int>(riidltf.Data4[1]) << "-"
              << static_cast<int>(riidltf.Data4[2]) << static_cast<int>(riidltf.Data4[3])
              << static_cast<int>(riidltf.Data4[4]) << static_cast<int>(riidltf.Data4[5])
              << static_cast<int>(riidltf.Data4[6]) << static_cast<int>(riidltf.Data4[7]) << std::endl;
    std::cout << "\tppvOut: " << ppvOut << std::endl;

    g_pDI = reinterpret_cast<LPDIRECTINPUT8>(ppvOut);
    void **pVTable = *(void ***)(g_pDI);

    // pCreateDevice = reinterpret_cast<CreateDevice_t>(pVTable[3]);
    // pEnumDevices = reinterpret_cast<EnumDevices_t>(pVTable[4]);
    // pGetDeviceStatus = reinterpret_cast<GetDeviceStatus_t>(pVTable[5]);
    // pRunControlPanel = reinterpret_cast<RunControlPanel_t>(pVTable[6]);
    // pInitialize = reinterpret_cast<Initialize_t>(pVTable[7]);
    // pFindDevice = reinterpret_cast<FindDevice_t>(pVTable[8]);
    // pEnumDevicesBySemantics = reinterpret_cast<EnumDevicesBySemantics_t>(pVTable[9]);
    // pConfigureDevices = reinterpret_cast<ConfigureDevices_t>(pVTable[10]);

    MH_CreateHook((LPVOID)pVTable[3], &detourCreateDevice, (LPVOID *)&pCreateDevice);
    MH_EnableHook((LPVOID)pVTable[3]);
    MH_CreateHook((LPVOID)pVTable[4], &detourEnumDevices, (LPVOID *)&pEnumDevices);
    MH_EnableHook((LPVOID)pVTable[4]);
    MH_CreateHook((LPVOID)pVTable[5], &detourGetDeviceStatus, (LPVOID *)&pGetDeviceStatus);
    MH_EnableHook((LPVOID)pVTable[5]);
    MH_CreateHook((LPVOID)pVTable[6], &detourRunControlPanel, (LPVOID *)&pRunControlPanel);
    MH_EnableHook((LPVOID)pVTable[6]);
    MH_CreateHook((LPVOID)pVTable[7], &detourInitialize, (LPVOID *)&pInitialize);
    MH_EnableHook((LPVOID)pVTable[7]);
    MH_CreateHook((LPVOID)pVTable[8], &detourFindDevice, (LPVOID *)&pFindDevice);
    MH_EnableHook((LPVOID)pVTable[8]);
    MH_CreateHook((LPVOID)pVTable[9], &detourEnumDevicesBySemantics, (LPVOID *)&pEnumDevicesBySemantics);
    MH_EnableHook((LPVOID)pVTable[9]);
    MH_CreateHook((LPVOID)pVTable[10], &detourConfigureDevices, (LPVOID *)&pConfigureDevices);
    MH_EnableHook((LPVOID)pVTable[10]);

    // ppvOut = NULL; // Set the output to our custom implementation
    return result;
}

typedef UINT(WINAPI *GetRawInputData_t)(HRAWINPUT hRawInput, UINT uiCommand, LPVOID pData, PUINT pcbSize, UINT cbSizeHeader);
GetRawInputData_t pGetRawInputData = nullptr; // original function pointer after hook
GetRawInputData_t pGetRawInputDataTarget;     // original function pointer BEFORE hook
UINT WINAPI detourGetRawInputData(HRAWINPUT hRawInput, UINT uiCommand, LPVOID pData, PUINT pcbSize, UINT cbSizeHeader)
{
    UINT result = pGetRawInputData(hRawInput, uiCommand, pData, pcbSize, cbSizeHeader);
    std::cout << "GetRawInputData: \n";
    std::cout << "\tResult: " << std::hex << result << std::dec << std::endl;
    std::cout << "\thRawInput: " << hRawInput << std::endl;
    std::cout << "\tuiCommand: " << uiCommand << std::endl;
    std::cout << "\tpData: " << pData << std::endl;
    std::cout << "\tpcbSize: " << pcbSize << std::endl;
    std::cout << "\tcbSizeHeader: " << cbSizeHeader << std::endl;

    return result;
}

typedef SHORT(WINAPI *GetKeyState_t)(int nVirtKey);
GetKeyState_t pGetKeyState = nullptr; // original function pointer after hook
GetKeyState_t pGetKeyStateTarget;     // original function pointer BEFORE hook
SHORT WINAPI detourGetKeyState(int nVirtKey)
{
    SHORT result = pGetKeyState(nVirtKey);
    std::cout << "GetKeyState: " << std::hex << nVirtKey << std::dec << std::endl;

#ifdef VERBOSE_OUTPUT
    // Example: Print the state of the key
    if (result & 0x8000)
    {
        std::cout << "Key " << nVirtKey << " is pressed." << std::endl;
    }
    else
    {
        std::cout << "Key " << nVirtKey << " is not pressed." << std::endl;
    }
#endif

    return result;
}

typedef HRESULT(WINAPI *GetAsyncKeyState_t)(int nVirtKey);
GetAsyncKeyState_t pGetAsyncKeyState = nullptr; // original function pointer after hook
GetAsyncKeyState_t pGetAsyncKeyStateTarget;     // original function pointer BEFORE hook
SHORT WINAPI detourGetAsyncKeyState(int nVirtKey)
{
    SHORT result = pGetAsyncKeyState(nVirtKey);
    std::cout << "GetAsyncKeyState: " << std::hex << nVirtKey << std::dec << std::endl;

#ifdef VERBOSE_OUTPUT
    // Example: Print the state of the key
    if (result & 0x8000)
    {
        std::cout << std::hex << "Key " << nVirtKey << " is pressed." << std::endl;
    }
    else
    {
        std::cout << "Key " << nVirtKey << " is not pressed." << std::endl;
    }
#endif

    return result;
}

DWORD __stdcall EjectThread(LPVOID lpParameter)
{
    Sleep(100);
    FreeLibraryAndExitThread(DllHandle, 0);
    return 0;
}

void DeInit(std::string reason)
{
    MH_Uninitialize();
    std::cout << reason << std::endl;
    Sleep(5000);
    if (fp != nullptr)
        fclose(fp);
    FreeConsole();
    CreateThread(0, 0, EjectThread, 0, 0, 0);
    return;
}

MH_STATUS __stdcall CreateHookApiExWrapper(LPCWSTR pszModule, LPCSTR pszProcName, LPVOID pDetour, void **ppOriginal, void **ppTarget)
{
    MH_STATUS status = MH_CreateHookApiEx(pszModule, pszProcName, pDetour, ppOriginal, ppTarget);
    if (status != MH_OK)
    {
        std::string sStatus = MH_StatusToString(status);
        std::cout << pszProcName << " CreateHookApiEx failed: " << sStatus << std::endl;
        DeInit("CreateHookApiEx failed: " + sStatus);
    }
    else
    {
        std::cout << pszProcName << " CreateHookApiEx success!" << std::endl;
    }
    return status;
}

void Init()
{
    AllocConsole();
    freopen_s(&fp, "CONOUT$", "w", stdout); // sets cout to be used with our newly created console

    MH_STATUS status = MH_Initialize();
    if (status != MH_OK)
    {
        std::string sStatus = MH_StatusToString(status);
        DeInit("Minhook init failed!\n" + sStatus);
        return;
    }

    SUCESS(CreateHookApiExWrapper(L"dinput8", "GetdfDIJoystick", &detourGetdfDIJoystick, reinterpret_cast<void **>(&pGetdfDIJoystick), reinterpret_cast<void **>(&pGetdfDIJoystickTarget)))
    SUCESS(CreateHookApiExWrapper(L"dinput8", "DirectInput8Create", &detourDirectInput8Create, reinterpret_cast<void **>(&pDirectInput8Create), reinterpret_cast<void **>(&pDirectInput8CreateTarget)))
    SUCESS(CreateHookApiExWrapper(L"user32", "GetRawInputData", &detourGetRawInputData, reinterpret_cast<void **>(&pGetRawInputData), reinterpret_cast<void **>(&pGetRawInputDataTarget)))
    SUCESS(CreateHookApiExWrapper(L"user32", "GetKeyState", &detourGetKeyState, reinterpret_cast<void **>(&pGetKeyState), reinterpret_cast<void **>(&pGetKeyStateTarget)))
    // SUCESS(CreateHookApiExWrapper(L"user32", "GetAsyncKeyState", &detourGetAsyncKeyState, reinterpret_cast<void **>(&pGetAsyncKeyState), reinterpret_cast<void **>(&pGetAsyncKeyStateTarget))) // Gets called by this DLL quite often

    // status = MH_EnableHook(pGetdfDIJoystickTarget); // Enable the hook only for GetdfDIJoystick
    status = MH_EnableHook(MH_ALL_HOOKS);
    if (status != MH_OK)
    {
        std::string sStatus = MH_StatusToString(status);
        DeInit("EnableHook failed!\n" + sStatus);
        return;
    }
    else
    {
        std::cout << "EnableHook success!" << std::endl;
    }
}

DWORD WINAPI MainThread()
{
    Init();

    std::cout << "[0] Exit" << std::endl;

    while (1)
    {
        Sleep(50);
        if (GetAsyncKeyState(VK_NUMPAD0) & 1)
        {
            break;
        }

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

    DeInit("Exiting normaly");
    return 0;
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