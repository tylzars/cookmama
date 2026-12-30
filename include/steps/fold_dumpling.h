#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"

struct GuideWork;
struct Picture;
struct FoldDumplingWrapWork;
struct PictureFiles;

// Values of GuideWork.mState.
#define FOLD_DUMPLING_GUIDE_BLINK 0
#define FOLD_DUMPLING_GUIDE_HIDE 1
#define FOLD_DUMPLING_GUIDE_SHOW 3
#define FOLD_DUMPLING_GUIDE_DRAG_UP 4

// Values of FoldDumplingWork.mState.
#define FOLD_DUMPLING_STATE_PLACE_WRAP 0
#define FOLD_DUMPLING_STATE_ADD_FILLING 1
#define FOLD_DUMPLING_STATE_FOLD_ROUND 2
#define FOLD_DUMPLING_STATE_FOLD_TRIANGLE 3
#define FOLD_DUMPLING_STATE_DRAG_UP 4
#define FOLD_DUMPLING_STATE_PRESS_ARC 5
#define FOLD_DUMPLING_STATE_SLIDE_OUT 6
#define FOLD_DUMPLING_STATE_DONE 7

// Values of FoldDumplingWork.mStep while a gesture is played.
#define FOLD_DUMPLING_STEP_IDLE 0
#define FOLD_DUMPLING_STEP_HELD 1
#define FOLD_DUMPLING_STEP_DONE 2

struct FoldDumplingArcWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ void (*mExitCallback)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ s32 mIndex;
};

struct FoldDumplingTrailWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mStateFrames;
    /* 28 */ s32 mX;
    /* 2c */ s32 mY;
};

struct FoldDumplingWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct FoldDumplingWrapWork *mWrapTasks[5];
    /* 30 */ struct GuideWork *mGuideTask;
    /* 34 */ struct FoldDumplingArcWork *mArcTasks[8];
    /* 54 */ struct Picture *mWrapPicture;
    /* 58 */ struct Picture *mFillingPicture;
    /* 5c */ struct Picture *mMeatPicture;
    /* 60 */ s32 mDoneCount;
    /* 64 */ s32 mState;
    /* 68 */ u16 mStep;
    /* 6a */ u16 mPrevStrokeAngle;
    /* 6c */ u16 mPrevTouchX;
    /* 6e */ u16 mPrevTouchY;
    /* 70 */ u16 mStateFrames;
};

struct FoldDumplingWrapWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[4];
    /* 14 */ void (*mExitCallback)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ s32 mIndex;
    /* 24 */ s32 mHideRequested;
};

extern void (*gFoldDumplingStateFuncs[])();
extern void (*gFoldDumplingNextScene)();
extern struct PictureFiles gFoldDumplingFiles[3];
extern s32 gFoldDumplingVariant;

void AdvanceFoldDumplingTrail(void);
void AdvanceFoldDumplingDragUp(void);
void FoldDumplingArcInit(void);
void NopFoldDumplingArc(void);
void FoldDumplingArcExit(struct FoldDumplingArcWork *work);
void AdvanceFoldDumplingPressArc(void);
void AdvanceFoldDumplingSlideOut(void);
void NopFoldDumplingState(void);
void FoldDumplingTrailInit(void);
void AdvanceFoldDumplingFoldTriangle(void);
void AdvanceFoldDumplingFoldRound(void);
void FoldDumplingGuideExit(struct GuideWork *work);
void AdvanceFoldDumplingGuide(void);
void FoldDumplingGuideInit(void);
void AdvanceFoldDumplingAddFilling(void);
void AdvanceFoldDumplingPlaceWrap(void);
void FoldDumplingWaitEnd(void);
void FoldDumplingPlay(void);
void FoldDumplingWaitStart(void);
void FoldDumplingWrapExit(struct FoldDumplingWrapWork *work);
void AdvanceFoldDumplingWrap(void);
void FoldDumplingWrapInit(void);
void FoldDumplingCreatePictures(void);
void FoldDumplingStart(void);
void FoldDumplingRelease(void);
void FoldDumplingLoad(void);
s32 FoldDumplingLoadScreen(void);
void FoldDumplingExit(void);
void FoldDumplingUpdate(void);
void FoldDumplingInit(void);
