#include "card_backup_lock.h"
#include "card_common_init_and_resource_lock.h"

void CARD_LockBackup(s32 lockId) {
    CARDi_LockResource(lockId, 2);
}

void CARD_UnlockBackup(s32 lockId) {
    CARDi_UnlockResource(lockId, 2);
}
