BOOT = src/boot
KERNEL = src/kernel
OBJ = obj
ISO = iso

CROSS = i686-elf-
AS = ${CROSS}as
GCC = ${CROSS}gcc

CFLAG = -std=gnu99 -ffreestanding -O2 -Wall -Wextra
LDFLAG = -ffreestanding -O2 -nostdlib -lgcc

.PHONY: all clean qemu

all: ./SlimeOS.iso

${OBJ}/%.o: ${KERNEL}/%.c
	@mkdir -p ${OBJ}
	${GCC} -c $< -o $@ ${CFLAG}

${OBJ}/%.o: ${BOOT}/%.s
	@mkdir -p ${OBJ}
	${AS} $< -o $@

${ISO}/boot/kernel.elf: ${OBJ}/boot.o ${OBJ}/kernel.o
	@mkdir -p ${ISO}/boot/grub
	${GCC} -T linker.ld -o $@ $^ ${LDFLAG}

./SlimeOS.iso: ${ISO}/boot/kernel.elf
	grub-mkrescue -o $@ iso

qemu: ./SlimeOS.iso
	qemu-system-i386 -cdrom SlimeOS.iso

clean:
	rm -rf ${OBJ}/*
	rm -rf ${ISO}/boot/*.elf
	rm -rf SlimeOS.iso