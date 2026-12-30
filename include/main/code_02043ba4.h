#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_02031a8c.h"

struct PictureFiles;
struct Picture;
struct AddToppingsWork;
struct AddToppingsLayout;

#define ADD_TOPPINGS_FLAG_FULL 1
#define ADD_TOPPINGS_FLAG_REMOVE_MODE 2

struct AddToppingsWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mToggleTimer;
    /* 2c */ s32 mButtonTimer;
    /* 30 */ s16 mPlacedCount;
    /* 32 */ s16 mDragIndex;
};

struct AddToppingsLayout {
    /* 0 */ s16 mBgNumber;
    /* 2 */ s16 mSpNumber;
    /* 4 */ s16 mKindCount;
    /* 6 */ s16 mCenterX;
    /* 8 */ s16 mCenterY;
};

extern struct PictureFiles gAddToppingsFiles[4];
extern struct AddToppingsLayout gAddToppingsLayouts[];
extern s32 gAddToppingsVariant;
extern s16 gAddToppingsOrder[];
extern s32 gAddToppingsPieceUsed[];
extern struct Picture *gAddToppingsPictures[0x21];

s32 AddToppingsPrintTitle(void);
void AddToppingsCreatePictures(void);
void AddToppingsWaitCenterPicture(void);
void AddToppingsShowButtons(void);
void AddToppingsPlay(void);
void AddToppingsPlayAdd(s32 button);
void AddToppingsPlayRemove(void);
s32 AddToppingsPickPiece(void);
void AddToppingsDrag(void);
BOOL AddToppingsIsOnArea(s32 x, s32 y);
void AddToppingsWaitEnd(void);
void AddToppingsWaitStart(void);
void AddToppingsStart(void);
void AddToppingsLoad(void);
s32 AddToppingsLoadScreen(void);
void AddToppingsExit(void);
void AddToppingsInit(void);
