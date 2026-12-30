#pragma once

#include "types.h"
#include "screen_and_palette_unpack.h"
// Owner id of a free OAM or affine slot.
#define OAM_OWNER_FREE 0xffff
// Fill value of a cleared OAM entry.
#define OAM_CLEARED_FILL 0xc0

struct OamEntry;
struct OamAffineView;
struct OamAffineSlot;
struct MtxFx22;
struct OamAffineBits;
struct OamManager;
struct PaletteProxy;
struct OamBuffers;

struct OamEntry {
    /* 0 */ u16 mAttr0;
    /* 2 */ u16 mAttr1;
    /* 4 */ u16 mAttr2;
    /* 6 */ u8 pad_06[0x2];
};

struct OamAffineBits {
    /* 0 */ u32 mY : 8;
    /* 1 */ u32 mAffineMode : 2;
    /* 1 */ u32 mUnk_00_10 : 15;
    /* 3 */ u32 mAffineIndex : 5;
    /* 3 */ u32 mUnk_00_30 : 2;
};

struct OamAffineSlot {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ u16 mPA;
    /* 08 */ u8 pad_08[0x6];
    /* 0e */ u16 mPB;
    /* 10 */ u8 pad_10[0x6];
    /* 16 */ u16 mPC;
    /* 18 */ u8 pad_18[0x6];
    /* 1e */ u16 mPD;
};

struct OamAffineView {
    /* 000 */ s32 pad_00[64];
    /* 100 */ struct OamAffineSlot mAffines[34];
};

struct OamBuffers {
    /* 000 */ u16 mOamOwnerIds[128];
    /* 100 */ struct OamEntry mOam[128];
    /* 500 */ u16 mAffineOwnerIds[32];
};

extern void (*gOamCopyFuncs[5])(void *, s32, s32);
extern u16 gNextOamOwnerId;
extern struct OamBuffers gOamBuffers[3];

void UploadAndResetOamManager(struct OamManager *manager);
void ResetOamManager(struct OamManager *manager);
void UploadOamManager(struct OamManager *manager);
s32 AddOamAffine(struct OamManager *manager, struct MtxFx22 *mtx);
BOOL AddOamEntry(struct OamManager *manager, struct OamEntry *source, s32 affineIndex);
BOOL ReserveOamRange(struct OamManager *manager, u16 first, u16 count, s32 screen);
void InitOamBuffers(void);
void CopyToMainOam(void *source, s32 offset, s32 size);
void CopyToSubOam(void *source, s32 offset, s32 size);
s32 LookupPaletteNumber(u16 *table, s32 index);
void UploadPaletteProxy(NNSG2dPaletteData *palette, s32 address, s32 target, struct PaletteProxy *proxy);
