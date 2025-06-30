// referenceStorage.hpp
// Author: [Tomas Deingruber]
// Date: [June 2025]
#pragma once

#include <Windows.h>

#include <atomic>
#include <cstdint>
#include <string>

#include "keySender.hpp"

class ReferenceStorage
{
public:
    ThreadSafeQueue<KeyMessage> keyMessageQueue;

private:
    // Example: up to 3 reference slots
    std::atomic<HWND> hwnd_dinput8{0};
    std::atomic<HWND> hwnd_main_window{0};
    // std::atomic<uintptr_t> ref2{0};

    ReferenceStorage() = default;
    ~ReferenceStorage() = default;

    ReferenceStorage(const ReferenceStorage &) = delete;
    ReferenceStorage &operator=(const ReferenceStorage &) = delete;

public:
    static ReferenceStorage &getInstance()
    {
        static ReferenceStorage instance;
        return instance;
    }

    void setHwndDInput8(HWND hwnd) { hwnd_dinput8.store(hwnd, std::memory_order_release); }
    HWND getHwndDInput8() const { return hwnd_dinput8.load(std::memory_order_acquire); }

    void setHwndMainWindow(HWND hwnd) { hwnd_main_window.store(hwnd, std::memory_order_release); }
    HWND getHwndMainWindow() const { return hwnd_main_window.load(std::memory_order_acquire); }

    // void setRef2(int val) { ref2.store(static_cast<uintptr_t>(val), std::memory_order_release); }
    // int getRef2() const { return static_cast<int>(ref2.load(std::memory_order_acquire)); }

    // void clearRef1() { ref1.store(0, std::memory_order_release); }
};
