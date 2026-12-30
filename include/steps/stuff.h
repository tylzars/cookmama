#pragma once

#include "types.h"
#include "steps/saute_toss.h"
#include "menu/step_select.h"
#include "menu/result.h"
#include "cooking/recipes_and_cooking_progress.h"

#define STUFF_VARIANT_PLAIN 0
#define STUFF_VARIANT_PUSH_DOWN 1
#define STUFF_VARIANT_GARNISH 2
#define STUFF_STATE_CIRCLE 0
#define STUFF_STATE_SHOW_FILLING 1
#define STUFF_STATE_SLIDE_OUT 2
#define STUFF_STATE_PUSH_DOWN 3
#define STUFF_STATE_SHAPE_WRAP 4
#define STUFF_STATE_ADD_GARNISH 5

struct StuffWork;
struct PictureFiles;
struct Picture;

// Values of StuffWork.mStep while the garnish is added.
#define STUFF_GARNISH_STEP_WAIT_WRAP 0
#define STUFF_GARNISH_STEP_WAIT_TAP 1
#define STUFF_GARNISH_STEP_DROP 2

// mAngleSum: the turn summed round the piece, not wrapped.
struct StuffPieceWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ struct Picture *mSecondPicture;
    /* 24 */ struct StuffWork *mWork;
    /* 28 */ s32 mIndex;
    /* 2c */ s32 mAngleSum;
    /* 30 */ s32 mPrevAngle;
    /* 34 */ s32 mHasPrevAngle;
    /* 38 */ s32 mStateFrames;
};

struct StuffWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mBasePicture;
    /* 20 */ struct Picture *mWrapPicture;
    /* 24 */ struct Picture *mFillingPicture;
    /* 28 */ struct Picture *mGarnishSourcePicture;
    /* 2c */ struct Picture *mTapGuidePicture;
    /* 30 */ struct Picture *mGarnishPicture;
    /* 34 */ u16 mLastTouchX;
    /* 36 */ u16 mLastTouchY;
    /* 38 */ s32 mStep;
    /* 3c */ s32 mTrailCount;
    /* 40 */ s32 mPortionCount;
    /* 44 */ s32 mTakenCount;
    /* 48 */ s32 mState;
    /* 4c */ s32 mStuffedCount;
    /* 50 */ s32 mScore;
    /* 54 */ s32 mStateFrames;
    /* 58 */ BOOL mYajiShown;
    /* 5c */ BOOL mSoundPending;
};

extern void (*gStuffPlayFuncs[])();
extern void (*gStuffNextScene)();
extern struct PictureFiles gStuffFiles[4];
extern s32 gStuffVariant;

void AdvanceStuffPushDown(void);
void AdvanceStuffShapeWrap(void);
void AdvanceStuffAddGarnish(void);
void AdvanceStuffSlideOut(void);
void StuffCreateTrailPicture(void);
void StuffPieceInit(void);
void AdvanceStuffPieceWaitCircle(void);
void AdvanceStuffPieceWaitLift(void);
void AdvanceStuffPieceLift(void);
void NopStuffPiece(void);
void AdvanceStuffShowFilling(void);
void AdvanceStuffCircle(void);
void StuffWaitEnd(void);
void StuffPlay(void);
void StuffWaitStart(void);
void StuffCreatePictures(void);
void StuffStart(void);
void StuffRelease(void);
void StuffLoad(void);
s32 StuffLoadScreen(void);
void StuffExit(void);
void StuffUpdate(void);
void StuffInit(void);
