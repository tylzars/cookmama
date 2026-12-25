#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct Picture;
struct WeighMeatWork;
#define WEIGH_MEAT_FLAG_WEIGHING 1
#define WEIGH_MEAT_FLAG_WEIGHT_HIDDEN 2
#define WEIGH_MEAT_REMOVE_NONE 0
#define WEIGH_MEAT_REMOVE_CIRCLED 1
#define WEIGH_MEAT_REMOVE_STARTED 2

struct WeighMeatWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mScalePicture;
    /* 20 */ struct Picture *mButtonPicture;
    /* 24 */ s32 mFlags;
    /* 28 */ u16 mTrailX;
    /* 2a */ u16 mTrailY;
    /* 2c */ BOOL mStroking;
    /* 30 */ s32 mPictureCount;
    /* 34 */ s32 mStateFrames;
    /* 38 */ s32 mTargetWeight;
    /* 3c */ s32 mWeight;
    /* 40 */ s32 mTriesRemaining;
    /* 44 */ s32 mYajiFrames;
    /* 48 */ s32 mRemoveState;
};

extern void (*gWeighMeatNextScene)();
extern char gWeighMeatText[];
extern struct PictureFiles gWeighMeatSp10Files[];
extern struct PictureFiles gWeighMeatKsp02Files[];
extern struct PictureFiles gWeighMeatFontFiles[];

void WeighMeatPieceInit(void);
void WeighMeatWaitEnd(void);
void WeighMeatPlay(void);
void AdvanceWeighMeatShowTarget(void);
void WeighMeatWaitStart(void);
void WeighMeatCreatePictures(void);
void WeighMeatStart(void);
void WeighMeatRelease(void);
void WeighMeatLoad(void);
s32 WeighMeatLoadScreen(void);
void WeighMeatExit(void);
void WeighMeatUpdate(void);
void WeighMeatInit(void);
