#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct PictureFileNames;
struct Unk0204b8b4Z;
struct PictureFiles;
struct Unk0210bc6c;

struct Unk0204b8b4Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 pad_28[1];
    /* 2c */ u16 mNoteFrames;
    /* 2e */ u8 pad_2e[0x2];
    /* 30 */ u16 mPressTimer;
    /* 32 */ s16 mHeatLevel;
    /* 34 */ u16 mTargetHeatLevel;
    /* 36 */ u16 mSpawnedCount;
    /* 38 */ u16 mNoteCount;
    /* 3a */ u16 mFirstNoteIndex;
    /* 3c */ u16 mSpeed;
};

extern struct PictureFiles gPanFryEggKsp00Files;
extern struct PictureFiles gPanFryEggSp10Files;
extern struct PictureFiles gPanFryEggMg001Sp00Files;
extern struct PictureFiles gPanFryEggMainFontFiles;
extern struct PictureFiles gPanFryEggFontFiles;

void PanFryEggCreatePictures(void);
void PanFryEggPrintTitleAndPictures(void);
void PanFryEggWaitStart(void);
void PanFryEggStart(void);
void PanFryEggRelease(void);
void PanFryEggLoad(void);
