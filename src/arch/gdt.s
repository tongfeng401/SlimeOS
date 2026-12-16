.section .text

.global gdt_flush
gdt_flush:
    mov eax, [esp + 4]
    lgdt [eax]

    mov ax, 0x10
    mov ds, ax
    mov ss, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    push 0x08
    push offset .Lflush_cs
    lret
.Lflush_cs:
    ret