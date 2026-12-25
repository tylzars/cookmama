#include "code_02003b30.h"
#include "code_02003c58.h"
#include "code_02003cf8.h"
#include "lock_word_and_bus_ownership.h"

void OS_LockCard(u16 lockID) {
    OS_LockByWord(lockID, (OSLockWord *) 0x27fffe0, (void (*)(void)) OSi_AllocateCardBus);
}

s32 OS_UnlockCard(u16 lockID) {
    return OS_UnlockByWord(lockID, (OSLockWord *) 0x27fffe0, (void (*)(void)) OSi_FreeCardBus);
}
