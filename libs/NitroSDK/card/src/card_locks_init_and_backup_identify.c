#include "card_locks_init_and_backup_identify.h"

void OS_LockCard(u16 lockID);
void func_0200c9b4(u32 lockId, u32 target);

void CARD_LockRom(u16 lockId) {
    func_0200c9b4(lockId, 1);
    OS_LockCard(lockId);
}
