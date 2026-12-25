#pragma once

#include "types.h"

struct NewRecipeWork;
struct Unk0210bc6c;

struct NewRecipeWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[1];
    /* 28 */ struct Unk0210bc6c *mFramePicture;
    /* 2c */ struct Unk0210bc6c *mRecipePicture;
};

extern s32 gRecipePage;
extern s32 gRecipePageCount;
extern s32 gRecipeCount;
extern s16 gRecipeTable[];

// every unlocked recipe
#define RECIPE_TABLE_ALL 0
// recipes of mix group 1, listed when a mix starts
#define RECIPE_TABLE_MIX_BASE 1
// recipes of mix group 2, mixed with the first one
#define RECIPE_TABLE_MIX_WITH 2
void AdvanceNewRecipePopup(void);
void BuildRecipeTable(s32 filter);
