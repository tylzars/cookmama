#pragma once

#include "types.h"
#include "main/code_0202dfd8.h"

struct Unk0202e848;
struct Unk0202e848B;
struct Unk0207b900;
struct Unk0207ba00;
struct Unk020780bcB;
struct Unk020781c0B;
struct Unk0207bd88S;
struct Unk0207bd88T;
struct Unk0207bd88W;
struct Unk0207bd88X;
struct Vec2Fx;
struct MtxFx22;
struct Unk0207bd88_111;
struct OamAttr01Bits;
struct Unk02116cd4;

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

struct Unk0207bd88_111 {
    /* 00 */ struct Unk0207bd88W mUnk_00;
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

extern const struct Unk0207bd88T gIdentityAffine;

void BeginCellRender(struct Unk0202e848 *renderer);
void SetRendererFlip(struct Unk0207b900 *renderer, s32 flipH, s32 flipV);
BOOL IsRendererFlipV(struct Unk0202e848 *renderer);
BOOL IsRendererFlipH(struct Unk0202e848 *renderer);
void SetRendererSurface(struct Unk0202e848 *renderer, struct Unk0202e848B *surface);
void SetRendererDepth(struct Unk0202e848 *renderer, s32 depth);
void SetRendererAffine(struct Unk0207bd88T *affine, struct Unk02116cd4 *cache);
void SetRendererMtx(struct Unk0207bd88T *affine);
void SetRendererOamCallbacks(struct Unk0202e848 *renderer, s32 (*registerOam)(), s32 (*registerAffine)());
void SetRendererProxies(struct Unk0207ba00 *renderer, struct Unk020781c0B *image, struct Unk020780bcB *pltt);
void InitCellRenderer(struct Unk0202e848 *renderer);
void DrawCellQuads(struct Unk0202e848B *surface, struct Unk0207bd88X *cell);
void DrawFlippedOamQuad(s32 *oam);
void DrawCellOam(struct Unk0202e848B *surface, struct Unk0207bd88X *cell);
void TransformOamByMtx(struct MtxFx22 *matrix, struct Unk0207bd88S *oam, struct Vec2Fx *origin);
