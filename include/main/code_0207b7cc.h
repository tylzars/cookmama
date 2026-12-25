#pragma once

#include "types.h"
#include "cell_data_unpack.h"
#include "main/code_0202dfd8.h"

struct CellRenderer;
struct RendererSurface;
struct RendererFlipView;
struct RendererProxyView;
struct PaletteProxy;
struct ImageProxy;
struct Unk0207bd88S;
struct AffineTransform;
struct Unk0207bd88W;
struct Vec2Fx;
struct MtxFx22;
struct FlippedAffine;
struct OamAttr01Bits;
struct AffineCacheEntry;

struct Vec2Fx {
    /* 0 */ s32 mX;
    /* 4 */ s32 mY;
};

struct MtxFx22 {
    /* 0 */ s32 mXx;
    /* 4 */ s32 mXy;
    /* 8 */ s32 mYx;
    /* c */ s32 mYy;
};

struct FlippedAffine {
    /* 00 */ struct Unk0207bd88W mMtx;
    /* 10 */ s32 pad_10[1];
};

struct OamAttr01Bits {
    /* 0 */ u32 mY : 8;
    u32 mUnk_00_8 : 6;
    u32 mUnk_00_14 : 2;
    u32 mX : 9;
    u32 mUnk_00_25 : 3;
    u32 mFlipH : 1;
    u32 mFlipV : 1;
    u32 mUnk_00_30 : 2;
};

extern const struct AffineTransform gIdentityAffine;

void BeginCellRender(struct CellRenderer *renderer);
void SetRendererFlip(struct RendererFlipView *renderer, s32 flipH, s32 flipV);
BOOL IsRendererFlipV(struct CellRenderer *renderer);
BOOL IsRendererFlipH(struct CellRenderer *renderer);
void SetRendererSurface(struct CellRenderer *renderer, struct RendererSurface *surface);
void SetRendererDepth(struct CellRenderer *renderer, s32 depth);
void SetRendererAffine(struct AffineTransform *affine, struct AffineCacheEntry *cache);
void SetRendererMtx(struct AffineTransform *affine);
void SetRendererOamCallbacks(struct CellRenderer *renderer, s32 (*registerOam)(), s32 (*registerAffine)());
void SetRendererProxies(struct RendererProxyView *renderer, struct ImageProxy *image, struct PaletteProxy *pltt);
void InitCellRenderer(struct CellRenderer *renderer);
void DrawCellQuads(struct RendererSurface *surface, NNSG2dCellDataWithBR *cell);
void DrawFlippedOamQuad(s32 *oam);
void DrawCellOam(struct RendererSurface *surface, NNSG2dCellDataWithBR *cell);
void TransformOamByMtx(struct MtxFx22 *matrix, struct Unk0207bd88S *oam, struct Vec2Fx *origin);
