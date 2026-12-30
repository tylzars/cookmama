#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"

// The second filling group of the items.
#define ROLL_SUSHI_KIND_SECOND_FILLING 3
#define ROLL_SUSHI_KIND_NONE 0
#define ROLL_SUSHI_KIND_SEAWEED 1
#define ROLL_SUSHI_KIND_FIRST_FILLING 2

struct GuideWork;
struct Picture;
struct PictureFiles;

// Values of GuideWork.mState.
#define ROLL_SUSHI_GUIDE_BLINK 0
#define ROLL_SUSHI_GUIDE_HIDE 1
#define ROLL_SUSHI_GUIDE_HIDDEN 2
#define ROLL_SUSHI_GUIDE_SHOW 3
#define ROLL_SUSHI_GUIDE_FOLD_LEFT 4
#define ROLL_SUSHI_GUIDE_FOLD_RIGHT 5

struct RollSushiWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct GuideWork *mGuideTask;
    /* 20 */ struct Picture *mRollPictures[8]; // 6 and 7: tap guides
    /* 40 */ s32 mRollCount;
    /* 44 */ s32 mState;
    /* 48 */ s32 mWantedKind;
    /* 4c */ s32 mPickedKind;
    /* 50 */ u16 mFoldState;
    /* 52 */ u16 mLastTouchX;
    /* 54 */ u8 pad_54[0x2];
    /* 56 */ u16 mStateFrames;
};

struct RollSushiItemWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ struct RollSushiWork *mRollWork;
    /* 24 */ s32 mIndex;
    /* 28 */ s32 mKind;
};

extern struct PictureFiles gRollSushiFiles[5];
extern void (*gRollSushiPlayFuncs[])();
extern void (*gRollSushiNextScene)();

void RollSushiWaitStart(void);
void RollSushiPlay(void);
void RollSushiWaitEnd(void);
void AdvanceRollSushiPickSeaweed(void);
void AdvanceRollSushiAddRice(void);
void AdvanceRollSushiPickFilling(void);
void AdvanceRollSushiFoldLeft(void);
void AdvanceRollSushiFoldRight(void);
void AdvanceRollSushiSlideOut(void);
void NopRollSushiDone(void);
void RollSushiGuideInit(void);
void AdvanceRollSushiGuide(void);
void RollSushiGuideExit(struct GuideWork *work);
void AdvanceRollSushiItem(void);
void RollSushiItemInit(void);
void RollSushiCreatePictures(void);
void RollSushiStart(void);
void RollSushiRelease(void);
void RollSushiLoad(void);
s32 RollSushiLoadScreen(void);
void RollSushiExit(void);
void RollSushiUpdate(void);
void RollSushiInit(void);
