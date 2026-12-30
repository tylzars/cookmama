#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_02031a8c.h"

struct Picture;
struct MeasureRiceSp00Entry;
struct PictureFiles;
struct MeasureRiceWork;
struct MeasureRicePictures;

#define MEASURE_RICE_FALLING 2
#define MEASURE_RICE_LANDED 4
#define MEASURE_RICE_FILLING 0x10
#define MEASURE_RICE_CUP_FREE 0x20
#define MEASURE_RICE_CUP_HELD 0x40
#define MEASURE_RICE_MISSED 0x80
#define MEASURE_RICE_OVERFLOW_FRAMES 0xb4

struct MeasureRiceWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mFlags;
    /* 24 */ s16 mCupLevel;
    /* 26 */ s16 mGoalAmount;
    /* 28 */ s16 mPouredAmount;
};

struct MeasureRicePictures {
    /* 00 */ struct Picture *mContainerPicture;
    /* 04 */ struct Picture *mUnk_04;
    /* 08 */ struct Picture *mContainerFrontPicture;
    /* 0c */ struct Picture *mContentsPicture;
    /* 10 */ struct Picture *mStreamPicture;
    /* 14 */ struct Picture *mCupPicture;
    /* 18 */ struct Picture *mSplashPicture;
    /* 1c */ struct Picture *mGoalLinePicture;
    /* 20 */ struct Picture *mSwitchPicture;
    /* 24 */ struct Picture *mHintPicture;
    /* 28 */ struct Picture *mCupLevelPicture;
    /* 2c */ struct Picture *mCupTopPicture;
    /* 30 */ struct Picture *mSwitchBasePicture;
    /* 34 */ struct Picture *mContainerBackPicture;
};

struct MeasureRiceSp00Entry {
    /* 0 */ s16 mNumber;
    /* 2 */ s16 mSp10Number;
    /* 4 */ s16 mContainerCell;
    /* 6 */ s16 mMouthHalfWidth;
};

extern s16 gMeasureRiceHintY;
extern s16 gMeasureRiceVariant;
extern s16 gMeasureRiceHintX;
extern struct MeasureRicePictures gMeasureRicePictures;
extern struct PictureFiles gMeasureRiceFiles[5];
extern struct MeasureRiceSp00Entry gMeasureRiceSp00Numbers[];

void MeasureRicePlay(void);
void MeasureRicePour(void);
void MeasureRiceSetResult(void);
void MeasureRiceWaitEnd(void);
s32 MeasureRiceDoPicturesOverlap(struct Picture *first, struct Picture *second);
void MeasureRiceCreatePictures(void);
s32 MeasureRicePrintTitle(void);
void MeasureRiceWaitStart(void);
void MeasureRiceStart(void);
void MeasureRiceRelease(void);
void MeasureRiceLoad(void);
s32 MeasureRiceLoadScreen(void);
void MeasureRiceExit(void);
void MeasureRiceInit(void);
