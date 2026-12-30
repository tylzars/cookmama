#include "atomic_word_exchange.h"
#include "try_lock_by_word.h"
#include "thread_scheduler.h"
#include "interrupt_flags_mode_and_spin_wait.h"

s32 OSi_DoTryLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), BOOL disableFiq) {
    u32 enabled;
    s32 prevValue;

    if (disableFiq != 0) {
        enabled = OS_DisableInterrupts_IrqAndFiq();
    } else {
        enabled = OS_DisableInterrupts();
    }
    prevValue = MI_SwapWord(lockID, lockp);
    if (prevValue == 0) {
        if (ctrlFuncp != 0) {
            ctrlFuncp();
        }
        lockp->mOwnerID = lockID;
    }
    if (disableFiq != 0) {
        OS_RestoreInterrupts_IrqAndFiq(enabled);
    } else {
        OS_RestoreInterrupts(enabled);
    }
    return prevValue;
}
