#pragma once

#include "types.h"

struct TossPanWork;

struct TossPanWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s16 mStateFrames;
    /* 2a */ s16 mShakeCount;
    /* 2c */ s16 mNoShakeCount;
    /* 2e */ s16 mPieceCount;
    /* 30 */ s16 mSlideXPerFrame;
};

extern s16 gTossPanPieceOffsetY[];
extern struct PictureFiles gTossPanSp00Files;

void TossPanPlay(void);
