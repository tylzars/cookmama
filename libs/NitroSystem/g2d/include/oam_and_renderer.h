#pragma once

#include "types.h"
#include "cell_data_unpack.h"
#include "system/sound_renderers_memory_and_picture_loading.h"

struct CellRenderer;
struct RendererSurface;
struct RendererFlipView;
struct RendererProxyView;
struct PaletteProxy;
struct ImageProxy;
struct PackedOam;
struct AffineTransform;
struct Vec2Fx;
struct MtxFx22;
struct FlippedAffine;
struct OamAttr01Bits;
struct AffineCacheEntry;

struct FlippedAffine {
    /* 00 */ struct MtxFx22 mMtx;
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
void TransformOamByMtx(struct MtxFx22 *matrix, struct PackedOam *oam, struct Vec2Fx *origin);
