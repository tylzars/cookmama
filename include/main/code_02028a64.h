#pragma once

#include "types.h"

struct TitlePictureWork;
struct Unk0202907cU;
struct Unk0202907cV;
struct Unk0202907cY;
struct Unk02029600Z;

struct Unk0202907cY {
    /* 0 */ u8 pad_00[0x1];
    /* 1 */ s8 mUnk_01;
    /* 2 */ s8 mUnk_02;
};

struct Unk0202907cU {
    /* 00 */ u8 pad_00[0xae];
    /* ae */ struct Unk0202907cY mUnk_ae;
};

struct Unk0202907cV {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 pad_04[1];
    /* 8 */ s32 mUnk_08;
};

struct Unk02029600Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mUnk_20;
};

extern void (*data_020af3d8[])();
extern s32 data_020d4f00;
extern u8 data_020d5020[];
extern u8 data_020d5088[];
extern u8 data_020d50f0[];

void func_02028a64(void);
void func_02028dd0(struct TitlePictureWork *a0, s32 a1);
void func_02028fe4(struct TitlePictureWork *a0, s32 a1);
void func_0202907c(void);
void func_02029600(void);
