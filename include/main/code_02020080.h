#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Picture;

struct PourPotControlWork {
    /* 00 */ u8 pad_00[0x10];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ u8 pad_14[0xc];
    /* 20 */ s32 mState;
    /* 24 */ u8 pad_24[0x8];
    /* 2c */ s32 mTouchStartX;
    /* 30 */ s32 mTouchStartY;
    /* 34 */ s32 mMidPieceCount;
    /* 38 */ s32 mPieceCount;
    /* 3c */ s32 mFlowFrames;
    /* 40 */ s32 mLevelFrames;
    /* 44 */ struct Picture *mPictures[10];
};

extern struct PictureFiles gPourPotSp10Files;

void AdvancePourPotControl(void);
