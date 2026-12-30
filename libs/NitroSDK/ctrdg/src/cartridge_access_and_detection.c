#include "dma_wait_stop_checks_and_wram_bank.h"
#include "display_init_mode_and_brightness.h"
#include "cartridge_lock_and_unlock.h"
#include "arm_fifo_messaging.h"
#include "cartridge_access_and_detection.h"
#include "console_type_detection.h"
#include "lock_id_and_cartridge_unlock.h"
#include "lock_word_and_bus_ownership.h"
#include "thread_scheduler.h"

u16 CTRDGi_Work[2];

void CTRDGi_InitCommon(void) {
    u32 zero;

    zero = 0;
    CpuSet(&zero, CTRDGi_Work, 0x05000001);
    CTRDGi_Work[1] = OS_GetLockID();
}

BOOL CTRDG_IsExisting(void) {
    CTRDGLockByProc lock;
    CTRDGRomCycle savedCycle;
    s32 result;
    CartridgeHeaderBuffer *cartridge;
    CTRDGModuleInfo *moduleInfo;

    result = TRUE;
    moduleInfo = &SYSTEM_WORK_PTR->mCartridgeModuleInfo;
    if (moduleInfo->mIdHalfword == CARTRIDGE_NO_ID_HALFWORD) {
        return FALSE;
    }
    if (moduleInfo->mDetectPullOut == 1) {
        return FALSE;
    }
    CTRDGi_LockByProcessor(CTRDGi_Work[1], &lock);
    CTRDGi_ChangeLatestAccessCycle(&savedCycle);
    cartridge = (CartridgeHeaderBuffer *) HW_CTRDG_ROM;
    if ((cartridge->mIdSelector == CARTRIDGE_ID_SELECTOR_HEADER_HALFWORD &&
         moduleInfo->mIdHalfword != cartridge->mIdHalfword) ||
        (cartridge->mIdSelector != CARTRIDGE_ID_SELECTOR_HEADER_HALFWORD &&
         moduleInfo->mIdHalfword != *(u16 *) (HW_CTRDG_ROM + 0x1fffe)) ||
        (moduleInfo->mIdWord != cartridge->mIdWord && moduleInfo->mIsAgbCartridge != 0)) {
        result = FALSE;
        moduleInfo->mDetectPullOut = 1;
    }
    CTRDGi_RestoreAccessCycle(&savedCycle);
    CTRDGi_UnlockByProcessor(CTRDGi_Work[1], &lock);
    return result;
}

void CTRDGi_ChangeLatestAccessCycle(CTRDGRomCycle *savedCycle) {
    savedCycle->mFirstAccess = (reg_MI_EXMEMCNT & 12) >> 2;
    savedCycle->mSecondAccess = (reg_MI_EXMEMCNT & 16) >> 4;
    reg_MI_EXMEMCNT = (reg_MI_EXMEMCNT & ~12) | 12;
    reg_MI_EXMEMCNT &= ~16;
}

void CTRDGi_RestoreAccessCycle(CTRDGRomCycle *savedCycle) {
    reg_MI_EXMEMCNT = (savedCycle->mFirstAccess << 2) | (reg_MI_EXMEMCNT & ~12);
    reg_MI_EXMEMCNT = (savedCycle->mSecondAccess << 4) | (reg_MI_EXMEMCNT & ~16);
}

void CTRDGi_LockByProcessor(u16 lockID, CTRDGLockByProc *info) {
    while (1) {
        info->mIrq = OS_DisableInterrupts();
        info->mLocked = OS_ReadOwnerOfLockWord(&SYSTEM_WORK_PTR->mLockCartridge) & 0x40;
        if (info->mLocked != 0) {
            return;
        }
        if (OS_TryLockCartridge(lockID) == 0) {
            return;
        }
        OS_RestoreInterrupts(info->mIrq);
        WaitByLoop(1);
    }
}

void CTRDGi_UnlockByProcessor(u16 lockID, CTRDGLockByProc *info) {
    if (info->mLocked == 0) {
        OS_UnLockCartridge(lockID);
    }
    OS_RestoreInterrupts(info->mIrq);
}

void CTRDGi_SendtoPxi(u32 data) {
    while (PXI_SendWordByFifo(13, data, 0) != 0) {
        WaitByLoop(1);
    }
}
