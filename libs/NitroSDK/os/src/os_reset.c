#include "os_reset.h"
#include "interrupt_wait.h"

void WaitByLoop(s32 count);

void OS_WaitVBlankIntr(void) {
    WaitByLoop(1);
    OS_WaitIrq(1, 1);
}
