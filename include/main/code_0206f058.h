#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct CutWork;
struct PictureFiles;
struct Unk0210bc6c;

struct CutWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0210bc6c *mFoodPicture;
    /* 20 */ struct Unk0210bc6c *mSecondFoodPicture;
    /* 24 */ struct Unk0210bc6c *mCutterPicture;
    /* 28 */ struct Unk0210bc6c *mCutterShadowPicture;
    /* 2c */ struct Unk0210bc6c *mGripPicture;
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
