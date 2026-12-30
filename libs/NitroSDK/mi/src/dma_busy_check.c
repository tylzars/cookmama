#include "dma_busy_check.h"

u32 MI_IsDmaBusy(u32 dmaNo) {
    return (*(vu32 *) (0x4000000 + (dmaNo * 3 + 2) * 4 + 0xb0) & 0x80000000) >> 31;
}
