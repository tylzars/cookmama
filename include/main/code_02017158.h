#pragma once

#include "types.h"

struct Unk02017360;
struct Unk02017434;
struct Unk020175e4;
struct Unk020177bc;
struct Unk0201790c;
struct Unk0201790cY;
struct Unk0201790cZ;
struct Unk02017b00;
struct Unk02017b34Z;
struct Unk020c62e0;
struct Unk020c6880;

struct Unk02017360 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
};

struct Unk02017434 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
    /* 4 */ u8 pad_04[0x4];
    /* 8 */ u16 mUnk_08;
};

struct Unk020175e4 {
    /* 00 */ u8 pad_00[0x2];
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u8 pad_06[0x6];
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u16 mUnk_12;
};

struct Unk020177bc {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
};

struct Unk0201790c {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
    /* 4 */ u8 pad_04[0x4];
    /* 8 */ u16 mUnk_08;
    /* a */ u16 mUnk_0a;
};

struct Unk0201790cY {
    /* 00 */ s32 pad_00[5];
    /* 14 */ u16 mUnk_14;
    /* 16 */ u8 pad_16[0x3a];
};

struct Unk0201790cZ {
    /* 0 */ u8 pad_00[0x1];
    /* 1 */ u8 mUnk_01;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk02017b00 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
};

struct Unk02017b34Z {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u8 pad_06[0x2];
};

struct Unk020c62e0 {
    /* 00 */ u8 pad_00[0x8];
    /* 08 */ s32 mUnk_08;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u8 pad_0e[0xa];
    /* 18 */ u16 mUnk_18;
    /* 1a */ u8 pad_1a[0x18];
    /* 32 */ u16 mUnk_32;
};

struct Unk020c6880 {
    /* 0 */ u16 mUnk_00[256];
};

extern u16 data_020c6260;
extern u16 data_020c6268;
extern u32 data_020c6270;
extern struct Unk020c62e0 data_020c62e0;
extern u8 data_020c63c4[];
extern u8 data_020c6410[];
extern u8 data_020c6480[];
extern u8 data_020c6680[];
extern struct Unk020c6880 data_020c6880[];

s32 func_02017158(void);
void func_02017294(void);
s32 func_02017334(void);
void func_02017360(struct Unk02017360 *a0);
void func_02017434(struct Unk02017434 *a0);
void func_020175e4(struct Unk020175e4 *a0);
void func_02017648(u32 a0, s32 a1, s32 a2);
void func_020177bc(struct Unk020177bc *a0);
void func_0201790c(struct Unk0201790c *a0);
void func_02017b00(struct Unk02017b00 *a0);
s32 func_02017b34(void);
void func_02017c34(s32 a0);
s32 func_02017c70(u16 a0);
s32 func_02017d4c(s32 a0);
