#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct AddToppingsWork;
struct AddToppingsLayout;
struct PictureFiles;
struct Unk0210bc6c;
struct Unk02113804;
#define ADD_TOPPINGS_FLAG_FULL 1
#define ADD_TOPPINGS_FLAG_REMOVE_MODE 2

struct AddToppingsWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mToggleTimer;
    /* 2c */ s32 mButtonTimer;
    /* 30 */ s16 mPlacedCount;
    /* 32 */ s16 mDragIndex;
};

struct AddToppingsLayout {
    /* 0 */ s16 mBgNumber;
    /* 2 */ s16 mUnk_02;
    /* 4 */ s16 mKindCount;
    /* 6 */ s16 mCenterX;
    /* 8 */ s16 mCenterY;
};

struct Unk02113804 {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ void (*mUnk_14)();
    /* 18 */ u8 pad_18[0x4];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
};

extern struct AddToppingsLayout gAddToppingsLayouts[];
extern s32 gAddToppingsVariant;
extern s16 gAddToppingsOrder[];
extern s32 gAddToppingsPieceUsed[];
extern struct Unk0210bc6c *gAddToppingsPictures[0x21];
extern struct PictureFiles gAddToppingsSp10Files;
extern struct PictureFiles gAddToppingsSp13Files;
extern struct PictureFiles gAddToppingsFontFiles;

void RollDoughInit(void);
void AddToppingsWaitEnd(void);
BOOL AddToppingsIsOnArea(s32 x, s32 y);
void AddToppingsDrag(void);
s32 AddToppingsPickPiece(void);
void AddToppingsPlayRemove(void);
void AddToppingsPlayAdd(s32 button);
void AddToppingsPlay(void);
void AddToppingsShowButtons(void);
void AddToppingsWaitCenterPicture(void);
void AddToppingsCreatePictures(void);
s32 AddToppingsPrintTitle(void);
