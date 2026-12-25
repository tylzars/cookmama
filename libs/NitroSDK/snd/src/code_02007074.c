#include "code_02007074.h"
#include "code_02004850.h"
#include "code_0200563c.h"

void SNDi_LockMutex(void) {
    OS_LockMutex(&sSndMutex);
}

void SNDi_UnlockMutex(void) {
    OS_UnlockMutex(&sSndMutex);
}
