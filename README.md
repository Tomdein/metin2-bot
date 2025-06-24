# DLL inject for metin2
I wanted a simple simulated keystroke sender for inactive/background app (metin2)...

As metin2 uses DirectInput8, it cannot receive PostMessage and SendMessage using win32. As I tried it using python and win32gui, the keys only worked in log/chat, so I tried pydirectinput which works but now the window needs to be active...

DirectInput needs to receive DirectInput key codes (using SendInput) instead of vkCodes from PostMessage [PyDirectInput](https://pypi.org/project/PyDirectInput/).

# Awesome, what now?
Down the rabbit hole... Let's use DLL injection to intercept reading of the key statuses from dinput8.dll, change the result and pass the new keystrokes to metin2 :).
You could use [Detours](https://github.com/microsoft/Detours), but I will use simpler [MinHook](https://github.com/TsudaKageyu/minhook)

## What to do with MinHook?
~~Here is some info about [MinHook](https://www.codeproject.com/Articles/44326/MinHook-The-Minimalistic-x-x-API-Hooking-Libra). Take a look at [this](https://www.youtube.com/watch?v=qEbPCIFtyOs) video with [this](https://github.com/CasualCoder91/MinHook-Tutorial/tree/master) example code. All you need is the ```dllmain.cpp```.~~
Scratch that, see [this](https://www.youtube.com/watch?v=uuMg7CeJF1k) video

# Structure
## Python prototyping:
In ```prototypes-python``` directory are some dirty prototypes and mainly ```metin2-autoclicker.py``` that was supposed to check the HP from memory (search text in the form ```hp_current/hp``` - for example ```328/328``` in cheatengine and get the address) and automatically apply potion and skill in hotbar1 and hotbar2 (keys 1 and 2).

## C++ DLL injection:
In ```dllinject.cpp``` is a code that injects the custom DLL with hooks (```dllmain.cpp```). Basicaly it gets the processID from window name, then it allocates memory so that we can put our DLL's path in the foreign process memory, and at last it spawns remote thread starting at LoadLibraryA (from ```kernel32.dll```) that immediately loads our DLL (injection done).

## C++ DLL hooking:
In ```dllmain.cpp``` is the code that does the hooking.

First we spawn a thread if we were attached to a process. Next we allocate a terminal and initialize the MinHook library. After that we hook all the API calls we want.

# Resources:
READ [Receiving (mouse) input](#receiving-(mouse)-input)

## Receiving (mouse) input:
- https://learn.microsoft.com/en-us/windows/win32/dxtecharts/taking-advantage-of-high-dpi-mouse-movement?redirectedfrom=MSDN#wm_input
- https://learn.microsoft.com/en-us/windows/win32/dxtecharts/taking-advantage-of-high-dpi-mouse-movement?redirectedfrom=MSDN#wm_input

## Windows Messages:
- https://stackoverflow.com/questions/3152011/why-are-translatemessage-and-dispatchmessage-separate-calls
- https://learn.microsoft.com/en-us/windows/win32/winmsg/about-messages-and-message-queues?redirectedfrom=MSDN#loop

