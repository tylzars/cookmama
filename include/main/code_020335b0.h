#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct PictureFileNames;
struct Unk020335b0W;
struct Unk02033b1cZ;
struct StewWork;
struct PictureFiles;
struct Unk0210bc6c;

struct Unk020335b0W {
    /* 000 */ struct Unk0210bc6c *mPictures[44];
    /* 0b0 */ struct Unk0210bc6c *mUnk_b0;
    /* 0b4 */ struct Unk0210bc6c *mUnk_b4;
    /* 0b8 */ struct Unk0210bc6c *mHeatLowerLeft;
    /* 0bc */ struct Unk0210bc6c *mHeatLowerRight;
    /* 0c0 */ struct Unk0210bc6c *mHeatOuterLeft;
    /* 0c4 */ struct Unk0210bc6c *mHeatOuterRight;
    /* 0c8 */ struct Unk0210bc6c *mHeatUpperLeft;
    /* 0cc */ struct Unk0210bc6c *mHeatUpperRight;
    /* 0d0 */ s32 pad_d0[2];
    /* 0d8 */ struct Unk0210bc6c *mHeatTrackPicture;
    /* 0dc */ struct Unk0210bc6c *mHeatKnobPicture;
    /* 0e0 */ struct Unk0210bc6c *mStirPicture;
    /* 0e4 */ s32 pad_e4[21];
    /* 138 */ struct Unk0210bc6c *mSurfacePicture;
    /* 13c */ s32 pad_13c[3];
    /* 148 */ struct Unk0210bc6c *mWrongHeatPicture;
};

struct Unk02033b1cZ {
    /* 00 */ struct Unk0210bc6c *mJudgePicture;
    /* 04 */ struct Unk0210bc6c *mTargetPicture;
    /* 08 */ s32 pad_08[40];
    /* a8 */ struct Unk0210bc6c *mUnk_a8;
    /* ac */ struct Unk0210bc6c *mUnk_ac;
};

struct StewWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s16 mNoteFrames;
    /* 2a */ u8 pad_2a[0x2];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ u16 mUnk_30;
    /* 32 */ s16 mHeatLevel;
    /* 34 */ s16 mTargetHeatLevel;
    /* 36 */ s16 mSpawnedCount;
    /* 38 */ s16 mNoteCount;
    /* 3a */ s16 mFirstNoteIndex;
    /* 3c */ s16 mSpeed;
    /* 3e */ s16 mShownSetCount;
    /* 40 */ s16 mNextButtonIndex;
    /* 42 */ s16 mIngredientIndex;
    /* 44 */ s16 mBoilStage;
    /* 46 */ s16 mNextBoilStage;
    /* 48 */ s16 mButtonIds[24];
};

extern u8 gStewBgPaletteName[];
extern struct PictureFiles gStewKsp00Files;
extern struct PictureFiles gStewKsp02Files;
extern struct PictureFiles gStewMainFontFiles;
extern struct PictureFiles gStewFontFiles;

void StewCreatePictures(void);
void StewCreateNotePictures(void);
void StewWaitStart(void);
void StewStart(void);
void StewRelease(void);
void StewLoad(void);
s32 StewLoadScreen(void);
void StewExit(void);
