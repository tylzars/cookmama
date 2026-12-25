#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

#define REMOVE_TENDON_CUT 1
#define REMOVE_TENDON_TOP_OR_LEFT_END 4
#define REMOVE_TENDON_BOTTOM_OR_RIGHT_END 8
struct PictureFileNames;
struct SteamRect;
struct SteamPlayWork;
struct SteamPictureWork;
struct SteamStartWork;
struct RemoveTendonResultWork;
struct PictureFiles;
struct StageProgress;
struct Picture;
struct RemoveTendonTendon;

struct SteamRect {
    /* 0 */ s16 mLeft;
    /* 2 */ s16 mTop;
    /* 4 */ s16 mRight;
    /* 6 */ s16 mBottom;
};

struct SteamPlayWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ u8 pad_28[0xa];
    /* 32 */ s16 mStagePlacedCount;
    /* 34 */ s16 mItemCount;
    /* 36 */ s16 mPlacedCount;
    /* 38 */ s16 mIsPlaced[1];
};

struct SteamPictureWork {
    /* 00 */ s32 pad_00[13];
    /* 34 */ s16 mItemCount;
};

struct SteamStartWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mHeldIndex;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ u16 mUnk_30;
    /* 32 */ u16 mStagePlacedCount;
    /* 34 */ s16 mItemCount;
    /* 36 */ u16 mPlacedCount;
    /* 38 */ s16 mIsPlaced[13];
};

struct RemoveTendonCutWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mTendonIndex;
};

struct RemoveTendonResultWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[10];
    /* 2c */ s32 mTendonCount;
    /* 30 */ s32 mCutCount;
};

struct RemoveTendonTendon {
    /* 00 */ struct Picture *mPicture;
    /* 04 */ s16 mLeft;
    /* 06 */ s16 mTop;
    /* 08 */ s16 mRight;
    /* 0a */ s16 mBottom;
    /* 0c */ BOOL mIsSideways;
    /* 10 */ s32 mFlags;
};

extern struct SteamRect gSteamFlapRects[];
extern u8 gSteamBgPaletteName[];
extern s32 gSteamVariant;
extern struct PictureFiles gSteamSp01Files;
extern struct PictureFiles gSteamSp02Files;
extern struct PictureFiles gSteamSp10Files;
extern struct PictureFiles gSteamKsp00Files;
extern struct PictureFiles gSteamMainFontFiles;
extern struct PictureFiles gSteamFontFiles;
extern struct StageProgress *gRemoveTendonStage;
extern struct RemoveTendonTendon gRemoveTendonTendons[];
extern struct PictureFiles gRemoveTendonMainSp00Files;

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
void RemoveTendonWaitEnd(void);
void RemoveTendonSetResult(void);
void RemoveTendonCreateCutPicture(void);
