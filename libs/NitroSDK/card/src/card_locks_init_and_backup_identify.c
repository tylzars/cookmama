#include "card_locks_init_and_backup_identify.h"

void OS_LockCard(u16 lockID);
void CARDi_LockResource(u32 lockId, u32 target);

void CARD_LockRom(u16 lockId) {
    CARDi_LockResource(lockId, 1);
    OS_LockCard(lockId);
}
