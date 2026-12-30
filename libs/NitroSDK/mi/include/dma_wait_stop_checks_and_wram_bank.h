#pragma once

#include "registers.h"

void MI_SetWramBank(u32 bank);
void MIi_CheckDma0SourceAddress(u32 dmaNo, const void *src, u32 size, u32 dir);
void MIi_CheckAnotherAutoDMA(u32 dmaNo, u32 dmaType);
void MI_StopDma(u32 dmaNo);
void MI_WaitDma(u32 dmaNo);

void CpuSet(void *src, void *dest, u32 control);
void WaitByLoop(s32 count);
