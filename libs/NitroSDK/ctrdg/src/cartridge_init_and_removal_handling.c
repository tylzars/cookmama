#include "cartridge_init_and_removal_handling.h"
#include "code_0200386c.h"
#include "code_020066a0.h"
#include "code_02014cf0.h"
#include "console_type_detection.h"
#include "thread_scheduler_2.h"
#include "registers.h"

void WaitByLoop(s32 a);
extern s32 gCartridgeInfoLoaded;
extern u16 CTRDGi_Work[2];
void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);
void DC_InvalidateRange(void *startAddr, u32 nBytes);
extern CartridgeHeaderBuffer gCartridgeHeaderBuffer;
void DC_FlushAll(void);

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
    gCartridgeInfoLoaded = 1;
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
    MIi_CpuCopy32((void *) 0xffff0020, gCartridgeHeaderBuffer.mUnk_04, 0x9c);
    DC_FlushAll();
    CTRDGi_SendtoPxi((((u32) &gCartridgeHeaderBuffer - 0x02000000) >> 5 << 6) | 1);
    while (CTRDGi_Work[0] != 1) {
        WaitByLoop(1);
    }
    reg_OS_IME;
    reg_OS_IME = ime;
    OS_SetIrqMask(irq);
}
