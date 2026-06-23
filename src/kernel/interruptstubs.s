.set IRQ_BASE, 0x20

.section .text
.extern handleInterrupt

// 隐患：有错误码的异常

// ---------- 异常入口(0~31)----------
.altmacro
.macro HandleException num
.global handleException\num
handleException\num:
    pushl $0
    pushl $(\num)
    jmp int_bottom
.endm

// ---------- 硬件中断入口(IRQ 0~15 -> 32~47)----------
.altmacro
.macro HandleInterruptRequest num
.global handleInterruptRequest\num
handleInterruptRequest\num:
    pushl $0
    pushl $(\num + IRQ_BASE)
    jmp int_bottom
.endm

.global ignoreInterruptRequest
ignoreInterruptRequest:
    iret

.global ignoreException
ignoreException:
    iret

.altmacro
.set i, 0
.rept 0x20
    HandleException %i
    .set i, i + 1
.endr

.altmacro
.set i, 0
.rept 0x10
    HandleInterruptRequest %i
    .set i, i + 1
.endr

// ---------- 公共处理 ----------
int_bottom:
pusha
pushl %ds
pushl %es
pushl %fs
pushl %gs

movl %esp, %ebp
pushl %ebp
movl 48(%ebp), %eax
pushl %eax
cld
call handleInterrupt
addl $8, %esp

popl %gs
popl %fs
popl %es
popl %ds
popa
addl $8, %esp

iret
