#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_020352f4.h"

struct PictureFileNames;
struct Unk02036b74X;
struct PanFryRecipe;
struct PanFryNoteList;
struct PictureFiles;
struct Picture;
struct MeltButterSprites;

struct Unk02036b74X {
    /* 00 */ s32 pad_00[11];
    /* 2c */ s16 mTrailX;
    /* 2e */ s16 mTrailY;
    /* 30 */ s32 mMeltCount;
    /* 34 */ s32 mTrailCount;
    /* 38 */ s32 mMarkCount;
};

struct MeltButterSprites {
    /* 0 */ struct Picture *mButterSprite;
    /* 4 */ struct Picture *mBaseSprite;
    /* 8 */ struct Picture *mButterAnimSprite;
};

extern struct PanFryRecipe gPanFryRecipes[];
extern struct PanFryNoteList gPanFryNotes[];
extern u8 gPanFryBgPaletteName[];
extern struct PictureFiles gPanFryMainFontFiles;
extern struct PictureFiles gPanFryFontFiles;
extern struct MeltButterSprites gMeltButterSprites;
extern struct Picture *gMeltButterMarkSprites[0x12];
extern s16 gMeltButterCells[0x50];
extern struct Picture *gMeltButterTrailSprites[0x168];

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
