#pragma once

#include "types.h"
#include "main/code_0202dfd8.h"
#include "cell_data_unpack.h"
// Value of gAffineStartLevel when no stack level has a scale or rotation.
#define AFFINE_LEVEL_NONE 0xfffe
// Affine index of a cache entry not yet sent to the OAM manager.
#define AFFINE_INDEX_UNCACHED 0xffff
// States of a stack level: no transform, own transform not cached, inherited one not cached, cached.
#define STACK_AFFINE_NONE 0
#define STACK_AFFINE_PENDING 1
#define STACK_AFFINE_INHERITED 2
#define STACK_AFFINE_CACHED 3

struct CellRenderer;
struct RendererSurface;
struct Unk0207754c;
struct PaletteProxy;
struct ImageProxy;
struct RendererOamView;
struct RendererOam;
struct RendererFlipView;
struct RendererProxyView;
struct Unk0207bd88T;
struct Unk0207bd88X;
struct Unk0207bd88Y;
struct StackAffineState;
struct Unk02116cd4;
struct AffineEntryTable;

struct StackAffineState {
    /* 0 */ u16 mCacheIndex;
    /* 2 */ u16 mGroupId;
    /* 4 */ u16 mState;
    /* 6 */ u8 pad_06[0x2];
};

struct RendererOam {
    /* 0 */ s32 mUnk_00;
    /* 4 */ union {
        u32 w;
        u16 h;
        struct {
            u32 mUnk_00 : 10;
            u32 mUnk_0a : 2;
            u32 mUnk_0c : 4;
            u32 mUnk_10 : 16;
        } b;
    } mAttr2;
};

struct RendererOamView {
    /* 00 */ u8 pad_00[0x38];
    /* 38 */ struct RendererOam mOam;
};

struct Unk0207bd88X {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
    /* 4 */ struct Unk0207bd88Y *mUnk_04;
};

struct Unk0207bd88Y {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
};

struct AffineEntryTable {
    /* 000 */ u16 mIndex;
    /* 002 */ u8 pad_02[0x2];
    /* 004 */ struct Unk02116cd4 *mEntries[256];
    /* 404 */ s32 mEnabled;
};

extern u16 gAffineStartLevel;
extern u16 gNextAffineGroupId;
extern s32 gTranslateOnly;
extern s32 gMtxStackTop;
extern s32 gDepthStack[];
extern struct StackAffineState gStackAffineStates[];
extern struct Unk0207bd88T gMtxStack[];
extern struct Unk0207bd88T gAffineMtxStack[];
extern s32 gCellTransferHandle;
extern struct Unk0207bd88T gTranslationMtx[];
extern u16 gAffineCacheCount;
extern struct CellRenderer *gCurrentRenderer;
extern struct Unk02116cd4 gAffineCache[];
extern struct AffineEntryTable gAffineEntryTable;

void SetRendererProxiesWrapper(struct RendererProxyView *renderer, struct ImageProxy *image,
                               struct PaletteProxy *palette);
u16 *GetRendererPaletteTable(struct CellRenderer *renderer);
void SetRendererFlipWrapper(struct RendererFlipView *renderer, s32 flipH, s32 flipV);
void RotateMtxStack(s32 sin, s32 cos);
void ScaleMtxStack();
void TranslateMtxStack(s32 x, s32 y, s32 z);
void PopMtxStack();
void PushMtxStack(void);
void DrawCellAnimWithDepth(struct Unk0207754c *cellAnim);
void DrawCellWithDepth(NNSG2dCellDataWithBR *cell);
void StopRendererDraw(void);
void StartRendererDraw(struct CellRenderer *renderer);
void InitRendererSurface(struct RendererSurface *surface);
void AddRendererSurface(struct CellRenderer *renderer, struct RendererSurface *surface);
void InitRenderer(struct CellRenderer *renderer);
void DrawCellAnimFrame(struct Unk0207754c *cellAnim);
void DrawCellOnSurfaces(void *cell);
