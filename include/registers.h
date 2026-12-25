// Hardware I/O register addresses.
#pragma once

#include "types.h"
#define reg_MI_DMA0SAD (*(vu32 *) 0x040000b0)
#define reg_MI_DMA0CNT (*(vu32 *) 0x040000b8)
#define reg_MI_DMA0_CLR_DATA (*(vu32 *) 0x040000e0)

