#pragma once

#include "types.h"

struct Unk0210b878B;

struct StewNote {
    /* 0 */ s16 mKind;
    /* 2 */ s16 mDelay;
    /* 4 */ u16 mLength;
};

extern s16 gStewNoteCells[];
extern u8 *gStewIngredientNames[5][36][5];
extern struct Unk0210b878B *gStewStage;
extern struct StewNote *gStewNoteList;
extern s16 gStewNoteStates[];
extern struct PictureFiles gStewUp00Files;

void StewPlay(void);
