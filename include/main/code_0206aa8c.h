#pragma once

#include "types.h"
#include "main/code_02018efc.h"

struct SushiRiceCirclerWork;
struct SushiRiceButtonWork;
struct SushiRiceGuideWork;
struct SushiRicePieceWork;
struct SushiRiceWork;
struct Unk0206c5e8W;
struct PictureFiles;
struct Picture;

struct SushiRiceCirclerWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ struct SushiRiceWork *mRiceWork;
    /* 24 */ s32 mTurnFrames;
};

struct SushiRiceButtonWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[3];
    /* 20 */ struct Unk0206c5e8W *mRiceWork;
};

struct SushiRiceGuideWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ s32 mState;
    /* 24 */ s32 mBlinkFrames;
};

struct SushiRicePieceWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ struct Picture *mBackPicture;
    /* 24 */ struct SushiRiceWork *mRiceWork;
    /* 28 */ s32 mIndex;
};

struct SushiRiceWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mFanPicture;
    /* 20 */ struct Picture *mBlowPromptPicture;
    /* 24 */ struct SushiRiceGuideWork *mGuideTask;
    /* 28 */ s32 mState;
// Strokes done this round; the circler sets it to 1 when it has gone round.
    /* 2c */ s32 mStrokeCount;
    /* 30 */ s32 mRoundCount;
    /* 34 */ s32 mStateFrames;
// The circler's angle; while stroking, TRUE once a stroke reached the bottom.
    /* 38 */ s32 mCircleAngle;
    /* 3c */ s32 mStrokeState;
    /* 40 */ u8 pad_40[0x2];
    /* 42 */ s16 mLastTouchY;
};

extern void (*gSushiRicePlayFuncs[])();
extern void (*gSushiRiceNextScene)();
extern struct PictureFiles gSushiRiceSp00Files;
extern struct PictureFiles gSushiRiceSp01Files[];
extern struct PictureFiles gSushiRiceSp10Files[];

void AdvanceSushiRiceCircler(void);
void SushiRiceCirclerInit(void);
void AdvanceSushiRiceButtonWait(void);
void AdvanceSushiRiceButtonShow(void);
void AdvanceSushiRiceGuide(void);
void SushiRiceGuideInit(void);
void AdvanceSushiRicePieceWaitStroke(void);
void AdvanceSushiRicePieceWaitCircle(void);
void SushiRicePieceInit(void);
void NopSushiRiceDone(void);
void AdvanceSushiRiceFanOut(void);
void AdvanceSushiRiceStroke(void);
void AdvanceSushiRiceWaitBlow(void);
void AdvanceSushiRiceFanIn(void);
void AdvanceSushiRiceCircle(void);
void SushiRiceWaitEnd(void);
void SushiRicePlay(void);
void SushiRiceWaitStart(void);
void SushiRiceCreatePictures(void);
