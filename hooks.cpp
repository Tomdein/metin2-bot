#include "hooks.hpp"

#include <fstream>
#include <format>
#include <optional>

#include "rawInputTemplate.hpp"
#include "referenceStorage.hpp"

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

// Hooks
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

    LPDIRECTINPUT8 g_pDI = nullptr; // pointer to DirectInput object
    // DirectInput8A_IMPL g_pDIImpl;   // instance of DirectInput8A_IMPL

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

GetForegroundWindow_t pGetForegroundWindow = nullptr; // original function pointer after hook
GetForegroundWindow_t pGetForegroundWindowTarget;     // original function pointer BEFORE hook
HWND WINAPI detourGetForegroundWindow()
{
    HWND hwnd = pGetForegroundWindow();
    // std::cout << "GetForegroundWindow: " << std::hex << std::showbase << hwnd << std::dec << std::noshowbase << std::endl;

    // return hwnd;
    // return (HWND)0x01D9147E;
    return ReferenceStorage::getInstance().getHwndMainWindow(); // Return the main window handle from the ReferenceStorage
}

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

constexpr size_t RAWINPUT_SIZE = sizeof(RAWINPUTHEADER) + sizeof(RAWKEYBOARD); // Size of the raw input data structure
GetRawInputData_t pGetRawInputData = nullptr;                                  // original function pointer after hook
GetRawInputData_t pGetRawInputDataTarget;                                      // original function pointer BEFORE hook
UINT WINAPI detourGetRawInputData(HRAWINPUT hRawInput, UINT uiCommand, LPVOID pData, PUINT pcbSize, UINT cbSizeHeader)
{
    std::cout << std::format("\033[31mfileno: {}\033[0m\n", _fileno(stdout));

    if (hRawInput == 0)
    {
        std::cout << "\nGetRawInputData Intercepted";
        if (pData == nullptr)
        {
            std::cout << std::format(" | pData is null, setting pcbSize to {:#0x}.\n", RAWINPUT_SIZE);
            *pcbSize = RAWINPUT_SIZE; // Set size for the data
            return NULL;
        }
        else
        {
            std::cout << " | pData is not null, copy data to pData";
            RAWINPUT rawInput = rawInputTemplate; // Get a template of raw input data structure

            ReferenceStorage &refStorage = ReferenceStorage::getInstance();
            auto keyMsg = refStorage.keyMessageQueue.try_pop(); // Pop the last key message from the queue

            if (keyMsg == std::nullopt)
            {

                std::cout << " | sending empty key message!" << std::endl;
                std::cout << "\033[31mKey message queue is empty, cannot copy data to pData!\033[0m" << std::endl;
            }
            else
            {

                std::cout << ".\n\tMakeCode: " << std::hex << keyMsg->MakeCode << std::dec << std::endl;
                std::cout << "\tFlags: " << std::hex << keyMsg->Flags << std::dec << std::endl;
                std::cout << "\tVKey: " << std::hex << keyMsg->VKey << std::dec << std::endl;
                std::cout << "\tMessage: " << keyMsg->Message << "=" << (keyMsg->Message == WM_KEYDOWN ? "WM_KEYDOWN" : (keyMsg->Message == WM_KEYUP ? "WM_KEYUP" : "Unknown")) << std::endl;
                // std::cout << std::format(" | sending key {:#0x}|{:#0x}|{}", keyMsg->MakeCode, keyMsg->VKey, (keyMsg->Message == WM_KEYDOWN) ? "WM_KEYDOWN" : (keyMsg->Message == WM_KEYUP) ? "WM_KEYUP"
                //                                                                                                                                                                            : "NULL")
                //           << std::endl;
                rawInput.data.keyboard.MakeCode = keyMsg->MakeCode; // Copy the MakeCode from the key message
                rawInput.data.keyboard.Flags = keyMsg->Flags;       // Copy the Flags from the key message
                rawInput.data.keyboard.VKey = keyMsg->VKey;         // Copy the VKey from the key message
                rawInput.data.keyboard.Message = keyMsg->Message;   // Copy the Message from the key message
            }

            RAWINPUT *pDataCasted = reinterpret_cast<RAWINPUT *>(pData); // Set pData to point to the raw input data structure
            pDataCasted->header = rawInput.header;                       // Copy the header from the raw input template
            pDataCasted->data.keyboard = rawInput.data.keyboard;         // Copy the keyboard data from the raw
            // memcpy(pData, &rawInput, RAWINPUT_SIZE); // Copy the handle to pData

            return RAWINPUT_SIZE; // Return the size of the raw input data structure
        }
    }

    UINT result = pGetRawInputData(hRawInput, uiCommand, pData, pcbSize, cbSizeHeader);

    std::cout << "\nGetRawInputData:\n";
    std::cout << std::format("\tResult: {:#0x}\n", result);
    std::cout << std::format("\thRawInput: {:#0x}\n", reinterpret_cast<intptr_t>(hRawInput));
    std::cout << std::format("\tuiCommand: {:#0x}\n", uiCommand);
    std::cout << std::format("\tpData: {:p}\n", pData);
    // std::cout << std::format("\tpData: {:#0x}\n", reinterpret_cast<intptr_t>(pData));
    std::cout << "\tcbSize: " << *pcbSize << "\n";
    std::cout << "\tcbSizeHeader: " << cbSizeHeader << std::endl;

    // Call did not fail, steal the handle
    if (result != 0xFFFFFFFF)
    {
        if (pData != nullptr)
        {
            std::cout << std::format("\thandle to device: {:p}", ((RAWINPUT *)pData)->header.hDevice) << std::endl;
        }
    }

    if (pData != nullptr)
    {
        // If pData is not null, we can print the MakeCode and VKey
        RAWINPUT *rawInput = reinterpret_cast<RAWINPUT *>(pData);
        std::cout << "\tMakeCode: " << std::hex << rawInput->data.keyboard.MakeCode << std::dec << std::endl;
        std::cout << "\tVKey: " << std::hex << rawInput->data.keyboard.VKey << std::dec << std::endl;
        std::cout << "\tMessage: " << rawInput->data.keyboard.Message << "=" << (rawInput->data.keyboard.Message == WM_KEYDOWN ? "WM_KEYDOWN" : (rawInput->data.keyboard.Message == WM_KEYUP ? "WM_KEYUP" : "Unknown")) << std::endl;
    }

    return result;
}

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

fflush_t pfflush = nullptr; // original function pointer after hook
fflush_t pfflushTarget;     // original function pointer BEFORE hook
int WINAPI detourfflush(FILE *stream)
{
    int result = pfflush(stream);

    char fileName[1024] = {};
    GetFinalPathNameByHandle(stream, fileName, sizeof(fileName), FILE_NAME_NORMALIZED | VOLUME_NAME_DOS);

    std::cout << std::format("fflush: {:p}, file name: {}\n", reinterpret_cast<void *>(stream), fileName);

    return result;
}
