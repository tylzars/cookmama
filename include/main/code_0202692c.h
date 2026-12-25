#pragma once

#include "types.h"

struct CompletionPicturesWork;
struct Unk0210bc6c;

struct CompletionPicturesWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[2];
    /* 2c */ struct Unk0210bc6c *mPictures[1];
    /* 30 */ struct Unk0210bc6c *mUnk_30;
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ struct Unk0210bc6c *mUnk_38;
    /* 3c */ struct Unk0210bc6c *mUnk_3c;
    /* 40 */ struct Unk0210bc6c *mUnk_40;
    /* 44 */ struct Unk0210bc6c *mUnk_44;
    /* 48 */ struct Unk0210bc6c *mUnk_48;
    /* 4c */ struct Unk0210bc6c *mUnk_4c;
};

extern s32 gOpeningScrollY;
extern s32 gCompletionFlags;
extern u8 gCompletionFiles[];

void AdvanceCompletionPictures(void);
