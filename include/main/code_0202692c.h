#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct CompletionPicturesWork;
struct Picture;

struct CompletionPicturesWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[2];
    /* 2c */ struct Picture *mPictures[1];
    /* 30 */ struct Picture *mUnk_30;
    /* 34 */ struct Picture *mUnk_34;
    /* 38 */ struct Picture *mUnk_38;
    /* 3c */ struct Picture *mUnk_3c;
    /* 40 */ struct Picture *mUnk_40;
    /* 44 */ struct Picture *mUnk_44;
    /* 48 */ struct Picture *mUnk_48;
    /* 4c */ struct Picture *mUnk_4c;
};

extern s32 gOpeningScrollY;
extern s32 gCompletionFlags;
extern struct PictureFiles gCompletionFiles;

void AdvanceCompletionPictures(void);
