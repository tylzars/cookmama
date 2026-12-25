#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct GuideWork;
struct PeelShrimpWork;
struct PictureFiles;
struct Picture;

struct PeelShrimpWork {
    /* 00 */ s32 pad_00[4];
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

extern struct PictureFiles gFoldDumplingFontFiles[];
extern void (*gPeelShrimpNextScene)();
extern s32 gPeelShrimpVariant;
extern struct PictureFiles gPeelShrimpSp10Files;
extern struct PictureFiles gPeelShrimpSp00Files;

void FoldDumplingStart(void);
void FoldDumplingRelease(void);
void FoldDumplingLoad(void);
s32 FoldDumplingLoadScreen(void);
void FoldDumplingExit(void);
void FoldDumplingUpdate(void);
void FoldDumplingInit(void);
void PeelShrimpGuideExit(struct GuideWork *work);
void AdvancePeelShrimpGuide(void);
void PeelShrimpGuideInit(void);
void AdvancePeelShrimpPullRight(void);
void AdvancePeelShrimpPullPiece(void);
s32 PeelShrimpComputeAngle(s32 x, s32 y);
void AdvancePeelShrimpWiggleOff(void);
void PeelShrimpWaitEnd(void);
