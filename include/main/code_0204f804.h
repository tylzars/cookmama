#pragma once

#include "types.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "cooking/recipes_and_cooking_progress.h"

struct SteamRect;
struct SteamWork;
struct PictureFiles;
struct Picture;
struct SteamPictures;

#define STEAM_ITEMS_IN 1
#define STEAM_CLOTH_CLOSED 2
#define STEAM_LID_ON 4
#define STEAM_SWITCHED_ON 8

struct SteamPictures {
    /* 00 */ struct Picture *mPictures[23];
};

struct SteamRect {
    /* 0 */ s16 mLeft;
    /* 2 */ s16 mTop;
    /* 4 */ s16 mRight;
    /* 6 */ s16 mBottom;
};

struct SteamWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mHeldIndex;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mStagePlacedCount;
    /* 34 */ s16 mItemCount;
    /* 36 */ s16 mPlacedCount;
    /* 38 */ s16 mIsPlaced[13];
    /* 52 */ s16 mHeldStartX;
    /* 54 */ s16 mHeldStartY;
    /* 56 */ s16 mHeldStartPriority;
};

extern struct SteamPictures gSteamPictures;
extern struct SteamRect gSteamFlapRects[];
extern s32 gSteamVariant;
extern struct PictureFiles gSteamFiles[6];

BOOL SteamDragPicture(s32 index, s32 needed, s32 doneFlag, s32 radius, s32 sound);
void SteamWaitEnd(void);
BOOL SteamDoPicturesOverlap(void *picture, void *other, s32 inset);
void SteamPlaceGuides(void);
void SteamPlay(void);
void SteamCreatePictures(void);
s32 SteamPrintTitle(void);
void SteamWaitStart(void);
void SteamStart(void);
void SteamRelease(void);
void SteamLoad(void);
s32 SteamLoadScreen(void);
void SteamExit(void);
void SteamInit(void);
