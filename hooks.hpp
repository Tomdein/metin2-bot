// hooks.hpp
// Author: [Tomas Deingruber]
// Date: [June 2025]
#pragma once

#define WIN32_LEAN_AND_MEAN // Exclude rarely-used stuff from Windows headers

// Windows Header Files
#include <Windows.h>
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>
#include <iostream>

#include <MinHook.h>

#define SUCESS(hook)         \
    {                        \
        if ((hook) != MH_OK) \
        {                    \
            return false;    \
        }                    \
    }

// Defines
// #define VERBOSE_OUTPUT

typedef LPCDIDATAFORMAT(WINAPI *GetdfDIJoystick_t)();

typedef HRESULT(WINAPI *CreateDevice_t)(THIS_ REFGUID, LPDIRECTINPUTDEVICE8A *, LPUNKNOWN);
typedef HRESULT(WINAPI *EnumDevices_t)(THIS_ DWORD, LPDIENUMDEVICESCALLBACKA, LPVOID, DWORD);
typedef HRESULT(WINAPI *GetDeviceStatus_t)(THIS_ REFGUID);
typedef HRESULT(WINAPI *RunControlPanel_t)(THIS_ HWND, DWORD);
typedef HRESULT(WINAPI *Initialize_t)(THIS_ HINSTANCE, DWORD);
typedef HRESULT(WINAPI *FindDevice_t)(THIS_ REFGUID, LPCSTR, LPGUID);
typedef HRESULT(WINAPI *EnumDevicesBySemantics_t)(THIS_ LPCSTR, LPDIACTIONFORMATA, LPDIENUMDEVICESBYSEMANTICSCBA, LPVOID, DWORD);
typedef HRESULT(WINAPI *ConfigureDevices_t)(THIS_ LPDICONFIGUREDEVICESCALLBACK, LPDICONFIGUREDEVICESPARAMSA, DWORD, LPVOID);

typedef HRESULT(WINAPI *DirectInput8Create_t)(HINSTANCE hinst, DWORD dwVersion, REFIID riidltf, LPVOID *ppvOut, LPUNKNOWN punkOuter);
typedef HWND(WINAPI *GetForegroundWindow_t)();
typedef UINT(WINAPI *GetRawInputDeviceList_t)(PRAWINPUTDEVICELIST pRawInputDeviceList, PUINT puiNumDevices, UINT cbSize);
typedef UINT(WINAPI *GetRawInputData_t)(HRAWINPUT hRawInput, UINT uiCommand, LPVOID pData, PUINT pcbSize, UINT cbSizeHeader);
typedef SHORT(WINAPI *GetKeyState_t)(int nVirtKey);
typedef HRESULT(WINAPI *GetAsyncKeyState_t)(int nVirtKey);
typedef DWORD(WINAPI *MsgWaitForMultipleObjectsEx_t)(DWORD nCount, const HANDLE *pHandles, DWORD dwMilliseconds, DWORD dwWakeMask, DWORD dwFlags);
typedef int(WINAPI *fflush_t)(FILE *stream);

extern GetdfDIJoystick_t pGetdfDIJoystick;       // original function pointer after hook
extern GetdfDIJoystick_t pGetdfDIJoystickTarget; // original function pointer BEFORE hook do not call this!

extern CreateDevice_t pCreateDevice;                     // original function pointer after hook
extern EnumDevices_t pEnumDevices;                       // original function pointer after hook
extern GetDeviceStatus_t pGetDeviceStatus;               // original function pointer after hook
extern RunControlPanel_t pRunControlPanel;               // original function pointer after hook
extern Initialize_t pInitialize;                         // original function pointer after hook
extern FindDevice_t pFindDevice;                         // original function pointer after hook
extern EnumDevicesBySemantics_t pEnumDevicesBySemantics; // original function pointer after hook
extern ConfigureDevices_t pConfigureDevices;             // original function pointer after hook

