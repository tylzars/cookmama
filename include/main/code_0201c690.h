#pragma once

#include "types.h"

struct StepSelectScrollWork;
struct SteamArea;
struct SteamPuffWork;
struct SteamPuffWorkView;
struct PictureFileNames;
struct PictureSource;
struct Unk020812e8B;
struct Unk020a7358;
struct Unk0210bc6c;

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
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mAreaIndex;
    /* 28 */ s32 mWaitFrameCount;
    /* 2c */ void *mFiles;
    /* 30 */ struct Unk0210bc6c *mPicture;
};

struct SteamPuffWorkView {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mAreaIndex;
    /* 28 */ s32 pad_28[1];
    /* 2c */ u8 *mFiles;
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

struct Unk020812e8B {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u8 pad_10[0xc];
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
struct SteamPuffWorkView *StopSteamGrowPuffs(void);
void AdvanceSteamGrowPuff(void);
void AdvanceSteamPuff(void);
void *StartSteam(u8 *files);
