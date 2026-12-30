#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"

struct PictureFiles;
struct Picture;

#define COAT_FOODS_STATE_PICK 0
#define COAT_FOODS_STATE_SHOW_SWIPE 1
#define COAT_FOODS_STATE_SWIPE 2
#define COAT_FOODS_STATE_PICK_SWIPED 3
#define COAT_FOODS_STATE_SHOW_CIRCLE 4
#define COAT_FOODS_STATE_CIRCLE 5
#define COAT_FOODS_STATE_PICK_CIRCLED 6

struct CoatFoodsWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mFlags;
    /* 20 */ s32 mStateFrames;
    /* 24 */ s32 mDoneCount;
    /* 28 */ s16 mRollCount;
    /* 2a */ s16 mPieceIndex;
    /* 2c */ s16 mState;
    /* 2e */ s16 mRollDirection;
    /* 30 */ s16 mPieceDone[4];
    /* 38 */ s16 mTargetX;
    /* 3a */ s16 mTargetY;
    /* 3c */ s16 mXPerFrame;
    /* 3e */ s16 mYPerFrame;
    /* 40 */ s16 mAnglePerFrame;
    /* 42 */ s16 mPrevSector;
    /* 44 */ s16 mHalfTurnSector;
    /* 46 */ s16 mAngleIncreasing;
    /* 48 */ s16 mSpinSpeed;
    /* 4a */ u8 pad_4a[0x2];
    /* 4c */ s16 mSpinFrames;
    /* 4e */ u8 pad_4e[0x2];
    /* 50 */ s32 mWrapped;
};

struct CoatFoodsGrowWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s16 mPieceIndex;
};

extern struct PictureFiles gCoatFoodsFiles[6];
extern struct Picture *gCoatFoodsPictures[0x1c];
extern s32 gCoatFoodsVariant;

void CoatFoodsPlayCircle(void);
void CoatFoodsPlaySwipe(void);
void CoatFoodsMovePiece(void);
void CoatFoodsUpdateSpin(void);
void CoatFoodsGrowPicture(void);
void CoatFoodsWaitEnd(void);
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
