#pragma once

#include "cooking/cooking_state_and_save_data.h"
#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"

struct PictureFiles;
struct Picture;
struct RiceBallWork;
struct RiceBallPictures;
struct CookingState;

#define RICE_BALL_FLAG_ABOVE 2
#define RICE_BALL_FLAG_BELOW 4

struct RiceBallWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mStateFrames;
    /* 2c */ s16 mPrevTouchX;
    /* 2e */ s16 mPrevTouchY;
    /* 30 */ s16 mArrowDirection;
    /* 32 */ s16 mShapeCount;
    /* 34 */ s16 mBallCount;
};

struct RiceBallPictures {
    /* 00 */ struct Picture *mLowerHandPicture;
    /* 04 */ struct Picture *mUpperHandPicture;
    /* 08 */ struct Picture *mRicePicture;
    /* 0c */ u8 pad_0c[0x18];
    /* 24 */ struct Picture *mFillingPicture;
    /* 28 */ struct Picture *mArrowPicture;
    /* 2c */ struct Picture *mWrapPicture;
    /* 30 */ struct Picture *mBowlPicture;
    /* 34 */ u8 pad_34[0xc];
};

extern struct CookingState *gRiceBallCooking;
extern struct RiceBallPictures gRiceBallPictures;
extern struct PictureFiles gRiceBallFiles[6];

void RiceBallPlayAddFilling(void);
void RiceBallPlayShape(void);
void RiceBallPlayWaitShape(void);
void RiceBallPlayWrap(void);
void RiceBallPlayFinishBall(void);
void RiceBallSetResult(void);
void RiceBallWaitEnd(void);
void RiceBallPlayChoose(void);
void RiceBallPlayPrepare(void);
void RiceBallCreatePictures(void);
void RiceBallPrintTitleAndPictures(void);
void RiceBallWaitStart(void);
void RiceBallStart(void);
void RiceBallRelease(void);
void RiceBallLoad(void);
s32 RiceBallLoadScreen(void);
void RiceBallExit(void);
void RiceBallInit(void);
