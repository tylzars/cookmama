#include "dma_wait_stop_checks_and_wram_bank.h"
#include "card_fifo_word_send.h"
#include "arm_fifo_messaging.h"

void CARDi_SendtoPxi(u32 data, u32 wait) {
    if (PXI_SendWordByFifo(14, data, 0) == 0) {
        return;
    }
    do {
        WaitByLoop(wait);
    } while (PXI_SendWordByFifo(14, data, 0) != 0);
}
