#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct PictureFileNames;
struct Unk020335b0W;
struct Unk02033b1cZ;
struct StewWork;
struct PictureFiles;
struct Picture;

struct Unk020335b0W {
    /* 000 */ struct Picture *mPictures[44];
    /* 0b0 */ struct Picture *mUnk_b0;
    /* 0b4 */ struct Picture *mUnk_b4;
    /* 0b8 */ struct Picture *mHeatLowerLeft;
    /* 0bc */ struct Picture *mHeatLowerRight;
    /* 0c0 */ struct Picture *mHeatOuterLeft;
    /* 0c4 */ struct Picture *mHeatOuterRight;
    /* 0c8 */ struct Picture *mHeatUpperLeft;
    /* 0cc */ struct Picture *mHeatUpperRight;
    /* 0d0 */ s32 pad_d0[2];
    /* 0d8 */ struct Picture *mHeatTrackPicture;
    /* 0dc */ struct Picture *mHeatKnobPicture;
    /* 0e0 */ struct Picture *mStirPicture;
    /* 0e4 */ s32 pad_e4[21];
    /* 138 */ struct Picture *mSurfacePicture;
    /* 13c */ s32 pad_13c[3];
    /* 148 */ struct Picture *mWrongHeatPicture;
};

struct Unk02033b1cZ {
    /* 00 */ struct Picture *mJudgePicture;
    /* 04 */ struct Picture *mTargetPicture;
    /* 08 */ s32 pad_08[40];
    /* a8 */ struct Picture *mUnk_a8;
    /* ac */ struct Picture *mUnk_ac;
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
