#pragma once

#include "types.h"
#include "main/code_020194b8.h"

#define WASH_RICE_TOUCH_SHOWN 4
#define WASH_RICE_TURNED 8
#define WASH_RICE_STIR_NONE -1
#define WASH_RICE_STIR_RISING 0
#define WASH_RICE_STIR_FALLING 1
#define WASH_RICE_INDICATOR_MAX 0xf0
struct WashRicePlayWork;
struct PictureFiles;

struct WashRicePlayWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s16 mPrevSector;
    /* 26 */ s16 mTurnSector;
    /* 28 */ s16 mStirDirection;
    /* 2a */ s16 mAngleRises;
    /* 2c */ s16 mPlayFrames;
    /* 2e */ s16 mFadedLayerCount;
    /* 30 */ s16 mMode;
    /* 32 */ s16 mSpotCount;
    /* 34 */ s16 mClockFrameCount;
    /* 36 */ s16 mFlags;
    /* 38 */ s16 mPrevTouchX;
    /* 3a */ s16 mPrevTouchY;
    /* 3c */ s16 mStirSpeed;
    /* 3e */ s16 mPrevStirSpeed;
    /* 40 */ u8 pad_40[0x2];
    /* 42 */ s16 mRadiusMax;
    /* 44 */ BOOL mIsStirring;
    /* 48 */ BOOL mCrossedZero;
};

extern struct PictureFiles gWashRiceSp11Files;

void WashRicePlay(void);
