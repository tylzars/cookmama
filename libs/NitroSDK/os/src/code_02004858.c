#include "code_02004858.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
extern u32 OSi_RescheduleCount;

u32 OS_DisableScheduler(void) {
    u32 a;
    u32 b;
    u32 c = OS_DisableInterrupts();

    a = OSi_RescheduleCount;
    if (a < 0xffffffff) {
        b = a;
        OSi_RescheduleCount = a + 1;
    }
    OS_RestoreInterrupts(c);
    return b;
}

u32 OS_EnableScheduler(void) {
    u32 a;
    u32 b;
    u32 c = OS_DisableInterrupts();

    b = 0;
    a = OSi_RescheduleCount;
    if (a != 0) {
        b = a;
        OSi_RescheduleCount = a - 1;
    }
    OS_RestoreInterrupts(c);
    return b;
}
