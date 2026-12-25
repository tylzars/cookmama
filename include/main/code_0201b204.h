#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk02008cf8B;
struct StepCardWork;
struct StepArrowWork;
struct CookingState;
struct Picture;

struct StepCardWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mWaitFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mStepIndex;
    /* 28 */ s32 mShrinking;
    /* 2c */ s32 mStretchAxis;
    /* 30 */ s32 mStretchTurnCount;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mMoveBack;
    /* 3c */ s32 mMoveAxis;
    /* 40 */ s32 mMoveTurnCount;
    /* 44 */ s32 mMoveFrames;
    /* 48 */ s32 mBaseX;
    /* 4c */ s32 mBaseY;
    /* 50 */ void (*mNextSceneFunc)();
    /* 54 */ struct Picture *mPicture;
};

struct StepArrowWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mArrowIndex;
    /* 28 */ s32 pad_28[1];
    /* 2c */ struct Picture *mPicture;
};

extern s32 gStepArrowBusy;
extern s32 gRebuildStepCards;
extern s32 gStepArrowMovedBits;
extern struct PictureFiles gStepCardFiles;

void PlaceStepCard(struct StepCardWork *work);
void AdvanceStepCard(void);
void CreateStepCards(s32 first);
BOOL CanStepArrowMove(struct StepArrowWork *work, struct CookingState *cooking);
void AdvanceStepArrow(void);
void CreateStepArrows(void);
