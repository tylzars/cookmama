#include "dma_and_halfword_copy_and_fill.h"
#include "card_removal_handling.h"
#include "arm_fifo_messaging.h"

void CARDi_SendtoPxi(u32 data, u32 wait) {
    if (PXI_SendWordByFifo(14, data, 0) == 0) {
        return;
    }
    do {
        WaitByLoop(wait);
    } while (PXI_SendWordByFifo(14, data, 0) != 0);
}
