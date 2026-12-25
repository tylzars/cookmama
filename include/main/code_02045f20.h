#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct PictureFileNames;
struct Unk02045f20Z;
struct Unk0204654cY;
struct Unk0204654cZ;
struct Unk0204684cZ;
struct PourHotWaterPictures;
struct PourHotWaterWork;
struct PictureFiles;
struct Unk0210bc6c;
#define POUR_HOT_WATER_FLAG_POURING 1

struct Unk02045f20Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mToggleTimer;
    /* 2c */ s32 mButtonTimer;
    /* 30 */ s16 mFoodCount;
    /* 32 */ s16 mStandingCount;
};

struct Unk0204654cZ {
    /* 0 */ u8 pad_00[0x2];
};

struct Unk0204654cY {
    /* 00 */ struct Unk0204654cZ mUnk_00[18];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mToggleTimer;
    /* 2c */ s32 mButtonTimer;
    /* 30 */ u16 mFoodCount;
    /* 32 */ u16 mStandingCount;
    /* 34 */ u8 pad_34[0x4];
    /* 38 */ u16 mFoodUsed[0x14];
};

struct Unk0204684cZ {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s16 mGoalLevel;
    /* 26 */ s16 mLevel;
};

struct PourHotWaterPictures {
    /* 00 */ struct Unk0210bc6c *mPictures[10];
    /* 28 */ struct Unk0210bc6c *mStreamPicture;
    /* 2c */ struct Unk0210bc6c *mSurfacePicture;
    /* 30 */ struct Unk0210bc6c *mOverflowPicture;
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ struct Unk0210bc6c *mUnk_38;
    /* 3c */ struct Unk0210bc6c *mPotPicture;
};

struct PourHotWaterWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mPourFrames;
    /* 20 */ s32 mFlags;
    /* 24 */ u8 pad_24[0x2];
    /* 26 */ s16 mLevel;
};

extern s16 gPourHotWaterHeights[];
extern struct PictureFiles gArrangePlateKsp02Files;
extern struct PictureFiles gArrangePlateMainFontFiles;
extern struct PictureFiles gArrangePlateFontFiles;
extern struct PourHotWaterPictures gPourHotWaterPictures;

void ArrangePlatePlay(void);
void ArrangePlateCreatePictures(void);
s32 ArrangePlatePrintTitle(void);
void ArrangePlateWaitStart(void);
void ArrangePlateStart(void);
void ArrangePlateLoad(void);
s32 ArrangePlateLoadScreen(void);
void ArrangePlateExit(void);
void ArrangePlateInit(void);
void PourHotWaterWaitEnd(void);
void PourHotWaterSetResult(void);
void PourHotWaterPlay(void);
