#include "code_0200c6f4.h"
#include "code_0200c800.h"

void CARD_LockBackup(s32 lockId) {
    CARDi_LockResource(lockId, 2);
}

void CARD_UnlockBackup(s32 lockId) {
    CARDi_UnlockResource(lockId, 2);
}
