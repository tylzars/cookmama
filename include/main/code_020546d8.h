#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct MashPotatoWork;
struct MashPotatoPieceWork;
struct Picture;
struct PictureFiles;

struct MashPotatoWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct MashPotatoPieceWork *mPieces[16];
    /* 5c */ s32 mMashCount;
    /* 60 */ s32 mEndFrames;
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
