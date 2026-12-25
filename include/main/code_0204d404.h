#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct PictureFileNames;
struct RollCoatingStartWork;
struct WashRiceEndWork;
struct WashRiceScatterWork;
struct WashRiceFadeWork;
struct WashRiceVariant;
struct PictureFiles;
struct StageProgress;
struct Unk0210bc6c;
struct WashRiceSwirlPiece;
struct WashRiceSwirlTable;
struct WashRicePictures;

struct RollCoatingStartWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[10];
    /* 2c */ u16 mPieceIndex;
    /* 2e */ u16 mDoneCount;
    /* 30 */ u16 mRollingCount;
};

struct WashRiceEndWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[7];
    /* 30 */ s16 mMode;
};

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
    /* 0 */ struct Unk0210bc6c *mPicture;
    /* 4 */ u16 mAngle;
    /* 6 */ s16 mRadius;
};

struct WashRiceSwirlTable {
    /* 00 */ struct WashRiceSwirlPiece mPieces[10];
};

struct WashRicePictures {
    /* 00 */ struct Unk0210bc6c *mLayerPictures[2];
    /* 08 */ struct Unk0210bc6c *mLastLayerPicture;
    /* 0c */ struct Unk0210bc6c *mSecondLayerPictures[3];
    /* 18 */ struct Unk0210bc6c *mTouchPicture;
    /* 1c */ struct Unk0210bc6c *mSpotPictures[10];
    /* 44 */ struct Unk0210bc6c *mUnk_44;
    /* 48 */ struct Unk0210bc6c *mScatterPictures[10];
    /* 70 */ struct Unk0210bc6c *mUnk_70;
    /* 74 */ struct Unk0210bc6c *mIndicatorPicture;
    /* 78 */ struct Unk0210bc6c *mExtraPictures[6];
    /* 90 */ struct Unk0210bc6c *mUnk_90;
    /* 94 */ u8 pad_94[0x2c];
    /* c0 */ struct Unk0210bc6c *mVariantPicture;
};

extern u8 gRollCoatingBgPaletteName[];
extern struct WashRiceVariant gWashRiceVariants[];
extern struct StageProgress *gRollCoatingStage;
extern struct PictureFiles gRollCoatingSp00Files;
extern struct PictureFiles gRollCoatingMainFontFiles;
extern struct PictureFiles gRollCoatingFontFiles;
extern s32 gWashRiceVariant;
extern struct WashRiceSwirlTable gWashRiceSwirlPieces;
extern struct WashRicePictures gWashRicePictures;

void RollCoatingCreatePictures(void);
s32 RollCoatingPrintTitle(void);
void RollCoatingWaitStart(void);
void RollCoatingStart(void);
void RollCoatingRelease(void);
void RollCoatingLoad(void);
s32 RollCoatingLoadScreen(void);
void RollCoatingExit(void);
void RollCoatingInit(void);
void WashRiceWaitEnd(void);
void WashRiceRespawnSpots(void);
void WashRiceScatter(void);
void WashRiceFadeLayer(void);
