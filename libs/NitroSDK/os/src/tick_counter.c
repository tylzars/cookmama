#include "tick_counter.h"
#include "reserved_timer_flags.h"
#include "shared_interrupt_callback.h"

u16 OSi_UseTick;
u32 OSi_NeedResetTimer;
volatile u64 gTickCount;

void OS_SetIrqFunction(OSIrqMask intrBit, void (*function)(u32));
OSIrqMask OS_EnableIrqMask(OSIrqMask intr);
void OSi_EnterTimerCallback(s32 timerNo, void (*callback)(u32), s32 arg);

void OS_InitTick(void) {
    if (OSi_UseTick != 0) {
        return;
    }
    OSi_UseTick = 1;
    OSi_SetTimerReserved(0);
    gTickCount = 0;
    reg_OS_TM0CNT_H = 0;
    reg_OS_TM0CNT_L = 0;
    reg_OS_TM0CNT_H = 0xc1;
    OS_SetIrqFunction(8, (void (*)(u32)) OSi_CountUpTick);
    OS_EnableIrqMask(8);
    OSi_NeedResetTimer = 0;
}

void OSi_CountUpTick(void) {
    gTickCount += 1;
    if (OSi_NeedResetTimer != 0) {
        reg_OS_TM0CNT_H = 0;
        reg_OS_TM0CNT_L = 0;
        reg_OS_TM0CNT_H = 0xc1;
        OSi_NeedResetTimer = 0;
    }
    OSi_EnterTimerCallback(0, (void (*)(u32)) OSi_CountUpTick, 0);
}
