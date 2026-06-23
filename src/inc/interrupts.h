#ifndef INTERRUPTS_H
#define INTERRUPTS_H

#include<type.h>
#include<pic.h>

typedef struct
{
    uint16_t handlerAddressLowBits;
    uint16_t gdt_codeSegmentSelector;
    uint8_t reserved;
    uint8_t access;
    uint16_t handlerAddressHighBits;
} __attribute__((packed)) GateDescriptor;

typedef struct
{
    uint16_t size;
    uint32_t base;
} __attribute__((packed)) interruptDescriptorTablePointer;

extern void setInterruptDescriptorTableEntry(
    uint8_t interruptNumber,
    uint16_t codeSegmentSelectorOffset,
    void (*handler)(void),
    uint8_t DescriptorPrivilegeLevel,
    uint8_t DescriptorType
);

void terminal_print(const char* str);

void interruptionManager();

typedef void (*interruption_manager_t)(void);

void activate();

extern void handleInterrupt(uint8_t interruptNumber, uint32_t esp);
void doInterrupt(uint8_t interruptNumber, uint32_t esp);

extern void ignoreInterruptRequest(void);
extern void handleInterruptRequest0(void);
extern void handleInterruptRequest1(void);
extern void handleInterruptRequest2(void);
extern void handleInterruptRequest3(void);
extern void handleInterruptRequest4(void);
extern void handleInterruptRequest5(void);
extern void handleInterruptRequest6(void);
extern void handleInterruptRequest7(void);
extern void handleInterruptRequest8(void);
extern void handleInterruptRequest9(void);
extern void handleInterruptRequest10(void);
extern void handleInterruptRequest11(void);
extern void handleInterruptRequest12(void);
extern void handleInterruptRequest13(void);
extern void handleInterruptRequest14(void);
extern void handleInterruptRequest15(void);

extern void ignoreException(void);
extern void handleException0(void);
extern void handleException1(void);
extern void handleException2(void);
extern void handleException3(void);
extern void handleException4(void);
extern void handleException5(void);
extern void handleException6(void);
extern void handleException7(void);
extern void handleException8(void);
extern void handleException9(void);
extern void handleException10(void);
extern void handleException11(void);
extern void handleException12(void);
extern void handleException13(void);
extern void handleException14(void);
extern void handleException15(void);
extern void handleException16(void);
extern void handleException17(void);
extern void handleException18(void);
extern void handleException19(void);
extern void handleException20(void);
extern void handleException21(void);
extern void handleException22(void);
extern void handleException23(void);
extern void handleException24(void);
extern void handleException25(void);
extern void handleException26(void);
extern void handleException27(void);
extern void handleException28(void);
extern void handleException29(void);
extern void handleException30(void);
extern void handleException31(void);

#endif