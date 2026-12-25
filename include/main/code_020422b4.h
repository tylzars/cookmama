#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct PictureFileNames;
struct CoatFoodsPictures;
struct Unk020422b4Y;
struct Unk020422b4Z;
struct Unk0204270cZ;
struct Unk020429d8Y;
struct Unk02042b48Z;
struct RollDoughLayout;
struct PictureFiles;
struct Unk0210bc6c;
struct RollDoughPictures;
#define COAT_FOODS_STATE_PICK 0
#define COAT_FOODS_STATE_SHOW_SWIPE 1
#define COAT_FOODS_STATE_SWIPE 2
#define COAT_FOODS_STATE_PICK_SWIPED 3
#define COAT_FOODS_STATE_SHOW_CIRCLE 4
#define COAT_FOODS_STATE_CIRCLE 5
#define COAT_FOODS_STATE_PICK_CIRCLED 6

struct CoatFoodsPictures {
    /* 00 */ struct Unk020422b4Y *mPictures[10];
    /* 28 */ void *mCirclePicture;
    /* 2c */ s32 pad_2c[7];
    /* 48 */ struct Unk0210bc6c *mGuidePicture;
};

struct Unk020422b4Y {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ s32 pad_0c[1];
    /* 10 */ u16 mUnk_10;
};

struct Unk020422b4Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mFlags;
    /* 20 */ s32 mStateFrames;
    /* 24 */ s32 mDoneCount;
    /* 28 */ u16 mRollCount;
    /* 2a */ s16 mPieceIndex;
    /* 2c */ s16 mState;
    /* 2e */ u16 mRollDirection;
    /* 30 */ s16 mPieceDone[4];
    /* 38 */ u16 mTargetX;
    /* 3a */ u16 mTargetY;
    /* 3c */ u16 mXPerFrame;
    /* 3e */ u16 mYPerFrame;
    /* 40 */ u16 mAnglePerFrame;
};

struct Unk0204270cZ {
    /* 00 */ struct Unk0210bc6c *mPictures[1];
    /* 04 */ struct Unk0210bc6c *mUnk_04;
    /* 08 */ struct Unk0210bc6c *mUnk_08;
    /* 0c */ struct Unk0210bc6c *mUnk_0c;
    /* 10 */ struct Unk0210bc6c *mUnk_10;
    /* 14 */ struct Unk0210bc6c *mUnk_14;
    /* 18 */ s32 pad_18[4];
    /* 28 */ struct Unk0210bc6c *mCirclePicture;
    /* 2c */ s32 pad_2c[7];
    /* 48 */ struct Unk0210bc6c *mGuidePicture;
};

struct Unk020429d8Y {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mFlags;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mDoneCount;
    /* 28 */ s32 pad_28[1];
    /* 2c */ u16 mState;
    /* 2e */ u8 pad_2e[0x2];
    /* 30 */ s16 mUnk_30[4];
    /* 38 */ u8 pad_38[0x14];
    /* 4c */ u16 mSpinFrames;
};

struct Unk02042b48Z {
    /* 0 */ s32 pad_00[7];
};

struct RollDoughLayout {
    /* 00 */ s16 mHalfWidth;
    /* 02 */ s16 mHalfHeight;
    /* 04 */ s16 mStartScaleX;
    /* 06 */ s16 mStartScaleY;
    /* 08 */ s16 mWidthLevelCount;
    /* 0a */ s16 mHeightLevelCount;
    /* 0c */ s16 mFrameHalfWidth;
    /* 0e */ s16 mFrameHalfHeight;
    /* 10 */ s16 mMaxHalfWidth;
    /* 12 */ s16 mMaxHalfHeight;
};

struct RollDoughPictures {
    /* 0 */ struct Unk0210bc6c *mDoughPicture;
    /* 4 */ struct Unk0210bc6c *mPinPicture;
    /* 8 */ struct Unk0210bc6c *mFramePicture;
    /* c */ struct Unk0210bc6c *mUnk_0c;
};

extern u8 gCoatFoodsBgPaletteName[];
extern struct RollDoughLayout gRollDoughLayouts[];
extern s32 gCoatFoodsVariant;
extern struct PictureFiles gCoatFoodsAKsp01Files;
extern struct PictureFiles gCoatFoodsAKsp02Files;
extern struct PictureFiles gCoatFoodsMainFontFiles;
extern struct PictureFiles gCoatFoodsFontFiles;
extern s16 gRollDoughVariant;
extern struct RollDoughPictures gRollDoughPictures;

void CoatFoodsPlay(void);
void CoatFoodsCreatePictures(void);
s32 CoatFoodsPrintTitle(void);
void CoatFoodsWaitStart(void);
void CoatFoodsStart(void);
void CoatFoodsRelease(void);
void CoatFoodsLoad(void);
s32 CoatFoodsLoadScreen(void);
void CoatFoodsExit(void);
void CoatFoodsInit(void);
void RollDoughWaitEnd(void);
void RollDoughSetResult(void);
