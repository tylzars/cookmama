#pragma once

#include "types.h"

struct WashRiceStartWork;
struct Unk0210bc6c;

struct WashRiceStartWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[9];
    /* 28 */ s16 mStirDirection;
    /* 2a */ u8 pad_2a[0x2];
    /* 2c */ u16 mPlayFrames;
    /* 2e */ u16 mFadedLayerCount;
    /* 30 */ s16 mMode;
    /* 32 */ u16 mSpotCount;
    /* 34 */ s16 mClockFrameCount;
    /* 36 */ u16 mFlags;
    /* 38 */ s32 pad_38[1];
    /* 3c */ u16 mStirSpeed;
    /* 3e */ u16 mPrevStirSpeed;
    /* 40 */ u16 mUnk_40;
    /* 42 */ u16 mRadiusMax;
    /* 44 */ BOOL mIsStirring;
    /* 48 */ BOOL mCrossedZero;
};

extern struct PictureFiles gWashRiceUp00Files;
extern struct PictureFiles gWashRiceFontFiles;

void WashRiceCreateUpperPictures(void);
void WashRiceWaitStart(void);
void WashRiceStart(void);
void WashRiceRelease(void);
