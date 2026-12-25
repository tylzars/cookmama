#pragma once

#include "types.h"

struct RecipeMarkerWorkView;

struct RecipeMarkerWorkView {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 mRecipeId;
    /* 28 */ u16 mX;
    /* 2a */ u16 mY;
};

extern u8 gRecipeRankFiles[];

void AdvanceRecipeIcon(void);
