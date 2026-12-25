#pragma once

#include "types.h"
#include "main/code_0202ec14.h"
#include "code_020730bc.h"

struct Unk02075e58;
struct Unk02114f80;
struct Unk02114aa8;
struct Unk02114fa4;

struct Unk02114f80 {
    /* 00 */ u8 pad_00[0x8];
    /* 08 */ s32 mUnk_08;
    /* 0c */ void *mUnk_0c;
    /* 10 */ void *mUnk_10;
    /* 14 */ void *mUnk_14;
};

struct Unk02114aa8 {
    /* 000 */ u8 pad_00[0x4c8];
    /* 4c8 */ struct Unk02114f80 mUnk_4c8;
    /* 4e0 */ NNSFndList mUnk_4e0;
};

struct Unk02114fa4 {
    /* 000 */ u8 pad_00[0x8];
    /* 008 */ u8 mUnk_08[0xc];
    /* 014 */ u8 mUnk_14[0x10];
    /* 024 */ s32 mUnk_24;
    /* 028 */ u8 pad_28[0x14];
    /* 03c */ s32 mUnk_3c;
    /* 040 */ s32 mUnk_40;
    /* 044 */ s32 mUnk_44;
    /* 048 */ s32 mUnk_48;
    /* 04c */ u8 mUnk_4c[156];
    /* 0e8 */ struct Unk02075e58 mUnk_e8;
    /* 0f8 */ u8 pad_f8[0x18];
    /* 110 */ s32 mUnk_110;
    /* 114 */ s32 mUnk_114;
    /* 118 */ s32 mUnk_118;
    /* 11c */ u8 pad_11c[0x4];
    /* 120 */ s32 mUnk_120;
    /* 124 */ u8 pad_124[0x28];
    /* 14c */ s32 *mUnk_14c;
    /* 150 */ u8 pad_150[0x4];
    /* 154 */ s32 mUnk_154;
    /* 158 */ s32 mUnk_158;
    /* 15c */ u8 pad_15c[0x8];
    /* 164 */ s32 (*mUnk_164)();
    /* 168 */ u8 pad_168[0x4];
    /* 16c */ s32 (*mUnk_16c)();
};

extern struct Unk02114aa8 *data_02114aa8;
extern struct Unk02114f80 data_02114f80;
extern u8 data_02114f98[];
extern struct Unk02114fa4 data_02114fa4[4];
extern s16 gVolumeDecibelTable[];

void func_02075b3c(struct Unk02114fa4 *a0);
void func_02075b84(struct Unk02114fa4 *a0);
void func_02075bf0(struct Unk02114fa4 *a0);
void func_02075c94(struct Unk02114fa4 *a0);
void func_02075cd0(void);
