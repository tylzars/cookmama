#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct FryDumplingWork;
struct PictureFiles;
struct Picture;

#define FRY_DUMPLING_FLAG_HELD 1
#define FRY_DUMPLING_FLAG_RAISED 2
#define FRY_DUMPLING_SPOILED 0
#define FRY_DUMPLING_POURED 1
#define FRY_DUMPLING_READY 2
#define FRY_DUMPLING_TURNED 4

struct FryDumplingWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mStateFrames;
    /* 2c */ s32 mSoundTimer;
    /* 30 */ s16 mPourIndex;
    /* 32 */ s16 mTakenCount;
    /* 34 */ s16 mDumplingStates[14];
    /* 50 */ s16 mHeldIndex;
    /* 52 */ s16 mTurnedCount;
    /* 54 */ s16 mReadyFrames[14];
    /* 70 */ s16 mTurnY;
};

extern struct Picture *gFryDumplingPictures[0x40];
extern struct PictureFiles gFryDumplingFiles[4];

void FryDumplingCheckTurn(void);
void FryDumplingSetResult(void);
void FryDumplingWaitEnd(void);
void AdvanceFryDumplingEffects(void);
void FryDumplingPlayCook(void);
void FryDumplingPlayDropPieces(void);
void FryDumplingPourNext(void);
void FryDumplingPlayPour(void);
void FryDumplingPlayStartPour(void);
void FryDumplingCreatePictures(void);
s32 FryDumplingPrintTitle(void);
void FryDumplingWaitStart(void);
void FryDumplingStart(void);
void FryDumplingRelease(void);
void FryDumplingLoad(void);
s32 FryDumplingLoadScreen(void);
void FryDumplingExit(void);
void FryDumplingInit(void);
