#pragma once

#include "registers.h"

#define GX_DISPCNT_KEEP_MASK 0xfff0fff0

void GXx_SetMasterBrightness_(vu16 *reg, s32 brightness);
void GXS_SetGraphicsMode(u32 bgMode);
void GX_SetGraphicsMode(u32 dispMode, u32 bgMode, u32 bg0As);
void GX_DispOn(void);
void GX_DispOff(void);
u32 GX_VBlankIntr(BOOL enable);
