#pragma once

#include "types.h"
#include "main/code_02032a5c.h"

struct Unk020b21c4;
struct Unk020346a0Z;
struct Unk02034d88;
struct Unk0210bc68;
struct Unk0210bc6c;
struct Unk0210bcb4;

struct Unk020346a0Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 *mUnk_24;
    /* 28 */ s16 mUnk_28;
};

struct Unk02034d88 {
    /* 0 */ u8 pad_00[0x8];
    /* 8 */ s16 mUnk_08;
};

struct Unk0210bcb4 {
    /* 000 */ struct Unk0210bc6c *mUnk_00;
    /* 004 */ struct Unk0210bc6c *mUnk_04;
    /* 008 */ struct Unk0210bc6c *mUnk_08;
    /* 00c */ struct Unk0210bc6c *mUnk_0c;
    /* 010 */ struct Unk0210bc6c *mUnk_10;
    /* 014 */ struct Unk0210bc6c *mUnk_14;
    /* 018 */ struct Unk0210bc6c *mUnk_18[20];
    /* 068 */ struct Unk0210bc6c *mUnk_68[20];
    /* 0b8 */ struct Unk0210bc6c *mUnk_b8;
    /* 0bc */ struct Unk0210bc6c *mUnk_bc;
    /* 0c0 */ struct Unk0210bc6c *mUnk_c0[6];
    /* 0d8 */ struct Unk0210bc6c *mUnk_d8;
    /* 0dc */ struct Unk0210bc6c *mUnk_dc;
    /* 0e0 */ struct Unk0210bc6c *mUnk_e0;
    /* 0e4 */ struct Unk0210bc6c *mUnk_e4;
    /* 0e8 */ struct Unk0210bc6c *mUnk_e8;
    /* 0ec */ struct Unk0210bc6c *mUnk_ec;
    /* 0f0 */ struct Unk0210bc6c *mUnk_f0;
    /* 0f4 */ struct Unk0210bc6c *mUnk_f4;
    /* 0f8 */ struct Unk0210bc6c *mUnk_f8;
    /* 0fc */ struct Unk0210bc6c *mUnk_fc;
    /* 100 */ struct Unk0210bc6c *mUnk_100;
    /* 104 */ struct Unk0210bc6c *mUnk_104;
    /* 108 */ u8 pad_108[0x4];
    /* 10c */ struct Unk0210bc6c *mUnk_10c;
    /* 110 */ u8 pad_110[0x4];
    /* 114 */ struct Unk0210bc6c *mUnk_114;
    /* 118 */ struct Unk0210bc6c *mUnk_118;
    /* 11c */ struct Unk0210bc6c *mUnk_11c;
};

extern struct Unk020b21c4 data_020b21c4[36];
extern struct Unk02032a5cY data_020b34e4[36][20];
extern struct Unk0210bc68 *data_0210bc68;
extern struct Unk0210bc6c *data_0210bc6c;
extern s32 data_0210bc70;
extern s32 data_0210bc84;
extern struct Unk0210bcb4 data_0210bcb4;
extern u8 data_0210bdcc[];

void func_02033f08(void);
s32 func_020340d0(s32 a0, s32 a1);
void func_02034174(void);
void func_020341bc(void);
void func_020342ec(u8 *a0, s16 a1);
void func_02034384(u8 *a0);
struct Unk0210bc68 *func_02034394(void *a0, void *a1);
s32 func_02034438(struct Unk0210bc6c **a0, s16 *a1, s32 a2, s32 a3, s32 a4, s32 a5);
s32 func_0203468c(s32 a0);
void func_020346a0(void);
void func_020347c0(void);
void func_020348a4(void);
void func_02034900(void);
void func_02034974(void);
void func_02034a8c(void);
