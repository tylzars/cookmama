#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk02070850Y;
struct Unk02070850Z;
struct Unk02070b6cY;
struct Unk02070c50Z;
struct Unk02070d0cS;
struct Unk02070d0cX;
struct Unk02070d0cY;
struct Unk020713c0Y;
struct PictureFiles;
struct Unk0210bc6c;

struct Unk02070850Y {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk02070850Z *mUnk_1c;
    /* 20 */ struct Unk02070850Z *mUnk_20;
    /* 24 */ s32 pad_24[2];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 pad_34[1];
    /* 38 */ s32 mUnk_38;
};

struct Unk02070850Z {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ s32 pad_0c[1];
    /* 10 */ u16 mUnk_10;
    /* 12 */ u8 pad_12[0x8];
    /* 1a */ u16 mUnk_1a;
};

struct Unk02070b6cY {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210bc6c *mPictures[1];
};

struct Unk02070c50Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[10];
    /* 3c */ s32 mStateFrames;
    /* 40 */ s16 mUnk_40;
    /* 42 */ s16 mUnk_42;
    /* 44 */ u8 pad_44[0x16];
    /* 5a */ s16 mUnk_5a;
};

struct Unk02070d0cS {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk02070d0cX {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk02070d0cY *mPanPicture;
    /* 20 */ struct Unk0210bc6c *mFinishPicture;
    /* 24 */ s32 pad_24[8];
    /* 44 */ s32 mUnk_44[4];
    /* 54 */ s8 mUnk_54[4];
    /* 58 */ u16 mUnk_58;
    /* 5a */ s16 mUnk_5a;
    /* 5c */ s16 mUnk_5c;
    /* 5e */ u16 mUnk_5e;
    /* 60 */ u16 mTouching;
    /* 62 */ u16 mPrevTouchX;
    /* 64 */ u16 mPrevTouchY;
    /* 66 */ u16 mBobAngle;
    /* 68 */ u16 mBobAnglePerFrame;
    /* 6a */ u8 pad_6a[0x2];
    /* 6c */ s32 mUnk_6c;
};

struct Unk02070d0cY {
    /* 0 */ s32 pad_00[2];
    /* 8 */ s16 mY;
};

struct Unk020713c0Y {
    /* 00 */ s32 pad_00[9];
    /* 24 */ void (**mSauteWork)();
    /* 28 */ s32 mPieceIndex;
    /* 2c */ s32 mIngredientIndex;
};

extern s32 gSauteRecipeIndex;
extern char *gSauteSeasoningNames[][24][4];
extern void (*gSauteNextScene)();
extern s32 gSauteSeasoningCount;
extern s32 gSauteIngredientCount;
extern struct PictureFiles gSauteSp10Files;
extern struct PictureFiles gSauteUp10Files;
extern struct PictureFiles gSauteFontFiles;
extern struct PictureFiles gSauteBKsp00Files;
extern struct PictureFiles gSauteMainFontFiles;

void SautePieceInit(void);
void SauteShowCookMark(s32 index, s32 cookLevel);
void SauteWaitEnd(void);
void SautePlay(void);
void SauteWaitStart(void);
void SauteCreatePictures(void);
void SauteStart(void);
void SauteRelease(void);
