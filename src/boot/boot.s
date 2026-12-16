.set ALIGN, 1<<0
.set MEMINFO, 1<<1
.set FLAG, ALIGN | MEMINFO
.set MAGIC, 0x1badb002
.set CHECKSUM, -(FLAG + MAGIC)

.section .multiboot, "a"
.align 4
.long MAGIC
.long FLAG
.long CHECKSUM

.section .bss
.align 16
stack_bottom:
.skip 16384
stack_top:

.section .text
.global _start
.type _start, @function
_start:
    mov esp, offset stack_top
    call kernel_main
    
    cli
1:  hlt
    jmp 1b

.size _start, . - _start
