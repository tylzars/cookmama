#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct PictureFileNames;
struct Unk0204654cY;
struct Unk0204654cZ;
struct PourHotWaterPictures;
struct PourHotWaterWork;
struct PictureFiles;
struct Picture;
#define POUR_HOT_WATER_FLAG_POURING 1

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

struct PourHotWaterPictures {
    /* 00 */ struct Picture *mPictures[10];
    /* 28 */ struct Picture *mStreamPicture;
    /* 2c */ struct Picture *mSurfacePicture;
    /* 30 */ struct Picture *mOverflowPicture;
    /* 34 */ struct Picture *mUnk_34;
    /* 38 */ struct Picture *mUnk_38;
    /* 3c */ struct Picture *mPotPicture;
};

struct PourHotWaterWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mPourFrames;
    /* 20 */ s32 mFlags;
    /* 24 */ s16 mGoalLevel;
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
