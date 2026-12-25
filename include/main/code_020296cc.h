#pragma once

#include "types.h"

struct SendDemoWork;
struct InitializeConfirmWork;
struct Unk02029d08W;
struct SingleStepDetailWork;
struct Picture;

struct SendDemoWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[1];
    /* 28 */ struct Picture *mPictures[2];
    /* 30 */ struct Picture *mUnk_30;
};

struct InitializeConfirmWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[13];
    /* 58 */ struct Picture *mPictures[1];
};

struct Unk02029d08W {
    /* 0 */ s32 pad_00[3];
    /* c */ char *mUnk_0c;
};

struct SingleStepDetailWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[13];
    /* 58 */ struct Picture *mFramePicture;
    /* 5c */ struct Picture *mRowPicture;
    /* 60 */ struct Picture *mSingleStepPicture;
};

void AddInfoMenuEntries(s32 page);
void AdvanceSendDemo(void);
void AdvanceInitializeConfirm(void);
void AdvanceSingleStepDetail(void);
void AdvanceInfoMenuPageArrow(void);
void AddInfoMenuPageArrows(void);
