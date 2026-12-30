#pragma once

#include "types.h"
#include "data_cache_flush.h"

extern u8 gRequestBlock[];
extern s32 gRomBaseOffset;
void MIi_CpuClearFast(u32, void *, u32);

s32 CARD_IsEnabled(void);
void CARDi_InitCommon(void);
void CARDi_UnlockResource(u32 owner, u32 target);
void CARDi_LockResource(u32 owner, u32 target);
void CARDi_SetTask(void (*task)());
