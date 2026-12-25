#pragma once

#include "types.h"

extern s32 gObjExtPaletteLoadBase;
extern s32 sOBJExtPltt;
void MIi_CpuCopy32(const void *, void *, u32);

void GXS_BeginLoadBGExtPltt(void);
void GX_EndLoadOBJExtPltt(void);
void GX_LoadOBJExtPltt(void *src, s32 offset, s32 size);
