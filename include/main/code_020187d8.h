#pragma once

#include "types.h"

struct Unk020187d8;
struct Unk02018c0cZ;
struct Unk02019290;
struct Unk02019338;
struct Unk020193bc;
struct Unk02019480Y;
struct Unk02019480Z;
struct Unk0201aac4;
struct Unk0201aac4B;
struct Unk02080adc;
struct Unk02080cd0B;
struct Unk0202d4f8;
struct Unk020a5780;
struct Unk020a7358;
struct Unk020c8198;
struct Unk020c81ae;
struct Unk020c81af;
struct Unk020c81b0;
struct Unk020c81b1;
struct Unk020c81b2;
struct Unk020c81b3;
struct Unk020c81b4;
struct Unk020d3328;
struct Unk0210b878B;

struct Unk02018c0cZ {
    /* 0 */ s32 pad_00[1];
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
    /* a */ u16 mUnk_0a;
    /* c */ u16 mUnk_0c;
    /* e */ u8 pad_0e[0x2];
};

struct Unk02019290 {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
};

struct Unk02080cd0B {
    /* 0 */ s32 mUnk_00;
    /* 4 */ char *mUnk_04;
    /* 8 */ char *mUnk_08;
    /* c */ char *mUnk_0c;
};

struct Unk02019338 {
    /* 00 */ struct Unk02080cd0B mUnk_00;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
};

struct Unk02019480Z {
    /* 0 */ u8 mUnk_00;
    /* 1 */ s8 mUnk_01;
};

struct Unk020193bc {
    /* 0 */ u8 mUnk_00;
    /* 1 */ u8 mUnk_01;
    /* 2 */ s8 mUnk_02;
};
struct Unk02019480Y {
    /* 000 */ u16 mUnk_00;
    /* 002 */ u8 mUnk_02[0x2];
    /* 004 */ s32 mUnk_04;
    /* 008 */ s32 pad_08[1];
    /* 00c */ struct Unk02019480Z mUnk_0c[0x51];
    /* 0ae */ struct Unk020193bc mUnk_ae[0x1e];
};

struct Unk0201aac4B {
    /* 0 */ u8 mUnk_00;
    /* 1 */ u8 mUnk_01;
    /* 2 */ u8 pad_02[0x2];
    /* 4 */ char *mUnk_04[5];
};

struct Unk0201aac4 {
    /* 0 */ u8 mUnk_00;
    /* 1 */ u8 pad_01[0x7];
    /* 8 */ struct Unk0201aac4B mUnk_08[4];
};

struct Unk0202d4f8 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ s16 mUnk_0c;
    /* 0e */ u8 pad_0e[0x2];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ char *mUnk_18;
};

struct Unk02080adc {
    /* 0 */ struct Unk0202d4f8 mUnk_00[2];
};

struct Unk020a5780 {
    /* 00 */ s32 pad_00[1];
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 (*mUnk_08)();
    /* 0c */ s16 mUnk_0c;
    /* 0e */ u8 pad_0e[0x2];
    /* 10 */ char *mUnk_10;
    /* 14 */ char *mUnk_14;
};

struct Unk020c8198 {
    /* 0 */ u8 pad_00[0x1e];
};

struct Unk020c81ae {
    /* 0 */ u8 mUnk_00;
    /* 1 */ u8 pad_01[0x1d];
};

struct Unk020c81af {
    /* 0 */ u8 mUnk_00;
    /* 1 */ u8 pad_01[0x1d];
};

struct Unk020c81b0 {
    /* 0 */ u8 mUnk_00;
    /* 1 */ u8 pad_01[0x1d];
};

struct Unk020c81b1 {
    /* 0 */ u8 mUnk_00;
    /* 1 */ u8 pad_01[0x1d];
};

struct Unk020c81b2 {
    /* 0 */ u8 mUnk_00;
    /* 1 */ u8 pad_01[0x1d];
};

struct Unk020c81b3 {
    /* 0 */ u8 mUnk_00;
    /* 1 */ u8 pad_01[0x1d];
};

struct Unk020c81b4 {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0x1c];
};

struct Unk0210b878B {
    /* 0 */ u8 mUnk_00;
    /* 1 */ u8 mUnk_01;
    /* 2 */ u8 mUnk_02;
    /* 3 */ u8 pad_03[0x1];
    /* 4 */ u16 mUnk_04;
};

struct Unk020d3328 {
    /* 000 */ s32 mUnk_00;
    /* 004 */ s32 mUnk_04;
    /* 008 */ s32 mUnk_08;
    /* 00c */ u8 mUnk_0c;
    /* 00d */ u8 pad_0d[0x3];
    /* 010 */ s32 mUnk_10;
    /* 014 */ s16 mUnk_14;
    /* 016 */ s16 mUnk_16;
    /* 018 */ s16 mUnk_18;
    /* 01a */ s16 mUnk_1a;
    /* 01c */ s16 mUnk_1c;
    /* 01e */ u16 mUnk_1e;
    /* 020 */ s16 mUnk_20;
    /* 022 */ u16 mUnk_22;
    /* 024 */ struct Unk020a7358 *mUnk_24;
    /* 028 */ struct Unk020a5780 *mUnk_28;
    /* 02c */ struct Unk0201aac4 *mUnk_2c;
    /* 030 */ struct Unk0210b878B mUnk_30;
    /* 036 */ u16 mUnk_36;
    /* 038 */ s16 mUnk_38;
    /* 03a */ s16 mUnk_3a;
    /* 03c */ struct Unk02019290 mUnk_3c[0x28];
    /* 17c */ s32 (*mUnk_17c)();
};

extern struct Unk02080adc data_02080adc;
extern s32 data_02089748[];
extern struct Unk020c8198 data_020c8198[];
extern struct Unk020c81ae data_020c81ae[];
extern struct Unk020c81af data_020c81af[];
extern struct Unk020c81b0 data_020c81b0[];
extern struct Unk020c81b1 data_020c81b1[];
extern struct Unk020c81b2 data_020c81b2[];
extern struct Unk020c81b3 data_020c81b3[];
extern struct Unk020c81b4 data_020c81b4[];
extern s32 data_020d3310;
extern s32 data_020d3314;

void func_020187d8(s32 a0, s32 a1, struct Unk020187d8 *a2);
s32 func_02018c0c(s32 a0);
void func_02018cc8(s32 a0);
void func_02018d50(void);
void func_02018d5c(void);
void func_02018dc0(void);
void func_02018e24(void);
void func_02018e28(void);
void func_02018e40(void);
void func_02018e44(void);
s32 func_02018ea0(void);
void func_02018efc(s32 a0);
s32 func_02018f0c(void);
void func_02018f1c(void);
s32 func_0201906c(s32 a0, s32 a1);
void func_02019118(void);
void func_020191f0(void);
s32 func_02019290(void);
s32 func_020192e8(s32 a0);
s32 func_02019338(struct Unk02019338 *a0);
s32 func_020193bc(s32 a0);
s32 func_020193f4(void);
s32 func_0201943c(void);
s32 func_02019480(s32 a0);
