#include "dma_and_halfword_copy_and_fill.h"
#include "os_reset.h"
#include "interrupt_wait.h"

void OS_WaitVBlankIntr(void) {
    WaitByLoop(1);
    OS_WaitIrq(1, 1);
}
