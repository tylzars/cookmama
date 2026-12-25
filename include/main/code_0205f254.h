#pragma once

#include "types.h"
#include "main/code_02018efc.h"

struct Task;
struct CharcoalGrillFireWork;
struct CharcoalGrillFoodWork;
struct CharcoalGrillFanWork;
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

extern s32 gCharcoalGrillBackCells[];
extern s32 gCharcoalGrillFoodKinds[];
extern s32 gCharcoalGrillVariant;
extern struct PictureFiles gCharcoalGrillSp00Files;
extern struct PictureFiles gCharcoalGrillSp01Files;
extern struct PictureFiles gCharcoalGrillSp10Files;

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
