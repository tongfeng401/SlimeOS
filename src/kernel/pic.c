#include<pic.h>

port_t pic_master_cmd = {0x20};
port_t pic_slave_cmd = {0xA0};
port_t pic_master_data = {0x21};
port_t pic_slave_data = {0xA1};


void pic_master_cmd_write(uint8_t data)
{
    write8_slow(data, pic_master_cmd);
}
void pic_slave_cmd_write(uint8_t data)
{
    write8_slow(data, pic_slave_cmd);
}

void pic_master_data_write(uint8_t data)
{
    write8_slow(data, pic_master_data);
}
void pic_slave_data_write(uint8_t data)
{
    write8_slow(data, pic_slave_data);
}

void pic_init()
{
    uint8_t mask_master = read8(pic_master_data);
    uint8_t mask_slave = read8(pic_slave_data);
    (void)mask_master;
    (void)mask_slave;
    // 启动初始化,设定在IWC4随后被发送时
    pic_master_cmd_write(0x11);
    pic_slave_cmd_write(0x11);

    // 设置中断向量基值
    pic_master_data_write(0x20);
    pic_slave_data_write(0x28);

    // 主从连接关系
    pic_master_data_write(0x4);
    pic_slave_data_write(0x2);

    // 8086模式
    pic_master_data_write(0x1);
    pic_slave_data_write(0x1);

    // 屏蔽
    pic_master_data_write(0x0);
    pic_slave_data_write(0x0);
}

void pic_send_eoi(uint8_t interrupt_number)
{
    if (0x20 <= interrupt_number && interrupt_number < 0x30)
    {
        pic_master_cmd_write(0x20);
        if (0x28 <= interrupt_number) pic_slave_cmd_write(0x20);
        
    }
}