#pragma once

#include "types.h"
#include "main/code_02018efc.h"

struct Picture;
struct ButtonWork;

struct ButtonWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ void (*mExitCallback)();
    /* 18 */ u8 pad_18[0x4];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ s32 mSlot;
    /* 24 */ s32 mStateFrames;
    /* 28 */ s32 mStatus;
    /* 2c */ BOOL mDisabled;
};

void RollDoughInit(void);
