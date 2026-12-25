#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct OpeningPicturesWork;
struct Picture;

struct OpeningPicturesWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mBlendWeight;
    /* 2c */ struct Picture *mPictures[0x14];
};

extern struct PictureFiles gOpeningAnimFiles[2];
extern struct PictureFiles gOpeningTopU01Files[2];

void AdvanceOpeningPictures(void);
