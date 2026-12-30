#include "lock_by_word.h"
#include "formatted_print_and_word_locking.h"
#include "lock_word_and_bus_ownership.h"

s32 OS_LockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void)) {
    return OSi_DoLockByWord(lockID, lockp, ctrlFuncp, 0);
}
