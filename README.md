# 32-bit x86 Monolithic Kernel

32-bit x86 monolithic kernel implementing Multiboot v1, segmented memory model, interrupt handling, VGA text mode, and PS/2 keyboard input.

## Architecture

### Boot Process

The kernel boots via Multiboot v1. The bootloader (`src/boot/boot.s`) provides:
- Multiboot header (magic 0x1BADB002, flags, checksum)
- 16KB stack allocation in BSS
- Stack pointer initialization at `stack_top`
- Disables interrupts (`cli`) before kernel entry
- Passes Multiboot info structure pointer in EBX and magic in EAX to `kernel_main`

Entry point is `start` at 0x100000 (1MB) as specified in `linker.ld`. The linker script places `.text` at 0x100000, `.data` and `.bss` following, with 4KB alignment.

### Memory Segmentation

GDT provides flat memory model with 4GB segments:
- Null descriptor (index 0)
- Kernel code (0x08): base 0x00000000, limit 0xFFFFFFFF, ring 0, executable, readable
- Kernel data (0x10): base 0x00000000, limit 0xFFFFFFFF, ring 0, writable
- User code (0x18): base 0x00000000, limit 0xFFFFFFFF, ring 3, executable, readable
- User data (0x20): base 0x00000000, limit 0xFFFFFFFF, ring 3, writable

All segments use 4KB granularity and 32-bit mode. GDT is loaded via `lgdt` in `gdt_flush.s`, followed by far jump to reload CS and segment register updates for DS, ES, FS, GS, SS.

### Interrupt Handling

IDT contains 256 entries. CPU exceptions (0-31) are registered with interrupt gates:
- Exceptions 8, 10-14, 17 push error codes; others push 0 for stack consistency
- ISR stubs in `isr.s` use macros `ISR_NOERRCODE` and `ISR_ERRCODE` to handle both cases
- Common stub (`isr_common_stub`) saves all registers via `pusha`, switches to kernel data segments (0x10), pushes ESP as `registers_t*`, calls `isr_handler`, restores segments, pops registers, and executes `iret`

Hardware interrupts (IRQs) are mapped to ISRs 32-47 after PIC remapping:
- IRQ 0-7 → ISR 32-39 (Master PIC)
- IRQ 8-15 → ISR 40-47 (Slave PIC)

PIC remapping moves interrupts from 0x00-0x0F to 0x20-0x2F to avoid conflict with CPU exceptions. Initialization sequence:
1. ICW1: initialization command to both PICs
2. ICW2: interrupt vector offsets (32 for master, 40 for slave)
3. ICW3: cascade configuration (master IRQ2, slave ID 2)
4. ICW4: 8086 mode
5. Mask all IRQs except keyboard (IRQ 1)

EOI is sent to appropriate PIC(s) after interrupt handling. IRQ 1 (keyboard) is unmasked; others remain masked.

### VGA Text Mode

VGA text mode driver operates at 0xB8000 (memory-mapped I/O). Each character is 16 bits: low byte is ASCII, high byte is color attribute (4-bit foreground, 4-bit background).

Terminal state:
- 80x25 character grid
- Current position: `terminal_row`, `terminal_column`
- Color: light grey on black (0x07)
- Hardware cursor disabled via VGA register 0x3D4/0x3D5

Functions:
- `terminal_putchar`: handles newline, carriage return, tab, wraps at screen edges
- `terminal_writestring`: writes null-terminated string
- `terminal_backspace`: moves cursor back, clears character
- `terminal_clear`: fills screen with spaces

### Keyboard Driver

PS/2 keyboard driver uses polling. `keyboard_poll()` checks status port 0x64 bit 0 (output buffer full). If set, reads scancode from data port 0x60.

Scancode processing:
- Ignores 0xE0 (extended), 0xF0 (break), and scancodes >= 128 (key release)
- Converts scancode to ASCII via lookup table
- Backspace (0x08): removes last character from buffer and screen
- Enter (0x0A): executes command via `shell_execute_command()`, clears buffer
- Other printable: adds to 256-byte buffer, displays character

Initialization (`keyboard_init()`):
- Waits for input buffer empty (status bit 1 clear)
- Sends 0xF4 (Enable Scanning) to keyboard controller
- Flushes any pending scancodes

Interrupt-driven path exists (`keyboard_handler()`) but kernel uses polling in main loop.

### Shell

Command interpreter parses input buffer and executes commands:
- `help`: lists available commands
- `clear`: calls `terminal_clear()`
- `reboot`: triggers keyboard controller reset (port 0x64, command 0xFE)
- Unknown commands: prints error message

String comparison via `strcmp()`: compares byte-by-byte, returns difference of first differing byte or 0 if equal.

### System Control

Reboot sequence:
1. Wait for keyboard controller ready (status port 0x64, bit 1 clear)
2. Send reset command 0xFE to port 0x64
3. Halt with interrupts disabled

Shutdown function exists but only halts; QEMU must be closed manually.

## Build System

Makefile uses cross-compiler toolchain:
- C compiler: `i686-elf-gcc` with flags `-std=gnu99 -ffreestanding -O2 -Wall -Wextra -g`
- Assembler: `nasm -f elf32`
- Linker: `i686-elf-ld -T linker.ld -nostdlib`

Source files:
- C: `src/kernel/*.c` → `build/kernel/*.o`
- Assembly: `src/boot/*.s`, `src/kernel/*.s` → `build/*/*.o`
- Final binary: `myos.bin`

Linker script (`linker.ld`):
- Entry point: `start`
- `.text` at 0x100000
- `.data` and `.bss` following with 4KB alignment
- Exports `start` symbol

## Execution

Run with QEMU:
```bash
make
qemu-system-i386 -kernel myos.bin
```