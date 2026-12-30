#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"

struct WashRiceWork;
struct PictureFiles;
struct Picture;
struct WashRiceInitWork;
struct WashRiceScatterWork;
struct WashRiceFadeWork;
struct WashRiceVariant;
struct WashRiceSwirlPiece;
struct WashRiceSwirlTable;
struct WashRicePictures;

#define WASH_RICE_TOUCH_SHOWN 4
#define WASH_RICE_TURNED 8
#define WASH_RICE_STIR_NONE -1
#define WASH_RICE_STIR_RISING 0
#define WASH_RICE_STIR_FALLING 1
#define WASH_RICE_INDICATOR_MAX 0xf0

struct WashRiceScatterWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s16 mAngleRises;
    /* 26 */ s16 mStirSpeed;
    /* 28 */ s32 mScatterFrames;
    /* 2c */ s16 mMode;
};

struct WashRiceFadeWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s16 mFadeFrames;
    /* 1e */ s16 mLayerIndex;
};

struct WashRiceVariant {
    /* 0 */ s16 mHasSecondLayers;
    /* 2 */ s16 mTurnSound;
    /* 4 */ s16 mOverflowSound;
};

struct WashRiceSwirlPiece {
    /* 0 */ struct Picture *mPicture;
    /* 4 */ u16 mAngle;
    /* 6 */ s16 mRadius;
};

struct WashRiceSwirlTable {
    /* 00 */ struct WashRiceSwirlPiece mPieces[10];
};

struct WashRicePictures {
    /* 00 */ struct Picture *mLayerPictures[2];
    /* 08 */ struct Picture *mLastLayerPicture;
    /* 0c */ struct Picture *mSecondLayerPictures[3];
    /* 18 */ struct Picture *mTouchPicture;
    /* 1c */ struct Picture *mSpotPictures[10];
    /* 44 */ struct Picture *mGaugePicture;
    /* 48 */ struct Picture *mScatterPictures[10];
    /* 70 */ struct Picture *mGaugeFramePicture;
    /* 74 */ struct Picture *mIndicatorPicture;
    /* 78 */ struct Picture *mExtraPictures[6];
    /* 90 */ struct Picture *mGaugeZonesPicture;
    /* 94 */ u8 pad_94[0x2c];
    /* c0 */ struct Picture *mVariantPicture;
};

struct WashRiceWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s16 mPrevSector;
    /* 26 */ s16 mTurnSector;
    /* 28 */ s16 mStirDirection;
    /* 2a */ s16 mAngleRises;
    /* 2c */ s16 mPlayFrames;
    /* 2e */ s16 mFadedLayerCount;
    /* 30 */ s16 mMode;
    /* 32 */ s16 mSpotCount;
    /* 34 */ s16 mClockFrameCount;
    /* 36 */ s16 mFlags;
    /* 38 */ s16 mPrevTouchX;
    /* 3a */ s16 mPrevTouchY;
    /* 3c */ s16 mStirSpeed;
    /* 3e */ s16 mPrevStirSpeed;
    /* 40 */ s16 mUnk_40;
    /* 42 */ s16 mRadiusMax;
    /* 44 */ BOOL mIsStirring;
    /* 48 */ BOOL mCrossedZero;
};

struct WashRiceInitWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[4];
    /* 14 */ void (*mExitCallback)();
    /* 18 */ s32 pad_18[6];
    /* 30 */ s16 mMode;
};

extern struct WashRiceVariant gWashRiceVariants[];
extern s32 gWashRiceVariant;
extern struct WashRiceSwirlTable gWashRiceSwirlPieces;
extern struct WashRicePictures gWashRicePictures;
extern struct PictureFiles gWashRiceFiles[5];

void WashRiceFadeLayer(void);
void WashRiceScatter(void);
void WashRiceRespawnSpots(void);
void WashRiceWaitEnd(void);
void WashRicePlay(void);
void WashRiceCreatePictures(void);
void WashRiceCreateUpperPictures(void);
void WashRiceWaitStart(void);
void WashRiceStart(void);
void WashRiceRelease(void);
void WashRiceLoad(void);
s32 WashRiceLoadScreen(void);
void WashRiceExit(void);
void WashRiceInit(void);
