#pragma once

#include "types.h"
#include "code_0200e04c.h"

struct Unk0200ed00X;
struct Unk0200ed00Y;
struct Unk0200ed00Z;

struct Unk0200ed00X {
    /* 00 */ s32 pad_00[6];
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 pad_1c[0x2];
    /* 1e */ u16 mUnk_1e;
    /* 20 */ s32 pad_20[1];
};

struct Unk0200ed00Y {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
    /* 4 */ u16 *mUnk_04;
};

struct Unk0200ed00Z {
    /* 000 */ s32 pad_00[83];
    /* 14c */ s32 mUnk_14c;
    /* 150 */ u16 mUnk_150;
};

s32 WM_Disconnect(WirelessMessageCallback a0, u32 a1);
s32 WM_StartConnectEx(void (*callback)(), u16 *pInfo, void *ssid, s32 powerSave, u16 authMode);
