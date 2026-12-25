#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct PictureFileNames;
struct BeatEggWork;
struct Unk0203bd34Z;
struct SeparateYolkWork;
struct Unk0203bf5cZ;
struct Unk0203c058Z;
struct Unk0203c10cZ;
struct PictureFiles;
struct StageProgress;
struct Picture;

struct BeatEggWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s16 mPrevSector;
    /* 26 */ s16 mHalfTurnSector;
    /* 28 */ s16 mDirection;
    /* 2a */ s16 mAngleIncreasing;
    /* 2c */ s16 mPlayFrames;
    /* 2e */ s16 mTurnCount;
    /* 30 */ s16 mSplashCount;
    /* 32 */ s16 mClockFrameCount;
    /* 34 */ s16 mFlags;
    /* 36 */ u16 mPressX;
    /* 38 */ u16 mPressY;
    /* 3a */ s16 mTurnSpeed;
    /* 3c */ s16 mSplashRadius;
    /* 3e */ u8 pad_3e[0x2];
    /* 40 */ BOOL mWrapped;
};

struct Unk0203bd34Z {
    /* 0 */ s32 pad_00[7];
};

struct SeparateYolkWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mStateFrames;
    /* 2c */ s32 mGoal;
    /* 30 */ s32 mAmount;
    /* 34 */ s16 mSide;
};

struct Unk0203bf5cZ {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[12];
    /* 34 */ s16 mSide;
};

struct Unk0203c058Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[9];
    /* 28 */ s32 mStateFrames;
    /* 2c */ s32 pad_2c[2];
    /* 34 */ s16 mSide;
};

struct Unk0203c10cZ {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mStateFrames;
};

extern u8 gBeatEggBgPaletteName[];
extern struct PictureFiles gBeatEggSp00Files;
extern struct PictureFiles gBeatEggKsp01Files;
extern struct PictureFiles gBeatEggMainFontFiles;
extern struct PictureFiles gBeatEggFontFiles;
extern struct StageProgress *gSeparateYolkStage;
extern struct Picture *gSeparateYolkSprites[4];

void BeatEggCreatePictures(void);
s32 BeatEggPrintTitle(void);
void BeatEggWaitStart(void);
void BeatEggStart(void);
void BeatEggRelease(void);
void BeatEggLoad(void);
s32 BeatEggLoadScreen(void);
void BeatEggExit(void);
void BeatEggInit(void);
void SeparateYolkSetResult(void);
void SeparateYolkWaitEnd(void);
void SeparateYolkSlideBack(void);
void SeparateYolkTiltBack(void);
void SeparateYolkWaitPour(void);
