#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"

struct PictureFiles;
struct Picture;
struct PourHotWaterPictures;
struct PourHotWaterWork;

#define POUR_HOT_WATER_FLAG_POURING 1

struct PourHotWaterPictures {
    /* 00 */ struct Picture *mPictures[10];
    /* 28 */ struct Picture *mStreamPicture;
    /* 2c */ struct Picture *mSurfacePicture;
    /* 30 */ struct Picture *mOverflowPicture;
    /* 34 */ struct Picture *mPotBodyPicture;
    /* 38 */ struct Picture *mHintPicture;
    /* 3c */ struct Picture *mButtonPicture;
};

struct PourHotWaterWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mPourFrames;
    /* 20 */ s32 mFlags;
    /* 24 */ s16 mGoalLevel;
    /* 26 */ s16 mLevel;
};

extern s16 gPourHotWaterHeights[];
extern struct PourHotWaterPictures gPourHotWaterPictures;
extern struct PictureFiles gPourHotWaterFiles[4];

void PourHotWaterPlay(void);
void PourHotWaterSetResult(void);
void PourHotWaterWaitEnd(void);
void PourHotWaterCreatePictures(void);
s32 PourHotWaterPrintTitle(void);
void PourHotWaterWaitStart(void);
void PourHotWaterStart(void);
void PourHotWaterRelease(void);
void PourHotWaterLoad(void);
s32 PourHotWaterLoadScreen(void);
void PourHotWaterExit(void);
void PourHotWaterInit(void);
