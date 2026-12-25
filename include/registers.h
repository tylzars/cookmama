// Hardware I/O register addresses.
#pragma once

#include "types.h"
#define reg_MI_DMA0SAD (*(vu32 *) 0x040000b0)
#define reg_MI_DMA0CNT (*(vu32 *) 0x040000b8)
#define reg_MI_DMA0_CLR_DATA (*(vu32 *) 0x040000e0)
#define reg_OS_TM0CNT_L (*(vu16 *) 0x04000100)
#define reg_OS_TM0CNT_H (*(vu16 *) 0x04000102)
#define reg_PXI_SUBPINTF (*(vu16 *) 0x04000180)
#define reg_PXI_SUBP_FIFO_CNT (*(vu16 *) 0x04000184)
#define reg_PXI_SEND_FIFO (*(vu32 *) 0x04000188)
#define reg_MI_EXMEMCNT (*(vu16 *) 0x04000204)
#define reg_OS_IME (*(vu16 *) 0x04000208)
#define reg_OS_IE (*(vu32 *) 0x04000210)
#define reg_OS_IF (*(vu32 *) 0x04000214)
#define reg_PXI_RECV_FIFO (*(vu32 *) 0x04100000)

