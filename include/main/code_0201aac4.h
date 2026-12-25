#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct RecipeChangeMenuWork;
struct Picture;

struct RecipeChangeMenuWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mPickedIndex;
    /* 28 */ s32 mPopStarts[5];
    /* 3c */ s32 mTextSlots[5];
    /* 50 */ struct Picture *mPictures[5];
};

extern struct PictureFiles gStepSelectMainFontFiles;

void AdvanceRecipeChangeMenu(void);
