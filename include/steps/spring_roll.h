#pragma once

#include "types.h"
#include "menu/step_select.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/result.h"

struct PictureFiles;
struct Picture;

// Values of SpringRollWork.mState.
#define SPRING_ROLL_STATE_PLACE_WRAP 0
#define SPRING_ROLL_STATE_SLIDE_OUT 7

// Values of SpringRollWork.mStep while a gesture is played.
#define SPRING_ROLL_STEP_IDLE 0
#define SPRING_ROLL_STEP_HELD 1
#define SPRING_ROLL_STEP_DONE 2

struct SpringRollTrailWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mStateFrames;
    /* 28 */ u16 mX;
    /* 2a */ u16 mY;
};

struct SpringRollWrapWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ s32 mIndex;
    /* 24 */ BOOL mHideRequested;
};

struct SpringRollWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct SpringRollWrapWork *mWrapTasks[5];
    /* 30 */ struct Picture *mWrapPicture;
    /* 34 */ struct Picture *mFillingPicture;
    /* 38 */ s32 mDoneCount;
    /* 3c */ s32 mState;
    /* 40 */ u16 mStep;
    /* 42 */ u16 mPrevTouchX;
    /* 44 */ u16 mPrevTouchY;
    /* 46 */ u16 mStateFrames;
};

extern void (*gSpringRollStateFuncs[])(void);
extern void (*gSpringRollNextScene)();
extern struct PictureFiles gSpringRollFiles[3];

void AdvanceSpringRollFoldOver(void);
void AdvanceSpringRollSlideOut(void);
void NopSpringRollState(void);
void SpringRollTrailInit(void);
void AdvanceSpringRollTrail(void);
void AdvanceSpringRollDrawLine(void);
void AdvanceSpringRollFoldBottom(void);
void AdvanceSpringRollFoldTop(void);
void AdvanceSpringRollFoldRight(void);
void AdvanceSpringRollAddFilling(void);
void AdvanceSpringRollPlaceWrap(void);
void AdvanceSpringRollWrap(void);
void SpringRollWrapInit(void);
void SpringRollWaitEnd(void);
void SpringRollPlay(void);
void SpringRollWaitStart(void);
void SpringRollCreatePictures(void);
void SpringRollStart(void);
void SpringRollRelease(void);
void SpringRollLoad(void);
s32 SpringRollLoadScreen(void);
void SpringRollExit(void);
void SpringRollUpdate(void);
void SpringRollInit(void);
