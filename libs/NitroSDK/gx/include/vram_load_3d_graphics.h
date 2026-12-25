#pragma once

#include "types.h"

typedef struct TextureBlockRow {
    /* 00 */ u16 mFirstBase;
    /* 02 */ u16 mSecondBase;
    /* 04 */ u16 mFirstSize;
} TextureBlockRow;

extern u32 gTexturePaletteLoadBankMask;
extern u32 sTexPltt;
extern u32 sTexLCDCBlk1;
extern u32 gTextureLoadBankMask;
extern u32 sTex;
extern u32 sTexLCDCBlk2;
extern const TextureBlockRow gTextureBlockTable[16];
extern const u16 gTexturePaletteBaseTable[8];

void GX_EndLoadTexPltt(void);
void GX_LoadTexPltt(void *src, s32 offset, s32 size);
void GX_BeginLoadTexPltt(void);
void GX_EndLoadTex(void);
void GX_LoadTex(const void *src, u32 offset, u32 size);
void GX_BeginLoadTex(void);
