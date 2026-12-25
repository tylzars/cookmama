#include "code_02003b30.h"
#include "code_02003c58.h"
#include "code_02003cf8.h"
#include "lock_word_and_bus_ownership.h"

void func_02003b4c(u16 a0) {
    func_02003cf8(a0, (OSLockWord *) 0x27fffe0, (void (*)(void)) OSi_AllocateCardBus);
}

s32 func_02003b30(u16 a0) {
    return func_02003c58(a0, (OSLockWord *) 0x27fffe0, (void (*)(void)) OSi_FreeCardBus);
}
