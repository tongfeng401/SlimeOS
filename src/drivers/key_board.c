#include "drivers/key_board.h"

scan_t scan_code;
uint32_t shift_left, shift_right;
uint32_t ctrl_left, ctrl_right;
uint32_t alt_left, alt_right;
uint32_t caps_lock, scroll_lock, number_lock;
uint32_t e0_prefix;


uint8_t scan_code_set[0x58] = {
    0,27,'1','2','3','4','5','6','7','8','9','0','-','=','\b',
    '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',
    0,'a','s','d','f','g','h','j','k','l',';','\'','`',
    0,'\\','z','x','c','v','b','n','m',',','.','/',0,'*',0,' ',0,
    0,0,0,0,0,0,0,0,0,0,0,0,'7','8','9','-','4','5','6','+','1','2','3','0','.',
    0,0,0,0,0
};

uint8_t shift_scan_code_set[0x58] = {
    0,27,'!','@','#','$','%','^','&','*','(',')','_','+','\b',
    '\t','Q','W','E','R','T','Y','U','I','O','P','{','}','\n',
    0,'A','S','D','F','G','H','J','K','L',':','\"','~',
    0,'|','Z','X','C','V','B','N','M','<','>','?',0,'*',0,' ',0,
    0,0,0,0,0,0,0,0,0,0,0,0,'7','8','9','-','4','5','6','+','1','2','3','0','.',
    0,0,0,0,0
};

uint8_t is_shift() {return shift_left || shift_right;}
uint8_t is_alt() {return alt_left || alt_right;}
uint8_t is_ctrl() {return ctrl_left || ctrl_right;}
uint8_t is_caps_lock() {return caps_lock;}
uint8_t is_scroll_lock() {return scroll_lock;}
uint8_t is_number_lock() {return number_lock;}
uint8_t is_e0_prefix() {return e0_prefix;}

uint8_t is_null()
{
    return scan_code.tail == scan_code.head;
}

uint8_t is_full()
{
    return (scan_code.head + 1) % 1024 == scan_code.tail;
}

uint8_t scan_code_handle(uint16_t sc)
{
    return (is_shift()) ? shift_scan_code_set[sc] : scan_code_set[sc];
}

void keyboard_init(void)
{
    while (inb(KDE_STATUS) & 1) inb(KDE_DATA);

    scan_code.head = 0;
    scan_code.tail = 0;
    
    shift_left = shift_right = 0;
    ctrl_left = ctrl_right = 0;
    alt_left = alt_right = 0;
    caps_lock = scroll_lock = number_lock = 0;
    e0_prefix = 0;

    uint8_t ret = 0xfe;
    
    while (ret == 0xfe)
    {
        outb(KDE_DATA, 0xf4);
        ret = inb(KDE_DATA);
    }
    
    pic_clear_mask(0x01);
}

void keyboard_scan(void)
{
    uint8_t status = inb(KDE_STATUS);
    if (!(status & 1)) return;

    if (status & 0x20)
    {
        (void)inb(KDE_DATA);
        return;
    }

    uint8_t sc = inb(KDE_DATA);

    if (sc == 0xe0)
    {
        e0_prefix = 1;
        sc = inb(KDE_DATA);
    }
    else
    {
        e0_prefix = 0;
    }
    
    keyboard_handle(sc);
    scan_code.buf[scan_code.head] = sc;
    scan_code.head++;
    if (scan_code.head >= 1024) scan_code.head = 0;
}

void keyboard_leds(uint8_t led)
{
    outb(KDE_DATA, 0xed);
    outb(KDE_DATA, led);
}

void keyboard_handle(uint8_t sc)
{
    switch (sc)
    {
    case 0x2a:
        shift_left = 1;
        break;
    
    case 0x36:
        shift_right = 1;
        break;

    case 0x38:
        if (!e0_prefix) alt_left = 1;
        else alt_right = 1;
        break;

    case 0x1d:
        if (!e0_prefix) ctrl_left = 1;
        else ctrl_right = 1;
        break;

    case 0xaa:
        shift_left = 0;
        break;
    
    case 0xb6:
        shift_right = 0;
        break;

    case 0xb8:
        if (!e0_prefix) alt_left = 0;
        else alt_right = 0;
        break;

    case 0x9d:
        if (!e0_prefix) ctrl_left = 0;
        else ctrl_right = 0;
        break;

    case 0x3a:
        caps_lock = !caps_lock;
        break;
        
    case 0x45:
        scroll_lock = !scroll_lock;
        break;
        
    case 0x46:
        number_lock = !number_lock;
        break;

    default:
        break;
    }
}

void keyboard_clear(void)
{
    scan_code.tail = scan_code.head;
}

uint8_t keyboard_read(void)
{
    uint8_t sc;
    if (!is_null())
    {    
        sc = scan_code.buf[scan_code.tail];
        scan_code.tail++;
        if (scan_code.tail >= 1024) scan_code.tail = 0;
        return sc;
    }    
    return 0x59;
}

void keyboard_listen(is_end end_flag, key_handle fn, uint16_t end_key)
{
    keyboard_clear();

    while (!end_flag())
    {
        if (is_null())
        {
            __asm__ volatile("sti; hlt");
            continue;
        }

        uint8_t sc = keyboard_read();
        uint16_t code = (uint16_t)e0_prefix << 8 | (uint16_t)sc;
        fn(code);
        if (code == end_key) break;
    }
}
