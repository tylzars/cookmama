#include "sound_library_mutex.h"
#include "thread_scheduler.h"
#include "thread_mutex.h"

void SNDi_LockMutex(void) {
    OS_LockMutex(&sSndMutex);
}

void SNDi_UnlockMutex(void) {
    OS_UnlockMutex(&sSndMutex);
}
