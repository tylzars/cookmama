#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

#define REMOVE_TENDON_WAIT_RELEASE 2
struct RemoveTendonWork;
struct RemoveTendonPictures;
struct RemoveTendonOffset;
struct BreakEggResultWork;
struct RemoveTendonRowValue;
struct CookingState;
struct PictureFiles;
struct Unk0210bc6c;
struct BreakEggPictures;

struct RemoveTendonWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mExampleFrames;
    /* 2c */ s32 mTendonCount;
    /* 30 */ s32 mCutCount;
    /* 34 */ s16 mIsOffsetUsed[8];
    /* 44 */ s16 mExampleFrameCount;
};

struct RemoveTendonPictures {
    /* 0 */ struct Unk0210bc6c *mPictures[2];
};

struct RemoveTendonOffset {
    /* 0 */ s16 mX;
    /* 2 */ s16 mY;
};

struct BreakEggResultWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mWaitFrames;
    /* 2c */ s32 mEggCount;
};

struct RemoveTendonRowValue {
    /* 0 */ s16 mValue;
    /* 2 */ s16 mUnk_02;
    /* 4 */ s16 mUnk_04;
};

struct BreakEggPictures {
    /* 00 */ struct Unk0210bc6c *mPictures[4];
    /* 10 */ struct Unk0210bc6c *mEggPicture;
    /* 14 */ struct Unk0210bc6c *mContentsPicture;
    /* 18 */ struct Unk0210bc6c *mFrontPicture;
    /* 1c */ struct Unk0210bc6c *mOffsetPicture;
};

extern struct RemoveTendonRowValue gRemoveTendonExampleFrameCounts[];
extern struct RemoveTendonOffset gRemoveTendonOffsets[];
extern u8 gRemoveTendonBgPaletteName[];
extern struct RemoveTendonPictures gRemoveTendonPictures;
extern struct PictureFiles gRemoveTendonSp00Files;
extern struct PictureFiles gRemoveTendonSp10Files;
extern struct PictureFiles gRemoveTendonMainFontFiles;
extern struct PictureFiles gRemoveTendonFontFiles;
extern s32 data_02110b6c;
extern struct CookingState *gBreakEggCooking;
extern struct BreakEggPictures gBreakEggPictures;
extern struct PictureFiles gBreakEggSp00Files;
extern struct PictureFiles gBreakEggSp10Files;

void RemoveTendonPlay(void);
void RemoveTendonCreatePictures(void);
s32 RemoveTendonPrintTitle(void);
void RemoveTendonWaitStart(void);
void RemoveTendonWaitExample(void);
void RemoveTendonStart(void);
void RemoveTendonRelease(void);
void RemoveTendonLoad(void);
s32 RemoveTendonLoadScreen(void);
void RemoveTendonExit(void);
void RemoveTendonInit(void);
void BreakEggWaitEnd(void);
void BreakEggSetResult(void);
void BreakEggWaitNextEgg(void);
