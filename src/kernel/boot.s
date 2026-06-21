.set ALIGN,     1 << 0
.set MEMINFO,   1 << 1
.set FLAGS,     ALIGN | MEMINFO
.set MAGIC,     0x1BADB002
.set CHECKSUM,  -(FLAGS + MAGIC)

.section .multiboot
.align 4
.long MAGIC
.long FLAGS
.long CHECKSUM
.section .bss
.align 16
stack_bottom:
.skip 2*1024*1024
stack_top:

.section .text
.extern _start
.global _start
.type _start @function
_start:
push %eax
push %ebx
mov $stack_top, %esp
call kernel_main

_stop:
cli
hlt
jmp _stop

.size _start, . - _start
