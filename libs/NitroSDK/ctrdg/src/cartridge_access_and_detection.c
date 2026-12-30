#include "cartridge_access_and_detection.h"
#include "console_type_detection.h"
#include "lock_word_and_bus_ownership.h"
#include "thread_scheduler.h"

u16 CTRDGi_Work[2];

s32 OS_GetLockID(void);
void CpuSet(void *src, void *dest, u32 control);
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 enabled);
void WaitByLoop(s32 count);
u16 OS_ReadOwnerOfLockWord(OSLockWord *lockp);
s32 OS_TryLockCartridge(u16 lockID);
s32 OS_UnLockCartridge(u16 lockId);
s32 PXI_SendWordByFifo(s32 fifotag, u32 data, BOOL err);

void CTRDGi_InitCommon(void) {
    u32 zero;

    zero = 0;
    CpuSet(&zero, CTRDGi_Work, 0x05000001);
    CTRDGi_Work[1] = OS_GetLockID();
}

BOOL CTRDG_IsExisting(void) {
    CTRDGLockByProc lock;
    CTRDGLockByProc savedCycle;
    s32 result;
    CartridgeHeaderBuffer *cartridge;
    CTRDGModuleInfo *moduleInfo;

    result = TRUE;
    moduleInfo = &SYSTEM_WORK_PTR->mCartridgeModuleInfo;
    if (moduleInfo->mIdHalfword == 0xffff) {
        return FALSE;
    }
    if (moduleInfo->mDetectPullOut == 1) {
        return FALSE;
    }
    CTRDGi_LockByProcessor(CTRDGi_Work[1], &lock);
    CTRDGi_ChangeLatestAccessCycle(&savedCycle);
    cartridge = (CartridgeHeaderBuffer *) HW_CTRDG_ROM;
    if ((cartridge->mUnk_b2[0] == 0x96 && moduleInfo->mIdHalfword != cartridge->mIdHalfword) ||
        (cartridge->mUnk_b2[0] != 0x96 && moduleInfo->mIdHalfword != *(u16 *) (HW_CTRDG_ROM + 0x1fffe)) ||
        (moduleInfo->mIdWord != cartridge->mIdWord && moduleInfo->mIsAgbCartridge != 0)) {
        result = FALSE;
        moduleInfo->mDetectPullOut = 1;
    }
    CTRDGi_RestoreAccessCycle(&savedCycle);
    CTRDGi_UnlockByProcessor(CTRDGi_Work[1], &lock);
    return result;
}

void CTRDGi_ChangeLatestAccessCycle(CTRDGLockByProc *savedCycle) {
    savedCycle->mUnk_00 = (reg_MI_EXMEMCNT & 12) >> 2;
    savedCycle->mUnk_04 = (reg_MI_EXMEMCNT & 16) >> 4;
    reg_MI_EXMEMCNT = (reg_MI_EXMEMCNT & ~12) | 12;
    reg_MI_EXMEMCNT &= ~16;
}

void CTRDGi_RestoreAccessCycle(CTRDGLockByProc *savedCycle) {
    reg_MI_EXMEMCNT = (savedCycle->mUnk_00 << 2) | (reg_MI_EXMEMCNT & ~12);
    reg_MI_EXMEMCNT = (savedCycle->mUnk_04 << 4) | (reg_MI_EXMEMCNT & ~16);
}

void CTRDGi_LockByProcessor(u16 lockID, CTRDGLockByProc *info) {
    while (1) {
        info->mUnk_04 = OS_DisableInterrupts();
        info->mUnk_00 = OS_ReadOwnerOfLockWord(&SYSTEM_WORK_PTR->mLockCartridge) & 0x40;
        if (info->mUnk_00 != 0) {
            return;
        }
        if (OS_TryLockCartridge(lockID) == 0) {
            return;
        }
        OS_RestoreInterrupts(info->mUnk_04);
        WaitByLoop(1);
    }
}

void CTRDGi_UnlockByProcessor(u16 lockID, CTRDGLockByProc *info) {
    if (info->mUnk_00 == 0) {
        OS_UnLockCartridge(lockID);
    }
    OS_RestoreInterrupts(info->mUnk_04);
}

void CTRDGi_SendtoPxi(u32 data) {
    while (PXI_SendWordByFifo(13, data, 0) != 0) {
        WaitByLoop(1);
    }
}
