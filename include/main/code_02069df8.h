#pragma once

#include "types.h"
#include "main/code_0201c690.h"

struct Unk02025f2cZ;
struct Unk02067af4Z;
struct Unk0206a15cX;
struct Unk0206a15cY;
struct Unk0206a430Z;
struct Unk0206a518X;
struct Unk0206a518Y;
struct Unk0206a518Z;
struct Unk0206a6a4Y;
struct Unk0206a7b8Z;
struct Unk0206a8a0X;
struct Unk0206a904X;
struct Unk0206a904Y;
struct Unk0206a904Z;
struct Unk0208481c;
struct Unk0210bc6c;

struct Unk0206a15cX {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk0206a15cY {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 pad_34[1];
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
};

struct Unk0206a430Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[12];
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
};

struct Unk0206a518X {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk0206a518Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ struct Unk0206a518Z *mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 pad_30[2];
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 pad_44[1];
    /* 48 */ s32 mUnk_48;
};

struct Unk0206a518Z {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mUnk_06;
    /* 8 */ s16 mUnk_08;
};

struct Unk0206a6a4Y {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk02067af4Z *mUnk_1c;
    /* 20 */ struct Unk02067af4Z *mUnk_20;
    /* 24 */ struct Unk02067af4Z *mUnk_24;
};

struct Unk0206a7b8Z {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
    /* a */ u8 pad_0a[0x2];
};

struct Unk0206a8a0X {
    /* 0 */ struct Unk02025f2cZ mUnk_00;
};

struct Unk0206a904Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk0206a904X {
    /* 0 */ struct Unk0206a904Z mUnk_00;
};

struct Unk0206a904Y {
    /* 00 */ struct Unk0206a904Z mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

struct Unk0208481c {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
};

extern struct Unk0208481c data_0208481c;
extern struct Unk0206a904X data_02084828;
extern struct Unk0206a8a0X data_02084844;
extern s32 (*data_021132a8)();
extern u8 data_02113314[];

void func_02069df8(void);
void func_0206a15c(void);
void func_0206a430(void);
void func_0206a518(void);
void func_0206a668(void);
void func_0206a6a4(void);
void func_0206a7b8(void);
void func_0206a86c(void);
void func_0206a8a0(void);
s32 func_0206a904(void);
void func_0206a98c(void);
void func_0206a9a8(void);
void func_0206a9e4(void);
