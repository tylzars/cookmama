#pragma once

#include "types.h"
#include "registers.h"

extern s32 sSubOBJExtPltt;
extern s32 sSubBGExtPltt;
extern u32 gObjExtPaletteLoadBase;
extern u32 sOBJExtPltt;
extern u32 gBgExtPaletteLoadBaseOffset;
extern u32 gBgExtPaletteLoadBase;
extern u32 sBGExtPltt;

void GXS_EndLoadOBJExtPltt(void);
void GXS_LoadOBJExtPltt(const void *src, u32 offset, u32 size);
void GXS_BeginLoadOBJExtPltt(void);
void GXS_EndLoadBGExtPltt(void);
void GXS_LoadBGExtPltt(const void *src, u32 offset, u32 size);
void MIi_CpuCopy32(const void *, void *, u32);
void GXS_BeginLoadBGExtPltt(void);
void GX_EndLoadOBJExtPltt(void);
void GX_LoadOBJExtPltt(void *src, s32 offset, s32 size);
void GX_BeginLoadOBJExtPltt(void);
void GX_EndLoadBGExtPltt(void);
void GX_LoadBGExtPltt(const void *src, u32 offset, u32 size);
void GX_BeginLoadBGExtPltt(void);
void GXS_LoadOBJ(const void *src, u32 offset, u32 size);
void GX_LoadOBJ(const void *src, u32 offset, u32 size);
void GXS_LoadOAM(const void *src, u32 offset, u32 size);
void GX_LoadOAM(const void *src, u32 offset, u32 size);
void GXS_LoadOBJPltt(const void *src, u32 offset, u32 size);
void GX_LoadOBJPltt(const void *src, u32 offset, u32 size);
void GXS_LoadBGPltt(const void *src, u32 offset, u32 size);
void GX_LoadBGPltt(const void *src, u32 offset, u32 size);
