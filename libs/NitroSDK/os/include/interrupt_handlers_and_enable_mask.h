#pragma once

#include "registers.h"
#include "shared_interrupt_callback.h"
#include "interrupt_dispatch_table.h"

#define DTCM_STACKS_END OFFSET_PTR(u8, &OSi_IrqThreadQueue, 0x3f80)

OSIrqMask OS_ResetRequestIrqMask(OSIrqMask intr);
OSIrqMask OS_DisableIrqMask(OSIrqMask intr);
OSIrqMask OS_EnableIrqMask(OSIrqMask intr);
OSIrqMask OS_SetIrqMask(OSIrqMask intr);
void OSi_EnterTimerCallback(s32 timerNo, void (*callback)(u32), s32 arg);
void OSi_EnterDmaCallback(u32 dmaNo, void (*callback)(u32), u32 arg);
void OS_SetIrqFunction(OSIrqMask intrBit, void (*function)(u32));

extern OSIrqCallbackInfo OSi_IrqCallbackInfo[8];
