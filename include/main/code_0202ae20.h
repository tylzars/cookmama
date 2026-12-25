#pragma once

#include "types.h"
#include "sprite_animation_control.h"
#include "main/code_0201a04c.h"

struct Rect;
struct ImageQuad;
struct TexImageInfo;
struct FlipFlags;
struct RendererFlipView;
struct RendererProxyView;
struct CellRenderer;
struct Picture;

struct ImageQuad {
    /* 00 */ s16 mX;
    /* 02 */ s16 mY;
    /* 04 */ s16 mWidth;
    /* 06 */ s16 mHeight;
    /* 08 */ u16 mAngle;
    /* 0a */ u8 mDepth;
    /* 0b */ u8 mAlpha;
    /* 0c */ struct TexImageInfo *mImage;
    /* 10 */ s32 mImageAddress;
    /* 14 */ s32 mPaletteAddress;
    /* 18 */ u16 mPaletteNumber;
    /* 1a */ u16 mColor;
    /* 1c */ s32 mSourceLeft;
    /* 20 */ s32 mSourceTop;
    /* 24 */ s32 mSourceRight;
    /* 28 */ s32 mSourceBottom;
    /* 2c */ s32 mFlipX;
    /* 30 */ s32 mFlipY;
    /* 34 */ u8 pad_34[0x8];
};

struct FlipFlags {
    /* 0 */ s32 mX;
    /* 4 */ s32 mY;
    /* 8 */ s32 pad_08[1];
};

struct RendererFlipView {
    /* 00 */ u8 pad_00[0x24];
    /* 24 */ s32 mFlipFlags;
};

struct RendererProxyView {
    /* 0 */ u8 pad_00[0x8];
    /* 8 */ struct ImageProxy *mImageProxy;
    /* c */ struct PaletteProxy *mPaletteProxy;
};

extern struct ImageQuad **gFreeImageQuadTop;
extern NNSG2dCellAnimation **gFreeCellAnimTop;
extern s32 gObjPictureCount;
extern void *gPicturesEnd;
extern struct Picture *gPicturesStart;
extern void *gLastPicture;
extern NNSG2dCellAnimation *gFreeCellAnims[];
extern NNSG2dCellAnimation *gFreeCellAnimsEnd[];
extern struct ImageQuad *gFreeImageQuads[];
extern struct ImageQuad *gFreeImageQuadsEnd[];
extern NNSG2dCellAnimation gCellAnimPool[];
extern struct Picture gPictures[];
extern struct ImageQuad gImageQuadPool[];
extern struct CellRenderer gRendererSub;
extern struct CellRenderer gRendererMain;
extern struct CellRenderer gRenderer3d;

void GetPictureRect(struct Picture *picture, struct Rect *rect);
void ShiftPictures(s32 mask, s32 addX, s32 addY);
struct Picture *SetPictureColor(struct Picture *picture, s32 red, s32 green, s32 blue);
void PlacePicture(struct Picture *picture, s16 x, s16 y, s16 priority);
void *CreatePicture(s32 kind, void *files, s32 cell, s32 anim, u16 flags);
void FreeAllPictures(void);
void FreePicturesOfKind(s32 kind);
struct Picture *FreePictureAndClearPointer(struct Picture **pictureSlot);
void FreePicturesWithoutFlags(s32 mask);
void FreePicturesWithFlags(s32 mask);
void InitPictures(void);
void FreeCellAnimAndClearPointer(NNSG2dCellAnimation **cellAnim);
NNSG2dCellAnimation *AllocCellAnim(void);
void InitCellAnimPool(void);
void FreeImageQuadAndClearPointer(struct ImageQuad **quad);
struct ImageQuad *AllocImageQuad(void);
void InitImageQuadPool(void);
void SetImagePictureRect(struct Picture *picture, s32 left, s32 top, s32 width, u16 height);
void InitImagePicture(struct Picture *picture);
void DrawImagePicture(struct Picture *picture);
BOOL IsPictureDrawable(struct Picture *picture);
void ApplyPictureTransform(struct Picture *picture);
void DrawPicture(s32 kind, struct CellRenderer *surface, struct Picture *picture);
void DrawImagePictures(void);
void Draw3dCellPictures(void);
void DrawSubPictures(void);
void DrawMainPictures(void);
void SetPicturesHiddenByFlags(s32 mask, s32 hidden);
void SetPictureAnimsPaused(s32 kind, s32 paused);
