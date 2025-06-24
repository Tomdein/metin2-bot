// dllmain.cpp : Defines the entry point for the DLL application.
#define WIN32_LEAN_AND_MEAN // Exclude rarely-used stuff from Windows headers

// Windows Header Files
#include <Windows.h>
#include <dinput.h>
// #include <winuser.h>
#include <iostream>
#include <fstream>
#include <assert.h>

#include <MinHook.h>

#include "dinput-helpers.hpp"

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
            return false;    \
        }                    \
    }

// Defines
// #define VERBOSE_OUTPUT

// Globals
FILE *fp;
HINSTANCE DllHandle;
HWND hwnd_dinput8 = nullptr; // global pointer to DirectInput8 window
RAWINPUT rawInput = {};      // Raw input data structure. Filled at Init(). Coppied in GetRawInputData().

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

typedef HWND(WINAPI *GetForegroundWindow_t)();
GetForegroundWindow_t pGetForegroundWindow = nullptr; // original function pointer after hook
GetForegroundWindow_t pGetForegroundWindowTarget;     // original function pointer BEFORE hook
HWND WINAPI detourGetForegroundWindow()
{
    HWND hwnd = pGetForegroundWindow();
    std::cout << "GetForegroundWindow: " << std::hex << std::showbase << hwnd << std::dec << std::noshowbase << std::endl;

    // return hwnd;
    return (HWND)0x0181366A;
}

typedef UINT(WINAPI *GetRawInputDeviceList_t)(PRAWINPUTDEVICELIST pRawInputDeviceList, PUINT puiNumDevices, UINT cbSize);
GetRawInputDeviceList_t pGetRawInputDeviceList = nullptr; // original function pointer after hook
GetRawInputDeviceList_t pGetRawInputDeviceListTarget;     // original function pointer BEFORE hook
UINT WINAPI detourGetRawInputDeviceList(PRAWINPUTDEVICELIST pRawInputDeviceList, PUINT puiNumDevices, UINT cbSize)
{
    DWORD dinput8_threadID = GetCurrentThreadId(); // Get the current thread ID for debugging purposes
    std::cout << "GetCurrentThreadId called by threadID: " << dinput8_threadID << std::endl;

    UINT result = pGetRawInputDeviceList(pRawInputDeviceList, puiNumDevices, cbSize);
    std::cout << "GetRawInputDeviceList: \n";
    std::cout << "\tResult: " << std::hex << result << std::dec << std::endl;
    std::cout << "\tpRawInputDeviceList: " << pRawInputDeviceList << std::endl;
    std::cout << "\tpuiNumDevices: " << puiNumDevices << std::endl;
    std::cout << "\tcbSize: " << cbSize << std::endl;

    return result;
}

