#pragma once

#include "types.h"
#include "main/code_02059b8c.h"
#include "main/code_0205a2c4.h"
#include "cooking/recipes_and_cooking_progress.h"

#define CUT_SQUID_DRAG_IDLE 0
#define CUT_SQUID_DRAG_ACTIVE 1
#define CUT_SQUID_DRAG_DONE 2
#define CUT_SQUID_DRAG_REVERSE 3

struct GuideWork;
struct PictureFiles;
struct Picture;

struct CutSquidWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPictures[11];
    /* 48 */ struct GuideWork *mGuideTask;
    /* 4c */ s32 mStrokeIndex;
    /* 50 */ s32 pad_50[1];
    /* 54 */ u16 mDragState;
    /* 56 */ u16 mPrevTouchX;
    /* 58 */ u16 mPrevTouchY;
    /* 5a */ u16 mStartTouchX;
    /* 5c */ u16 mStartTouchY;
    /* 5e */ u8 pad_5e[0x6];
    /* 64 */ s32 mStateFrames;
};

extern void (*gCutSquidStrokes[])();
extern void (*gCutSquidNextScene)();
extern struct PictureFiles gCutSquidFiles[3];

void AdvanceCutSquidStrokeVertical(void);
void CutSquidShowStrokeMark(s32 anim);
void CutSquidGuideInit(void);
void AdvanceCutSquidGuide(void);
void CutSquidGuideExit(struct GuideWork *guide);
void AdvanceCutSquidStrokeAcross(void);
void AdvanceCutSquidStrokeFalling(void);
void AdvanceCutSquidStrokeRising(void);
void AdvanceCutSquidPullRight(void);
void CutSquidWaitEnd(void);
void CutSquidPlay(void);
void CutSquidWaitStart(void);
void CutSquidCreatePictures(void);
void CutSquidStart(void);
void CutSquidRelease(void);
void CutSquidLoad(void);
s32 CutSquidLoadScreen(void);
void CutSquidExit(void);
void CutSquidUpdate(void);
void CutSquidInit(void);
