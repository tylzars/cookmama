#pragma once

#include "main/code_0201c690.h"
#include "types.h"

struct Unk0203ac90Z;
struct Unk0203ad5cX;
struct Unk0203af38Z;
struct PictureFiles;
struct Unk0210bc6c;

struct Unk0203ac90Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk0203ad5cX {
    /* 00 */ u8 pad_00[0x2e];
    /* 2e */ s16 mRoundCount;
    /* 30 */ u16 mDoneCount;
};

struct Unk0203af38Z {
    /* 00 */ s32 pad_00[15];
    /* 3c */ s16 mSplashRadius;
};

extern struct PictureFiles gPeelEggMainFontFiles;
extern struct PictureFiles gPeelEggFontFiles;
extern struct Unk0210bc6c *gBeatEggSprites[0x2b];

void PeelEggLoad(void);
s32 PeelEggLoadScreen(void);
void PeelEggExit(void);
void PeelEggWaitStart(void);
void PeelEggInit(void);
void BeatEggWaitEnd(void);
void BeatEggAddSplash(s32 slot);