typedef UINT(WINAPI *GetRawInputData_t)(HRAWINPUT hRawInput, UINT uiCommand, LPVOID pData, PUINT pcbSize, UINT cbSizeHeader);
GetRawInputData_t pGetRawInputData = nullptr; // original function pointer after hook
GetRawInputData_t pGetRawInputDataTarget;     // original function pointer BEFORE hook
UINT WINAPI detourGetRawInputData(HRAWINPUT hRawInput, UINT uiCommand, LPVOID pData, PUINT pcbSize, UINT cbSizeHeader)
{
    if (hRawInput == 0)
    {
        std::cout << "GetRawInputData Intercepted";
        if (pData == nullptr)
        {
            std::cout << " | pData is null, setting pcbSize to 32." << std::endl;
            *pcbSize = sizeof(RAWINPUT); // Set size for the data
            return NULL;
        }
        else
        {
            std::cout << " | pData is not null, copy data to pData." << std::endl;
            memcpy(pData, &rawInput, sizeof(RAWINPUT)); // Copy the handle to pData
            return sizeof(RAWINPUT);
        }
    }

    UINT result = pGetRawInputData(hRawInput, uiCommand, pData, pcbSize, cbSizeHeader);

    std::cout << "GetRawInputData: \n";
    std::cout << "\tResult: " << std::hex << std::showbase << result << std::endl;
    std::cout << "\thRawInput: " << std::hex << std::showbase << hRawInput << std::endl;
    std::cout << "\tuiCommand: " << std::hex << std::showbase << uiCommand << std::endl;
    std::cout << "\tpData: " << std::hex << std::showbase << pData << std::endl;
    std::cout << "\tcbSize: " << std::dec << std::noshowbase << *pcbSize << std::endl;
    std::cout << "\tcbSizeHeader: " << cbSizeHeader << std::endl;

    // Call did not fail, steal the handle
    if (result != 0xFFFFFFFF)
    {
        if (pData != nullptr)
        {
            std::cout << "\thandle to device: " << std::hex << std::showbase << ((RAWINPUT *)pData)->header.hDevice << std::dec << std::noshowbase << std::endl;
        }
    }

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

// #define PoolMS 50 // Pooling interval in milliseconds
typedef DWORD(WINAPI *MsgWaitForMultipleObjectsEx_t)(DWORD nCount, const HANDLE *pHandles, DWORD dwMilliseconds, DWORD dwWakeMask, DWORD dwFlags);
MsgWaitForMultipleObjectsEx_t pMsgWaitForMultipleObjectsEx = nullptr; // original function pointer after hook
MsgWaitForMultipleObjectsEx_t pMsgWaitForMultipleObjectsExTarget;     // original function pointer BEFORE hook
DWORD WINAPI detourMsgWaitForMultipleObjectsEx(DWORD nCount, const HANDLE *pHandles, DWORD dwMilliseconds, DWORD dwWakeMask, DWORD dwFlags)
{
    DWORD result = pMsgWaitForMultipleObjectsEx(nCount, pHandles, dwMilliseconds, dwWakeMask, dwFlags);
    std::cout << "MsgWaitForMultipleObjectsEx: " << std::hex << result << std::dec << std::endl;
#ifdef VERBOSE_OUTPUT
    std::cout << "\tResult: " << std::hex << result << std::dec << std::endl;
    std::cout << "\tnCount: " << nCount << std::endl;
    std::cout << "\tpHandles: " << pHandles << std::endl;
    std::cout << "\tdwMilliseconds: " << dwMilliseconds << std::endl;
    std::cout << "\tdwWakeMask: " << dwWakeMask << std::endl;
    std::cout << "\tdwFlags: " << dwFlags << std::endl;
#endif

    return NULL;
    // return result;
}

DWORD __stdcall EjectThread(LPVOID lpParameter)
{
    Sleep(100);
    FreeLibraryAndExitThread(DllHandle, 0);
    return 0;
}

int deinit_counter = 0; // Counter to prevent multiple deinitializations
void DeInit(std::string reason)
{
    assert(deinit_counter == 0 && "DeInit called multiple times! This is not allowed!");
    deinit_counter++;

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

BOOL Init()
{
    AllocConsole();
    freopen_s(&fp, "CONOUT$", "w", stdout); // sets cout to be used with our newly created console

    MH_STATUS status = MH_Initialize();
    if (status != MH_OK)
    {
        std::string sStatus = MH_StatusToString(status);
        DeInit("Minhook init failed!\n" + sStatus);
        return false;
    }

    SUCESS(CreateHookApiExWrapper(L"dinput8", "GetdfDIJoystick", &detourGetdfDIJoystick, reinterpret_cast<void **>(&pGetdfDIJoystick), reinterpret_cast<void **>(&pGetdfDIJoystickTarget)))
    SUCESS(CreateHookApiExWrapper(L"dinput8", "DirectInput8Create", &detourDirectInput8Create, reinterpret_cast<void **>(&pDirectInput8Create), reinterpret_cast<void **>(&pDirectInput8CreateTarget)))
    SUCESS(CreateHookApiExWrapper(L"user32", "GetForegroundWindow", &detourGetForegroundWindow, reinterpret_cast<void **>(&pGetForegroundWindow), reinterpret_cast<void **>(&pGetForegroundWindowTarget)))
    SUCESS(CreateHookApiExWrapper(L"user32", "GetRawInputDeviceList", &detourGetRawInputDeviceList, reinterpret_cast<void **>(&pGetRawInputDeviceList), reinterpret_cast<void **>(&pGetRawInputDeviceListTarget)))
    SUCESS(CreateHookApiExWrapper(L"user32", "GetRawInputData", &detourGetRawInputData, reinterpret_cast<void **>(&pGetRawInputData), reinterpret_cast<void **>(&pGetRawInputDataTarget)))
    SUCESS(CreateHookApiExWrapper(L"user32", "GetKeyState", &detourGetKeyState, reinterpret_cast<void **>(&pGetKeyState), reinterpret_cast<void **>(&pGetKeyStateTarget)))
    // SUCESS(CreateHookApiExWrapper(L"user32", "GetAsyncKeyState", &detourGetAsyncKeyState, reinterpret_cast<void **>(&pGetAsyncKeyState), reinterpret_cast<void **>(&pGetAsyncKeyStateTarget))) // Gets called by this DLL quite often
    SUCESS(CreateHookApiExWrapper(L"user32", "MsgWaitForMultipleObjectsEx", &detourMsgWaitForMultipleObjectsEx, reinterpret_cast<void **>(&pMsgWaitForMultipleObjectsEx), reinterpret_cast<void **>(&pMsgWaitForMultipleObjectsExTarget)))

    // status = MH_EnableHook(pGetdfDIJoystickTarget); // Enable the hook only for GetdfDIJoystick
    status = MH_EnableHook(MH_ALL_HOOKS);
    if (status != MH_OK)
    {
        std::string sStatus = MH_StatusToString(status);
        DeInit("EnableHook failed!\n" + sStatus);
        return false;
    }
    else
    {
        std::cout << "EnableHook success!" << std::endl;
    }

    std::cout << "========== Hooks initialized successfully! ==========\n"
              << std::endl;

    std::cout << "Waiting for DInput8 thread to start..." << std::endl;

    std::vector<DWORD> threadIDs;
    while (threadIDs.empty())
    {
        Sleep(100);                        // Wait for the DInput8 thread to start
        threadIDs = FindDInput8ThreadId(); // Find the thread ID of the DInput8 thread so we can PostMessages to its window.
    }

    std::cout << "DInput8 thread IDs found: ";
    for (const auto &id : threadIDs)
    {
        std::cout << id << " ";
    }
    std::cout << std::endl;

    if (threadIDs.size() > 1)
    {
        DeInit("Too many DInput8 threads found!");
        return false;
    }

    hwnd_dinput8 = FindDInput8Window(threadIDs[0], 0); // Find the window of the DInput8 thread so we can PostMessages to it.
    if (hwnd_dinput8 == NULL)
    {
        DeInit("DInput8 window not found!");
        return false;
    }

    std::cout << "DInput8 window found: " << hwnd_dinput8 << std::endl;
    std::cout << "========== Handles found! ==========\n";

    return true;
}

DWORD WINAPI MainThread()
{
    if (!Init())
    {
        return 1; // Initialization failed, exit the thread
    }

    std::cout << "[0] Exit" << std::endl;

    // ========== Construct RAWKEYBOARD data ==========
    // typedef struct tagRAWKEYBOARD
    // {
    //     USHORT MakeCode;
    //     USHORT Flags;
    //     USHORT Reserved;
    //     USHORT VKey;
    //     UINT Message;
    //     ULONG ExtraInformation;
    // } RAWKEYBOARD, *PRAWKEYBOARD, *LPRAWKEYBOARD;

    USHORT MakeCode = 0x0039;   // Make code of the key
    USHORT Flags = RI_KEY_MAKE; // Flags for the key event, can be RI_KEY_MAKE, RI_KEY_BREAK, RI_KEY_E0 or RI_KEY_E1
    USHORT Reserved = 0;        // Reserved, must be 0
    USHORT VKey = VK_SPACE;     // Virtual key code of the key
    UINT Message = WM_KEYDOWN;  // Message for the key event, can be WM_KEYDOWN, WM_KEYUP, WM_SYSKEYDOWN or WM_SYSKEYUP (https://learn.microsoft.com/en-us/windows/win32/inputdev/keyboard-input-notifications)
    ULONG ExtraInformation = 0; // Extra information for the key event, can be used to store additional data

    RAWKEYBOARD rawKeyboard = {MakeCode, Flags, Reserved, VKey, Message, ExtraInformation}; // Raw keyboard data structure

    // ========== Construct rawInput header ==========
    // typedef struct tagRAWINPUTHEADER
    // {
    //     DWORD dwType;
    //     DWORD dwSize;
    //     HANDLE hDevice;
    //     WPARAM wParam;
    // } RAWINPUTHEADER, *PRAWINPUTHEADER, *LPRAWINPUTHEADER;

    DWORD dwType = RIM_TYPEKEYBOARD;     // Type of raw input, can be RIM_TYPEKEYBOARD or RIM_TYPEMOUSE or RIM_TYPEHID
    DWORD dwSize = sizeof(rawKeyboard);  // Size of the raw input data structure
    HANDLE hDevice = (HANDLE)0x33F81D43; // Handle to the raw input device // TODO: Can be NULL?
    // wParam can be one of the following:
    // WPARAM rawInputCode = RIM_INPUT; // Input occurred while the application was in the foreground. The application must call DefWindowProc so the system can perform cleanup.
    WPARAM rawInputCode = RIM_INPUTSINK; // Input occurred while the application was not in the foreground.

    RAWINPUTHEADER rawInputHeader = {dwType, dwSize, hDevice, rawInputCode}; // Header for raw input data

    // ========== Create handle ==========
    HGLOBAL hRaw = ::GlobalAlloc(GHND, sizeof(RAWINPUT));
    RAWINPUT *pRaw = reinterpret_cast<RAWINPUT *>(::GlobalLock(hRaw));
    // initialize the structure using pRaw
    pRaw->header = rawInputHeader;     // Set the header for raw input data
    pRaw->data.keyboard = rawKeyboard; // Set the keyboard data for raw input
    ::GlobalUnlock(hRaw);
    // use hRaw as the LPARAM

    // // ========== Construct rawInput ==========
    // // RAWINPUT rawInput = {.header = rawInputHeader, .data = {.keyboard = rawKeyboard}}; // C++20 designated initializers
    // RAWINPUT rawInput = {};               // Raw input data structure
    rawInput.header = rawInputHeader;     // Set the header for raw input data
    rawInput.data.keyboard = rawKeyboard; // Set the keyboard data for raw input

    // HRAWINPUT hRawInput = &rawInput; // Handle to the raw input device

    std::cout << "sizeof(RAWINPUT): " << sizeof(rawInput) << std::endl;

    int i = 0;
    while (1)
    {
        Sleep(50);
        if (GetAsyncKeyState(VK_NUMPAD0) & 1)
        {
            break;
        }

        i++;
        if (i % 10 == 0) // Activate key every 0,5 seconds
        {
            // Post a message to the DInput8 window to stimulate a new input readout
            // PostMessage(hwnd_dinput8, WM_INPUT, rawInputCode, (LPARAM)hRaw);
            PostMessage(hwnd_dinput8, WM_INPUT, rawInputCode, 0);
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