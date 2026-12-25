#pragma once

#include "types.h"
struct Picture;

struct PanFryRollEggNote {
    /* 0 */ s16 mKind;
    /* 2 */ s16 mDelay;
    /* 4 */ u16 mLength;
};

extern s16 gPanFryRollEggGrabOffsets[];
extern s16 gPanFryRollEggNoteCells[];
extern struct PanFryRollEggNote gPanFryRollEggNotes[20];
extern s16 gPanFryRollEggNoteStates[];
extern struct PictureFiles gPanFryRollEggSp10Files;
extern struct PictureFiles gPanFryRollEggSp00Files;
extern struct PictureFiles gPanFryRollEggUpFiles;

void PanFryRollEggPlay(void);
