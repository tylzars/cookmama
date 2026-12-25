#pragma once

#include "types.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_02018efc.h"

struct RollMeatballPieceWork;
struct RollMeatballWork;
struct PictureFiles;
struct Picture;

struct RollMeatballPieceWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ struct Picture *mSecondPicture;
    /* 24 */ struct RollMeatballWork *mWork;
    /* 28 */ s32 mIndex;
};

// mAngleSum: the turn summed while circling, not wrapped; a release keeps it.
struct RollMeatballWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mHandPicture;
    /* 20 */ struct Picture *mBallPicture;
    /* 24 */ s32 mState;
// mPieceHandle: index + 1 of the piece taken from the bowl, 0 = none.
    /* 28 */ s32 mPieceHandle;
    /* 2c */ s32 mAngleSum;
    /* 30 */ s32 mPrevAngle;
    /* 34 */ s32 mTurnCount;
    /* 38 */ s32 mDoneCount;
    /* 3c */ s32 mStateFrames;
};

extern void (*gRollMeatballStateFuncs[])();
extern void (*gRollMeatballNextScene)();
extern struct PictureFiles gRollMeatballSp00Files;
extern struct PictureFiles gRollMeatballSp10Files[];
extern struct PictureFiles gRollMeatballKsp01Files[];
extern struct PictureFiles gRollMeatballFontFiles[];
extern struct PictureFiles gSauteTossSp00Files[];

void SpringRollExit(void);
void SpringRollUpdate(void);
void SpringRollInit(void);
void NopRollMeatballPiece(void);
void AdvanceRollMeatballPiece(void);
void RollMeatballPieceInit(void);
void AdvanceRollMeatballSlideOut(void);
void AdvanceRollMeatballRoll(void);
void RollMeatballWaitEnd(void);
void RollMeatballPlay(void);
void RollMeatballWaitStart(void);
void RollMeatballCreatePictures(void);
void RollMeatballStart(void);
void RollMeatballRelease(void);
void RollMeatballLoad(void);
s32 RollMeatballLoadScreen(void);
void RollMeatballExit(void);
void RollMeatballUpdate(void);
void RollMeatballInit(void);
void AdvanceSauteTossFadeOut(void);
void SauteTossCreateFadePicture(void);
