#pragma once

#include "cooking/cooking_state_and_save_data.h"
#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"

struct CookingState;
struct PictureFiles;
struct Picture;

// Bits of TenderizeWork.mFlags.
#define TENDERIZE_FLAG_YAJI_HIDDEN 2

struct TenderizeHitWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mHitFrames;
    /* 2c */ s32 *mProgress;
    /* 30 */ s16 mDropIndex;
    /* 32 */ s16 mSpotIndex;
    /* 34 */ s16 *mDropCount;
    /* 38 */ s16 mGoal;
};

struct TenderizePictures {
    /* 00 */ struct Picture *mPictures[56];
    /* e0 */ struct Picture *mMeatPicture;
    /* e4 */ struct Picture *mUnk_e4;
};

struct TenderizeWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s32 mProgress;
    /* 30 */ s16 mDropIndex;
    /* 32 */ s16 mDropCount;
    /* 34 */ s16 mGoal;
};

struct TenderizeStartWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mProgress;
    /* 30 */ u16 mDropIndex;
    /* 32 */ u8 pad_32[0x2];
    /* 34 */ s16 mGoal;
};

struct SpotOffset {
    /* 0 */ s16 mX;
    /* 2 */ s16 mY;
};

struct TenderizeGoal {
    /* 0 */ s16 mClockFrameCount;
    /* 2 */ s16 mGoal;
};

struct TenderizeVariantInfo {
    /* 0 */ s16 mSp10Number;
    /* 2 */ s16 mSp00Number;
    /* 4 */ s32 mSquashes;
};

extern s32 gTenderizeVariant;
extern s16 gTenderizeTimers[];
extern struct TenderizePictures gTenderizePictures;
extern struct TenderizeGoal gTenderizeGoals[5];
extern struct TenderizeVariantInfo gTenderizeVariants[3];
extern struct CookingState *gTenderizeCooking;
extern struct PictureFiles gTenderizeFiles[5];

void AdvanceTenderizeHit(void);
void TenderizeWaitEnd(void);
void TenderizePlay(void);
void TenderizeCreatePictures(void);
s32 TenderizePrintTitle(void);
void TenderizeWaitStart(void);
void TenderizeStart(void);
void TenderizeRelease(void);
void TenderizeLoad(void);
s32 TenderizeLoadScreen(void);
void TenderizeExit(void);
void TenderizeInit(void);
