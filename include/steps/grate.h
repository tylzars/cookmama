#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"

struct GrateWork;
struct Picture;
struct GratePileWork;
struct GrateShavingWork;
struct PictureFiles;

// Values of GrateWork.mSoundDirection, the way the food last moved.
#define GRATE_SOUND_NONE 0
#define GRATE_SOUND_RIGHT 1
#define GRATE_SOUND_LEFT 2

struct GratePileWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ struct GrateWork *mGrate;
    /* 24 */ s32 mDropFrames;
};

struct GrateShavingWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ s16 mX;
    /* 22 */ s16 mY;
};

struct GrateWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mFoodPicture;
    /* 20 */ struct Picture *mBoxPicture;
    /* 24 */ struct Picture *mGraterPicture;
    /* 28 */ struct Picture *mGratedAmountPicture;
    /* 2c */ s32 mGratedAmount;
    /* 30 */ s32 mGrabOffsetX;
    /* 34 */ s32 mEndFrames;
    /* 38 */ s32 mPileAmount;
    /* 3c */ s32 mSoundDirection;
    /* 40 */ s32 mGoalAmount;
};

extern s32 gGrateVariant;
extern void (*gGrateNextScene)();
extern struct PictureFiles gGrateFiles[2];

void GrateWaitStart(void);
void GratePlay(void);
void GrateDragFood(void);
void GrateWaitEnd(void);
void GrateShavingInit(void);
void AdvanceGrateShaving(void);
void GratePileInit(void);
void AdvanceGratePile(void);
void AdvanceGratePileDrop(void);
void GrateCreatePictures(void);
void GrateStart(void);
void GrateRelease(void);
void GrateLoad(void);
s32 GrateLoadScreen(void);
void GrateExit(void);
void GrateUpdate(void);
void GrateInit(void);
