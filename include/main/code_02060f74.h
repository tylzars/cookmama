#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

#define WEIGH_MEAT_FLAG_WEIGHING 1
#define WEIGH_MEAT_FLAG_WEIGHT_HIDDEN 2
#define WEIGH_MEAT_REMOVE_NONE 0
#define WEIGH_MEAT_REMOVE_CIRCLED 1
#define WEIGH_MEAT_REMOVE_STARTED 2

struct Picture;
struct WeighMeatWork;

struct WeighMeatPieceWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ struct Picture *mShadowPicture;
    /* 24 */ struct WeighMeatWork *mWork;
    /* 28 */ s32 mPieceIndex;
    /* 2c */ s32 mAngleSum;
    /* 30 */ s32 mPrevAngle;
    /* 34 */ BOOL mHasPrevAngle;
    /* 38 */ s32 mOffsetY;
    /* 3c */ s32 mStateFrames;
};

struct WeighMeatDigitWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mDigitPictures[3];
    /* 28 */ struct WeighMeatWork *mWork;
    /* 2c */ s32 mShownWeight;
    /* 30 */ BOOL mHidden;
};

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
extern struct PictureFiles gWeighMeatFiles[4];

void AdvanceWeighMeatPieceDrop(void);
void AdvanceWeighMeatPieceBounce(void);
void AdvanceWeighMeatPieceCircle(void);
void AdvanceWeighMeatPieceSubtract(void);
void AdvanceWeighMeatPieceRemove(void);
void NopWeighMeatPiece(void);
void WeighMeatDigitInit(void);
void AdvanceWeighMeatDigits(void);
void WeighMeatAddTrailPicture(void);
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
