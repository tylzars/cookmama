#include "code_02003b98.h"
#include "code_02003b68.h"
#include "code_02003bd8.h"
#include "code_02003c68.h"
#include "lock_word_and_bus_ownership.h"

void OS_UnlockCartridge(u16 lockID) {
    OSi_DoUnlockByWord(lockID, (OSLockWord *) 0x27fffe8, OSi_FreeCartridgeBus, 1);
}

s32 OS_TryLockCartridge(u16 lockID) {
    return OSi_DoTryLockByWord(lockID, (OSLockWord *) 0x27fffe8, OSi_AllocateCartridgeBus, 1);
}
