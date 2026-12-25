#pragma once

#include "types.h"
#include "main/code_0201a04c.h"

struct Unk0202add4;
struct Unk0202ae20;
struct Unk0202b220Z;
struct Unk0202b464;
struct Unk0202b4b8W;
struct Unk0202b4b8X;
struct Unk0202b4b8Y;
struct Unk0202b4b8Z;
struct Unk0202b694Z;
struct Unk0206dd7c;
struct Unk0207754c;
struct Unk02078a18D;
struct Unk0207b900;
struct Unk0207ba00;
struct Unk0207c53c;
struct Unk0210bc6c;
struct Unk0210c0bc;

struct Unk0202b220Z {
    /* 0 */ struct Unk0206dd7c *mUnk_00;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u8 pad_06[0x26];
};

struct Unk0202b464 {
    /* 00 */ s32 pad_00[6];
    /* 18 */ u16 mUnk_18;
    /* 1a */ u8 pad_1a[0x2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk0202b4b8W {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 pad_04[2];
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ u8 pad_10[0xa];
    /* 1a */ u16 mUnk_1a;
    /* 1c */ s32 pad_1c[1];
    /* 20 */ struct Unk0202b4b8Y *mUnk_20;
    /* 24 */ struct Unk0202b4b8X *mUnk_24;
};

struct Unk0202b4b8X {
    /* 00 */ u8 pad_00[0xb];
    /* 0b */ u8 mUnk_0b;
    /* 0c */ struct Unk0202b4b8Z *mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u16 mUnk_18;
    /* 1a */ u16 mUnk_1a;
    /* 1c */ s32 pad_1c[4];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
};

struct Unk0202b4b8Z {
    /* 0 */ s32 pad_00[1];
};

struct Unk0202b4b8Y {
    /* 00 */ s32 pad_00[10];
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 pad_2c[2];
    /* 34 */ struct Unk0202b4b8Z mUnk_34;
    /* 38 */ s32 pad_38[7];
    /* 54 */ s32 mUnk_54;
};

struct Unk0202b694Z {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 pad_08[1];
};

struct Unk02078a18D {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
};

struct Unk0207b900 {
    /* 00 */ u8 pad_00[0x24];
    /* 24 */ s32 mUnk_24;
};

struct Unk0207ba00 {
    /* 0 */ u8 pad_00[0x8];
    /* 8 */ u8 *mUnk_08;
    /* c */ u8 *mUnk_0c;
};

struct Unk0207c53c {
    /* 0 */ s16 mUnk_00[2];
};

struct Unk0210c0bc {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ s32 pad_0c[2];
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
    /* 18 */ u8 pad_18[0x2];
    /* 1a */ u16 mUnk_1a;
    /* 1c */ s32 pad_1c[2];
    /* 24 */ struct Unk0202b464 *mUnk_24;
};

extern struct Unk0207c53c data_0207c53c[];
extern u8 data_020afa44[];
extern u8 data_020afa48[];
extern s32 data_020d5290;
extern void *data_020d5294;
extern struct Unk0206dd7c *data_020d5298;
extern void *data_020d529c;
extern u8 data_020d52a0[];
extern u8 data_020d569c[];
extern u8 data_020d56a0[];
extern u8 data_020d5e9c[];
extern u8 data_020d5ea0[];
extern struct Unk0206dd7c data_020db2a0[];
extern u8 data_020e0aa0[];
extern u8 data_021009dc[];
extern u8 data_02100a74[];
extern u8 data_02100b0c[];

void func_0202ae20(struct Unk0202ae20 *a0, struct Unk0202add4 *a1);
void func_0202afa0(s32 a0, s32 a1, s32 a2);
struct Unk0210bc6c *func_0202b004(struct Unk0210bc6c *a0, s32 a1, s32 a2, s32 a3);
struct Unk0210bc6c *func_0202b014();
void *func_0202b024();
void func_0202b0f0(void);
s32 func_0202b148(s32 a0);
struct Unk0206dd7c *func_0202b1a0(struct Unk0206dd7c **a0);
struct Unk0206dd7c *func_0202b220(s32 a0);
void func_0202b284(s32 a0);
void func_0202b2e8(void);
void *func_0202b33c(void *a0);
struct Unk0207754c *func_0202b364(void);
s32 func_0202b3a4(void);
void func_0202b3d0(s32 *a0);
struct Unk0202b4b8X *func_0202b3f8(void);
void func_0202b438(void);
void func_0202b464(struct Unk0210c0bc *a0, s32 a1, s32 a2, s32 a3, u16 a4);
void func_0202b4b8(struct Unk0202b4b8W *a0);
void func_0202b544(struct Unk0206dd7c *a0);
s32 func_0202b5ec(struct Unk0210bc6c *a0);
void func_0202b634(struct Unk0210bc6c *a0);
void func_0202b694(s32 a0, u8 *a1, struct Unk0210bc6c *a2);
void func_0202b910(void);
void func_0202b95c(void);
void func_0202b9b0(void);
void func_0202ba04(void);
void func_0202ba58(s32 a0, s32 a1);
void func_0202bab0(s32 a0, s32 a1);
