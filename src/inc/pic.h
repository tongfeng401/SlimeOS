#ifndef PIC_H
#define PIC_H

#include<port.h>

void pic_master_cmd_write(uint8_t data);
void pic_slave_cmd_write(uint8_t data);

void pic_master_data_write(uint8_t data);
void pic_slave_data_write(uint8_t data);

void pic_init();

void pic_send_eoi(uint8_t interruptnumber);

#endif
