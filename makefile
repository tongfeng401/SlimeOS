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
OBJS = $(BUILD)/kernel/boot.o \
	$(BUILD)/kernel/kernel.o \
	$(BUILD)/kernel/terminal.o \
	$(BUILD)/kernel/gdt.o \
	$(BUILD)/kernel/port.o \
	$(BUILD)/kernel/interrupts.o \
	$(BUILD)/kernel/interruptstubs.o \
	$(BUILD)/kernel/pic.o \
	$(BUILD)/kernel/pmm.o \
	$(BUILD)/kernel/heap.o

master: $(OBJS)

install: iso/boot/SlimeKernel.bin
	mkdir $(BUILD)/iso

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

$(ISO)/boot/SlimeKernel.bin: $(OBJS) 
	mkdir -p $(dir $@)
	$(CC) $(LDFLAGS) -T $(SRC)/kernel/link.ld -o $@ -ffreestanding -O2 -nostdlib -Wl,-melf_i386 $^