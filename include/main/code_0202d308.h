#pragma once

#include "types.h"
#include "code_02076fc8.h"
#include "main/code_0202c648.h"

struct Unk0202d4f8;
struct Unk0202d574X;
struct Unk0202d92cZ;
struct Unk0202da0cZ;
struct Unk0202dc24W;
struct Unk020d34c4;
struct Unk020e8fdc;
struct Unk020e8fdcB;
struct Unk020e8fdcC;
struct Unk0210bc6c;
struct Unk020e8fde;
struct Unk020e8fe0;
struct Unk020e8fdeB;

struct Unk0202d574X {
    /* 00 */ s32 pad_00[3];
    /* 0c */ struct Unk020e8fdcB *mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s16 mUnk_1c;
};

struct Unk0202d92cZ {
    /* 0 */ s32 pad_00[3];
    /* c */ struct Unk020e8fdcB *mUnk_0c;
};

struct Unk0202da0cZ {
    /* 0 */ s32 mUnk_00[10];
};

struct Unk0202dc24W {
    /* 00 */ s32 pad_00[3];
    /* 0c */ struct Unk020e8fdcB *mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s16 mUnk_1c;
    /* 1e */ u8 pad_1e[0x2];
    /* 20 */ s16 mUnk_20;
};

struct Unk020e8fdcC {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 mUnk_03;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 pad_0a[0x2];
    /* 0c */ s32 mUnk_0c;
    /* 10 */ struct Unk0210bc6c *mUnk_10;
};

struct Unk020e8fdcB {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ struct Unk020e8fdcC mUnk_0c[120];
};

struct Unk020e8fdc {
    /* 0 */ struct Unk020e8fdcB mUnk_00[20];
};

struct Unk020e8fe0B {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u8 pad_04[0x968];
};

struct Unk020e8fe0 {
    /* 0 */ struct Unk020e8fe0B mUnk_00[20];
};

struct Unk020e8fdeB {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0x96a];
};

struct Unk020e8fde {
    /* 0 */ struct Unk020e8fdeB mUnk_00[20];
};

extern u16 data_02081994[];
extern struct Unk0202da0cZ data_02081998;
extern u8 data_020afa78[];
extern struct Unk020e8fdc data_020e8fdc[];
extern struct Unk020e8fde data_020e8fde[];
extern struct Unk020e8fe0 data_020e8fe0[];
extern struct Unk020e8fe6 data_020e8fe4[];
extern struct Unk020d34c4 *data_021008bc[];

s32 func_0202d308(s32 a0, s32 a1, s32 a2, s32 a3, void *a4, u8 *a5, s32 a6, s32 a7, s32 a8);
s32 func_0202d4f8(struct Unk0202d4f8 *a0, void *a1);
void func_0202d574(void);
void func_0202d74c(struct Unk020e8fdcB *a0, s32 a1);
void func_0202d92c(struct Unk0202d92cZ *a0);
void func_0202d948(s32 a0, s32 a1);
char *func_0202da0c(s32 a0);
void func_0202db24(char *a0, s32 a1);
void func_0202dc24(void);
void *func_0202dcb0(s32 a0, s32 a1);
void func_0202dd48(void);
void *func_0202dd68(s32 a0);
void func_0202ddc4(s32 a0, s32 a1);
void func_0202de6c(s32 a0, s32 a1, s32 a2);
s32 func_0202df00(s32 a0);
struct Unk020d34c4 *func_0202df58(s32 a0);
NNSG2dBinaryFileHeader *func_0202df68(u8 *a0, u8 *a1, s32 a2);
NNSG2dBinaryFileHeader *func_0202dfa0(u8 *a0, void *a1, s32 a2);
