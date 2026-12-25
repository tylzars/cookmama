#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_02031cc4.h"

struct CoatTurnWork;
struct Unk0203e42cU;
struct Unk0203e42cY;
struct Unk0203e42cZ;
struct CoatWork;
struct Unk02081d30B;
struct PictureFiles;
struct Unk0210bc6c;
struct CoatPictures;
struct TossPanPictures;

struct CoatTurnWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 *mDoneCountPtr;
    /* 24 */ s16 mIngredientIndex;
    /* 26 */ s16 mDoneLimit;
    /* 28 */ s32 mDoneCount;
    /* 2c */ s16 *mTurningCountPtr;
};

struct Unk0203e42cU {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 *mDoneCountPtr;
    /* 24 */ u16 mIngredientIndex;
    /* 26 */ u16 mDoneLimit;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s16 *mTurningCountPtr;
};

struct Unk0203e42cY {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mFlags;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mDoneCount;
    /* 28 */ s16 mHeldIndex;
    /* 2a */ s16 mDragStartX;
    /* 2c */ s16 mDoneLimit;
    /* 2e */ s16 mTurningCount;
};

struct Unk0203e42cZ {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
};

struct CoatWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mFlags;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mDoneCount;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s16 mDoneLimit;
    /* 2e */ u16 mTurningCount;
};

struct CoatPictures {
    /* 00 */ struct Unk0210bc6c *mPictures[14];
    /* 38 */ struct Unk0210bc6c *mUnk_38;
};

struct TossPanPictures {
    /* 00 */ struct Unk0210bc6c *mPictures[10];
    /* 28 */ struct Unk0210bc6c *mPanPicture;
    /* 2c */ u8 pad_2c[0x28];
    /* 54 */ struct Unk0210bc6c *mSwitchPicture;
    /* 58 */ struct Unk0210bc6c *mUnk_58;
    /* 5c */ struct Unk0210bc6c *mUnk_5c;
    /* 60 */ struct Unk0210bc6c *mFoodPicture;
    /* 64 */ struct Unk0210bc6c *mUnk_64;
    /* 68 */ struct Unk0210bc6c *mUnk_68;
    /* 6c */ struct Unk0210bc6c *mUnk_6c;
    /* 70 */ struct Unk0210bc6c *mUnk_70;
    /* 74 */ struct Unk0210bc6c *mUnk_74;
    /* 78 */ struct Unk0210bc6c *mUnk_78;
    /* 7c */ struct Unk0210bc6c *mUnk_7c;
    /* 80 */ struct Unk0210bc6c *mUnk_80;
    /* 84 */ struct Unk0210bc6c *mUnk_84;
    /* 88 */ struct Unk0210bc6c *mUnk_88;
};

extern struct CoatPictures gCoatPictures;
extern struct TossPanPictures gTossPanPictures;

void CoatTurnIngredient(void);
void CoatPlay(void);
void CoatCreatePictures(void);
void CoatPrintTitleAndPictures(void);
void CoatWaitStart(void);
void CoatStart(void);
void CoatRelease(void);
void CoatLoad(void);
s32 CoatLoadScreen(void);
void CoatExit(void);
void CoatInit(void);
BOOL TossPanIsInPan(s32 xPos, s32 yPos);
void TossPanUpdateEffects(void);
