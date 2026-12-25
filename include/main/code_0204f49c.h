#pragma once

#include "types.h"
#include "main/code_0201c690.h"

#define STEAM_ITEMS_IN 1
#define STEAM_CLOTH_CLOSED 2
#define STEAM_LID_ON 4
#define STEAM_SWITCHED_ON 8
struct PictureFileNames;
struct WashRiceInitWork;
struct SteamPictures;
struct SteamDragWork;
struct Unk0210bc6c;

struct WashRiceInitWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[4];
    /* 14 */ void (*mExitCallback)();
    /* 18 */ s32 pad_18[6];
    /* 30 */ s16 mMode;
};

struct SteamPictures {
    /* 00 */ struct Unk0210bc6c *mPictures[23];
};

struct SteamDragWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mHeldIndex;
    /* 2c */ u8 pad_2c[0x6];
    /* 32 */ s16 mStagePlacedCount;
    /* 34 */ s16 mItemCount;
    /* 36 */ s16 mPlacedCount;
    /* 38 */ s16 mIsPlaced[13];
    /* 52 */ s16 mHeldStartX;
    /* 54 */ s16 mHeldStartY;
    /* 56 */ s16 mHeldStartPriority;
};

extern char gWashRiceBgCharsFormat[];
extern char gWashRiceBgPaletteFormat[];
extern char gWashRiceBgScreenMapFormat[];
extern u8 gWashRiceBgPaletteName[];
extern struct PictureFiles gWashRiceMainFontFiles;
extern struct SteamPictures gSteamPictures;

void WashRiceLoad(void);
s32 WashRiceLoadScreen(void);
void WashRiceExit(void);
void WashRiceInit(void);
void SteamPlaceGuides(void);
BOOL SteamDoPicturesOverlap(void *picture, void *other, s32 inset);
void SteamWaitEnd(void);
BOOL SteamDragPicture(s32 index, s32 needed, s32 doneFlag, s32 radius, s32 sound);
