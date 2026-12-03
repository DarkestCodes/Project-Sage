import os
import sys
from pathlib import Path

# --- Cross-Platform Key Capture ---
if os.name == 'nt':
    import msvcrt
    os.system('')  # Enable ANSI color sequences on Windows console

    def get_key():
        key = msvcrt.getch()
        if key in (b'\x00', b'\xe0'):
            key = msvcrt.getch()
            if key == b'H': return 'UP'
            if key == b'P': return 'DOWN'
        elif key in (b'\r', b'\n'):
            return 'ENTER'
        elif key == b'\x1b':
            return 'ESCAPE'
        return None
else:
    import tty
    import termios

    def get_key():
        fd = sys.stdin.fileno()
        old_settings = termios.tcgetattr(fd)
        try:
            tty.setraw(sys.stdin.fileno())
            ch = sys.stdin.read(1)
            if ch == '\x1b':
                ch2 = sys.stdin.read(1)
                if ch2 == '[':
                    ch3 = sys.stdin.read(1)
                    if ch3 == 'A': return 'UP'
                    if ch3 == 'B': return 'DOWN'
                return 'ESCAPE'
            elif ch in ('\r', '\n'):
                return 'ENTER'
        finally:
            termios.tcsetattr(fd, termios.TCSADRAIN, old_settings)
        return None

# --- UI Color Codes ---
COLOR = {
    "RESET": "\033[0m",
    "RED": "\033[0;91m",      # System (Reboot/Shutdown: 0x01, 0x02)
    "GREEN": "\033[0;92m",    # Arithmetic (Add, Sub, Mult, Div: 0x04-0x07)
    "YELLOW": "\033[0;93m",   # General data/values
    "BLUE": "\033[0;94m",     # Memory total counters
    "PURPLE": "\033[0;95m",   # Memory usage (GetMemoryUsage: 0x08)
    "CYAN": "\033[0;96m",     # IO (Print: 0x03)
    "WHITE": "\033[0;97m"     # UI text
}

# Mapping opcodes to designated colors & labels
OPCODE_MAP = {
    "01": (COLOR["RED"], "REBOOT"),
    "02": (COLOR["RED"], "SHUTDOWN"),
    "03": (COLOR["CYAN"], "PRINT"),
    "04": (COLOR["GREEN"], "ADD"),
    "05": (COLOR["GREEN"], "SUB"),
    "06": (COLOR["GREEN"], "MULT"),
    "07": (COLOR["GREEN"], "DIV"),
    "08": (COLOR["PURPLE"], "MEM")
}

def clear_screen():
    os.system('cls' if os.name == 'nt' else 'clear')

def colorize_hex_line(line_str):
    """Parses hex tokens in a line and applies corresponding colors based on opcode rules."""
    tokens = line_str.strip().split()
    colorized_tokens = []

    for token in tokens:
        clean_tok = token.replace("0x", "").upper()
        if len(clean_tok) == 1:
            clean_tok = "0" + clean_tok

        if clean_tok in OPCODE_MAP:
            color, label = OPCODE_MAP[clean_tok]
            colorized_tokens.append(f"{token}:{color}{label}{COLOR['RESET']}\t")
        else:
            colorized_tokens.append(f"{COLOR['WHITE']}{token}{COLOR['RESET']}\t")

    return " ".join(colorized_tokens)

def select_smd_file(target_dir="../DATA"):
    data_path = Path(target_dir)
    
    if not data_path.exists():
        clear_screen()
        print(f"Sage Memory Tool v1 (.smd)\n\n[!] Directory '{data_path.resolve()}' does not exist.")
        return None

    smd_files = sorted([f.name for f in data_path.glob("*.smd")])

    if not smd_files:
        clear_screen()
        print(f"Sage Memory Tool v1 (.smd)\n\n[!] No .smd files found in '{data_path.resolve()}'")
        return None

    selected_index = 0

    while True:
        clear_screen()
        print("Sage Memory Tool v1 (.smd)")
        print("Use UP/DOWN arrow keys to navigate and ENTER to select:\n")

        for idx, file in enumerate(smd_files):
            if idx == selected_index:
                print(f"  [>] \033[1;32m{file}\033[0m")
            else:
                print(f"      {file}")

        key = get_key()
        if key == 'UP':
            selected_index = (selected_index - 1) % len(smd_files)
        elif key == 'DOWN':
            selected_index = (selected_index + 1) % len(smd_files)
        elif key == 'ENTER':
            return data_path / smd_files[selected_index]

