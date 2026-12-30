#pragma once

#include "types.h"
#include "menu/step_select.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/result.h"

struct GuideWork;
struct PictureFiles;
struct Picture;

// Values of GuideWork.mState, the pieces after the first follow it in order.
#define PEEL_SHRIMP_GUIDE_BLINK 0
#define PEEL_SHRIMP_GUIDE_HIDE 1
#define PEEL_SHRIMP_GUIDE_SHOW 3
#define PEEL_SHRIMP_GUIDE_FIRST_PIECE 4
#define PEEL_SHRIMP_GUIDE_THIRD_PIECE 6

// Values of PeelShrimpWork.mState, the states between them pull one piece each.
#define PEEL_SHRIMP_STATE_WIGGLE_OFF 0
#define PEEL_SHRIMP_STATE_SLIDE_OUT 5

// Values of PeelShrimpWork.mStep.
#define PEEL_SHRIMP_STEP_IDLE 0
#define PEEL_SHRIMP_STEP_HELD 1
#define PEEL_SHRIMP_STEP_OFF 2
#define PEEL_SHRIMP_STEP_OFF_ANGLED 3

struct PeelShrimpWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPictures[7];
    /* 38 */ struct GuideWork *mGuideTask;
    /* 3c */ s32 mState;
    /* 40 */ s32 mAngleSum;
    /* 44 */ s32 mStep;
    /* 48 */ s32 mGrabX;
    /* 4c */ s32 mGrabY;
    /* 50 */ u16 mPrevAngle;
    /* 52 */ u8 pad_52[0x2];
    /* 54 */ s32 mDoneCount;
    /* 58 */ s32 mStateFrames;
    /* 5c */ s32 mRoundCount;
};

extern void (*gPeelShrimpStateFuncs[])(void);
extern struct PictureFiles gPeelShrimpFiles[3];
extern void (*gPeelShrimpNextScene)();
extern s32 gPeelShrimpVariant;

void PeelShrimpWaitEnd(void);
void AdvancePeelShrimpWiggleOff(void);
s32 PeelShrimpComputeAngle(s32 x, s32 y);
void AdvancePeelShrimpPullPiece(void);
void AdvancePeelShrimpPullRight(void);
void PeelShrimpGuideInit(void);
void AdvancePeelShrimpGuide(void);
void PeelShrimpGuideExit(struct GuideWork *work);
void AdvancePeelShrimpSlideOut(void);
void PeelShrimpPlay(void);
void AdvancePeelShrimpSlideIn(void);
void PeelShrimpWaitStart(void);
void PeelShrimpCreatePictures(void);
void PeelShrimpStart(void);
void PeelShrimpRelease(void);
void PeelShrimpLoad(void);
s32 PeelShrimpLoadScreen(void);
void PeelShrimpExit(void);
void PeelShrimpUpdate(void);
void PeelShrimpInit(void);
