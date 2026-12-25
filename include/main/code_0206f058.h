#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct CutWork;
struct PictureFiles;
struct Picture;

struct CutWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ u8 pad_04[0xc];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mFoodPicture;
    /* 20 */ struct Picture *mSecondFoodPicture;
    /* 24 */ struct Picture *mCutterPicture;
    /* 28 */ struct Picture *mCutterShadowPicture;
    /* 2c */ struct Picture *mGripPicture;
    /* 30 */ s32 mDragDistance;
    /* 34 */ s32 mDistanceLimit;
    /* 38 */ s32 mNudgeY;
    /* 3c */ s32 mGripOffsetY;
    /* 40 */ s32 mDragState;
    /* 44 */ s32 mPrevTouchY;
    /* 48 */ s32 mCutCount;
    /* 4c */ s32 mStateFrames;
    /* 50 */ s32 mCutSoundDirection;
};

extern u8 gCutBgPaletteName[];
extern struct PictureFiles gCutSp00Files;
extern struct PictureFiles gCutFontFiles[];

void CutPlay(void);
void CutWaitStart(void);
void CutCreatePictures(void);
void CutStart(void);
void CutRelease(void);
void CutLoad(void);
s32 CutLoadScreen(void);
void CutExit(void);
void CutUpdate(void);
