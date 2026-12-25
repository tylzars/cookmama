#pragma once

#include "types.h"
#include "main/code_0201a04c.h"

struct Rect;
struct Unk0202ae20;
struct ImageQuad;
struct FlipFlags;
struct Unk0207754c;
struct Unk0207b900;
struct Unk0207ba00;
struct Unk0207c53c;
struct Unk0210bc6c;

struct ImageQuad {
    /* 00 */ u16 mX;
    /* 02 */ u16 mY;
    /* 04 */ u16 mWidth;
    /* 06 */ u16 mHeight;
    /* 08 */ u16 mAngle;
    /* 0a */ u8 mDepth;
    /* 0b */ u8 mAlpha;
    /* 0c */ s32 *mImage;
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

struct Unk0207b900 {
    /* 00 */ u8 pad_00[0x24];
    /* 24 */ s32 mUnk_24;
};

struct Unk0207ba00 {
    /* 0 */ u8 pad_00[0x8];
    /* 8 */ struct Unk020781c0B *mUnk_08;
    /* c */ struct Unk020780bcB *mUnk_0c;
};

struct Unk0207c53c {
    /* 0 */ s16 mUnk_00[2];
};

extern const struct Unk0207c53c data_0207c53c[];
extern struct ImageQuad **gFreeImageQuadTop;
extern struct Unk0207754c **gFreeCellAnimTop;
extern s32 gObjPictureCount;
extern void *gPicturesEnd;
extern struct Unk0210bc6c *gPicturesStart;
extern void *gLastPicture;
extern struct Unk0207754c *gFreeCellAnims[];
extern struct Unk0207754c *gFreeCellAnimsEnd[];
extern struct ImageQuad *gFreeImageQuads[];
extern struct ImageQuad *gFreeImageQuadsEnd[];
extern struct Unk0207754c gCellAnimPool[];
extern struct Unk0210bc6c gPictures[];
extern struct ImageQuad gImageQuadPool[];
extern u8 gRendererSub[];
extern u8 gRendererMain[];
extern u8 gRenderer3d[];

void GetPictureRect(struct Unk0202ae20 *picture, struct Rect *rect);
void ShiftPictures(s32 mask, s32 addX, s32 addY);
struct Unk0210bc6c *SetPictureColor(struct Unk0210bc6c *picture, s32 red, s32 green, s32 blue);
void PlacePicture(struct Unk0210bc6c *picture, s16 x, s16 y, s16 priority);
void *CreatePicture(s32 kind, void *files, s32 cell, s32 anim, u16 flags);
void FreeAllPictures(void);
void FreePicturesOfKind(s32 kind);
struct Unk0210bc6c *FreePictureAndClearPointer(struct Unk0210bc6c **pictureSlot);
void FreePicturesWithoutFlags(s32 mask);
void FreePicturesWithFlags(s32 mask);
void InitPictures(void);
void FreeCellAnimAndClearPointer(struct Unk0207754c **cellAnim);
struct Unk0207754c *AllocCellAnim(void);
void InitCellAnimPool(void);
void FreeImageQuadAndClearPointer(struct ImageQuad **quad);
struct ImageQuad *AllocImageQuad(void);
void InitImageQuadPool(void);
void SetImagePictureRect(struct Unk0210bc6c *picture, s32 left, s32 top, s32 width, u16 height);
void InitImagePicture(struct Unk0210bc6c *picture);
void DrawImagePicture(struct Unk0210bc6c *picture);
BOOL IsPictureDrawable(struct Unk0210bc6c *picture);
void ApplyPictureTransform(struct Unk0210bc6c *picture);
void DrawPicture(s32 kind, u8 *surface, struct Unk0210bc6c *picture);
void DrawImagePictures(void);
void Draw3dCellPictures(void);
void DrawSubPictures(void);
void DrawMainPictures(void);
void SetPicturesHiddenByFlags(s32 mask, s32 hidden);
void SetPictureAnimsPaused(s32 kind, s32 paused);
