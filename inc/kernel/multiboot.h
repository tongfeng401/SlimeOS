#ifndef MULTIBOOT_H
#define MULTIBOOT_H

#include "kernel/stdint.h"

#define MULTIBOOT_BOOTLOADER_MAGIC 0x2BADB002
#define MULTIBOOT_INFO_MEM_MAP     0x00000040

typedef struct {
    uint32_t flags;
    uint32_t mem_lower;
    uint32_t mem_upper;
    uint32_t boot_device;
    uint32_t cmdline;
    uint32_t mods_count;
    uint32_t mods_addr;
    uint32_t syms[4];
    uint32_t mmap_length;
    uint32_t mmap_addr;
    /* 后面字段先不关心 */
} __attribute__((packed)) multiboot_info_t;

typedef struct {
    uint32_t size;       /* 通常 20 */
    uint64_t base;
    uint64_t length;
    uint32_t type;       /* 1 = 可用 */
} __attribute__((packed)) mmap_entry_t;

#endif