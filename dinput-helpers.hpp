#pragma once

#define WIN32_LEAN_AND_MEAN // Exclude rarely-used stuff from Windows headers
#include <Windows.h>

#include <vector>

// dinput-helpers.hpp
// Author: [Tomas Deingruber]
// Date: [24.6.2025]

std::vector<DWORD> FindDInput8ThreadId();
HWND FindDInput8Window(DWORD ThreadId, int window_num);
