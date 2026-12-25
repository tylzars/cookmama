#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"
#include "main/code_020352f4.h"

struct PictureFileNames;
struct Unk020366e0Z;
struct Unk02036b74X;
struct PanFryRecipe;
struct PanFryNoteList;
struct PictureFiles;
struct Unk0210bc6c;
struct Unk0210c0b0;

struct Unk020366e0Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ u16 mNoteFrames;
    /* 2a */ u16 mCookFrames;
    /* 2c */ u16 mPressTimer;
    /* 2e */ s16 mHeatLevel;
    /* 30 */ u16 mTargetHeatLevel;
    /* 32 */ u16 mSpawnedCount;
    /* 34 */ u16 mNoteCount;
    /* 36 */ u16 mFirstNoteIndex;
    /* 38 */ u16 mTossCount;
    /* 3a */ u16 mCookStage;
    /* 3c */ u16 mSpeed;
    /* 3e */ u16 mButtonCount;
    /* 40 */ u16 mIngredientIndex;
};

struct Unk02036b74X {
    /* 00 */ s32 pad_00[11];
    /* 2c */ s16 mTrailX;
    /* 2e */ s16 mTrailY;
    /* 30 */ s32 mMeltCount;
    /* 34 */ s32 mTrailCount;
    /* 38 */ s32 mMarkCount;
};

struct Unk0210c0b0 {
    /* 0 */ struct Unk0210bc6c *mUnk_00;
    /* 4 */ struct Unk0210bc6c *mUnk_04;
    /* 8 */ struct Unk0210bc6c *mUnk_08;
};

extern struct PanFryRecipe gPanFryRecipes[];
extern struct PanFryNoteList gPanFryNotes[];
extern u8 gPanFryBgPaletteName[];
extern struct PictureFiles gPanFryMainFontFiles;
extern struct PictureFiles gPanFryFontFiles;
extern struct Unk0210c0b0 data_0210c0b0;
extern struct Unk0210bc6c *data_0210c0bc[0x12];
extern s16 data_0210c104[0x50];
extern struct Unk0210bc6c *data_0210c344[0x168];

void PanFryCreateNotePictures(void);
void PanFryWaitStart(void);
void PanFryStart(void);
void PanFryRelease(void);
void PanFryLoad(void);
s32 PanFryLoadScreen(void);
void PanFryExit(void);
void PanFryInit(void);
void MeltButterAddTrailSprite(void);
void MeltButterWaitEnd(void);
