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
#define reg_MI_MCCNT0_B1 (*(vu8 *) 0x040001a1)
#define reg_MI_MCCNT1 (*(vu32 *) 0x040001a4)
#define reg_MI_MCCMD0_B0 (*(vu8 *) 0x040001a8)
#define reg_MI_MCCMD0_B1 (*(vu8 *) 0x040001a9)
#define reg_MI_MCCMD0_B2 (*(vu8 *) 0x040001aa)
#define reg_MI_MCCMD0_B3 (*(vu8 *) 0x040001ab)
#define reg_MI_MCCMD1_B0 (*(vu8 *) 0x040001ac)
#define reg_MI_MCCMD1_B1 (*(vu8 *) 0x040001ad)
#define reg_MI_MCCMD1_B2 (*(vu8 *) 0x040001ae)
#define reg_MI_MCCMD1_B3 (*(vu8 *) 0x040001af)
#define reg_MI_EXMEMCNT (*(vu16 *) 0x04000204)
#define reg_OS_IME (*(vu16 *) 0x04000208)
#define reg_OS_IE (*(vu32 *) 0x04000210)
#define reg_OS_IF (*(vu32 *) 0x04000214)
#define reg_CP_DIVCNT (*(vu16 *) 0x04000280)
#define reg_CP_DIV_NUMER (*(vu64 *) 0x04000290)
#define reg_CP_DIV_DENOM (*(vu64 *) 0x04000298)
#define reg_CP_DIV_RESULT (*(vu64 *) 0x040002a0)
#define reg_CP_SQRTCNT (*(vu16 *) 0x040002b0)
#define reg_CP_SQRT_PARAM (*(vu64 *) 0x040002b8)
#define reg_PXI_RECV_FIFO (*(vu32 *) 0x04100000)
#define reg_MI_MCD1 (*(vu32 *) 0x04100010)
#define HW_BUTTON_XY_BUF ((vu16 *) 0x27fffa8)
#define HW_CTRDG_ROM 0x08000000
#define REG_CP_DIVCNT_BUSY_MASK 0x8000

