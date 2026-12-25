#pragma once

#include "registers.h"

#define reg_GX_VRAMCNT_WRAM (*(vu8 *) 0x04000247)

void MI_SetWramBank(u32 bank);
void MIi_CheckDma0SourceAddress(u32 dmaNo, const void *src, u32 size, u32 dir);
void MIi_CheckAnotherAutoDMA(u32 dmaNo, u32 dmaType);
void MI_StopDma(u32 dmaNo);
void MI_WaitDma(u32 dmaNo);
