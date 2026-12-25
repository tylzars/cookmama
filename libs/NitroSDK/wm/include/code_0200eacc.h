#pragma once

#include "types.h"

struct Unk0200eaccY;
struct Unk0200eaccZ;

struct Unk0200eaccY {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ u16 mUnk_06;
    /* 08 */ void *mUnk_08;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ s32 pad_10[9];
};

struct Unk0200eaccZ {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u16 mUnk_12;
};

s32 WM_SetPortCallback(s32 port, void (*callback)(), void *arg);
s32 WM_SetIndCallback(void (*a0)(void *));
