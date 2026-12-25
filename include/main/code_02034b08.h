#pragma once

#include "types.h"

struct Unk0210bc6c;
struct Unk02034c84Z;
struct Unk02035084W;
struct PanFryWork;
struct StageProgress;

struct Unk02034c84Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
};

struct Unk02035084W {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 *mFlags;
    /* 28 */ s16 mTossFrames;
    /* 2a */ s16 mTossCount;
};

struct PanFryWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s16 mNoteFrames;
    /* 2a */ s16 mCookFrames;
    /* 2c */ s16 mPressTimer;
    /* 2e */ s16 mHeatLevel;
    /* 30 */ s16 mTargetHeatLevel;
    /* 32 */ s16 mSpawnedCount;
    /* 34 */ s16 mNoteCount;
    /* 36 */ s16 mFirstNoteIndex;
    /* 38 */ s16 mTossCount;
    /* 3a */ s16 mCookStage;
    /* 3c */ s16 mSpeed;
    /* 3e */ s16 mButtonCount;
    /* 40 */ s16 mIngredientIndex;
    /* 42 */ s16 mButtonIds[3];
};

extern struct StageProgress *gPanFryStage;
extern s32 gPanFryTossTopY;
extern s32 gPanFryTossGrabY;

void PanFryWaitEnd(void);
void PanFryThrowPan(void);
void AdvancePanFryToss(void);
void PanFryCheckToss(void);
