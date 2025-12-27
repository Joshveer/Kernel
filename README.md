# 32-bit x86 Monolithic Kernel

32-bit x86 monolithic kernel implementing Multiboot v1, segmented memory model, interrupt handling, VGA text mode, PS/2 keyboard input, PIT timer, heap allocator, and paging.

## Architecture

### Boot Process

Multiboot v1 bootloader provides header, 16KB stack, and passes Multiboot info to `kernel_main` at entry point 0x100000.

### Memory Segmentation

GDT provides flat 4GB memory model:
- Null descriptor (index 0)
- Kernel code (0x08): ring 0, executable, readable
- Kernel data (0x10): ring 0, writable
- User code (0x18): ring 3, executable, readable
- User data (0x20): ring 3, writable

All segments use 4KB granularity, 32-bit mode. Loaded via `lgdt` with far jump to reload CS.

### Interrupt Handling

IDT contains 256 entries. CPU exceptions (0-31) registered with interrupt gates. Exceptions 8, 10-14, 17 push error codes; others push 0. ISR stubs use macros for consistent stack frames. Common stub saves registers, switches to kernel segments, calls `isr_handler`, restores state, executes `iret`.

Hardware interrupts (IRQs) mapped to ISRs 32-47 after PIC remapping (master 32, slave 40). PIC initialized with ICW1-4 sequence. IRQ 0 (timer) and IRQ 1 (keyboard) unmasked.

### Paging

32-bit paging enabled with identity mapping for first 4MB. Page directory at aligned address, first page table maps kernel code/data. Paging enabled via CR0 bit 31. Functions provided for mapping/unmapping pages, querying physical addresses, and allocating/freeing pages.

### VGA Text Mode

Memory-mapped I/O at 0xB8000. 80x25 grid, each character 16 bits (ASCII + color). Hardware cursor disabled. Functions handle newline, carriage return, tab, wrapping, backspace, and screen clearing.

### Keyboard Driver

PS/2 keyboard driver uses polling. Checks status port 0x64 bit 0, reads scancode from 0x60. Scancode-to-ASCII lookup table. Input buffered (256 bytes). Backspace removes from buffer and screen. Enter executes command via shell. Initialization sends 0xF4 (Enable Scanning) and flushes pending scancodes.

### Timer

PIT programmed to 100 Hz (10ms intervals). IRQ 0 handler increments tick counter. Functions: `timer_get_ticks()` returns tick count, `timer_sleep(ticks)` sleeps for specified ticks.

### Heap Allocator

Free list allocator in region 0x200000-0x300000 (1MB). Functions: `kmalloc(size)` allocates aligned memory, `kfree(ptr)` frees memory. Automatic coalescing of adjacent free blocks. 4-byte alignment.

### Shell

Command interpreter parses input buffer: `help` lists commands, `clear` clears screen, `reboot` triggers keyboard controller reset (port 0x64, command 0xFE). Unknown commands print error. String comparison via `strcmp()`.

## Build System

Cross-compiler toolchain: `i686-elf-gcc`, `nasm`, `i686-elf-ld`. Compiler flags: `-std=gnu99 -ffreestanding -O2 -Wall -Wextra`. Linker script loads kernel at 0x100000, exports `start` symbol.

## Execution

```bash
make
qemu-system-i386 -kernel myos.bin
```