#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0202ae20;
struct Unk02052614Z;
struct Unk0205267cS;
struct Unk0205267cT;
struct Unk0205267cU;
struct Unk0205267cX;
struct MeasureRiceWork;
struct Unk0205267c_108;
struct Unk02052b00Z;
struct MeasureRicePictures;
struct PictureFiles;
struct Picture;

struct Unk02052614Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[7];
    /* 20 */ s32 mFlags;
    /* 24 */ u8 pad_24[0x2];
    /* 26 */ s16 mGoalAmount;
    /* 28 */ s16 mPouredAmount;
};

struct Unk0205267cS {
    /* 0 */ u8 pad_00[0xa];
    /* a */ s16 mPriority;
};

struct Unk0205267cT {
    /* 0 */ u8 pad_00[0xa];
    /* a */ s16 mPriority;
};

struct Unk0205267cU {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mX;
    /* 8 */ u16 mY;
    /* a */ u16 mPriority;
};

struct Unk0205267cX {
    /* 0 */ s32 pad_00[2];
    /* 8 */ s16 mY;
    /* a */ s16 mPriority;
};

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
    /* 00 */ struct Unk0202ae20 *mContainerPicture;
    /* 04 */ s32 pad_04[2];
    /* 0c */ struct Unk0205267cX *mContentsPicture;
    /* 10 */ struct Picture *mStreamPicture;
    /* 14 */ struct Picture *mCupPicture;
    /* 18 */ struct Unk0205267cU *mSplashPicture;
    /* 1c */ struct Unk0205267cT *mGoalLinePicture;
    /* 20 */ s32 pad_20[1];
    /* 24 */ struct Picture *mHintPicture;
    /* 28 */ s32 pad_28[3];
    /* 34 */ struct Unk0205267cS *mContainerBackPicture;
};

struct Unk02052b00Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mFlags;
    /* 24 */ s16 mCupLevel;
};

struct MeasureRicePictures {
    /* 00 */ struct Unk0202ae20 *mContainerPicture;
    /* 04 */ s32 pad_04[2];
    /* 0c */ struct Unk0205267cX *mContentsPicture;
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
s32 MeasureRiceDoPicturesOverlap(void *first, struct Unk0202ae20 *second);
void MeasureRiceWaitEnd(void);
void MeasureRiceSetResult(void);
void MeasureRicePour(void);
void MeasureRicePlay(void);
