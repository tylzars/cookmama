#pragma once

#include "types.h"

struct Unk0200dc68;
struct Unk0200dc68D;
struct Unk0200e3acW;
struct Unk0200e3acY;
struct Unk0200e3acZ;
struct Unk020c556cB;
struct WirelessMessage;

struct Unk0200e3acZ {
    /* 0 */ s32 pad_00[1];
};

struct Unk0200e3acY {
    /* 000 */ s32 pad_00[64];
    /* 100 */ struct Unk0200e3acZ mUnk_100;
};

struct Unk0200dc68D {
    /* 000 */ u16 mUnk_00;
    /* 002 */ u8 pad_02[0x70];
    /* 072 */ u16 mUnk_72;
    /* 074 */ s32 pad_74[483];
    /* 800 */ struct Unk0200e3acY mUnk_800;
};

struct Unk0200e3acW {
    /* 000 */ s32 pad_00[192];
    /* 300 */ struct Unk0200dc68D mUnk_300;
};

struct Unk020c556cB {
    /* 000 */ struct Unk0200e3acW *mUnk_00;
    /* 004 */ struct Unk0200dc68D *mStatusArea;
    /* 008 */ s32 pad_08[1];
    /* 00c */ struct Unk0200e3acY *mUnk_0c;
    /* 010 */ struct WirelessMessage *mMessageArea;
    /* 014 */ u16 mUnk_14;
    /* 016 */ u16 mUnk_16;
    /* 018 */ s32 (*mUnk_18[44])();
    /* 0c8 */ s32 (*mIndicationCallback)();
    /* 0cc */ s32 (*mPortCallbacks[16])();
    /* 10c */ void *mPortCallbackArgs[16];
    /* 14c */ s32 mUnk_14c;
    /* 150 */ u16 mUnk_150;
    /* 152 */ u8 pad_152[0xae];
    /* 200 */ struct Unk0200e3acW mUnk_200;
};

extern struct Unk020c556cB *wm9buf;

s32 WM_GetConnectedAIDs(void);
s32 WM_GetAID(void);
