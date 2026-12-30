#ifndef KEY_BOARD_H
#define KEY_BOARD_H

#include "kernel/stdint.h"
#include "arch/io.h"
#include "drivers/pic.h"

#define KDE_STATUS 0x64
#define KDE_DATA 0X60

typedef struct key_board
{
    uint8_t buf[1024];
    uintptr_t head;
    uintptr_t tail;
}__attribute__((packed))scan_t;

typedef void (*key_handle)(uint8_t sc);
typedef uint8_t (*is_end)(void);

uint8_t is_shift();
uint8_t is_alt();
uint8_t is_ctrl();
uint8_t is_caps_lock();
uint8_t is_scroll_lock();
uint8_t is_number_lock();
uint8_t is_e0_prefix();
uint8_t is_null();
uint8_t is_full();
uint8_t scan_code_handle(uint16_t sc);
void keyboard_init(void);
void keyboard_scan(void);
void keyboard_leds(uint8_t led);
void keyboard_handle(uint8_t sc);
uint8_t keyboard_read(void);
void keyboard_clear(void);
void keyboard_listen(is_end end_flag, key_handle fn, uint16_t end_key);

#endif