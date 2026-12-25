#pragma once

#include "registers.h"
#include "code_02003798.h"

#define DTCM_STACKS_END OFFSET_PTR(u8, &OSi_IrqThreadQueue, 0x3f80)

extern void (*data_027e0008[22])(void);

OSIrqMask OS_ResetRequestIrqMask(OSIrqMask intr);
OSIrqMask OS_DisableIrqMask(OSIrqMask intr);
OSIrqMask OS_EnableIrqMask(OSIrqMask intr);
OSIrqMask OS_SetIrqMask(OSIrqMask intr);
void OSi_EnterTimerCallback(s32 timerNo, void (*callback)(u32), s32 arg);
void OSi_EnterDmaCallback(u32 dmaNo, void (*callback)(u32), u32 arg);
void OS_SetIrqFunction(OSIrqMask intrBit, void (*function)(u32));
