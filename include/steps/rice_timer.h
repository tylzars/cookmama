#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"

struct PictureFiles;
struct Picture;

struct RiceTimerWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPictures[12];
    /* 4c */ struct Picture *mConfirmPicture;
    /* 50 */ s32 mMinutes;
    /* 54 */ s32 mStateFrames;
    /* 58 */ s32 mPressedIndex;
    /* 5c */ s32 mGoalMinutes;
    /* 60 */ BOOL mIsConfirmed;
};

extern s32 gRiceTimerGoalMinutes[];
extern char gRiceTimerText[];
extern struct PictureFiles gRiceTimerFiles[2];
extern void (*gRiceTimerNextScene)();

void RiceTimerWaitEnd(void);
void RiceTimerPlay(void);
void RiceTimerWaitStart(void);
void RiceTimerCreatePictures(void);
void RiceTimerStart(void);
void RiceTimerRelease(void);
void RiceTimerLoad(void);
s32 RiceTimerLoadScreen(void);
void RiceTimerExit(void);
void RiceTimerUpdate(void);
void RiceTimerInit(void);
