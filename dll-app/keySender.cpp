#include "keySender.hpp"

#include "referenceStorage.hpp"
#include "rawInputTemplate.hpp"

void KeySender::sendKeyTap(USHORT MakeCode, USHORT VKey)
{
    const HWND &hwnd_dinput8 = ReferenceStorage::getInstance().getHwndDInput8();

    // Note: The actual sending of the key events is handled in dll injection of GetRawInputData,
    ReferenceStorage::getInstance().keyMessageQueue.push(KeyMessage{MakeCode, RI_KEY_MAKE, VKey, WM_KEYDOWN});
    // Post the message to the DInput8 thread to stimulate a new input readout.
    PostMessage(hwnd_dinput8, WM_INPUT, rawInputTemplate.header.wParam, 0);

    std::this_thread::sleep_for<>(std::chrono::milliseconds(100)); // Delay to simulate a realistic key press duration

    ReferenceStorage::getInstance().keyMessageQueue.push(KeyMessage{MakeCode, RI_KEY_BREAK, VKey, WM_KEYUP});
    // Post the message to the DInput8 thread to stimulate a new input readout.
    PostMessage(hwnd_dinput8, WM_INPUT, rawInputTemplate.header.wParam, 0);
}
