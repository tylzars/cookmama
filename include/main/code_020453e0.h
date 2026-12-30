#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_02031a8c.h"

struct ArrangePlateWork;
struct Picture;
struct ArrangePlatePictures;
struct PictureFiles;

#define ARRANGE_PLATE_FLAG_SINGLE_PLACED 1
#define ARRANGE_PLATE_FLAG_FOOD_FULL 2
#define ARRANGE_PLATE_FLAG_DRAG_SINGLE 4
#define ARRANGE_PLATE_FLAG_DRAG_FOOD 8
#define ARRANGE_PLATE_FLAG_DRAG_STANDING 0x10
#define ARRANGE_PLATE_FLAG_REMOVE_MODE 0x20

struct ArrangePlateWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mToggleTimer;
    /* 2c */ s32 mButtonTimer;
    /* 30 */ s16 mFoodCount;
    /* 32 */ s16 mStandingCount;
    /* 34 */ s16 mPickedFood;
    /* 36 */ s16 mDragIndex;
    /* 38 */ s16 mFoodUsed[0x14];
};

struct ArrangePlatePictures {
    /* 00 */ struct Picture *mFoodPictures[20];
    /* 50 */ struct Picture *mSinglePiecePicture;
    /* 54 */ u8 pad_54[0x14];
    /* 68 */ struct Picture *mUnk_68;
    /* 6c */ struct Picture *mFinishPicture;
    /* 70 */ struct Picture *mRemoveModePicture;
};

extern struct PictureFiles gArrangePlateFiles[4];
extern s32 gArrangePlateHasStandingFood[];
extern s32 gArrangePlateVariant;
extern s16 gArrangePlateStandingOrder[6];
extern s16 gArrangePlateFoodOrder[0x14];
extern struct ArrangePlatePictures gArrangePlatePictures;

void ArrangePlateReleaseFood(void);
BOOL ArrangePlateIsOnPlate(s32 pointX, s32 pointY);
void ArrangePlateSortStandingFood(void);
s32 ArrangePlatePickFood(void);
void ArrangePlateWaitEnd(void);
void ArrangePlateDrag(void);
void ArrangePlatePlayRemove(void);
void ArrangePlatePlayAdd(s32 button);
void ArrangePlatePlay(void);
void ArrangePlateCreatePictures(void);
s32 ArrangePlatePrintTitle(void);
void ArrangePlateWaitStart(void);
void ArrangePlateStart(void);
void ArrangePlateLoad(void);
s32 ArrangePlateLoadScreen(void);
void ArrangePlateExit(void);
void ArrangePlateInit(void);
