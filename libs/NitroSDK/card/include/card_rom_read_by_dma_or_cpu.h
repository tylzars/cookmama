#pragma once

#include "types.h"

struct CARDRomStat;

s32 IC_InvalidateRange(s32 startAddr, s32 nBytes);
s32 OS_GetDTCMAddress(void);
s32 OS_IrqHandler(s32 value);
void DC_StoreRange(const void *, u32);

void CARDi_ReadCard(struct CARDRomStat *romStat);
s32 CARDi_TryReadCardDma(struct CARDRomStat *romStat);
void CARDi_OnReadCard(void);
void CARDi_SetCardDma(void);
