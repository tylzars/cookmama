#include "thread_scheduler_4.h"

extern u32 OSi_ThreadIdCount;

// Adds 1 to the thread id counter and returns the new value.
u32 OSi_GetUnusedThreadId(void) {
    OSi_ThreadIdCount = OSi_ThreadIdCount + 1;
    return OSi_ThreadIdCount;
}
