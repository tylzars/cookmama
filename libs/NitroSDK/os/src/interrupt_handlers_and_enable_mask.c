#include "interrupt_handlers_and_enable_mask.h"

OSIrqCallbackInfo OSi_IrqCallbackInfo[8];

void OS_SetIrqFunction(OSIrqMask intrBit, void (*function)(u32)) {
    s32 i;
    OSIrqCallbackInfo *info;

    for (i = 0; i < 22; i++, intrBit >>= 1) {
        if ((intrBit & 1) != 0) {
            info = 0;
            if (i >= 8 && i <= 11) {
                info = &OSi_IrqCallbackInfo[i - 8];
            } else if (i >= 3 && i <= 6) {
                info = &OSi_IrqCallbackInfo[i + 1];
            } else {
                ((void (**)(u32)) data_027e0008)[i] = function;
            }
            if (info != 0) {
                info->mFunc = function;
                info->mArg = 0;
                info->mEnable = 1;
            }
        }
    }
}

void OSi_EnterDmaCallback(u32 dmaNo, void (*callback)(u32), u32 arg) {
    u32 savedMask;
    u32 irqNo;
    s32 prevMask;
    OSIrqCallbackInfo *unused;
    OSIrqCallbackInfo *info;
    info = OSi_IrqCallbackInfo;
    info += dmaNo;
    unused = &OSi_IrqCallbackInfo[dmaNo];
    irqNo = dmaNo;
    irqNo += 8;
    info->mFunc = callback;
    OSi_IrqCallbackInfo[dmaNo].mArg = arg;
    prevMask = OS_EnableIrqMask(1 << irqNo);
    savedMask = prevMask;
    OSi_IrqCallbackInfo[dmaNo].mEnable = savedMask & 1 << irqNo;
}

void OSi_EnterTimerCallback(s32 timerNo, void (*callback)(u32), s32 arg) {
    (OSi_IrqCallbackInfo + 4)[timerNo].mFunc = callback;
    (OSi_IrqCallbackInfo + 4)[timerNo].mArg = arg;
    OS_EnableIrqMask(1 << (timerNo + 3));
    (OSi_IrqCallbackInfo + 4)[timerNo].mEnable = 1;
}

// Writes the interrupt enable mask with interrupts off and returns the previous mask.
OSIrqMask OS_SetIrqMask(OSIrqMask intr) {
    u16 savedMasterEnable;
    OSIrqMask prev;

    savedMasterEnable = reg_OS_IME;
    reg_OS_IME = 0;
    prev = reg_OS_IE;
    reg_OS_IE = intr;
    reg_OS_IME;
    reg_OS_IME = savedMasterEnable;
    return prev;
}

// Sets the bits of intr in the interrupt enable mask and returns the previous mask.
OSIrqMask OS_EnableIrqMask(OSIrqMask intr) {
    u16 savedMasterEnable;
    OSIrqMask prev;

    savedMasterEnable = reg_OS_IME;
    reg_OS_IME = 0;
    prev = reg_OS_IE;
    reg_OS_IE = prev | intr;
    reg_OS_IME;
    reg_OS_IME = savedMasterEnable;
    return prev;
}

// Clears the bits of intr in the interrupt enable mask and returns the previous mask.
OSIrqMask OS_DisableIrqMask(OSIrqMask intr) {
    u16 savedMasterEnable;
    OSIrqMask prev;

    savedMasterEnable = reg_OS_IME;
    reg_OS_IME = 0;
    prev = reg_OS_IE;
    reg_OS_IE = prev & ~intr;
    reg_OS_IME;
    reg_OS_IME = savedMasterEnable;
    return prev;
}

// Writes the interrupt request flags with interrupts off and returns the previous flags.
OSIrqMask OS_ResetRequestIrqMask(OSIrqMask intr) {
    u16 savedMasterEnable;
    OSIrqMask prev;

    savedMasterEnable = reg_OS_IME;
    reg_OS_IME = 0;
    prev = reg_OS_IF;
    reg_OS_IF = intr;
    reg_OS_IME;
    reg_OS_IME = savedMasterEnable;
    return prev;
}
