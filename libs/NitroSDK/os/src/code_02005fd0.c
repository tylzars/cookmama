#include "code_02005fd0.h"
#include "code_02003798.h"

OSIrqMask OS_DisableIrqMask(OSIrqMask intr);
extern u32 OSi_VAlarmQueue[2];
extern u32 OSi_PreviousVCount;
extern u32 OSi_VFrameCount;
extern u16 OSi_UseVAlarm;
extern volatile u64 gTickCount;
void OS_SetIrqFunction(OSIrqMask intrBit, void (*function)(u32));
extern u16 OSi_UseTick;
extern u32 OSi_NeedResetTimer;
OSIrqMask OS_EnableIrqMask(OSIrqMask intr);
void OSi_EnterTimerCallback(s32 timerNo, void (*callback)(u32), s32 arg);
extern u16 OSi_TimerReserved;

void OS_InitVAlarm(void) {
    if (OSi_UseVAlarm != 0) {
        return;
    }
    OSi_UseVAlarm = 1;
    OSi_VAlarmQueue[0] = 0;
    OSi_VAlarmQueue[1] = 0;
    OS_DisableIrqMask(4);
    OSi_VFrameCount = 0;
    OSi_PreviousVCount = 0;
}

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
    OS_SetIrqFunction(8, (void (*)(u32))OSi_CountUpTick);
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

void OSi_SetTimerReserved(u32 timerNum) {
    OSi_TimerReserved |= 1 << timerNum;
}
