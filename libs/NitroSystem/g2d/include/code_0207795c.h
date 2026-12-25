#pragma once

#include "types.h"

struct Unk02077978B;
struct Unk02077c9cW;
struct Unk02077c9cX;
struct Unk02077c9cY;
struct Unk02077d70;
struct Unk02077e54;
struct Unk020780bc;
struct Unk020780bcB;
struct Unk02115580;

struct Unk02077978B {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u8 pad_06[0x2];
};

struct Unk02077d70 {
    /* 0 */ u32 mUnk_00_0 : 8;
    /* 1 */ u32 mUnk_00_8 : 2;
    /* 1 */ u32 mUnk_00_10 : 15;
    /* 3 */ u32 mUnk_00_25 : 5;
    /* 3 */ u32 mUnk_00_30 : 2;
};

struct Unk02077c9cX {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ u16 mUnk_06;
    /* 08 */ u8 pad_08[0x6];
    /* 0e */ u16 mUnk_0e;
    /* 10 */ u8 pad_10[0x6];
    /* 16 */ u16 mUnk_16;
    /* 18 */ u8 pad_18[0x6];
    /* 1e */ u16 mUnk_1e;
};

struct Unk02077c9cW {
    /* 000 */ s32 pad_00[64];
    /* 100 */ struct Unk02077c9cX mUnk_100[34];
};

struct Unk02115580 {
    /* 000 */ u16 mUnk_00[128];
    /* 100 */ struct Unk02077978B mUnk_100[128];
    /* 500 */ u16 mUnk_500[32];
};

extern s32 (*data_020c2afc[])();
extern u16 data_0211557c;
extern struct Unk02115580 data_02115580[];
extern u8 data_02115680[];
extern u8 data_02115a80[];
extern u8 data_02115ac0[];
extern u8 data_02115bc0[];
extern u8 data_02115fc0[];
extern u8 data_02116000[];
extern u8 data_02116100[];
extern u8 data_02116500[];

void func_0207795c(struct Unk02077e54 *a0);
void func_02077978(struct Unk02077e54 *a0);
void func_02077a88(struct Unk02077e54 *a0);
s32 func_02077c9c(struct Unk02077e54 *a0, struct Unk02077c9cY *a1);
s32 func_02077d70(struct Unk02077e54 *a0, struct Unk02077978B *a1, s32 a2);
s32 func_02077e54(struct Unk02077e54 *a0, u16 a1, u16 a2, s32 a3);
void func_02077fbc(void);
void func_02078088(void *a0, s32 a1, s32 a2);
void func_02078098(void *a0, s32 a1, s32 a2);
s32 func_020780b0(u16 *a0, s32 a1);
void func_020780bc(struct Unk020780bc *a0, s32 a1, s32 a2, struct Unk020780bcB *a3);
