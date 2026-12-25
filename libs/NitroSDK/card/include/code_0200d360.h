#pragma once

#include "types.h"

struct Unk0200d794Z;

s32 IC_InvalidateRange(s32 a0, s32 a1);
s32 OS_GetDTCMAddress(void);
s32 OS_IrqHandler(s32 a0);
void DC_StoreRange(const void *, u32);

void CARDi_ReadCard(struct Unk0200d794Z *romStat);
s32 CARDi_TryReadCardDma(struct Unk0200d794Z *romStat);
void CARDi_OnReadCard(void);
void CARDi_SetCardDma(void);
