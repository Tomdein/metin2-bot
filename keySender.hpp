// keySender.hpp
// Author: [Tomas Deingruber]
// Date: [June 2025]
#pragma once

#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>

#include "threadSafeQueue.hpp"

struct KeyMessage
{
    USHORT MakeCode = 0x0000;
    USHORT Flags = RI_KEY_BREAK; // Flags for the key event, can be RI_KEY_MAKE, RI_KEY_BREAK, RI_KEY_E0 or RI_KEY_E1
    USHORT VKey = 0x00;
    UINT Message = WM_KEYUP;
};

class KeySender
{
public:
    KeySender() = default;
    ~KeySender() = default;

    KeySender(const KeySender &) = delete;
    KeySender &operator=(const KeySender &) = delete;

    // // Sends a key press event for the specified virtual key code.
    // void sendKeyPress(int virtualKey);

    // // Sends a key release event for the specified virtual key code.
    // void sendKeyRelease(int virtualKey);

    // Sends a key press and release (key tap).
    static void sendKeyTap(USHORT MakeCode, USHORT VKey);
};
