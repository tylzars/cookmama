#pragma once

#include "types.h"

struct ArrangePlateWork;
struct Unk0210bc6c;
struct ArrangePlatePictures;
#define ARRANGE_PLATE_FLAG_SINGLE_PLACED 1
#define ARRANGE_PLATE_FLAG_FOOD_FULL 2
#define ARRANGE_PLATE_FLAG_DRAG_SINGLE 4
#define ARRANGE_PLATE_FLAG_DRAG_FOOD 8
#define ARRANGE_PLATE_FLAG_DRAG_STANDING 0x10
#define ARRANGE_PLATE_FLAG_REMOVE_MODE 0x20

struct ArrangePlateWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 pad_28[2];
    /* 30 */ s16 mFoodCount;
    /* 32 */ s16 mStandingCount;
    /* 34 */ s16 mPickedFood;
    /* 36 */ s16 mDragIndex;
    /* 38 */ s16 mFoodUsed[0x14];
};

struct ArrangePlatePictures {
    /* 00 */ struct Unk0210bc6c *mFoodPictures[20];
    /* 50 */ struct Unk0210bc6c *mSinglePiecePicture;
    /* 54 */ u8 pad_54[0x14];
    /* 68 */ struct Unk0210bc6c *mUnk_68;
    /* 6c */ struct Unk0210bc6c *mFinishPicture;
    /* 70 */ struct Unk0210bc6c *mRemoveModePicture;
};

extern s32 gArrangePlateHasStandingFood[];
extern s32 gArrangePlateVariant;
extern s16 gArrangePlateStandingOrder[6];
extern s16 gArrangePlateFoodOrder[0x14];
extern struct ArrangePlatePictures gArrangePlatePictures;

BOOL ArrangePlateIsOnPlate(s32 pointX, s32 pointY);
void ArrangePlateSortStandingFood(void);
s32 ArrangePlatePickFood(void);
void ArrangePlateWaitEnd(void);
void ArrangePlateDrag(void);
void ArrangePlatePlayRemove(void);
void ArrangePlatePlayAdd(s32 button);
