import pymem
import pymem.process
import win32gui
import win32api
import win32con
import time
import threading

import pyautogui
import pydirectinput
from win32gui import GetWindowText, GetForegroundWindow

# === Configuration ===
GAME_WINDOW_TITLE = "METIN2"  # Replace with actual window title
THREAD_ID_DINPUT = 21788

SKILL_KEY = ' '
HEAL_KEY = '+'
HP_THRESHOLD = 0.7  # 30% HP
CHECK_INTERVAL = 1.0  # seconds
SPAM_INTERVAL = 2.0  # seconds
MAX_STRING_LENGTH = 32  # Max length of HP string to read

# Example static base address and offsets from pointer scan
BASE_MODULE_NAME = "metin2client.exe"  # replace with actual module
# BASE_OFFSET = 0x00B23F6C
# OFFSETS = [0x260, 0xE9C]
BASE_OFFSET = 0x03D0944C
OFFSETS = [0x24, 0x100, 0x2C, 0x50, 0xC34]


# === Key simulation (to background window) ===
def trigger_read_raw_input():
    """
    This function triggers the reading of raw input from the keyboard.
    """
    win32api.PostMessage(g_hwnd_kbd, win32con.QS_INPUT, 0, 0)  # Send WM_INPUT message to the keyboard window

def send_key_to_window(hwnd, key_char):
    vk = ord(key_char.upper())  # virtual keycode
    win32gui.PostMessage(hwnd, win32con.WM_KEYDOWN, vk, 0)
    # print((win32api.GetKeyState(50) + 2**8) % 256 )
    # print(hex((win32api.GetKeyState(50) + 2**8) % 256 ))
    time.sleep(0.05)
    win32gui.PostMessage(hwnd, win32con.WM_KEYUP, vk, 0)
    
def send_key_to_window2(hwnd, key_char):
    vk = ord(key_char.upper())  # virtual keycode
    win32gui.PostMessage(hwnd, win32con.WM_CHAR, vk, 0)

def send_key_to_window3(key_char):
    pydirectinput.press(key_char)

def send_key_to_window4(hwnd, key_char):
    vk = ord(key_char.upper())  # virtual keycode
    win32gui.PostMessage(hwnd, win32con.WM_KEYDOWN, vk, 0x00390001)
    win32gui.PostMessage(hwnd, win32con.WM_CHAR, vk, 0x00390001)
    win32gui.PostMessage(hwnd, 0x0060, 0x80000006, 0)
    time.sleep(0.05)
    win32gui.PostMessage(hwnd, win32con.WM_KEYUP, vk, 0x00390001)
    win32gui.PostMessage(hwnd, 0x0060, 0x80000006, 0)

def send_key_to_window5(key_char):
    vk = ord(key_char.upper())  # virtual keycode
    win32api.keybd_event(vk, 0, 0, 0)   # Key down
    time.sleep(0.05)
    win32api.keybd_event(vk, 0, win32con.KEYEVENTF_KEYUP, 0)  # Key up
    

# === Find game window handle ===
def find_window(title):
    return win32gui.FindWindow(None, title)


# === Read HP from memory ===
def get_hp(pm, base_addr, offsets):
    addr = base_addr
    for offset in offsets:
        addr = pm.read_int(addr) + offset
    return pm.read_string(addr, MAX_STRING_LENGTH).split('/')  # Read HP string and split to get current HP


# def get_max_hp(pm, base_addr, offsets):
#     # Assume Max HP is at same pointer +4, or you can use another offset chain
#     addr = base_addr
#     for offset in offsets[:-1]:
#         addr = pm.read_int(addr + offset)
#     final_addr = addr + offsets[-1] + 4  # adjust based on your game
#     return pm.read_int(final_addr)


# === Thread to monitor HP and heal ===
def hp_monitor(pm, hwnd, base_addr, offsets):
    while True:
        if GetForegroundWindow() != hwnd:
            print("[SKILL] Not in game window, skipping skill spam.")
            time.sleep(SPAM_INTERVAL)
            continue
        try:
            current_hp, max_hp = get_hp(pm, base_addr, offsets)
            current_hp = int(current_hp)  # Convert to integer
            max_hp = int(max_hp)  # Convert to integer
            # max_hp = get_max_hp(pm, base_addr, offsets)
            if current_hp / max_hp < HP_THRESHOLD:
                print(f"[HEAL] HP low: {current_hp}/{max_hp}")
                send_key_to_window(hwnd, HEAL_KEY)
                print("[HEAL] Sent key:", HEAL_KEY)
        except Exception as e:
            print(f"[ERROR] Reading HP failed: {e}")
        time.sleep(CHECK_INTERVAL)


# === Thread to spam skill ===
def skill_spammer(hwnd):
    while True:
        send_key_to_window(g_hwnd_kbd, SKILL_KEY)
        send_key_to_window2(g_hwnd_kbd, SKILL_KEY)

        # send_key_to_window(hwnd, SKILL_KEY)
        # send_key_to_window2(hwnd, SKILL_KEY)
        # send_key_to_window4(hwnd, SKILL_KEY)


        # # Check if the game window is in focus, because
        # # pydirectinput sends keys to the currently active window
        # if GetForegroundWindow() != hwnd:
        #     print("[SKILL] Not in game window, skipping skill spam.")
        #     time.sleep(SPAM_INTERVAL)
        #     continue
        # else:
        #     send_key_to_window3(SKILL_KEY)
        #     send_key_to_window5(SKILL_KEY)

        print("[SKILL] Sent key:", SKILL_KEY)
        time.sleep(SPAM_INTERVAL)

g_hwnd_kbd = 0
g_counter = 0

# === Main ===
def main():
    def callback(hwnd_kbd, lParam):
        global g_hwnd_kbd, g_counter

        print(f"Window callback: {hex(hwnd_kbd)}, call number: {g_counter + 1}")

        if g_counter == lParam:
            g_hwnd_kbd = hwnd_kbd

        g_counter += 1
        return True

    win32gui.EnumThreadWindows(THREAD_ID_DINPUT, callback, 0)
    hwnd_kbd = g_hwnd_kbd
    if hwnd_kbd == 0:
        print("Input window not found.")
        return
    
    print(f"Found Metin2 input window: {hwnd_kbd}")

    hwnd = find_window(GAME_WINDOW_TITLE)
    if hwnd == 0:     
        print("Game window not found.")
        return

    print(f"Found Metin2 window: {hex(hwnd)}")

    try:
        pm = pymem.Pymem("metin2client.exe")  # process name
        module = pymem.process.module_from_name(pm.process_handle, BASE_MODULE_NAME)
        base_addr = module.lpBaseOfDll + BASE_OFFSET
        print(f"Base address resolved to: {hex(base_addr)}")
    except Exception as e:
        print(f"Could not open game process: {e}")
        return

    # Start both threads
    # threading.Thread(target=hp_monitor, args=(pm, hwnd, base_addr, OFFSETS), daemon=True).start()
    threading.Thread(target=skill_spammer, args=(hwnd,), daemon=True).start()

    print("Bot running. Press Ctrl+C to exit.")
    while True:
        time.sleep(1)


if __name__ == "__main__":
    main()
