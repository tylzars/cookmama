#pragma once

#include "types.h"
#include "main/code_02018efc.h"

struct GuideWork;
struct Picture;
struct Task;
struct FoldDumplingTrailWork;
struct FoldDumplingWork;
struct FoldDumplingWrapWork;
struct PictureFiles;

struct FoldDumplingTrailWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ s32 pad_20[2];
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
    /* 34 */ s32 pad_34[8];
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
extern struct PictureFiles gFoldDumplingKsp01Files;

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
