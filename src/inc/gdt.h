#ifndef GDT_H
#define GDT_H

#include<type.h>

/*
 * GDT 访问字节标志
 * 第 7 位：现在（P）
 * 第 6-5 位：描述符特权等级（DPL） - 0 内核, 3 用户
 * 位 4：段类型（S）- 1 用于代码/数据，0 用于系统
 * 第 3 位：可执行文件（E） - 代码为 1，数据为 0
 * 第 2 位：方向（数据用 DC，代码用 ED）- 0 表示向上/一致
 * 位 1：可读（代码）/ 可写（数据）- 1 启用
 * 位 0：访问（由 CPU 设置）
 */
#define GDT_ACCESS_KERNEL_CODE  (1 << 7 | 0 << 5 | 1 << 4 | 1 << 3 | 0 << 2 | 1 << 1 | 0 << 0)
#define GDT_ACCESS_KERNEL_DATA  (1 << 7 | 0 << 5 | 1 << 4 | 0 << 3 | 0 << 2 | 1 << 1 | 0 << 0)
#define GDT_ACCESS_USER_CODE    (1 << 7 | 3 << 5 | 1 << 4 | 1 << 3 | 0 << 2 | 1 << 1 | 0 << 0)
#define GDT_ACCESS_USER_DATA    (1 << 7 | 3 << 5 | 1 << 4 | 0 << 3 | 0 << 2 | 1 << 1 | 0 << 0)

#define GDT_FLAG_GRANULARITY    (1 << 3)
#define GDT_FLAG_SIZE_32      (1 << 2)
#define GDT_FLAG_LONG_MODE      (1 << 1)
#define GDT_FLAG_AVAIL          (1 << 0)

typedef struct
{
    uint16_t limit_l;
    uint16_t base_l;
    uint8_t  base_m;
    uint8_t access;
    uint8_t flag_limit_h;
    uint8_t base_h;
} __attribute__((packed)) gdt_t;

typedef struct
{
    uint16_t limit;
    uint32_t base;
} __attribute__((packed)) gdtr_t;

gdt_t make_gdt_entry(uint32_t base, uint32_t limit, uint8_t access);
uint32_t base(gdt_t entry);
uint32_t limit(gdt_t entry);

gdt_t make_gdt_null_entry();
gdt_t make_gdt_unused_entry();
gdt_t make_gdt_kernel_code_entry();
gdt_t make_gdt_kernel_data_entry();
gdt_t make_gdt_user_code_entry();
gdt_t make_gdt_user_data_entry();

void gdt_init();
void gdt_load();

#endif