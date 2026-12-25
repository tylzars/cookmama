#pragma once

#include "types.h"

struct PanFryEggWork;
struct PanFryEggNoteList;
struct PanFryEggNote;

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
};

struct PanFryEggNote {
    /* 0 */ s16 mKind;
    /* 2 */ s16 mDelay;
    /* 4 */ u16 mLength;
};

struct PanFryEggNoteList {
    /* 0 */ struct PanFryEggNote mNotes[20];
};

extern s16 gPanFryEggNoteCells[];
extern s16 gPanFryEggVariant;
extern struct PanFryEggNoteList *gPanFryEggNoteList;
extern s16 gPanFryEggNoteStates[];
extern struct PictureFiles gPanFryEggSp00Files;
extern struct PictureFiles gPanFryEggUp00Files;

void PanFryEggPlay(void);
