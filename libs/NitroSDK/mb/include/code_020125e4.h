#pragma once

#include "types.h"
#include "code_0200e04c.h"
#include "code_0200efa4.h"

typedef struct Unk020125e4 {
    /* 000 */ u8 pad_0[0xc0];
    /* 0c0 */ WirelessMessage mUnk_c0;
    /* 178 */ u8 pad_178[8];
} Unk020125e4;

typedef struct Unk020125e4B {
    /* 000 */ ParentParameter mParentParameter;
    /* 038 */ u8 pad_38[8];
    /* 040 */ u8 mUnk_40[0x400];
    /* 440 */ u8 mUnk_440[0xc0];
    /* 500 */ u16 mSendDataSize;
    /* 502 */ u16 mReceiveDataSize;
    /* 504 */ void *mUnk_504;
    /* 508 */ WirelessMessageCallback mWirelessCallback;
    /* 50c */ u8 mUnk_50c;
    /* 50d */ u8 mUnk_50d;
    /* 50e */ u8 mUnk_50e[2];
    /* 510 */ u8 mUnk_510[8];
    /* 518 */ u16 mUnk_518;
    /* 51a */ u16 mUnk_51a;
    /* 51c */ void (*mUnk_51c)(u32 a, void *b);
    /* 520 */ u16 *mUnk_520;
    /* 524 */ u16 mUnk_524;
    /* 526 */ u16 mEndStarted;
    /* 528 */ u16 mUnk_528;
    /* 52a */ u16 mUnk_52a;
    /* 52c */ u16 mUnk_52c;
    /* 52e */ u8 mUnk_52e[2];
    /* 530 */ u16 mUnk_530[4];
    /* 538 */ u16 mGameName[16];
    /* 558 */ u8 mUnk_558[0x88];
    /* 5e0 */ u16 mUnk_5e0;
    /* 5e2 */ u16 mUnk_5e2;
    /* 5e4 */ u32 mUnk_5e4;
    /* 5e8 */ u32 mUnk_5e8;
    /* 5ec */ u32 mUnk_5ec;
    /* 5f0 */ u8 pad_5f0[0x10];
    /* 600 */ Unk020125e4 mUnk_600[16];
} Unk020125e4B;

u8 MBi_GetAttribute(void);
u16 MBi_GetTgid(void);
s32 MBi_GetGgid(void);
