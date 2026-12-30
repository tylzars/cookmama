#include "owner_checked_word_unlock.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts_IrqAndFiq(u32 state);
u32 OS_DisableInterrupts_IrqAndFiq(void);
u32 OS_RestoreInterrupts(u32 state);

s32 OSi_DoUnlockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), BOOL disableFiq) {
    u32 savedIrqState;

    if (lockID != lockp->mOwnerID) {
        return -2;
    }
    if (disableFiq != 0) {
        savedIrqState = OS_DisableInterrupts_IrqAndFiq();
    } else {
        savedIrqState = OS_DisableInterrupts();
    }
    lockp->mOwnerID = 0;
    if (ctrlFuncp != 0) {
        ctrlFuncp();
    }
    lockp->mLockFlag = 0;
    if (disableFiq != 0) {
        OS_RestoreInterrupts_IrqAndFiq(savedIrqState);
    } else {
        OS_RestoreInterrupts(savedIrqState);
    }
    return 0;
}
