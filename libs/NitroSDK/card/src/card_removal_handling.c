#include "card_removal_handling.h"

s32 PXI_SendWordByFifo(s32 fifotag, u32 data, BOOL err);
void WaitByLoop(s32 count);

void CARDi_SendtoPxi(u32 data, u32 wait) {
    if (PXI_SendWordByFifo(14, data, 0) == 0) {
        return;
    }
    do {
        WaitByLoop(wait);
    } while (PXI_SendWordByFifo(14, data, 0) != 0);
}
