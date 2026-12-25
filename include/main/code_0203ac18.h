#pragma once

#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "types.h"

struct Unk0203ac90Z;
struct PictureFiles;
struct Picture;

struct Unk0203ac90Z {
    /* 0 */ s32 pad_00[7];
};

extern struct PictureFiles gPeelEggMainFontFiles;
extern struct PictureFiles gPeelEggFontFiles;
extern struct Picture *gBeatEggSprites[0x2b];

void PeelEggLoad(void);
s32 PeelEggLoadScreen(void);
void PeelEggExit(void);
void PeelEggWaitStart(void);
void PeelEggInit(void);
void BeatEggWaitEnd(void);
void BeatEggAddSplash(s32 slot);
