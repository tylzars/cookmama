#pragma once

#include "types.h"

#define PICTURE_TARGET_3D 0
#define PICTURE_TARGET_MAIN 1
#define PICTURE_TARGET_SUB 2

struct StepSelectScrollWork;
struct SteamArea;
struct PictureFiles;
struct SteamPuffWork;
struct PictureFileNames;
struct PictureSource;
struct Recipe;
struct Picture;

struct StepSelectScrollWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mScrollFrames;
};

struct SteamArea {
    /* 0 */ s32 mX;
    /* 4 */ s32 mWidth;
    /* 8 */ s32 mY;
    /* c */ s32 mPuffPairCount;
};

struct SteamPuffWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mAreaIndex;
    /* 28 */ s32 mWaitFrameCount;
    /* 2c */ struct PictureFiles *mFiles;
    /* 30 */ struct Picture *mPicture;
};

struct PictureSource {
    /* 00 */ s32 mTarget;
    /* 04 */ char *mCharsName;
    /* 08 */ char *mNcbrName;
    /* 0c */ char *mCellsName;
    /* 10 */ char *mCellAnimsName;
    /* 14 */ char *mPaletteName;
    /* 18 */ s32 pad_18[1];
    /* 1c */ s32 mCharsAddress;
    /* 20 */ s32 mPaletteAddress;
    /* 24 */ s32 pad_24[1];
};

struct PictureFileNames {
    /* 0 */ struct PictureSource mSource;
};

extern u8 gCookUOj00NclrName[];
extern u8 gInfoU03Oj000NclrName[];
extern struct SteamArea gSteamAreas[];
extern s32 gSteamGrowPuffsEnabled;

void StepSelectLoad(void);
void ScrollStepSelectBg(void);
void StepSelectLoadBg(void);
s32 StepSelectInitDisplay(void);
void StepSelectExit(void);
void StepSelectUpdate(void);
void StepSelectInit(void);
struct SteamPuffWork *StopSteamGrowPuffs(void);
void AdvanceSteamGrowPuff(void);
void AdvanceSteamPuff(void);
void *StartSteam(struct PictureFiles *files);
