#pragma once

#include "types.h"

struct Unk0204a5b4Z;
struct Unk0210bc6c;

struct Unk0204a5b4Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ u8 pad_28[0x16];
    /* 3e */ s16 mDragY;
};

extern s32 gPanFryEggTossFrames;
extern s32 gPanFryEggTossGrabY;

void AdvancePanFryEggToss(void);
void PanFryEggCheckTwoDrags(void);
void PanFryEggCheckToss(void);
