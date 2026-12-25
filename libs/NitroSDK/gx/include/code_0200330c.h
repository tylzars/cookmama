#pragma once

#include "types.h"

extern s32 gTexturePaletteLoadBankMask;
extern s32 sTexPltt;

void GX_EndLoadTexPltt(void);
void GX_LoadTexPltt(void *src, s32 offset, s32 size);
