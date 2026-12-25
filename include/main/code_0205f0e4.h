#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct Task;
struct CharcoalGrillWork;
struct PictureFiles;
struct Picture;

struct CharcoalGrillFireWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct CharcoalGrillWork *mWork;
    /* 20 */ struct Picture *mCellPicture;
    /* 24 */ struct Picture *mAnimPicture;
    /* 28 */ s32 mSpotIndex;
};

struct CharcoalGrillFoodCells {
    /* 00 */ s32 mBackCells[4];
    /* 10 */ s32 mFoodKinds[4];
};

struct CharcoalGrillFoodWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct CharcoalGrillWork *mWork;
    /* 20 */ struct Picture *mBackPicture;
    /* 24 */ struct Picture *mFoodPicture;
    /* 28 */ s32 mSlotIndex;
    /* 2c */ s32 mCookLevel;
    /* 30 */ s32 mStateFrames;
};

struct CharcoalGrillFanWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct CharcoalGrillWork *mWork;
    /* 20 */ struct Picture *mPicture;
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mSlotIndex;
};

struct CharcoalGrillWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mFireLevels[4];
    /* 2c */ s32 mFanHandle;
    /* 30 */ s32 mGrilledCount;
    /* 34 */ s32 mStateFrames;
    /* 38 */ s32 mPlacedCount;
    /* 3c */ s32 mFinishedCount;
    /* 40 */ s32 mFoodCount;
    /* 44 */ s32 mHighestFireIndex;
};

struct Unk020600b4Z {
    /* 0 */ s32 pad_00[7];
};

extern s32 gCharcoalGrillVariant;
extern struct CharcoalGrillFoodCells gCharcoalGrillFoodCells;
extern struct PictureFiles gCharcoalGrillFiles[4];
extern void (*gCharcoalGrillNextScene)();

void CharcoalGrillWaitStart(void);
void CharcoalGrillPlay(void);
void CharcoalGrillWaitEnd(void);
void AdvanceCharcoalGrillFire(void);
void CharcoalGrillFireInit(void);
struct Picture *CharcoalGrillShowJudge(s32 isMiss);
void AdvanceCharcoalGrillLift(void);
void CharcoalGrillAddSmoke(s32 stage);
void AdvanceCharcoalGrillFood(void);
void CharcoalGrillFoodInit(void);
void AdvanceCharcoalGrillFanAnim(void);
void AdvanceCharcoalGrillFan(void);
void CharcoalGrillFanInit(void);
struct Task *CharcoalGrillCreatePictures(void);
void CharcoalGrillStart(void);
void CharcoalGrillRelease(void);
void CharcoalGrillLoad(void);
s32 CharcoalGrillLoadScreen(void);
void CharcoalGrillExit(void);
void CharcoalGrillUpdate(void);
void CharcoalGrillInit(void);