extern DirectInput8Create_t pDirectInput8Create;       // original function pointer after hook
extern DirectInput8Create_t pDirectInput8CreateTarget; // original function pointer BEFORE hook do not call this!

extern GetForegroundWindow_t pGetForegroundWindow;       // original function pointer after hook
extern GetForegroundWindow_t pGetForegroundWindowTarget; // original function pointer BEFORE hook

extern GetRawInputDeviceList_t pGetRawInputDeviceList;       // original function pointer after hook
extern GetRawInputDeviceList_t pGetRawInputDeviceListTarget; // original function pointer BEFORE hook

extern GetRawInputData_t pGetRawInputData;       // original function pointer after hook
extern GetRawInputData_t pGetRawInputDataTarget; // original function pointer BEFORE hook

extern GetKeyState_t pGetKeyState;       // original function pointer after hook
extern GetKeyState_t pGetKeyStateTarget; // original function pointer BEFORE hook

extern GetAsyncKeyState_t pGetAsyncKeyState;       // original function pointer after hook
extern GetAsyncKeyState_t pGetAsyncKeyStateTarget; // original function pointer BEFORE hook

extern MsgWaitForMultipleObjectsEx_t pMsgWaitForMultipleObjectsEx;       // original function pointer after hook
extern MsgWaitForMultipleObjectsEx_t pMsgWaitForMultipleObjectsExTarget; // original function pointer BEFORE hook

extern fflush_t pfflush;       // original function pointer after hook
extern fflush_t pfflushTarget; // original function pointer BEFORE hook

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

LPCDIDATAFORMAT WINAPI detourGetdfDIJoystick();
HRESULT WINAPI detourCreateDevice(THIS_ REFGUID rguid, LPDIRECTINPUTDEVICE8A *ppDevice, LPUNKNOWN pUnkOuter);
HRESULT WINAPI detourEnumDevices(THIS_ DWORD dwDevType, LPDIENUMDEVICESCALLBACKA lpCallback, LPVOID pvRef, DWORD dwFlags);
HRESULT WINAPI detourGetDeviceStatus(THIS_ REFGUID rguid);
HRESULT WINAPI detourRunControlPanel(THIS_ HWND hwndOwner, DWORD dwFlags);
HRESULT WINAPI detourInitialize(THIS_ HINSTANCE hinst, DWORD dwVersion);
HRESULT WINAPI detourFindDevice(THIS_ REFGUID rguid, LPCSTR pszName, LPGUID pguidInstance);
HRESULT WINAPI detourEnumDevicesBySemantics(THIS_ LPCSTR lpszUserName, LPDIACTIONFORMATA lpActionFormat, LPDIENUMDEVICESBYSEMANTICSCBA lpCallback, LPVOID pvRef, DWORD dwFlags);
HRESULT WINAPI detourConfigureDevices(THIS_ LPDICONFIGUREDEVICESCALLBACK lpCallback, LPDICONFIGUREDEVICESPARAMSA lpdiConfigParams, DWORD dwFlags, LPVOID pvRef);
HRESULT WINAPI detourDirectInput8Create(HINSTANCE hinst, DWORD dwVersion, REFIID riidltf, LPVOID *ppvOut, LPUNKNOWN punkOuter);
HWND WINAPI detourGetForegroundWindow();
UINT WINAPI detourGetRawInputDeviceList(PRAWINPUTDEVICELIST pRawInputDeviceList, PUINT puiNumDevices, UINT cbSize);
UINT WINAPI detourGetRawInputData(HRAWINPUT hRawInput, UINT uiCommand, LPVOID pData, PUINT pcbSize, UINT cbSizeHeader);
SHORT WINAPI detourGetKeyState(int nVirtKey);
SHORT WINAPI detourGetAsyncKeyState(int nVirtKey);
DWORD WINAPI detourMsgWaitForMultipleObjectsEx(DWORD nCount, const HANDLE *pHandles, DWORD dwMilliseconds, DWORD dwWakeMask, DWORD dwFlags);
int WINAPI detourfflush(FILE *stream);
