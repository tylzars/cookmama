#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct PictureSource;
struct Unk020492e4Z;
struct Unk02049594Z;
struct PictureFiles;
struct Unk0210bc6c;
struct SandwichPictures;

struct Unk020492e4Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mStateFrames;
    /* 2c */ s32 mSoundTimer;
    /* 30 */ u16 mPourIndex;
    /* 32 */ u16 mTakenCount;
    /* 34 */ u8 pad_34[0x1e];
    /* 52 */ u16 mTurnedCount;
};

struct Unk02049594Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s16 mLayerIndex;
    /* 1e */ s16 mTargetY;
    /* 20 */ s16 *mDroppingCount;
    /* 24 */ s32 *mFlags;
};

struct SandwichPictures {
    /* 00 */ struct Unk0210bc6c *mLayerPictures[20];
    /* 50 */ struct Unk0210bc6c *mUnk_50;
    /* 54 */ struct Unk0210bc6c *mFinishPicture;
};

extern struct PictureFiles gFryDumplingMainFontFiles;
extern struct PictureFiles gFryDumplingFontFiles;
extern struct SandwichPictures gSandwichPictures;
extern struct PictureFiles gSandwichSp10Files;

void FryDumplingCreatePictures(void);
s32 FryDumplingPrintTitle(void);
void FryDumplingWaitStart(void);
void FryDumplingStart(void);
void FryDumplingRelease(void);
void FryDumplingLoad(void);
s32 FryDumplingLoadScreen(void);
void FryDumplingExit(void);
void FryDumplingInit(void);
void SandwichReleaseFixings(void);
void SandwichWaitEnd(void);
void AdvanceSandwichDrop(void);
