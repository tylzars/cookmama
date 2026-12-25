#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct AddToppingsWork;
struct AddToppingsLayout;
struct PictureFiles;
struct Picture;
struct ButtonWork;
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
    /* 2 */ s16 mSpNumber;
    /* 4 */ s16 mKindCount;
    /* 6 */ s16 mCenterX;
    /* 8 */ s16 mCenterY;
};

struct ButtonWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ void (*mExitCallback)();
    /* 18 */ u8 pad_18[0x4];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ s32 mSlot;
    /* 24 */ s32 mStateFrames;
    /* 28 */ s32 mStatus;
    /* 2c */ BOOL mDisabled;
};

extern struct AddToppingsLayout gAddToppingsLayouts[];
extern s32 gAddToppingsVariant;
extern s16 gAddToppingsOrder[];
extern s32 gAddToppingsPieceUsed[];
extern struct Picture *gAddToppingsPictures[0x21];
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
