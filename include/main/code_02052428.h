#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct MeasureRiceWork;
struct Unk0205267c_108;
struct MeasureRicePictures;
struct PictureFiles;
struct Picture;

struct MeasureRiceWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mFlags;
    /* 24 */ s16 mCupLevel;
    /* 26 */ s16 mGoalAmount;
    /* 28 */ s16 mPouredAmount;
};

struct Unk0205267c_108 {
    /* 00 */ struct Picture *mContainerPicture;
    /* 04 */ s32 pad_04[2];
    /* 0c */ struct Picture *mContentsPicture;
    /* 10 */ struct Picture *mStreamPicture;
    /* 14 */ struct Picture *mCupPicture;
    /* 18 */ struct Picture *mSplashPicture;
    /* 1c */ struct Picture *mGoalLinePicture;
    /* 20 */ s32 pad_20[1];
    /* 24 */ struct Picture *mHintPicture;
    /* 28 */ s32 pad_28[3];
    /* 34 */ struct Picture *mContainerBackPicture;
};

struct MeasureRicePictures {
    /* 00 */ struct Picture *mContainerPicture;
    /* 04 */ s32 pad_04[2];
    /* 0c */ struct Picture *mContentsPicture;
    /* 10 */ struct Picture *mStreamPicture;
    /* 14 */ struct Picture *mCupPicture;
    /* 18 */ struct Picture *mSplashPicture;
    /* 1c */ s32 pad_1c[1];
    /* 20 */ struct Picture *mSwitchPicture;
    /* 24 */ void *mHintPicture;
    /* 28 */ struct Picture *mCupLevelPicture;
    /* 2c */ struct Picture *mCupTopPicture;
    /* 30 */ struct Picture *mUnk_30;
    /* 34 */ struct Picture *mUnk_34;
};

extern s16 gMeasureRiceHintY;
extern s16 gMeasureRiceVariant;
extern s16 gMeasureRiceHintX;
extern struct MeasureRicePictures gMeasureRicePictures;
extern struct PictureFiles gMeasureRiceSp00Files;
extern struct PictureFiles gMeasureRiceSp10Files;

s32 BreakEggLoadScreen(void);
void BreakEggExit(void);
void BreakEggInit(void);
s32 MeasureRiceDoPicturesOverlap(struct Picture *first, struct Picture *second);
void MeasureRiceWaitEnd(void);
void MeasureRiceSetResult(void);
void MeasureRicePour(void);
void MeasureRicePlay(void);
