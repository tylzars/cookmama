#pragma once

#include "types.h"

struct Unk0210bc6c;

struct SeparateStockControlWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[2];
    /* 2c */ s32 mTouchStartX;
    /* 30 */ s32 mTouchStartY;
    /* 34 */ s32 mLevelFrames;
    /* 38 */ struct Unk0210bc6c *mPictures[9];
};

extern u8 gSeparateStockSp10Files[];

void AdvanceSeparateStockControl(void);
