#pragma once

#include "types.h"
#include "main/code_0202dfd8.h"

struct Unk0202e848;
struct Unk0202e848B;
struct Unk0207b900;
struct Unk0207ba00;
struct Unk0207bb28X;
struct Unk0207bb28Y;
struct Unk0207bb28Z;
struct Unk0207bd88S;
struct Unk0207bd88T;
struct Unk0207bd88W;
struct Unk0207bd88X;
struct Unk0207bd88_109;
struct Unk0207bd88_110;
struct Unk0207bd88_111;
struct Unk0207bd88_114;
struct Unk02116cd4;

struct Unk0207bb28X {
    /* 0 */ u16 mUnk_00[4];
};

struct Unk0207bb28Y {
    /* 0 */ u16 mUnk_00[4];
};

struct Unk0207bb28Z {
    /* 00 */ s32 pad_00[2];
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 pad_0c[2];
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 pad_1c[2];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[6];
    /* 40 */ u8 mUnk_40[0x4];
};

struct Unk0207bd88_109 {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
};

struct Unk0207bd88_110 {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 mUnk_08;
    /* c */ s32 mUnk_0c;
};

struct Unk0207bd88_111 {
    /* 00 */ struct Unk0207bd88W mUnk_00;
    /* 10 */ s32 pad_10[1];
};

struct Unk0207bd88_114 {
    /* 0 */ u32 mUnk_00_0 : 8;
    u32 mUnk_00_8 : 6;
    u32 mUnk_00_14 : 2;
    u32 mUnk_00_16 : 9;
    u32 mUnk_00_25 : 3;
    u32 mUnk_00_28 : 1;
    u32 mUnk_00_29 : 1;
    u32 mUnk_00_30 : 2;
};

extern const struct Unk0207bd88T data_02084e44;

void func_0207b7cc(struct Unk0202e848 *a0);
void func_0207b900(struct Unk0207b900 *a0, s32 a1, s32 a2);
s32 func_0207b93c(struct Unk0202e848 *a0);
s32 func_0207b950(struct Unk0202e848 *a0);
void func_0207b964(struct Unk0202e848 *a0, struct Unk0202e848B *a1);
void func_0207b96c(struct Unk0202e848 *a0, s32 a1);
void func_0207b974(struct Unk0207bd88T *a0, struct Unk02116cd4 *a1);
void func_0207b98c(struct Unk0207bd88T *a0);
void func_0207b9f4(struct Unk0202e848 *a0, s32 (*a1)(), s32 (*a2)());
void func_0207ba00(struct Unk0207ba00 *a0, u8 *a1, u8 *a2);
void func_0207ba0c(struct Unk0202e848 *a0);
void func_0207ba54(struct Unk0202e848B *a0, struct Unk0207bd88X *a1);
void func_0207bb28(s32 *a0);
void func_0207bd88(struct Unk0202e848B *a0, struct Unk0207bd88X *a1);
void func_0207c1b8(struct Unk0207bd88_110 *a0, struct Unk0207bd88S *a1, struct Unk0207bd88_109 *a2);
