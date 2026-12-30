#include "cartridge_lock_and_unlock.h"
#include "cartridge_bus_ownership.h"
#include "try_lock_by_word.h"
#include "owner_checked_word_unlock.h"
#include "lock_word_and_bus_ownership.h"

void OS_UnlockCartridge(u16 lockID) {
    OSi_DoUnlockByWord(lockID, (OSLockWord *) 0x27fffe8, OSi_FreeCartridgeBus, 1);
}

s32 OS_TryLockCartridge(u16 lockID) {
    return OSi_DoTryLockByWord(lockID, (OSLockWord *) 0x27fffe8, OSi_AllocateCartridgeBus, 1);
}
