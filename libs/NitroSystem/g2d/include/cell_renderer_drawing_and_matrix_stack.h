#pragma once

#include "types.h"
#include "animation_controller_bind.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "cell_data_lookup.h"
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
struct PaletteProxy;
struct ImageProxy;
struct RendererOamView;
struct RendererOam;
struct RendererFlipView;
struct RendererProxyView;
struct AffineTransform;
struct StackAffineState;
struct AffineCacheEntry;
struct AffineEntryTable;

struct StackAffineState {
    /* 0 */ u16 mCacheIndex;
    /* 2 */ u16 mGroupId;
    /* 4 */ u16 mState;
    /* 6 */ u8 pad_06[0x2];
};

struct RendererOam {
    /* 0 */ s32 mAttr01;
    /* 4 */ union {
        u32 word;
        u16 half;
        struct {
            u32 mUnk_00 : 10;
            u32 mPriority : 2;
            u32 mPaletteNumber : 4;
            u32 mUnk_10 : 16;
        } b;
    } mAttr2;
};

struct RendererOamView {
    /* 00 */ u8 pad_00[0x38];
    /* 38 */ struct RendererOam mOam;
};

struct AffineEntryTable {
    /* 000 */ u16 mIndex;
    /* 002 */ u8 pad_02[0x2];
    /* 004 */ struct AffineCacheEntry *mEntries[256];
    /* 404 */ s32 mEnabled;
};

extern u16 gAffineStartLevel;
extern u16 gNextAffineGroupId;
extern s32 gTranslateOnly;
extern s32 gMtxStackTop;
extern s32 gDepthStack[];
extern struct StackAffineState gStackAffineStates[];
extern struct AffineTransform gMtxStack[];
extern struct AffineTransform gAffineMtxStack[];
extern s32 gCellTransferHandle;
extern struct AffineTransform gTranslationMtx[];
extern u16 gAffineCacheCount;
extern struct CellRenderer *gCurrentRenderer;
extern struct AffineCacheEntry gAffineCache[];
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
void DrawCellAnimWithDepth(NNSG2dCellAnimation *cellAnim);
void DrawCellWithDepth(NNSG2dCellDataWithBR *cell);
void StopRendererDraw(void);
void StartRendererDraw(struct CellRenderer *renderer);
void InitRendererSurface(struct RendererSurface *surface);
void AddRendererSurface(struct CellRenderer *renderer, struct RendererSurface *surface);
void InitRenderer(struct CellRenderer *renderer);
void DrawCellAnimFrame(NNSG2dCellAnimation *cellAnim);
void DrawCellOnSurfaces(void *cell);
