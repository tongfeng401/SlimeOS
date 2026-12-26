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

.global stack_guard_magic
.global stack_bottom
.global stack_top

stack_guard:
.skip 12
stack_guard_magic:
.skip 4
stack_bottom:
.skip 16384
stack_top:

.section .text
.global _start
.type _start, @function
_start:
    mov esp, offset stack_top

    mov esi, ebx
    mov edx, eax

    cld
    mov edi, offset stack_bottom
    mov ecx, 4096
    mov eax, 0xaaaaaaaa
    rep stosd

    mov dword ptr [stack_guard_magic], 0xDEADBEEF
    
    push esi
    push edx
    call kernel_main
    
    cli
1:  hlt
    jmp 1b

.size _start, . - _start
