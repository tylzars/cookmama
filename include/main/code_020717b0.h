#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0206fccc.h"

#define INGREDIENT_KIND_LIQUID 1
#define INGREDIENT_KIND_SALT 2

struct AddIngredientsPromptWork;
struct AddIngredientsEntry;
struct AddIngredientsRecipe;
struct SauteRecipe;
struct Picture;

struct AddIngredientsPromptWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ s32 pad_20[1];
    /* 24 */ struct AddIngredientsWork *mAddIngredientsWork;
    /* 28 */ s32 mRevealFrames;
    /* 2c */ s32 mChangeFrames;
};

struct AddIngredientsEntry {
    /* 0 */ s32 mCellIndex;
    /* 4 */ s32 mKind;
    /* 8 */ char *mNames[5];
};

struct AddIngredientsRecipe {
    /* 0 */ s32 mFileNumber;
    /* 4 */ s32 mOrder[8];
};

extern struct SauteRecipe gSauteRecipes[];
extern char *gAddIngredientsBowlNames[][5];
extern s32 gAddIngredientsCount;
extern struct AddIngredientsEntry *gAddIngredientsTable;
extern struct AddIngredientsRecipe *gAddIngredientsRecipe;
extern struct PictureFiles gAddIngredientsSp10Files[];
extern struct PictureFiles gAddIngredientsUp10Files[];
extern struct PictureFiles gAddIngredientsBKsp00Files[];
extern struct PictureFiles gAddIngredientsMainFontFiles[];

void SauteUpdate(void);
void SauteInit(void);
void *AddIngredientsShowBowlName(void);
void AddIngredientsPromptUpdate(void);
void AddIngredientsPromptInit(void);
void AddIngredientsItemReturn(void);
void AddIngredientsItemRefuse(void);
void AddIngredientsItemAnimate(void);
void AddIngredientsItemFadeOut(void);
