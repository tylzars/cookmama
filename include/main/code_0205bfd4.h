#pragma once

#include "types.h"
#include "main/code_020194b8.h"

#define CUT_SQUID_DRAG_IDLE 0
#define CUT_SQUID_DRAG_ACTIVE 1
#define CUT_SQUID_DRAG_DONE 2
#define CUT_SQUID_DRAG_REVERSE 3

struct GuideWork;
struct CutSquidWork;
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
extern struct PictureFiles gCutSquidSp10Files;

void AdvanceCutSquidStrokeAcross(void);
void AdvanceCutSquidStrokeFalling(void);
void AdvanceCutSquidStrokeRising(void);
void AdvanceCutSquidPullRight(void);
void CutSquidWaitEnd(void);
void CutSquidPlay(void);
void CutSquidWaitStart(void);
void CutSquidCreatePictures(void);
