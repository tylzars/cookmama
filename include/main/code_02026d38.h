#pragma once

#include "types.h"

struct OpeningPicturesWork;
struct Unk0210bc6c;

struct OpeningPicturesWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mBlendWeight;
    /* 2c */ struct Unk0210bc6c *mPictures[0x14];
};

extern u8 gOpeningAnimFiles[];
extern u8 gOpeningTopU01Files[];

void AdvanceOpeningPictures(void);
