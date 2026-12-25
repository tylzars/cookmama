#pragma once

#include "types.h"

struct Unk0202e848;
struct Unk0207a390;
struct Unk0207a8f4;
struct Unk0207aba8B;
struct Unk0207ae64;
struct Unk0207ae64B;
struct Unk0207af10B;
struct Unk0207b2c4;
struct Unk0207b2c4B;
struct Unk0207b398;
struct Unk0207b398B;
struct Unk0207b544;
struct Unk0207bd88X;
struct Unk02084dac;

struct Unk0207a390 {
    /* 00 */ u8 pad_00[0x20];
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
};

struct Unk0207b2c4 {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u8 pad_04[0x4];
    /* 8 */ s32 mUnk_08;
    /* c */ s32 mUnk_0c;
};

struct Unk0207b2c4B {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
    /* 4 */ u16 *mUnk_04;
};

struct Unk0207b398 {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u8 pad_04[0x4];
    /* 8 */ s32 mUnk_08;
    /* c */ void *mUnk_0c;
};

struct Unk0207b398B {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
    /* 4 */ u16 *mUnk_04;
};

struct Unk0207b544 {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
};

struct Unk02084dac {
    /* 0 */ u8 mUnk_00[8];
};

extern struct Unk02084dac data_02084dac[2];
extern u16 data_02084dbc[];
extern struct Unk02084dac data_02084dcc[2];
extern struct Unk0207b544 data_02084ddc[4];
extern struct Unk0207b544 data_02084df4[4];
extern struct Unk0207b544 data_02084e0c[4];
extern struct Unk02084dac data_02084e24[4];
extern u16 *data_02084e5c[];
extern s32 data_021174ec;
extern struct Unk0202e848 *data_021174f0;

void func_0207aba8(u16 *a0, struct Unk0207aba8B *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
void func_0207acf8(s32 a0, s32 a1, struct Unk0207ae64 *a2, s32 a3, s32 a4, s32 a5, s32 a6);
void func_0207ad98(s32 a0, struct Unk0207a8f4 *a1);
void func_0207ae64(s32 a0, struct Unk0207ae64 *a1, struct Unk0207ae64B *a2);
void func_0207af10(s32 a0, s32 *a1, struct Unk0207af10B *a2, void *a3);
void func_0207afb0(s32 a0, s32 a1, void *a2, void *a3);
void func_0207affc(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
void func_0207b048(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
void func_0207b094(s32 a0, struct Unk0207ae64 *a1, s32 a2, s32 a3, s32 a4, s32 a5);
void func_0207b0e0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
void func_0207b168(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
void func_0207b1f0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
s32 func_0207b298(s32 a0);
void func_0207b2c4(s32 a0, struct Unk0207b2c4 *a1, struct Unk0207b2c4B *a2);
void func_0207b398(s32 a0, struct Unk0207b398 *a1, struct Unk0207b398B *a2);
void func_0207b4d8(struct Unk02084dac *a0);
void func_0207b500(struct Unk02084dac *a0);
struct Unk0207b544 *func_0207b544(struct Unk0207b544 *a0, s32 a1, s32 a2);
void func_0207b59c(struct Unk0207bd88X *a0, s32 a1);
void func_0207b690(struct Unk0207bd88X *a0);
void func_0207b760(void);
