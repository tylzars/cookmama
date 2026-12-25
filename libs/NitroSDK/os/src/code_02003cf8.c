#include "code_02003cf8.h"
#include "code_02003d08.h"
#include "lock_word_and_bus_ownership.h"

s32 func_02003cf8(u16 a0, OSLockWord *a1, void (*a2)(void)) {
    return OSi_DoLockByWord(a0, a1, a2, 0);
}
