#pragma once

#include "types.h"

struct PanFryRollEggWork;
struct PanFryRollEggGrabRect;
struct PanFryRollEggPictures;
struct Picture;
// Bits of PanFryRollEggWork.mFlags.
#define PAN_FRY_ROLL_EGG_FLAG_FINISHED 1
#define PAN_FRY_ROLL_EGG_FLAG_MISTAKE 2
#define PAN_FRY_ROLL_EGG_FLAG_DRAGGING 0x10
#define PAN_FRY_ROLL_EGG_FLAG_DROPPING 0x200
#define PAN_FRY_ROLL_EGG_FLAG_HAS_EGG 0x400
#define PAN_FRY_ROLL_EGG_FLAG_ADD_DUE 0x800
// Bits of PanFryRollEggWork.mPressFlags.
#define PAN_FRY_ROLL_EGG_PRESS_ADD 1
#define PAN_FRY_ROLL_EGG_PRESS_ROLL 0x100
// Values of gPanFryRollEggNoteStates, 0 is a note still open.
#define PAN_FRY_ROLL_EGG_NOTE_HIT 1
#define PAN_FRY_ROLL_EGG_NOTE_PASSED 2
// Values of PanFryRollEggNote.mKind.
#define PAN_FRY_ROLL_EGG_NOTE_HEAT_TWO 0
#define PAN_FRY_ROLL_EGG_NOTE_HEAT_ONE 1
#define PAN_FRY_ROLL_EGG_NOTE_HEAT_ZERO 2
#define PAN_FRY_ROLL_EGG_NOTE_ADD_EGG 3
#define PAN_FRY_ROLL_EGG_NOTE_ROLL 4

struct PanFryRollEggWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mPressFlags;
    /* 2c */ s16 mNoteFrames;
    /* 2e */ s16 mCookFrames;
    /* 30 */ s16 mHeatLevel;
    /* 32 */ s16 mTargetHeatLevel;
    /* 34 */ s16 mSpawnedCount;
    /* 36 */ s16 mNoteCount;
    /* 38 */ s16 mFirstNoteIndex;
    /* 3a */ s16 mSpeed;
    /* 3c */ s16 mDragY;
    /* 3e */ s16 mRollCount;
};

struct PanFryRollEggPictures {
    /* 000 */ struct Picture *mPictures[67];
};

struct PanFryRollEggGrabRect {
    /* 0 */ s16 mLeft;
    /* 2 */ s16 mTop;
    /* 4 */ s16 mRight;
    /* 6 */ s16 mBottom;
};

extern struct PanFryRollEggGrabRect gPanFryRollEggGrabRect;
extern s32 gPanFryRollEggDragFrames;
extern struct PanFryRollEggPictures gPanFryRollEggPictures;

void PanFryRollEggWaitEnd(void);
void PanFryRollEggCheckDrag(void);
