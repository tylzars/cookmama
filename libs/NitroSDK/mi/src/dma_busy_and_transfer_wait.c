#include "dma_busy_and_transfer_wait.h"

u32 MI_IsDmaBusy(u32 a) {
    return (*(vu32 *) (0x4000000 + (a * 3 + 2) * 4 + 0xb0) & 0x80000000) >> 31;
}
