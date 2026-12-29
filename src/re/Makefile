CCC ?= clang
LD ?= ld.lld
OBJCOPY ?= llvm-objcopy

TARGET_TRIPLE := x86_64-unknown-none-elf
ROOT_DIR ?= $(abspath ../..)
BUILD_DIR := $(ROOT_DIR)/build/re
BOOT_DIR ?= $(ROOT_DIR)/build/mnt

CFLAGS := --target=$(TARGET_TRIPLE) -std=gnu23 -ffreestanding -fno-stack-protector \
          -fpie -mno-red-zone -Wall -Wextra -I.
ASFLAGS := --target=$(TARGET_TRIPLE) -x assembler-with-cpp -ffreestanding -fpie \
           -mno-red-zone -Wall -Wextra -I.
LDFLAGS := -nostdlib -static -T linker.ld

TARGET_ELF := $(BUILD_DIR)/re.elf
TARGET_BIN := $(BUILD_DIR)/re
DEST_FILE := $(BOOT_DIR)/boot/re

ASM_SRCS := entry.s
C_SRCS := entry.c

ASM_OBJS := $(ASM_SRCS:%.s=$(BUILD_DIR)/asm/%.o)
C_OBJS := $(C_SRCS:%.c=$(BUILD_DIR)/c/%.o)
OBJS := $(ASM_OBJS) $(C_OBJS)

.PHONY: all install clean

all: $(TARGET_BIN)

$(BUILD_DIR)/asm/%.o: %.s
	mkdir -p $(dir $@)
	$(CCC) $(ASFLAGS) -c $< -o $@

$(BUILD_DIR)/c/%.o: %.c
	mkdir -p $(dir $@)
	$(CCC) $(CFLAGS) -c $< -o $@

$(TARGET_ELF): $(OBJS) linker.ld
	mkdir -p $(dir $@)
	$(LD) $(LDFLAGS) $(OBJS) -o $@

$(TARGET_BIN): $(TARGET_ELF)
	$(OBJCOPY) -O binary $< $@

install: $(TARGET_BIN)
	mkdir -p $(dir $(DEST_FILE))
	cp $(TARGET_BIN) $(DEST_FILE)

clean:
	rm -rf $(BUILD_DIR)
