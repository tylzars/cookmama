#pragma once

#include "types.h"
#include "code_02004850.h"
#include "code_0200c754.h"

struct Unk0200c768Z;
struct Unk0200c768Y;

struct Unk0200c768Z {
    /* 0 */ s32 pad_00[1];
};

struct Unk0200c768Y {
    /* 000 */ s32 *mUnk_00;
    /* 004 */ s32 pad_04[66];
    /* 10c */ struct Unk0200c768Z mUnk_10c;
    /* 110 */ s32 pad_110[1];
    /* 114 */ s32 mUnk_114;
};

extern s32 data_020c4c9c;
extern CARDiCommon gAccessState;

s32 CARDi_WaitAsync(void);
void CARD_Enable(s32 enable);
