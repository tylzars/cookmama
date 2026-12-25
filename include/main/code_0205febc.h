#pragma once

#include "types.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_02018efc.h"

struct CharcoalGrillWork;
struct Unk0205fffcX;
struct Unk020600b4X;
struct Unk020600b4Z;
struct RemoveFoamWork;
struct RemoveFoamPieceWork;
struct PictureFiles;
struct Picture;

struct CharcoalGrillWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mFireLevels[4];
    /* 2c */ s32 mFanHandle;
    /* 30 */ s32 mGrilledCount;
    /* 34 */ s32 pad_34[1];
    /* 38 */ s32 mPlacedCount;
    /* 3c */ s32 mFinishedCount;
    /* 40 */ s32 mFoodCount;
    /* 44 */ s32 mHighestFireIndex;
};

struct Unk0205fffcX {
    /* 0 */ struct PictureFileNames mUnk_00[3];
};

struct Unk020600b4Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk020600b4X {
    /* 0 */ struct Unk020600b4Z mUnk_00;
};

struct RemoveFoamWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mFrontPicture;
    /* 20 */ struct Picture *mSpinPicture;
    /* 24 */ u16 mTrailX;
    /* 26 */ u16 mTrailY;
    /* 28 */ s32 mStroking;
    /* 2c */ s32 mFoamCount;
    /* 30 */ s32 mRemovedCount;
    /* 34 */ s32 mSpawnFrames;
    /* 38 */ s32 mReleasedFrames;
    /* 3c */ s32 mTrailCount;
};

struct RemoveFoamPieceWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ struct RemoveFoamWork *mWork;
    /* 24 */ s32 mAngle;
    /* 28 */ s32 mPrevAngle;
    /* 2c */ BOOL mHasPrevAngle;
    /* 30 */ s32 mStateFrames;
};

extern struct Unk020600b4X data_0208419c;
extern struct Unk0205fffcX data_020841b8;
extern s32 gRemoveFoamSpawnFrameCounts[];
extern struct PictureFiles gCharcoalGrillFontFiles;
extern void (*gRemoveFoamNextScene)();
extern struct PictureFiles gRemoveFoamSp00Files;

void CharcoalGrillStart(void);
void CharcoalGrillRelease(void);
void CharcoalGrillLoad(void);
s32 CharcoalGrillLoadScreen(void);
void CharcoalGrillExit(void);
void CharcoalGrillUpdate(void);
void CharcoalGrillInit(void);
void RemoveFoamAddTrailPicture(void);
void RemoveFoamWaitEnd(void);
void RemoveFoamPlay(void);
void RemoveFoamWaitStart(void);
void AdvanceRemoveFoamFade(void);
void AdvanceRemoveFoamCircle(void);
void AdvanceRemoveFoamDrift(void);
void RemoveFoamPieceInit(void);
