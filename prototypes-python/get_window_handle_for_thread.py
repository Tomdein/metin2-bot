import win32gui

TITLE = "METIN2"
THREAD_ID_DINPUT = 52392

print(f"Main window handle: {win32gui.FindWindow(None, TITLE)}")

def callback(hwnd, lParam):
    print(f"Window callback: {hwnd}")
    return True

win32gui.EnumThreadWindows(THREAD_ID_DINPUT, callback, 0)
