#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct MashPotatoPieceWork;
struct MashPotatoPosition;
struct PictureFiles;
struct Picture;
struct MashPotatoWork;

struct MashPotatoWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct MashPotatoPieceWork *mPieces[16];
    /* 5c */ s32 mMashCount;
    /* 60 */ s32 mEndFrames;
};

struct MashPotatoPieceWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ struct Picture *mMashedPicture;
    /* 24 */ s32 mBaseCell;
    /* 28 */ s32 mMashLevel;
    /* 2c */ s16 mX;
    /* 2e */ s16 mY;
    /* 30 */ s16 mPriority;
};

struct MashPotatoPosition {
    /* 0 */ s16 mX;
    /* 2 */ s16 mY;
};

extern void (*gMashPotatoNextScene)();
extern struct MashPotatoPosition gMashPotatoPiecePositions[];
extern struct PictureFiles gMashPotatoFiles[3];

void NopMashPotatoPiece(void);
void MashPotatoWaitStart(void);
void MashPotatoPlay(void);
void MashPotatoWaitEnd(void);
void MashPotatoMashPiece(void);
void MashPotatoPieceInit(void);
void MashPotatoCreatePictures(void);
void MashPotatoStart(void);
void MashPotatoRelease(void);
void MashPotatoLoad(void);
s32 MashPotatoLoadScreen(void);
void MashPotatoExit(void);
void MashPotatoUpdate(void);
void MashPotatoInit(void);
