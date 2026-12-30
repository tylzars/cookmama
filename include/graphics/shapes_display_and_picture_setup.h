#pragma once

#include "types.h"
#include "animation_controller_bind.h"
#include "cell_data_lookup.h"

struct Shape;
struct Picture;

struct Shape {
    /* 00 */ s32 mKind;
    /* 04 */ u16 mFlags;
    /* 06 */ s16 mLeft;
    /* 08 */ s16 mTop;
    /* 0a */ s16 mRight;
    /* 0c */ s16 mBottom;
    /* 0e */ s16 mPolygonId;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ s32 pad_14[2];
    /* 1c */ u16 mAlpha;
    /* 1e */ u16 mTopLeftColor;
    /* 20 */ u16 mTopRightColor;
    /* 22 */ u16 mBottomRightColor;
    /* 24 */ u16 mBottomLeftColor;
    /* 26 */ u8 pad_26[0x2];
};

extern struct Shape *gShapesStart;

void SetSubPicturesHidden(s32 hidden);
void SetPictureObjMode(struct Picture *picture, s32 mode);
void ApplyPicturePriority(struct Picture *picture);
struct Picture *SetPictureFlags(struct Picture *picture, s32 flags);
void SetPictureAlpha(struct Picture *picture, s32 alpha);
void SetPictureMosaic(struct Picture *picture, s32 mosaicX, s32 mosaicY);
void SetPictureWindowMode(struct Picture *picture);
void FreePictureAnim(struct Picture *picture);
s32 GetPictureAnimFrame(struct Picture *picture);
BOOL IsPictureAnimFinished(struct Picture *picture);
void RestartPictureAnim(s32 playMode, struct Picture *picture);
void SetPictureAnimSpeed(struct Picture *picture, s32 speed);
void RandomizePictureAnimTime(struct Picture *picture);
void SetPictureAnimSequence(struct Picture *picture, s32 sequence);
void SetPictureAnim(struct Picture *picture, s32 sequence);
void SetPictureCell(struct Picture *picture, s32 cell);
void InitPicture(s32 kind, struct Picture *picture, void *files, s32 cell, s32 anim, u16 flags);
s32 InitState3d(void);
s32 SetDisplaysOn(s32 displaysOn);
void InitScreens(void);
void ResetBgRegisters(void);
void InitDisplayAndVramPools(void);
void ResetDisplayAndVramPools(void);
void ClearVram(void);
void InitGraphics(void);
void FreeAllShapes(void);
void FreeShapeAndClearPointer(struct Shape **shapeSlot);
BOOL IsShapeDrawable(struct Shape *shape);
