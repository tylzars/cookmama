#include "cartridge_slot_init_and_pullout.h"
#include "arm_fifo_init.h"
#include "arm_fifo_messaging.h"
#include "cartridge_access_and_detection.h"
#include "interrupt_handlers_and_enable_mask.h"
#include "halfword_copy_clear_and_dma_transfers.h"
#include "console_type_detection.h"
#include "thread_scheduler.h"
#include "registers.h"
#include "lock_word_and_bus_ownership.h"

s32 gCartridgeInfoLoaded;
s32 (*CTRDG_UserCallback)(s32);
s32 gCartridgeInitialized;
CartridgeHeaderBuffer gCartridgeHeaderBuffer __attribute__((aligned(32)));

void WaitByLoop(s32 count);
extern u16 CTRDGi_Work[2];
void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);
void DC_InvalidateRange(void *startAddr, u32 nBytes);
void DC_FlushAll(void);
void OS_Terminate(void);

void CTRDG_Init(void) {
    if (gCartridgeInitialized != 0) {
        return;
    }
    gCartridgeInitialized = 1;
    CTRDGi_InitCommon();
    PXI_Init();
    while (!PXI_IsCallbackReady(13, 1)) {
    }
    PXI_SetFifoRecvCallback(13, CTRDGi_CallbackForInitModuleInfo);
    InitModuleInfo();
    PXI_SetFifoRecvCallback(13, 0);
    PXI_SetFifoRecvCallback(13, CTRDGi_PulledOutCallback);
    CTRDG_UserCallback = 0;
}

void InitModuleInfo(void) {
    CTRDGLockByProc lock;
    CTRDGLockByProc savedCycle;
    u32 irq;
    s32 x;
    u16 ime;
    s32 i;
    CTRDGModuleInfo *moduleInfo;
    CartridgeHeaderBuffer *headerBuffer;

    if (gCartridgeInfoLoaded != 0) {
        return;
    }
    gCartridgeInfoLoaded = TRUE;
    if ((reg_OS_PAUSE & 1) == 0) {
        return;
    }
    irq = OS_SetIrqMask(0x40000);
    ime = reg_OS_IME;
    reg_OS_IME = 1;
    CTRDGi_LockByProcessor(CTRDGi_Work[1], &lock);
    x = (reg_MI_EXMEMCNT & 0x8000) >> 15;
    CTRDGi_ChangeLatestAccessCycle(&savedCycle);
    reg_MI_EXMEMCNT = reg_MI_EXMEMCNT & ~0x8000;
    DC_InvalidateRange((u8 *) &gCartridgeHeaderBuffer + 0x80, 0x40);
    MI_DmaCopy16(1, (void *) 0x08000080, (u8 *) &gCartridgeHeaderBuffer + 0x80, 0x40);
    reg_MI_EXMEMCNT = (reg_MI_EXMEMCNT & ~0x8000) | (x << 15);
    CTRDGi_RestoreAccessCycle(&savedCycle);
    CTRDGi_UnlockByProcessor(CTRDGi_Work[1], &lock);
    headerBuffer = &gCartridgeHeaderBuffer;
    moduleInfo = &SYSTEM_WORK_PTR->mCartridgeModuleInfo;
    moduleInfo->mIdHalfword = headerBuffer->mIdHalfword;
    for (i = 0; i < 3; i++) {
        moduleInfo->mExLsiId[i] = headerBuffer->mExLsiId[i];
    }
    moduleInfo->mMakerCode = headerBuffer->mMakerCode;
    moduleInfo->mIdWord = headerBuffer->mIdWord;
    MIi_CpuCopy32((void *) 0xffff0020, gCartridgeHeaderBuffer.mBiosBytes, 0x9c);
    DC_FlushAll();
    CTRDGi_SendtoPxi((((u32) &gCartridgeHeaderBuffer - 0x02000000) >> 5 << 6) | 1);
    while (CTRDGi_Work[0] != 1) {
        WaitByLoop(1);
    }
    reg_OS_IME;
    reg_OS_IME = ime;
    OS_SetIrqMask(irq);
}

void CTRDGi_CallbackForInitModuleInfo(u32 tag, u32 data) {
    if ((data & 0x3f) == 1) {
        CTRDGi_Work[0] = 1;
        return;
    }
    OS_Terminate();
}

void CTRDGi_PulledOutCallback(s32 tag, s32 data) {
    s32 terminateNow;

    if ((data & 0x3f) == 0x11) {
        terminateNow = 0;
        if (CTRDG_UserCallback != 0) {
            terminateNow = CTRDG_UserCallback(terminateNow);
        }
        if (terminateNow != 0) {
            CTRDG_TerminateForPulledOut();
        }
    } else {
        OS_Terminate();
    }
}

void CTRDG_TerminateForPulledOut(void) {
    CTRDGi_SendtoPxi(2);
    OS_Terminate();
}
