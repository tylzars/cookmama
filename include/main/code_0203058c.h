#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct Picture;
struct PictureFiles;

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

struct PanFryRollEggNote {
    /* 0 */ s16 mKind;
    /* 2 */ s16 mDelay;
    /* 4 */ u16 mLength;
};

struct PanFryRollEggStartWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 pad_28[1];
    /* 2c */ u16 mNoteFrames;
    /* 2e */ u8 pad_2e[0x2];
    /* 30 */ s16 mHeatLevel;
    /* 32 */ u16 mTargetHeatLevel;
    /* 34 */ u16 mSpawnedCount;
    /* 36 */ u16 mNoteCount;
    /* 38 */ u16 mFirstNoteIndex;
    /* 3a */ u16 mSpeed;
};

struct Unk02031a8cZ {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
};

extern struct PanFryRollEggGrabRect gPanFryRollEggGrabRect;
extern s32 gPanFryRollEggDragFrames;
extern struct PanFryRollEggPictures gPanFryRollEggPictures;
extern s16 gPanFryRollEggGrabOffsets[];
extern s16 gPanFryRollEggNoteCells[];
extern struct PanFryRollEggNote gPanFryRollEggNotes[20];
extern s16 gPanFryRollEggNoteStates[];
extern struct PictureFiles gPanFryRollEggFiles[6];

void PanFryRollEggWaitEnd(void);
void PanFryRollEggCheckDrag(void);
void PanFryRollEggPlay(void);
void PanFryRollEggCreatePictures(void);
void PanFryRollEggPrintTitleAndPictures(void);
void PanFryRollEggWaitStart(void);
void PanFryRollEggStart(void);
void PanFryRollEggRelease(void);
void PanFryRollEggLoad(void);
s32 PanFryRollEggLoadScreen(void);
void PanFryRollEggExit(void);
void PanFryRollEggInit(void);
