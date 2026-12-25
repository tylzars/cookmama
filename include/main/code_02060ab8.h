#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct Unk02060ab8Y;
struct WeighMeatDigitWork;
struct WeighMeatPieceWork;
struct PictureFiles;
struct Picture;

struct Unk02060ab8Y {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Picture *mPanPicture;
    /* 20 */ struct Picture *mFinishPicture;
};

struct WeighMeatDigitWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mDigitPictures[3];
    /* 28 */ struct WeighMeatWork *mWork;
    /* 2c */ s32 mShownWeight;
    /* 30 */ BOOL mHidden;
};

struct WeighMeatPieceWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ struct Picture *mShadowPicture;
    /* 24 */ struct WeighMeatWork *mWork;
    /* 28 */ s32 mPieceIndex;
    /* 2c */ s32 mAngleSum;
    /* 30 */ s32 mPrevAngle;
    /* 34 */ BOOL mHasPrevAngle;
    /* 38 */ s32 mOffsetY;
    /* 3c */ s32 mStateFrames;
};

extern u8 gRemoveFoamBgPaletteName[];
extern struct PictureFiles gRemoveFoamSp10Files[];
extern struct PictureFiles gRemoveFoamKsp01Files[];
extern struct PictureFiles gRemoveFoamFontFiles[];
extern struct PictureFiles gWeighMeatSp00Files;

void RemoveFoamCreatePictures(void);
void RemoveFoamStart(void);
void RemoveFoamRelease(void);
void RemoveFoamLoad(void);
s32 RemoveFoamLoadScreen(void);
void RemoveFoamExit(void);
void RemoveFoamUpdate(void);
void RemoveFoamInit(void);
void WeighMeatAddTrailPicture(void);
void AdvanceWeighMeatDigits(void);
void WeighMeatDigitInit(void);
void NopWeighMeatPiece(void);
void AdvanceWeighMeatPieceRemove(void);
void AdvanceWeighMeatPieceSubtract(void);
void AdvanceWeighMeatPieceCircle(void);
void AdvanceWeighMeatPieceBounce(void);
void AdvanceWeighMeatPieceDrop(void);
