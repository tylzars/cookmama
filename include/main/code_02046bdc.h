#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct PictureFileNames;
struct Unk02046e6cZ;
struct RiceBallWork;
struct CookingState;
struct PictureFiles;
struct Picture;
struct RiceBallPictures;

struct Unk02046e6cZ {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[7];
    /* 20 */ s32 mFlags;
    /* 24 */ u16 mGoalLevel;
    /* 26 */ u16 mLevel;
};

struct RiceBallWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mStateFrames;
    /* 2c */ s16 mPrevTouchX;
    /* 2e */ s16 mPrevTouchY;
    /* 30 */ s16 mArrowDirection;
    /* 32 */ s16 mShapeCount;
    /* 34 */ s16 mBallCount;
};

struct RiceBallPictures {
    /* 00 */ struct Picture *mBallPicture;
    /* 04 */ struct Picture *mUnk_04;
    /* 08 */ struct Picture *mUnk_08;
    /* 0c */ u8 pad_0c[0x18];
    /* 24 */ struct Picture *mFillingPicture;
    /* 28 */ struct Picture *mArrowPicture;
    /* 2c */ struct Picture *mWrapPicture;
    /* 30 */ struct Picture *mUnk_30;
    /* 34 */ u8 pad_34[0xc];
};

extern struct PictureFiles gPourHotWaterSp00Files;
extern struct PictureFiles gPourHotWaterSp10Files;
extern struct PictureFiles gPourHotWaterMainFontFiles;
extern struct PictureFiles gPourHotWaterFontFiles;
extern struct CookingState *gRiceBallCooking;
extern struct RiceBallPictures gRiceBallPictures;
extern struct PictureFiles gRiceBallSp10Files;

void PourHotWaterCreatePictures(void);
s32 PourHotWaterPrintTitle(void);
void PourHotWaterWaitStart(void);
void PourHotWaterStart(void);
void PourHotWaterRelease(void);
void PourHotWaterLoad(void);
s32 PourHotWaterLoadScreen(void);
void PourHotWaterExit(void);
void PourHotWaterInit(void);
void RiceBallWaitEnd(void);
void RiceBallSetResult(void);
void RiceBallPlayFinishBall(void);
void RiceBallPlayWrap(void);
void RiceBallPlayWaitShape(void);
void RiceBallPlayShape(void);
void RiceBallPlayAddFilling(void);
