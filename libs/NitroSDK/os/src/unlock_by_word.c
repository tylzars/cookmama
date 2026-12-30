#include "unlock_by_word.h"
#include "owner_checked_word_unlock.h"
#include "lock_word_and_bus_ownership.h"

s32 OS_UnlockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void)) {
    return OSi_DoUnlockByWord(lockID, lockp, ((void (*)()) ctrlFuncp), 0);
}
