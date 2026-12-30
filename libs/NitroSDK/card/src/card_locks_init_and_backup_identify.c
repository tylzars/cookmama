#include "card_locks_init_and_backup_identify.h"
#include "card_bus_lock.h"
#include "card_common_init_and_resource_lock.h"

void CARD_LockRom(u16 lockId) {
    CARDi_LockResource(lockId, 1);
    OS_LockCard(lockId);
}
