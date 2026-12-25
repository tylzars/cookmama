#include "code_02003b98.h"
#include "code_02003b68.h"
#include "code_02003bd8.h"
#include "code_02003c68.h"
#include "lock_word_and_bus_ownership.h"

// non-matching: size: 8 bytes larger (0x28 vs 0x20); 5 words differ (first +0x4)
void func_02003bb8(s32 a0) {
    OSi_DoUnlockByWord(a0, (OSLockWord *) 0x27fffe8, OSi_FreeCartridgeBus, 1);
}

s32 func_02003b98(u16 a0) {
    return OSi_DoTryLockByWord(a0, (OSLockWord *) 0x27fffe8, OSi_AllocateCartridgeBus, 1);
}
