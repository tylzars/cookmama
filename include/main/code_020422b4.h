#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct PictureFileNames;
struct Unk02042b48Z;
struct RollDoughLayout;
struct PictureFiles;
struct Picture;
struct RollDoughPictures;
#define COAT_FOODS_STATE_PICK 0
#define COAT_FOODS_STATE_SHOW_SWIPE 1
#define COAT_FOODS_STATE_SWIPE 2
#define COAT_FOODS_STATE_PICK_SWIPED 3
#define COAT_FOODS_STATE_SHOW_CIRCLE 4
#define COAT_FOODS_STATE_CIRCLE 5
#define COAT_FOODS_STATE_PICK_CIRCLED 6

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
    /* 0 */ struct Picture *mDoughPicture;
    /* 4 */ struct Picture *mPinPicture;
    /* 8 */ struct Picture *mFramePicture;
    /* c */ struct Picture *mUnk_0c;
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
