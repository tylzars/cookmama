#include "code_02003cf8.h"
#include "code_02003d08.h"
#include "lock_word_and_bus_ownership.h"

s32 OS_LockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void)) {
    return OSi_DoLockByWord(lockID, lockp, ctrlFuncp, 0);
}
