#include "code_02003c58.h"
#include "code_02003c68.h"
#include "lock_word_and_bus_ownership.h"

s32 func_02003c58(u16 a0, OSLockWord *a1, void (*a2)(void)) {
    return OSi_DoUnlockByWord(a0, a1, ((void (*)()) a2), 0);
}
