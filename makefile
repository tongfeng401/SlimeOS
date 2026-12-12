# ================= 变量定义 =================
BOOT = src/boot
KERNEL = src/kernel
INCLUDE = inc
OBJ = obj
ISO = iso

CROSS = i686-elf-
AS = ${CROSS}as
CC = ${CROSS}gcc

CFLAGS = -std=gnu99 -ffreestanding -O0 -Wall -Wextra -g -I ${INCLUDE}
LDFLAGS = -ffreestanding -O0 -nostdlib

# 自动获取所有 C 和汇编文件（不用每次加文件都要手动改 Makefile）
C_SOURCES = $(wildcard ${KERNEL}/*.c)
ASM_SOURCES = $(wildcard ${BOOT}/*.s)

C_OBJS = $(patsubst ${KERNEL}/%.c, ${OBJ}/%.o, ${C_SOURCES})
ASM_OBJS = $(patsubst ${BOOT}/%.s, ${OBJ}/%.o, ${ASM_SOURCES})
ALL_OBJS = $(ASM_OBJS) $(C_OBJS)

# ================= 目标定义 =================

# 声明伪目标（防止同名文件导致 make 罢工）
.PHONY: all clean qemu

all: clean ./SlimeOS.iso

${OBJ}/%.o: ${KERNEL}/%.c
	@mkdir -p ${OBJ}
	${CC} -c $< -o $@ ${CFLAGS}

${OBJ}/%.o: ${BOOT}/%.s
	@mkdir -p ${OBJ}
	${AS} $< -o $@

${ISO}/boot/kernel.elf: ${ALL_OBJS}
	@mkdir -p ${ISO}/boot/grub
	${CC} -T linker.ld -o $@ ${LDFLAGS} $^ -lgcc

./SlimeOS.iso: ${ISO}/boot/kernel.elf
	grub-mkrescue -o $@ iso

qemu: all
	qemu-system-i386 -cdrom SlimeOS.iso -s -S

clean:
	rm -rf ${OBJ}/*
	rm -rf ${ISO}/boot/*.elf
	rm -rf SlimeOS.iso