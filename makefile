# ================= 变量定义 =================
SRC = src
INCLUDE = inc
OBJ = obj
ISO = iso
LOG = log

CROSS = i686-elf-
AS = ${CROSS}as
CC = ${CROSS}gcc
LD = ${CROSS}ld

ASFLAGS = -msyntax=intel -mnaked-reg
CFLAGS = -masm=intel -std=gnu99 -ffreestanding -O0 -Wall -Wextra -g -nostdinc -I ${INCLUDE}
LDFLAGS = -ffreestanding -O0 -nostdlib -lgcc

# 自动获取所有 C 和汇编文件（不用每次加文件都要手动改 Makefile）
C_SOURCES   = $(wildcard $(SRC)/kernel/*.c) $(wildcard $(SRC)/drivers/*.c)
ASM_SOURCES = $(wildcard $(SRC)/boot/*.s) $(wildcard $(SRC)/arch/*.s)

C_OBJS   = $(patsubst $(SRC)/%.c, $(OBJ)/%.o, $(C_SOURCES))
ASM_OBJS = $(patsubst $(SRC)/%.s, $(OBJ)/%.o, $(ASM_SOURCES))
ALL_OBJS = $(ASM_OBJS) $(C_OBJS)

# ================= 目标定义 =================

# 声明伪目标（防止同名文件导致 make 罢工）
.PHONY: all clean qemu

all: clean ./SlimeOS.iso

${OBJ}/%.o: ${SRC}/%.c
	@mkdir -p $(dir $@)
	${CC} ${CFLAGS} -c $< -o $@ ${CFLAGS}

${OBJ}/%.o: ${SRC}/%.s
	@mkdir -p $(dir $@)
	${AS} ${ASFLAGS} -g -c $< -o $@

${ISO}/boot/kernel.elf: ${ALL_OBJS}
	@mkdir -p $(dir $@)
	${CC} ${LDFLAGS} -T linker.ld -o $@ $^

./SlimeOS.iso: ${ISO}/boot/kernel.elf
	grub-mkrescue -o $@ iso

qemu: all
	qemu-system-i386 -cdrom SlimeOS.iso -no-reboot -d int -D ${LOG}/int.log -serial stdio -s -S | tee ${LOG}/serial.log

clean:
	rm -rf ${OBJ}/*
	rm -rf ${ISO}/boot/*.elf
	rm -rf SlimeOS.iso