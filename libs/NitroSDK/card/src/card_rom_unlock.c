#include "card_rom_unlock.h"

void CARDi_UnlockResource(u32 lockId, u32 target);
s32 OS_UnlockCard(u16 lockId);

void CARD_UnlockRom(u16 lockId) {
    OS_UnlockCard(lockId);
    CARDi_UnlockResource(lockId, 1);
}
