#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct Picture;
struct PictureFiles;

struct BeatEggPiece {
    /* 0 */ struct Picture *mSprite;
    /* 4 */ u16 mAngle;
    /* 6 */ s16 mRadius;
};

struct BeatEggWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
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

extern struct BeatEggPiece gBeatEggPieces[4];
extern struct Picture *gBeatEggSprites[0x2b];
extern struct PictureFiles gBeatEggFiles[4];

void BeatEggAddSplash(s32 slot);
void BeatEggWaitEnd(void);
void BeatEggPlay(void);
void BeatEggCreatePictures(void);
s32 BeatEggPrintTitle(void);
void BeatEggWaitStart(void);
void BeatEggStart(void);
void BeatEggRelease(void);
void BeatEggLoad(void);
s32 BeatEggLoadScreen(void);
void BeatEggExit(void);
void BeatEggInit(void);
