#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Picture;

struct SeparateStockControlWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[2];
    /* 2c */ s32 mTouchStartX;
    /* 30 */ s32 mTouchStartY;
    /* 34 */ s32 mLevelFrames;
    /* 38 */ struct Picture *mPictures[9];
};

extern struct PictureFiles gSeparateStockSp10Files;

void AdvanceSeparateStockControl(void);
