.section .text
.global enter_userland
.type enter_userland, @function

/* void enter_userland(uint32_t eip, uint32_t user_esp) */
enter_userland:
    mov eax, [esp + 4]      /* eip */
    mov ecx, [esp + 8]      /* user_esp */

    mov dx, 0x23
    mov ds, dx
    mov es, dx
    mov fs, dx
    mov gs, dx

    push 0x23               /* SS */
    push ecx                /* ESP */
    push 0x202              /* EFLAGS: IF=1 */
    push 0x1B               /* CS */
    push eax                /* EIP */
    iret

.size enter_userland, . - enter_userland