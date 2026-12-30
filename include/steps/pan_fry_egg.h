#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"
#include "steps/fry_dumpling.h"
#include "steps/sandwich.h"

struct Picture;
struct PanFryEggWork;
struct PanFryEggNoteList;
struct PanFryEggNote;
struct PictureFiles;
struct PanFryEggDropWork;
struct PanFryEggTossWork;
struct PanFryEggPictures;

#define PANFRYEGG_FLAG_FINISHED 1
#define PANFRYEGG_FLAG_MISTAKE 2
#define PANFRYEGG_FLAG_THROWN 4
#define PANFRYEGG_FLAG_RAISED 8
#define PANFRYEGG_FLAG_GRABBED 0x10
#define PANFRYEGG_FLAG_SHORT_TOSS 0x20
#define PANFRYEGG_FLAG_ADD_DUE 0x80
#define PANFRYEGG_FLAG_TOSSING 0x100
#define PANFRYEGG_FLAG_DRAG_HELD 0x200
#define PANFRYEGG_FLAG_HAS_FOOD 0x800
#define PANFRYEGG_FLAG_DRAGS_ON 0x2000
#define PANFRYEGG_FLAG_DRAGGED_DOWN 0x4000
#define PANFRYEGG_FLAG_DRAGGED_UP 0x8000
#define PANFRYEGG_PRESS_ADD 1
#define PANFRYEGG_PRESS_FOOD 2
#define PANFRYEGG_NOTE_HIT 1
#define PANFRYEGG_NOTE_PASSED 2

// Values of PanFryEggNote.mKind.
#define PANFRYEGG_NOTE_HEAT_TWO 0
#define PANFRYEGG_NOTE_HEAT_ONE 1
#define PANFRYEGG_NOTE_HEAT_ZERO 2
#define PANFRYEGG_NOTE_ADD_EGG 3
#define PANFRYEGG_NOTE_ADD_INGREDIENT 4
#define PANFRYEGG_NOTE_DRAG_UP 5
#define PANFRYEGG_NOTE_TOSS 6
#define PANFRYEGG_NOTE_PRESS_FOOD 7

struct PanFryEggTossWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 *mFlags;
};

struct PanFryEggDropWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 *mFlags;
    /* 28 */ s16 mLandAnimStarted;
    /* 2a */ u8 pad_2a[0x2];
    /* 2c */ s16 mHasLandAnim;
    /* 2e */ u8 pad_2e[0x2];
    /* 30 */ s16 *mHeatLevel;
};

struct PanFryEggPictures {
    /* 000 */ struct Picture *mPictures[1];
    /* 004 */ struct Picture *mPanPicture;
    /* 008 */ struct Picture *mJudgePicture;
    /* 00c */ struct Picture *mTargetPicture;
    /* 010 */ u8 pad_10[0xa0];
    /* 0b0 */ struct Picture *mGaugePicture;
    /* 0b4 */ struct Picture *mGaugeFramePicture;
    /* 0b8 */ u8 pad_b8[0x18];
    /* 0d0 */ struct Picture *mHandlePicture;
    /* 0d4 */ struct Picture *mHeatLowerLeft;
    /* 0d8 */ struct Picture *mHeatLowerRight;
    /* 0dc */ struct Picture *mHeatOuterLeft;
    /* 0e0 */ struct Picture *mHeatOuterRight;
    /* 0e4 */ struct Picture *mHeatUpperLeft;
    /* 0e8 */ struct Picture *mHeatUpperRight;
    /* 0ec */ struct Picture *mHeatMiddleLeft;
    /* 0f0 */ struct Picture *mHeatMiddleRight;
    /* 0f4 */ struct Picture *mTossGuidePicture;
    /* 0f8 */ struct Picture *mHeatTrackPicture;
    /* 0fc */ struct Picture *mHeatKnobPicture;
    /* 100 */ struct Picture *mDropPicture;
    /* 104 */ struct Picture *mDragPicture;
    /* 108 */ struct Picture *mDropSourcePicture;
    /* 10c */ struct Picture *mWrongHeatPicture;
};

struct PanFryEggWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mPressFlags;
    /* 2c */ s16 mNoteFrames;
    /* 2e */ s16 mCookFrames;
    /* 30 */ s16 mPressTimer;
    /* 32 */ s16 mHeatLevel;
    /* 34 */ s16 mTargetHeatLevel;
    /* 36 */ s16 mSpawnedCount;
    /* 38 */ s16 mNoteCount;
    /* 3a */ s16 mFirstNoteIndex;
    /* 3c */ s16 mSpeed;
    /* 3e */ s16 mDragY;
};

struct PanFryEggNote {
    /* 0 */ s16 mKind;
    /* 2 */ s16 mDelay;
    /* 4 */ u16 mLength;
};

struct PanFryEggNoteList {
    /* 0 */ struct PanFryEggNote mNotes[20];
};

extern struct PanFryEggPictures gPanFryEggPictures;
extern s32 gPanFryEggTossFrames;
extern s32 gPanFryEggTossGrabY;
extern s16 gPanFryEggNoteCells[];
extern s16 gPanFryEggVariant;
extern struct PanFryEggNoteList *gPanFryEggNoteList;
extern s16 gPanFryEggNoteStates[];
extern struct PictureFiles gPanFryEggFiles[7];
extern struct PanFryEggNoteList gPanFryEggNotes[];

void PanFryEggThrowPan(void);
void AdvancePanFryEggDrop(void);
void PanFryEggWaitEnd(void);
void AdvancePanFryEggToss(void);
void PanFryEggCheckTwoDrags(void);
void PanFryEggCheckToss(void);
void PanFryEggPlay(void);
void PanFryEggCreatePictures(void);
void PanFryEggPrintTitleAndPictures(void);
void PanFryEggWaitStart(void);
void PanFryEggStart(void);
void PanFryEggRelease(void);
void PanFryEggLoad(void);
s32 PanFryEggLoadScreen(void);
void PanFryEggExit(void);
void PanFryEggInit(void);
