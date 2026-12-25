#pragma once

#include "types.h"
#define TOSS_PAN_SWITCHED_ON 1
#define TOSS_PAN_GROW_DONE 2
#define TOSS_PAN_FRIED 4
#define TOSS_PAN_SERVE_SLID 0x20
#define TOSS_PAN_SERVE_TIPPED 0x40
#define TOSS_PAN_ON_TARGET 0x100
#define TOSS_PAN_MISSED 0x200
#define TOSS_PAN_BURNT 0x800
#define TOSS_PAN_RAISED 0x1000
#define TOSS_PAN_DRAGGING 0x2000

struct Unk0203f090Z;

struct Unk0203f090Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s16 mStateFrames;
    /* 2a */ u8 pad_2a[0x6];
    /* 30 */ s16 mSlideXPerFrame;
};

void TossPanWaitEnd(void);
void TossPanDropFood(void);
void TossPanServe(void);
