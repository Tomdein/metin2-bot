#include "rawInputTemplate.hpp"

// RAWINPUT templateRAWINPUT()
// {
//     // ========== Construct RAWKEYBOARD data ==========
//     // typedef struct tagRAWKEYBOARD
//     // {
//     //     USHORT MakeCode;
//     //     USHORT Flags;
//     //     USHORT Reserved;
//     //     USHORT VKey;
//     //     UINT Message;
//     //     ULONG ExtraInformation;
//     // } RAWKEYBOARD, *PRAWKEYBOARD, *LPRAWKEYBOARD;

//     // USHORT MakeCode = 0x0039;   // Make code of the key
//     USHORT MakeCode = 0x0002;   // Make code of the key
//     USHORT Flags = RI_KEY_MAKE; // Flags for the key event, can be RI_KEY_MAKE, RI_KEY_BREAK, RI_KEY_E0 or RI_KEY_E1
//     USHORT Reserved = 0;        // Reserved, must be 0
//     // USHORT VKey = VK_SPACE;     // Virtual key code of the key
//     USHORT VKey = '1';          // Virtual key code of the key
//     UINT Message = WM_KEYDOWN;  // Message for the key event, can be WM_KEYDOWN, WM_KEYUP, WM_SYSKEYDOWN or WM_SYSKEYUP (https://learn.microsoft.com/en-us/windows/win32/inputdev/keyboard-input-notifications)
//     ULONG ExtraInformation = 0; // Extra information for the key event, can be used to store additional data

//     RAWKEYBOARD rawKeyboard = {MakeCode, Flags, Reserved, VKey, Message, ExtraInformation}; // Raw keyboard data structure

//     // ========== Construct rawInput header ==========
//     // typedef struct tagRAWINPUTHEADER
//     // {
//     //     DWORD dwType;
//     //     DWORD dwSize;
//     //     HANDLE hDevice;
//     //     WPARAM wParam;
//     // } RAWINPUTHEADER, *PRAWINPUTHEADER, *LPRAWINPUTHEADER;

//     DWORD dwType = RIM_TYPEKEYBOARD;     // Type of raw input, can be RIM_TYPEKEYBOARD or RIM_TYPEMOUSE or RIM_TYPEHID
//     DWORD dwSize = sizeof(rawKeyboard);  // Size of the raw input data structure
//     HANDLE hDevice = (HANDLE)0x33F81D43; // Handle to the raw input device // TODO: Can be NULL?
//     // wParam can be one of the following:
//     // WPARAM rawInputCode = RIM_INPUT; // Input occurred while the application was in the foreground. The application must call DefWindowProc so the system can perform cleanup.
//     WPARAM rawInputCode = RIM_INPUTSINK; // Input occurred while the application was not in the foreground.

//     RAWINPUTHEADER rawInputHeader = {dwType, dwSize, hDevice, rawInputCode}; // Header for raw input data

//     // ========== Create handle ==========
//     // HGLOBAL hRaw = ::GlobalAlloc(GHND, sizeof(RAWINPUT));
//     // RAWINPUT *pRaw = reinterpret_cast<RAWINPUT *>(::GlobalLock(hRaw));
//     // // initialize the structure using pRaw
//     // pRaw->header = rawInputHeader;     // Set the header for raw input data
//     // pRaw->data.keyboard = rawKeyboard; // Set the keyboard data for raw input
//     // ::GlobalUnlock(hRaw);
//     // // use hRaw as the LPARAM

//     // // ========== Construct rawInput ==========
//     // RAWINPUT rawInput = {.header = rawInputHeader, .data = {.keyboard = rawKeyboard}}; // C++20 designated initializers
//     RAWINPUT rawInput = {};               // Raw input data structure
//     rawInput.header = rawInputHeader;     // Set the header for raw input data
//     rawInput.data.keyboard = rawKeyboard; // Set the keyboard data for raw input

//     // HRAWINPUT hRawInput = &rawInput; // Handle to the raw input device

//     std::cout << "sizeof(RAWINPUT): " << sizeof(rawInput) << std::endl;

//     // Return a template of raw input data structure
//     return rawInput;
// }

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

//     // USHORT MakeCode = 0x0039;   // Make code of the key
//     USHORT MakeCode = 0x0002;   // Make code of the key
//     USHORT Flags = RI_KEY_MAKE; // Flags for the key event, can be RI_KEY_MAKE, RI_KEY_BREAK, RI_KEY_E0 or RI_KEY_E1
//     USHORT Reserved = 0;        // Reserved, must be 0
//     // USHORT VKey = VK_SPACE;     // Virtual key code of the key
//     USHORT VKey = '1';          // Virtual key code of the key
//     UINT Message = WM_KEYDOWN;  // Message for the key event, can be WM_KEYDOWN, WM_KEYUP, WM_SYSKEYDOWN or WM_SYSKEYUP (https://learn.microsoft.com/en-us/windows/win32/inputdev/keyboard-input-notifications)
//     ULONG ExtraInformation = 0; // Extra information for the key event, can be used to store additional data

// RAWKEYBOARD rawKeyboard = {MakeCode, Flags, Reserved, VKey, Message, ExtraInformation}; // Raw keyboard data structure

// ========== Construct rawInput header ==========
// typedef struct tagRAWINPUTHEADER
// {
//     DWORD dwType;
//     DWORD dwSize;
//     HANDLE hDevice;
//     WPARAM wParam;
// } RAWINPUTHEADER, *PRAWINPUTHEADER, *LPRAWINPUTHEADER;

//     DWORD dwType = RIM_TYPEKEYBOARD;     // Type of raw input, can be RIM_TYPEKEYBOARD or RIM_TYPEMOUSE or RIM_TYPEHID
//     DWORD dwSize = sizeof(rawKeyboard);  // Size of the raw input data structure
//     HANDLE hDevice = (HANDLE)0x33F81D43; // Handle to the raw input device // TODO: Can be NULL?
//     // wParam can be one of the following:
//     // WPARAM rawInputCode = RIM_INPUT; // Input occurred while the application was in the foreground. The application must call DefWindowProc so the system can perform cleanup.
//     WPARAM rawInputCode = RIM_INPUTSINK; // Input occurred while the application was not in the foreground.

//     RAWINPUTHEADER rawInputHeader = {dwType, dwSize, hDevice, rawInputCode}; // Header for raw input data

const RAWINPUT rawInputTemplate = {
    .header = {
        .dwType = RIM_TYPEKEYBOARD,
        .dwSize = sizeof(RAWKEYBOARD),
        .hDevice = NULL, //(HANDLE)0x33F81D43, // Example handle, can be NULL
        .wParam = RIM_INPUTSINK},
    .data = {.keyboard = {.MakeCode = 0x0000, // 0x0002, // Example make code
                          .Flags = RI_KEY_MAKE,
                          .Reserved = 0,
                          .VKey = 0x0000,     // '1', // Example virtual key code
                          .Message = WM_NULL, // WM_KEYDOWN,
                          .ExtraInformation = 0}}};
