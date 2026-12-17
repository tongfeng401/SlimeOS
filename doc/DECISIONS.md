## 1.关键决策
- 先完成32位1.0全栈，再以64位2.0重写；降低长模式/四级页表复杂度；排除直接上64位。
- GRUB Multiboot1+i686-elf交叉工具链；免手写MBR/保护模式；排除NASM/MBR主线。
- WSL+VSCode+GDB+QEMU调试，QEMU Monitor查系统寄存器；兼顾源码级调试与底层验尸；排除纯Bochs。
- GAS统一Intel语法：as用`-msyntax=intel -mnaked-reg`，gcc用`-masm=intel`；排除AT&T混写。
- GDT采用4GB平坦模型：内核代码`0x9A`、数据`0x92`、flags`0xC`、limit`0xFFFFF`；未来靠分页隔离；排除分段模型。
- 输出分层：`print`写环形流，VGA消费更新`cells[25][80]`并滚屏flush到`0xB8000`；`kprint`直通绕流；保证崩溃前可见并解耦；排除到处直接写显存。
- TSS描述符预留但不`ltr`；当前全Ring0；排除过早任务切换。
- 大缓冲/GDT/TSS常驻`.bss`，`kernel_main`只做初始化；16KB栈无保护；排除大局部数组。

## 2.踩过的坑
- 安装binutils报`Permission denied`：源码脚本无可执行位；`chmod -R +x`源码目录。
- 源码内构建且用sudo：产物污染家目录/权限乱；改源码外构建、不用sudo。
- 找不到`stdint.h`：交叉GCC的`include_next`依赖宿主libc；自写`inc/stdint.h`。
- `cannot find crt0.o/-lc`：编译漏`-c`；加`-c`，链接用`-nostdlib`。
- `no multiboot header`：段拼错/缺`"a"`/顺序错；用`.section .multiboot,"a"`并依次`.long MAGIC,FLAG,CHECKSUM`。
- GDT段只有256MB：limit传`0xFFFF`；改`0xFFFFF`，granularity成`0xCF`。
- `gdt_flush`未定义：`wildcard`未含`src/arch/*.s`且目标目录不存在；按`src/%.s→obj/%.o`并`mkdir -p $(dir $@)`。
- `mov cs,ax`停机：CS不能直接mov；改`push 0x08; push offset .Lflush_cs; lret`。
- `sizeof(gdt)`错/`address=*gdt`错：数组参数退化；改`sizeof(gdt_t)*count`、`(uint32_t)gdt`。
- `tss={0}`报错：C不能列表赋值；改`tss=(tss_t){0}`，且定义不能`static`。
- VSCode报`-var-create`：调试控制台按C表达式解析；GDB原生命令加`-exec`。

## 3.未完成的想法与待办
- [ ] 1. 写VGA/stdio：`vga_clear/putchar/scroll/flush`、环形输出流、`print/kprint`；卡在打印尚未实现。
- [ ] 2. 写IDT与32个异常ISR：汇编存根+分发器+异常打印；需先有打印。
- [ ] 3. 启用TSS：初始化后`tss_load(0x28)`；当前全Ring0，可暂缓。
- [ ] 4. 扩大启动栈至64/128KB并考虑保护页；卡在`boot.s`未改。
- [ ] 5. 后续：PIT/键盘中断、物理内存管理、分页、堆、Ring3、syscall、文件系统。