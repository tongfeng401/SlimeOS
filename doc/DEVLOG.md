# SlimeOS 开发状态

## 环境
- WSL + VSCode + GDB + QEMU
- 交叉编译器：i686-elf-gcc / i686-elf-as
- 汇编语法：GAS Intel（as: -msyntax=intel -mnaked-reg；gcc: -masm=intel）
- 构建：make / make qemu / F5 GDB 调试

## 已完成
- Multiboot1 + GRUB 能进 kernel_main
- 手写 stdint.h
- GDT 已加载成功
  - CS=0x08
  - DS/ES/FS/GS/SS=0x10
  - GDTR: base=0x205000, limit=0x2F（6 项）
  - 4GB 平坦内核代码/数据段；Ring3 用户段已预留
  - TSS 描述符在索引 5，选择子 0x28（暂未 ltr）
- gdt_flush 汇编完成：lgdt + 刷新 DS/ES/FS/GS/SS + lret 刷 CS
- tss.h / tss.c 结构已写，tss_init/tss_load/tss_set_kernel_stack 已有骨架
- 启动栈 16KB 正常
- 写 VGA 文本驱动 + 打印（当前尚无打印，黑屏不代表死机）
 - vga_clear / vga_putchar / vga_scroll / vga_flush
 - 环形输出流 + cells[25][80]
 - print 走流，kprint 绕流直刷

## 当前卡点 / 下一步
1. kernel_main 调 gdt_init 后调用 gdt_init/gdt_init 可见日志验证
2. 写 32 个异常 ISR + IDT + handler 分发
3. 之后启用 TSS：tss_init(); tss_load(0x28);
4. 键盘/时钟中断、分页、堆、Ring3、syscall、文件系统

## 注意
- 大数组/ GDT / TSS 放 static/.bss，别放 16KB 栈
- GAS Intel 下注释用 # 或 /* */，取地址用 offset
- VSCode 报 -var-create 时，GDB 原生命令加 -exec