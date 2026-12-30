#pragma once

#include "types.h"
#include "touch_panel_calibration_and_sampling.h"
#include "wireless/wireless_session.h"

#define NUMBER_PAD_NONE 0
#define NUMBER_PAD_ZERO 1
#define NUMBER_PAD_SPACE 2
#define FONT_SCREEN_MAIN 1
#define FONT_SCREEN_SUB 2

struct VramBlock;
struct RandomState;
struct PictureFiles;

struct VramPoolTable {
    /* 0 */ struct VramBlock *mPools[4];
};

struct NumberChars {
    /* 00 */ char *mDigits[10];
    /* 28 */ char *mSpace;
};

extern struct NumberChars gNumberChars;
extern struct RandomState gRandomState;
extern char gPaddedNumberText[];
extern s32 gVramPoolBlockCounts[];
extern struct VramPoolTable gVramPools;

s32 SeedRandom(s32 seed);
struct RandomState *GetRandomState(void);
void LoadFontFiles(s32 screens, struct PictureFiles *files);
void *FormatPaddedNumber(s32 number, s32 padding);
