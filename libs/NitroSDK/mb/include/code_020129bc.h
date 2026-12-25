#pragma once

#include "types.h"

struct Unk02013138C;
struct Unk02013138D;
struct Unk02013138E;
struct Unk02013138F;
struct Unk02013138G;
struct Unk020c6138;

struct Unk02013138C {
    /* 0 */ u8 pad_00[0x1];
};

struct Unk02013138E {
    /* 0 */ u8 pad_00[0x10];
};

struct Unk02013138G {
    /* 0 */ struct Unk02013138E mUnk_00;
};

struct Unk02013138F {
    /* 000 */ u8 pad_00[0xca];
    /* 0ca */ u8 mUnk_ca;
    /* 0cb */ u8 mUnk_cb;
    /* 0cc */ u8 mUnk_cc;
    /* 0cd */ u8 mUnk_cd;
    /* 0ce */ u8 mUnk_ce;
    /* 0cf */ u8 mUnk_cf;
    /* 0d0 */ u8 pad_d0[0x26];
    /* 0f6 */ u16 mUnk_f6;
    /* 0f8 */ struct Unk02013138G mUnk_f8;
    /* 108 */ u8 pad_108[0x78];
};

struct Unk02013138D {
    /* 0 */ struct Unk02013138F mUnk_00[1];
};

struct Unk020c6138 {
    /* 0000 */ s32 mUnk_00;
    /* 0004 */ u16 mUnk_04;
    /* 0006 */ u8 pad_06[0x2];
    /* 0008 */ s32 mUnk_08;
    /* 000c */ u16 mUnk_0c;
    /* 000e */ u16 mUnk_0e;
    /* 0010 */ u16 mUnk_10;
    /* 0012 */ u16 mUnk_12;
    /* 0014 */ u16 mUnk_14;
    /* 0016 */ u16 mUnk_16;
    /* 0018 */ u16 mUnk_18;
    /* 001a */ u8 pad_1a[0x18];
    /* 0032 */ u16 mUnk_32;
    /* 0034 */ u16 mUnk_34;
    /* 0036 */ u16 mUnk_36;
    /* 0038 */ u8 pad_38[0x8];
    /* 0040 */ u8 mUnk_40[0x400];
    /* 0440 */ struct Unk02013138C mUnk_440;
    /* 0441 */ u8 pad_441[0xbf];
    /* 0500 */ u16 mUnk_500;
    /* 0502 */ u16 mUnk_502;
    /* 0504 */ void *mUnk_504;
    /* 0508 */ s32 (*mUnk_508)();
    /* 050c */ u8 mUnk_50c;
    /* 050d */ u8 mUnk_50d;
    /* 050e */ u8 pad_50e[0xa];
    /* 0518 */ u16 mUnk_518;
    /* 051a */ u16 mUnk_51a;
    /* 051c */ s32 (*mUnk_51c)();
    /* 0520 */ u16 *mUnk_520;
    /* 0524 */ u16 mUnk_524;
    /* 0526 */ u16 mUnk_526;
    /* 0528 */ u16 mUnk_528;
    /* 052a */ u16 mUnk_52a;
    /* 052c */ u16 mUnk_52c;
    /* 052e */ u8 pad_52e[0x2];
    /* 0530 */ u16 mUnk_530;
    /* 0532 */ u8 pad_532[0x6];
    /* 0538 */ u16 mUnk_538;
    /* 053a */ u8 pad_53a[0xe];
    /* 0548 */ u16 mUnk_548;
    /* 054a */ u8 pad_54a[0x96];
    /* 05e0 */ u16 mUnk_5e0;
    /* 05e2 */ u16 mUnk_5e2;
    /* 05e4 */ s32 mUnk_5e4;
    /* 05e8 */ s32 mUnk_5e8;
    /* 05ec */ s32 mUnk_5ec;
    /* 05f0 */ u8 pad_5f0[0x10];
    /* 0600 */ struct Unk02013138D mUnk_600;
    /* 0780 */ u8 pad_780[0x169f];
    /* 1e1f */ u8 mUnk_1e1f[0x4];
};

extern struct Unk020c6138 *p_mbi_param;

u32 func_020129bc(void);
void func_02012a44(void);
s32 func_02012a50(void);
