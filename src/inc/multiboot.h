#ifndef MULTIBOOT_H
#define MULTIBOOT_H

#include<type.h>

/* Multiboot 信息结构（仅列出我们需要的字段） */
typedef struct {
    uint32_t flags;          // 指示哪些字段有效
    uint32_t mem_lower;      // 低端内存大小（KB）
    uint32_t mem_upper;      // 高端内存大小（KB）
    uint32_t boot_device;
    uint32_t cmdline;
    uint32_t mods_count;
    uint32_t mods_addr;
    uint32_t syms[4];
    uint32_t mmap_length;
    uint32_t mmap_addr;
    // ... 其他字段可忽略
} __attribute__((packed)) multiboot_info_t;

/* 内存映射条目 */
typedef struct {
    uint32_t size;           // 条目大小（不含自身）
    uint64_t base_addr;
    uint64_t length;
    uint32_t type;           // 1 = 可用 RAM，其他 = 保留
} __attribute__((packed)) multiboot_memory_map_t;

/* Multiboot 魔数 */
#define MULTIBOOT_BOOTLOADER_MAGIC 0x2BADB002

#endif