def AnalyzeTool(file_path, total_blocks):
    clear_screen()
    if total_blocks <= 0:
        print(f"{COLOR['RED']}[!] No blocks available to analyze.{COLOR['RESET']}")
        input("\nPress Enter to return...")
        return

    print(f"Available Blocks: 0 to {total_blocks - 1}")
    try:
        value = int(input("Block Number> "))
        if value < 0 or value >= total_blocks:
            print(f"{COLOR['RED']}[!] Block out of range.{COLOR['RESET']}")
            input("\nPress Enter to return...")
            return
    except ValueError:
        print(f"{COLOR['RED']}[!] Invalid block number.{COLOR['RESET']}")
        input("\nPress Enter to return...")
        return

    target_header = f"BLOCK ({value})"
    found_lines = -1

    print("\n" + "="*50)
    with open(file_path, 'r', encoding='utf-8', errors='ignore') as f:
        for line in f:
            stripped = line.strip()
            if not stripped:
                continue

            if found_lines != -1:
                if stripped.startswith("BLOCK ("):
                    break
                
                colored_content = colorize_hex_line(stripped)
                print(f"  [{COLOR['BLUE']}{found_lines:02d}{COLOR['RESET']}]{COLOR['RED']} : {COLOR['RESET']}{colored_content}")
                found_lines += 1
                if found_lines >= 16:
                    break
            elif stripped == target_header or stripped.startswith(f"{target_header} "):
                print(f"{COLOR['GREEN']}{stripped}{COLOR['RESET']}")
                found_lines = 0

    if found_lines == -1:
        print(f"{COLOR['RED']}[!] Block ({value}) not found in file.{COLOR['RESET']}")

    input(f"\n{COLOR['WHITE']}Press Enter to return...{COLOR['RESET']}")

