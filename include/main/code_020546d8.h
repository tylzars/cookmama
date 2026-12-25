#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk02054cf0Z;
struct MashPotatoWork;
struct Unk02055238Z;
struct MashPotatoPieceWork;
struct Picture;
struct PictureFiles;

struct Unk02054cf0Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mHeldPieceIndex;
    /* 28 */ u16 mFloatedCount;
    /* 2a */ s16 mPieceCount;
    /* 2c */ u16 mDoneCount;
    /* 2e */ u16 mServedCount;
    /* 30 */ u8 pad_30[0x2];
    /* 32 */ u16 mInOilCount;
    /* 34 */ BOOL mDragging;
    /* 38 */ u16 mFrySlotMask;
    /* 3a */ u8 pad_3a[0x2];
    /* 3c */ u16 mFlags;
};

struct MashPotatoWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct MashPotatoPieceWork *mPieces[16];
    /* 5c */ s32 mMashCount;
    /* 60 */ s32 mEndFrames;
};

struct Unk02055238Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[22];
    /* 5c */ s32 mMashCount;
};

extern u8 gDeepFryBgPaletteName[];
extern struct PictureFiles gDeepFryKsp00Files;
extern struct PictureFiles gDeepFryKsp01Files;
extern struct PictureFiles gDeepFrySp01Files;
extern struct PictureFiles gDeepFryMainFontFiles;
extern struct PictureFiles gDeepFryFontFiles;
extern void (*gMashPotatoNextScene)();

void DeepFryCreatePictures(void);
s32 DeepFryPrintTitle(void);
void DeepFryWaitStart(void);
void DeepFryStart(void);
void DeepFryRelease(void);
void DeepFryLoad(void);
s32 DeepFryLoadScreen(void);
void DeepFryExit(void);
void DeepFryInit(void);
void MashPotatoMashPiece(void);
void MashPotatoWaitEnd(void);
void MashPotatoPlay(void);
void MashPotatoWaitStart(void);
void NopMashPotatoPiece(void);
