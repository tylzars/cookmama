#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0210bc6c;
struct AddIngredientsItemWork;
struct AddIngredientsWork;
struct PictureFiles;

struct AddIngredientsItemWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct AddIngredientsWork *mAddIngredientsWork;
    /* 20 */ struct Unk0210bc6c *mPicture;
    /* 24 */ struct Unk0210bc6c *mOverlayPicture;
    /* 28 */ s32 mIndex;
    /* 2c */ s32 mStateFrames;
    /* 30 */ s32 mDropped;
    /* 34 */ s32 mPrevTouchX;
    /* 38 */ s32 mPrevTouchY;
};

struct AddIngredientsWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0210bc6c *mBackPicture;
    /* 20 */ struct Unk0210bc6c *mFrontPicture;
    /* 24 */ s32 mOrder[8];
    /* 44 */ s32 mAddedCount;
    /* 48 */ s32 mMissCount;
    /* 4c */ s32 mDraggedHandle;
    /* 50 */ s32 mStateFrames;
    /* 54 */ s32 mPromptRequested;
};

extern void (*gAddIngredientsNextScene)();
extern struct PictureFiles gAddIngredientsBKsp01Files;
extern struct PictureFiles gAddIngredientsFontFiles[];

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
