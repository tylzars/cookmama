#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

// The second filling group of the items.
#define ROLL_SUSHI_KIND_SECOND_FILLING 3

#define ROLL_SUSHI_KIND_NONE 0
#define ROLL_SUSHI_KIND_SEAWEED 1
#define ROLL_SUSHI_KIND_FIRST_FILLING 2

struct GuideWork;
struct RollSushiWork;
struct PictureFiles;
struct Picture;

struct RollSushiWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct GuideWork *mGuideTask;
    /* 20 */ struct Picture *mRollPictures[6];
    /* 38 */ struct Picture *mTapGuidePicture;
    /* 3c */ struct Picture *mSecondTapGuidePicture;
    /* 40 */ s32 mRollCount;
    /* 44 */ s32 mState;
    /* 48 */ s32 mWantedKind;
    /* 4c */ s32 mPickedKind;
    /* 50 */ u16 mFoldState;
    /* 52 */ u16 mLastTouchX;
    /* 54 */ u8 pad_54[0x2];
    /* 56 */ u16 mStateFrames;
};

extern void (*gRollSushiPlayFuncs[])();
extern struct PictureFiles gSushiRiceFontFiles[];
extern void (*gRollSushiNextScene)();
extern struct PictureFiles gRollSushiSp00Files;

void SushiRiceStart(void);
void SushiRiceRelease(void);
void SushiRiceLoad(void);
s32 SushiRiceLoadScreen(void);
void SushiRiceExit(void);
void SushiRiceUpdate(void);
void SushiRiceInit(void);
void RollSushiGuideExit(struct GuideWork *work);
void AdvanceRollSushiGuide(void);
void RollSushiGuideInit(void);
void NopRollSushiDone(void);
void AdvanceRollSushiSlideOut(void);
void AdvanceRollSushiFoldRight(void);
void AdvanceRollSushiFoldLeft(void);
void AdvanceRollSushiPickFilling(void);
void AdvanceRollSushiAddRice(void);
void AdvanceRollSushiPickSeaweed(void);
void RollSushiWaitEnd(void);
void RollSushiPlay(void);
void RollSushiWaitStart(void);
