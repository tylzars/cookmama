#include "dma_wait_stop_checks_and_wram_bank.h"
#include "vblank_interrupt_wait.h"
#include "interrupt_wait.h"

void OS_WaitVBlankIntr(void) {
    WaitByLoop(1);
    OS_WaitIrq(1, 1);
}
