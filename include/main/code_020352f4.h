#pragma once

#include "types.h"

struct PanFryRecipe;
struct PanFryNoteList;
struct PanFryNote;

struct PanFryRecipe {
    /* 0 */ s32 mStartsWithFood;
    /* 4 */ s16 mNoteCount;
    /* 6 */ s16 mCookStageMax;
    /* 8 */ s16 mSp10Number;
    /* a */ s16 mSp00Number;
    /* c */ s16 mIc01Number;
    /* e */ u8 pad_0e[0x2];
    /* 10 */ char *mUnk_10;
    /* 14 */ char *mUnk_14;
    /* 18 */ u8 pad_18[0xc];
};

struct PanFryNote {
    /* 0 */ s16 mKind;
    /* 2 */ u8 pad_02[0x2];
    /* 4 */ u16 mLength;
};

struct PanFryNoteList {
    /* 0 */ struct PanFryNote mNotes[20];
};

extern s16 gPanFryNoteDelays[];
extern s16 gPanFryNoteCells[];
extern u8 *gPanFryIngredientNames[5][12][5];
extern struct PanFryRecipe *gPanFryRecipe;
extern struct PanFryNoteList *gPanFryNoteList;
extern s16 gPanFryNoteStates[];
extern struct PictureFiles gPanFryIc01Files;
extern struct PictureFiles gPanFryUp00Files;

void PanFryPlay(void);
