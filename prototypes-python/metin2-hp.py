# # import pymem
# # import pymem.process
# # import struct

# # # === Configuration ===
# # PROCESS_NAME = "metin2client.exe"

# # # Replace this with the actual base offset you found
# # BASE_OFFSET = 0x00B23F6C
# # OFFSET_CHAIN = [0x260, 0xE9C]

# # # === Read Memory ===
# # def read_int(pm, address):
# #     return struct.unpack("i", pm.read_bytes(address, 4))[0]

# # def resolve_pointer_chain(pm, base, offsets):
# #     addr = base
# #     for offset in offsets:
# #         addr = read_int(pm, addr) + offset
# #     return addr

# # def main():
# #     # Attach to process
# #     pm = pymem.Pymem(PROCESS_NAME)

# #     # Get base module address
# #     base_address = pymem.process.module_from_name(pm.process_handle, PROCESS_NAME).lpBaseOfDll
# #     root_ptr = base_address + BASE_OFFSET

# #     # Resolve full pointer address
# #     final_address = resolve_pointer_chain(pm, root_ptr, OFFSET_CHAIN)

# #     # Read HP and MaxHP
# #     pm.read_string(final_address, 32)
# #     # hp = read_int(pm, final_address)
# #     # max_hp = read_int(pm, final_address + 4)

# #     # Print result
# #     # print(f"HP: {hp} / {max_hp}")

# # if __name__ == "__main__":
# #     main()


# import pymem
# import re


# def get_hp(pm, base_addr, offsets):
#     addr = base_addr
#     for offset in offsets:
#         addr = pm.read_int(addr) + offset
#     return pm.read_string(addr, 32).split('/')  # Read HP string and split to get current HP

# pm = pymem.Pymem("metin2client.exe")
# base_module = pymem.process.module_from_name(pm.process_handle, "metin2client.exe").lpBaseOfDll
# base_address = base_module + 0x00B23F6C

# HP_current, HP_max = get_hp(pm, base_address, [0x260, 0xE9C])

# # lvl1 = pm.read_int(base_address)        # Follow first pointer
# # lvl2 = pm.read_int(lvl1 + 0x260)        # Follow second
# # final_address = lvl2 + 0xE9C            # Final offset to string

# # string_value = pm.read_string(final_address, 32)  # Read up to 32 bytes
# # print("HP String:", string_value)

# # result = re.fullmatch(r"^(\d+)\/(\d+)$", string_value)
# # HP_current = result.group(1) if result else exec('raise ValueError("String does not match expected format")')
# # HP_max = result.group(2) if result else exec('raise ValueError("String does not match expected format")')

# print(f"HP Current: {HP_current}")
# print(f"HP Max: {HP_max}")



import win32gui
import win32api

GAME_WINDOW_TITLE = "METIN2"  # Replace with actual window title

# === Find game window handle ===
def find_window(title):
    return win32gui.FindWindow(None, title)

hwnd = find_window(GAME_WINDOW_TITLE)
if hwnd == 0:
    print("Game window not found.")

win32api.GetKeyboardState()