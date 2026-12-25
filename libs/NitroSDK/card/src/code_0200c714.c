#include "code_0200c714.h"

void func_0200c910(u32 lockId, u32 target);
s32 func_02003b30(u16 lockId);

void CARD_UnlockRom(u16 lockId) {
    func_02003b30(lockId);
    func_0200c910(lockId, 1);
}
