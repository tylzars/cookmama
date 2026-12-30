#include "card_bus_lock.h"
#include "card_rom_unlock.h"
#include "card_common_init_and_resource_lock.h"

void CARD_UnlockRom(u16 lockId) {
    OS_UnlockCard(lockId);
    CARDi_UnlockResource(lockId, 1);
}
