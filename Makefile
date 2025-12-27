CC = i686-elf-gcc
ASM = nasm
LD = i686-elf-ld

SRC_DIR = src
KERNEL_DIR = $(SRC_DIR)/kernel
BOOT_DIR = $(SRC_DIR)/boot
INCLUDE_DIR = include
BUILD_DIR = build

CFLAGS = -std=gnu99 -ffreestanding -O2 -Wall -Wextra
CFLAGS += -I$(INCLUDE_DIR)
CFLAGS += -nostdlib -nostartfiles -nodefaultlibs
CFLAGS += -fno-builtin -fno-stack-protector

ASMFLAGS = -f elf32

LDFLAGS = -T linker.ld -nostdlib

C_SOURCES = $(wildcard $(KERNEL_DIR)/*.c)
ASM_ASM_SOURCES = $(wildcard $(BOOT_DIR)/*.asm) $(wildcard $(KERNEL_DIR)/*.asm)
ASM_S_SOURCES = $(wildcard $(BOOT_DIR)/*.s) $(wildcard $(KERNEL_DIR)/*.s)
ASM_SOURCES = $(ASM_ASM_SOURCES) $(ASM_S_SOURCES)

C_OBJECTS = $(C_SOURCES:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
ASM_OBJECTS = $(ASM_ASM_SOURCES:$(SRC_DIR)/%.asm=$(BUILD_DIR)/%.o) \
              $(ASM_S_SOURCES:$(SRC_DIR)/%.s=$(BUILD_DIR)/%.o)
OBJECTS = $(C_OBJECTS) $(ASM_OBJECTS)

TARGET = myos.bin

all: $(BUILD_DIR) $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)/kernel $(BUILD_DIR)/boot

$(TARGET): $(OBJECTS) linker.ld
	$(LD) $(LDFLAGS) -o $@ $(OBJECTS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.asm
	$(ASM) $(ASMFLAGS) $< -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.s
	$(ASM) $(ASMFLAGS) $< -o $@

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

.PHONY: all clean