def EditTool(file_path, total_blocks):
    clear_screen()
    if total_blocks <= 0:
        print(f"{COLOR['RED']}[!] No blocks available to edit.{COLOR['RESET']}")
        input("\nPress Enter to return...")
        return

    print(f"{COLOR['YELLOW']}--- Edit Block ---{COLOR['RESET']}")
    print(f"Available Blocks: 0 to {total_blocks - 1}")
    try:
        block_num = int(input("Enter Block Number to Edit > "))
        if block_num < 0 or block_num >= total_blocks:
            print(f"{COLOR['RED']}[!] Block out of range.{COLOR['RESET']}")
            input("\nPress Enter to return...")
            return
    except ValueError:
        print(f"{COLOR['RED']}[!] Invalid input.{COLOR['RESET']}")
        input("\nPress Enter to return...")
        return

    with open(file_path, 'r', encoding='utf-8', errors='ignore') as f:
        all_lines = f.readlines()

    target_header = f"BLOCK ({block_num})"
    block_start_idx = -1

    for idx, line in enumerate(all_lines):
        stripped = line.strip()
        if stripped == target_header or stripped.startswith(f"{target_header} "):
            block_start_idx = idx
            break

    if block_start_idx == -1:
        print(f"{COLOR['RED']}[!] Target Block ({block_num}) header was not found.{COLOR['RESET']}")
        input("\nPress Enter to return...")
        return

    data_line_indices = []
    curr_idx = block_start_idx + 1
    while curr_idx < len(all_lines) and len(data_line_indices) < 16:
        stripped = all_lines[curr_idx].strip()
        if stripped.startswith("BLOCK ("):
            break
        if stripped:
            data_line_indices.append(curr_idx)
        curr_idx += 1

    if not data_line_indices:
        print(f"{COLOR['RED']}[!] Selected block contains no data lines to edit.{COLOR['RESET']}")
        input("\nPress Enter to return...")
        return

    while True:
        clear_screen()
        print(f"{COLOR['YELLOW']}Editing {target_header}{COLOR['RESET']}\n")
        
        for idx, line_file_idx in enumerate(data_line_indices):
            line_val = all_lines[line_file_idx].strip()
            colored_val = colorize_hex_line(line_val)
            print(f"  {COLOR['CYAN']}[Line {idx:02d}]{COLOR['RESET']} : {colored_val}")

        print(f"\n{COLOR['WHITE']}Actions:{COLOR['RESET']}")
        print(f"  Enter line number (0 - {len(data_line_indices) - 1}) to edit a line")
        print("  Type 'S' to Save changes to file")
        print("  Type 'Q' to Cancel/Quit without saving\n")

        user_choice = input(f"{COLOR['WHITE']}Edit Action > {COLOR['RESET']}").strip().upper()

        if user_choice == 'Q':
            print("Changes discarded.")
            input("\nPress Enter to return...")
            return
        elif user_choice == 'S':
            with open(file_path, 'w', encoding='utf-8') as f:
                f.writelines(all_lines)
            print(f"{COLOR['GREEN']}[+] Changes successfully written to '{file_path.name}'.{COLOR['RESET']}")
            input("\nPress Enter to return...")
            return
        else:
            try:
                line_to_edit = int(user_choice)
                if line_to_edit < 0 or line_to_edit >= len(data_line_indices):
                    print(f"{COLOR['RED']}[!] Out of line range.{COLOR['RESET']}")
                    input("Press Enter...")
                    continue
            except ValueError:
                continue

            target_file_line = data_line_indices[line_to_edit]
            current_val = all_lines[target_file_line].strip()

            print(f"\n{COLOR['CYAN']}Current Line [{line_to_edit:02d}]:{COLOR['RESET']} {colorize_hex_line(current_val)}")
            new_hex = input(f"{COLOR['YELLOW']}Enter New Hex Bytes (e.g. 01 04 08) > {COLOR['RESET']}").strip()

            if not new_hex:
                print(f"{COLOR['RED']}[!] Input cannot be empty.{COLOR['RESET']}")
                input("Press Enter to continue...")
            else:
                all_lines[target_file_line] = f"{new_hex}\n"
                print(f"{COLOR['GREEN']}[+] Line updated in memory buffer.{COLOR['RESET']}")

def RunTool(file_path):
    while True:
        clear_screen()
        total_blocks = 0

        with open(file_path, 'r', encoding='utf-8', errors='ignore') as f:
            for line in f:
                stripped = line.strip()
                if stripped.startswith("BLOCK (") and stripped.endswith(")"):
                    total_blocks += 1

        bytes_size = 16 * 16 * total_blocks
        kb_size = bytes_size / 1024
        mb_size = kb_size / 1024

        print(f"File: {COLOR['GREEN']}{file_path.name}{COLOR['RESET']}")
        print(f"{COLOR['PURPLE']}Total of 16x16 Memory Blocks: {COLOR['CYAN']}{total_blocks}{COLOR['RESET']}")
        print(f"{COLOR['PURPLE']}Total Memory: {COLOR['RED']}{bytes_size} bytes{COLOR['PURPLE']} | {COLOR['GREEN']}{kb_size:.2f} KB{COLOR['PURPLE']} | {COLOR['BLUE']}~{mb_size:.2f} MB{COLOR['RESET']}")

        print(f"\n\t{COLOR['CYAN']}[1] Analyze Block")
        print(f"\t{COLOR['YELLOW']}[2] Edit Block")
        print(f"\t{COLOR['RED']}[3] Exit")

        choice = input(f"\n{COLOR['WHITE']}>{COLOR['RESET']} ").strip()

        if choice == '1':
            AnalyzeTool(file_path, total_blocks)
        elif choice == '2':
            EditTool(file_path, total_blocks)
        elif choice == '3':
            break

if __name__ == "__main__":
    chosen_file = select_smd_file("DATA")
    if chosen_file:
        RunTool(chosen_file)