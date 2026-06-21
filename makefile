CROSS_COMPILE = x86_64-elf-
CC = $(CROSS_COMPILE)gcc
AS = $(CROSS_COMPILE)as
LD = $(CROSS_COMPILE)ld

SRC = ./src
BUILD = ./build
INC = $(SRC)/inc
ISO = ./iso
DEPS_DIR = $(BUILD)/deps
CFLAGS = -m32 -ffreestanding -gdwarf-2 -O0 -I$(INC) -fno-pie -fno-stack-protector -fno-builtin -nostdinc -Wall -Wextra -MMD -MP -MF $(DEPS_DIR)/$*.d
SFLAGS = --32
LDFLAGS = -m32 -nostdlib -ffreestanding -Wl,-melf_i386

master: build/kernel/kernel.o \
	build/kernel/boot.o \
	build/kernel/terminal.o

install: iso/boot/SlimeKernel.bin

clean:
	rm -rf $(BUILD)
	rm -rf $(ISO)/boot/SlimeKernel.bin

ios:


$(BUILD)/%.o: $(SRC)/%.s
	mkdir -p $(dir $@)
	$(AS) $(SFLAGS) -o $@ $<

$(BUILD)/%.o: $(SRC)/%.c
	mkdir -p $(dir $@)
	mkdir -p $(dir $(DEPS_DIR)/$*.d)
	$(CC) $(CFLAGS) -c -o $@ $<

$(ISO)/boot/SlimeKernel.bin: $(BUILD)/kernel/boot.o \
	$(BUILD)/kernel/kernel.o \
	$(BUILD)/kernel/terminal.o
	mkdir -p $(dir $@)
	$(CC) $(LDFLAGS) -T $(SRC)/kernel/link.ld -o $@ -ffreestanding -O2 -nostdlib -Wl,-melf_i386 $^