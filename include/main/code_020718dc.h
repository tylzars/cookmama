#pragma once

#include "types.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206fdf0.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

#define INGREDIENT_KIND_LIQUID 1
#define INGREDIENT_KIND_SALT 2

struct Picture;
struct AddIngredientsWork;
struct PictureFiles;

struct AddIngredientsRecipe {
    /* 0 */ s32 mFileNumber;
    /* 4 */ s32 mOrder[8];
};

struct AddIngredientsEntry {
    /* 0 */ s32 mCellIndex;
    /* 4 */ s32 mKind;
    /* 8 */ char *mNames[5];
};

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

struct AddIngredientsItemWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct AddIngredientsWork *mAddIngredientsWork;
    /* 20 */ struct Picture *mPicture;
    /* 24 */ struct Picture *mOverlayPicture;
    /* 28 */ s32 mIndex;
    /* 2c */ s32 mStateFrames;
    /* 30 */ s32 mDropped;
    /* 34 */ s32 mPrevTouchX;
    /* 38 */ s32 mPrevTouchY;
};

struct AddIngredientsWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mBackPicture;
    /* 20 */ struct Picture *mFrontPicture;
    /* 24 */ s32 mOrder[8];
    /* 44 */ s32 mAddedCount;
    /* 48 */ s32 mMissCount;
    /* 4c */ s32 mDraggedHandle;
    /* 50 */ s32 mStateFrames;
    /* 54 */ s32 mPromptRequested;
};

extern void (*gAddIngredientsNextScene)();
extern struct PictureFiles gAddIngredientsFiles[6];
extern struct AddIngredientsEntry *gAddIngredientsTables[];
extern struct AddIngredientsRecipe gAddIngredientsRecipes[];
extern char *gAddIngredientsBowlNames[][5];
extern s32 gAddIngredientsCount;
extern struct AddIngredientsEntry *gAddIngredientsTable;
extern struct AddIngredientsRecipe *gAddIngredientsRecipe;

void AddIngredientsItemFadeOut(void);
void AddIngredientsItemAnimate(void);
void AddIngredientsItemRefuse(void);
void AddIngredientsItemReturn(void);
void AddIngredientsPromptInit(void);
void AddIngredientsPromptUpdate(void);
void *AddIngredientsShowBowlName(void);
void AddIngredientsItemPour(void);
void AddIngredientsShowMiss(void);
void AddIngredientsItemDrag(void);
void AddIngredientsItemWait(void);
void AddIngredientsItemInit(void);
void AddIngredientsWaitEnd(void);
void AddIngredientsPlay(void);
void AddIngredientsWaitStart(void);
void AddIngredientsCreateBowl(void);
void AddIngredientsStart(void);
void AddIngredientsRelease(void);
void AddIngredientsLoad(void);
s32 AddIngredientsLoadScreen(void);
void AddIngredientsExit(void);
void AddIngredientsUpdate(void);
void AddIngredientsInit(void);
