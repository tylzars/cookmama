#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct TearLeafSinView;
struct TearLeafSlideView;
struct Unk020590d4Z;
struct TearLeafPieceWork;
struct TearLeafPieceInitView;
struct TearLeafEndView;
struct TearLeafWork;
struct Unk020595a8Z;
struct TearLeafPicturesView;
struct TearLeafPlaceView;
struct RiceTimerEndView;
struct PictureFiles;
struct Unk0210bc6c;

struct TearLeafSinView {
    /* 0 */ s16 mSin;
    /* 2 */ u8 pad_02[0x2];
};

struct TearLeafSlideView {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk020590d4Z *mPicture;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s16 mPieceIndex;
    /* 26 */ u8 pad_26[0x6];
    /* 2c */ s32 mStateFrames;
};

struct Unk020590d4Z {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ u16 mUnk_06;
    /* 08 */ u8 pad_08[0x12];
    /* 1a */ u16 mUnk_1a;
};

struct TearLeafPieceWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0210bc6c *mPicture;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s16 mPieceIndex;
    /* 26 */ u8 pad_26[0x2];
    /* 28 */ s32 mPullDistance;
    /* 2c */ s32 pad_2c[1];
    /* 30 */ s32 mIsRipped;
};

struct TearLeafPieceInitView {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0210bc6c *mPicture;
    /* 20 */ s16 mX;
    /* 22 */ s16 mY;
    /* 24 */ s16 mPieceIndex;
};

struct TearLeafEndView {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[16];
    /* 54 */ s32 mGoodCount;
    /* 58 */ s32 mStateFrames;
};

struct TearLeafWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[7];
    /* 20 */ struct Unk020595a8Z *mPieces[12];
    /* 50 */ s32 mTornCount;
    /* 54 */ s32 mGoodCount;
    /* 58 */ s32 pad_58[1];
    /* 5c */ s32 mRippedCount;
    /* 60 */ s32 mPrevTouchX;
};

struct Unk020595a8Z {
    /* 00 */ s32 pad_00[7];
    /* 1c */ void *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s16 mUnk_24;
    /* 26 */ u8 pad_26[0x2];
    /* 28 */ s32 mUnk_28;
};

struct TearLeafPicturesView {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210bc6c *mPicture;
    /* 20 */ struct TearLeafPlaceView *mPieces[1];
};

struct TearLeafPlaceView {
    /* 00 */ s32 pad_00[8];
    /* 20 */ u16 mX;
    /* 22 */ u16 mY;
    /* 24 */ u16 mPieceIndex;
};

struct RiceTimerEndView {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[14];
    /* 4c */ struct Unk0210bc6c *mConfirmPicture;
    /* 50 */ s32 mMinutes;
    /* 54 */ s32 mStateFrames;
    /* 58 */ s32 pad_58[1];
    /* 5c */ s32 mGoalMinutes;
    /* 60 */ s32 mIsConfirmed;
};

extern u8 gTearLeafBgPaletteName[];
extern void (*gTearLeafNextScene)();
extern struct PictureFiles gTearLeafSp00Files;
extern struct PictureFiles gTearLeafSp10Files;
extern struct PictureFiles gTearLeafFontFiles;
extern void (*gRiceTimerNextScene)();

void AdvanceTearLeafPieceSlideOff(void);
void AdvanceTearLeafPieceWait(void);
void AdvanceTearLeafPiecePull(void);
void TearLeafPieceInit(void);
void TearLeafWaitEnd(void);
void TearLeafPlay(void);
void TearLeafWaitStart(void);
void TearLeafCreatePictures(void);
void TearLeafStart(void);
void TearLeafRelease(void);
void TearLeafLoad(void);
s32 TearLeafLoadScreen(void);
void TearLeafExit(void);
void TearLeafUpdate(void);
void TearLeafInit(void);
void RiceTimerWaitEnd(void);
