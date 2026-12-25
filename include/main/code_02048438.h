#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct FryDumplingWork;
struct PictureFiles;
struct Unk0210bc6c;

struct FryDumplingWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mStateFrames;
    /* 2c */ s32 mSoundTimer;
    /* 30 */ s16 mPourIndex;
    /* 32 */ s16 mTakenCount;
    /* 34 */ s16 mDumplingStates[14];
    /* 50 */ u8 pad_50[0x4];
    /* 54 */ s16 mReadyFrames[14];
};

extern struct PictureFiles gFryDumplingSp00Files;
extern struct PictureFiles gFryDumplingSp10Files;

void FryDumplingPlayCook(void);
void FryDumplingPlayDropPieces(void);
void FryDumplingPourNext(void);
void FryDumplingPlayPour(void);
void FryDumplingPlayStartPour(void);
