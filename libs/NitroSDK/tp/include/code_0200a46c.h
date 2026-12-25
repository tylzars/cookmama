#pragma once

#include "types.h"

struct Unk0200a600;
struct Unk020c4bb4;

struct Unk0200a600 {
    /* 0 */ u16 mX;
    /* 2 */ u16 mY;
    /* 4 */ u16 mTouch;
    /* 6 */ u16 mValidity;
};

struct Unk020c4bb4 {
    /* 00 */ s32 (*mCallback)();
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u16 mAutoSampleIndex;
    /* 0e */ u16 mFrequence;
    /* 10 */ struct Unk0200a600 *mAutoSampleBuffer;
    /* 14 */ u16 mAutoSampleBufferCount;
    /* 16 */ u8 pad_16[0x2];
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ u16 mCalibrated;
    /* 32 */ u16 mState;
    /* 34 */ u16 mErrorFlags;
    /* 36 */ u16 mBusyFlags;
};

extern struct Unk020c4bb4 gTouchPanelState;

void GetLatestTouchSample(void *sample);
void GetLatestRawTouchSample(struct Unk0200a600 *sample);
