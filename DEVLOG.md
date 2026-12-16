# SlimeOS 开发状态

## 环境
- WSL + VSCode + GDB + QEMU
- 交叉编译器：i686-elf-gcc / i686-elf-as
- 汇编语法：统一使用 GAS Intel 语法（-msyntax=intel -mnaked-reg）

## 已完成
- boot.s 使用 Multiboot1，能进 kernel_main
- GDB 可断点调试，能进 kernel_main，栈 16KB 正常
- stdint.h 已手写
- gdt.h 结构体 8 字节对齐验证通过
- kernel_main 目前只有 while(1) 测试

## 当前卡点 / 下一步
1. 修复 gdt.c：
   - sizeof(gdt) -> sizeof(gdt_t)
   - gdt_init 补全函数体
   - 填 3 个表项：0、0x9A/0xC、0x92/0xC
2. 写 gdt_flush 汇编：
   - lgdt [eax]
   - DS/ES/FS/GS/SS = 0x10
   - lret 刷新 CS = 0x08
3. kernel_main 调 gdt_init()
4. 验证：GDB info registers 看 CS=0x08, DS=0x10；QEMU Monitor 看 GDT= 自己的地址

## 后续 TODO
- VGA 文本模式 + print/kprint（kprint 绕开流直接刷）
- 输出环形流 + 屏幕网格 cells[25][80] + 滚屏
- 32 个异常 ISR + IDT + handler 分发
- 键盘/时钟中断
- 分页、堆、用户态、系统调用……