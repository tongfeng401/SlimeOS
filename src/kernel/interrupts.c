#include<interrupts.h>

GateDescriptor interruptDescriptorTable[256];

// interruption_manager_t activeInterruptManager = 0;

 void setInterruptDescriptorTableEntry(
    uint8_t interruptNumber,
    uint16_t codeSegmentSelectorOffset,
    void (*handler)(void),
    uint8_t DescriptorPrivilegeLevel,
    uint8_t DescriptorType
)
{
    const uint8_t IDT_DESC_PRESENT = 0x80;
    
    interruptDescriptorTable[interruptNumber].handlerAddressLowBits = ((uint32_t)handler) & 0xFFFF;
    interruptDescriptorTable[interruptNumber].handlerAddressHighBits = (((uint32_t)handler) >> 16) & 0xFFFF;
    interruptDescriptorTable[interruptNumber].gdt_codeSegmentSelector = codeSegmentSelectorOffset;
    interruptDescriptorTable[interruptNumber].access = IDT_DESC_PRESENT | DescriptorType | ((DescriptorPrivilegeLevel & 3) << 5);
    interruptDescriptorTable[interruptNumber].reserved = 0;
}

void interruptionManager()
{
    uint16_t codeSeg = (2 << 3) | 0 | 0;
    const uint8_t IDT_INTERRUPT_GATE = 0xE;

    for (uint16_t i = 0; i < 256; i++)
    {
        setInterruptDescriptorTableEntry(i, codeSeg, ignoreInterruptRequest, 0, IDT_INTERRUPT_GATE);
    }
    // 2. 设置异常入口（0~31）
    void (*exceptionHandlers[32])(void) = {
        handleException0,  handleException1,  handleException2,  handleException3,
        handleException4,  handleException5,  handleException6,  handleException7,
        handleException8,  handleException9,  handleException10, handleException11,
        handleException12, handleException13, handleException14, handleException15,
        handleException16, handleException17, handleException18, handleException19,
        handleException20, handleException21, handleException22, handleException23,
        handleException24, handleException25, handleException26, handleException27,
        handleException28, handleException29, handleException30, handleException31
    };
    for (int i = 0; i < 32; i++) {
        setInterruptDescriptorTableEntry(i, codeSeg, exceptionHandlers[i], 0, IDT_INTERRUPT_GATE);
    }

    // 3. 设置硬件中断入口（IRQ 0~15 -> 中断号 32~47）
    void (*irqHandlers[16])(void) = {
        handleInterruptRequest0,  handleInterruptRequest1,  handleInterruptRequest2,  handleInterruptRequest3,
        handleInterruptRequest4,  handleInterruptRequest5,  handleInterruptRequest6,  handleInterruptRequest7,
        handleInterruptRequest8,  handleInterruptRequest9,  handleInterruptRequest10, handleInterruptRequest11,
        handleInterruptRequest12, handleInterruptRequest13, handleInterruptRequest14, handleInterruptRequest15
    };
    for (int i = 0; i < 16; i++) {
        setInterruptDescriptorTableEntry(32 + i, codeSeg, irqHandlers[i], 0, IDT_INTERRUPT_GATE);
    }

    pic_init();

    interruptDescriptorTablePointer idt;
    idt.size = 256 * sizeof(GateDescriptor) - 1;
    idt.base = (uint32_t)interruptDescriptorTable;
    __asm__ volatile("lidt %0"::"m"(idt));
}

void activate()
{
    // if (activeInterruptManager != 0)
    // {
    //     deactivate(activeInterruptManager);
    // }
    // activeInterruptManager = mgr;
    __asm__ volatile("sti");
}

void deactivate()
{
    // if (activeInterruptManager != 0)
    // {
    //     activeInterruptManager = 0;
    //     __asm__ volatile("cli");
    // }
    
    __asm__ volatile("cli");
}

void handleInterrupt(uint8_t interruptNumber, uint32_t esp)
{
    doInterrupt(interruptNumber, esp);
    // return esp;
}


void doInterrupt(uint8_t interruptNumber, uint32_t esp)
{
    (void)esp;
    pic_send_eoi(interruptNumber);
    if (interruptNumber == 32) terminal_print("Interrupt loaded successfully!\n");
    // return esp;
}
