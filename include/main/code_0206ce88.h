#pragma once

#include "types.h"

struct Unk0202f35c;
struct Unk0206ce88X;
struct Unk0206d3c4Z;
struct Unk0206d580;
struct Unk0206d60cY;
struct Unk0206d60cZ;
struct Unk0206d6a4X;
struct Unk0206d6a4Y;
struct Unk0206d6a4Z;
struct Unk0206da04;
struct Unk0206da44;
struct Unk0206dd7c;
struct Unk020849fc;
struct Unk020849fcB;
struct Unk0210bc6c;
struct Unk02113804;
struct Unk02113844B;

struct Unk0206ce88X {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210bc6c *mUnk_1c[1];
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ s32 pad_24[18];
    /* 6c */ s32 mUnk_6c;
    /* 70 */ s32 mUnk_70;
    /* 74 */ s32 mUnk_74;
};

struct Unk020849fcB {
    /* 0 */ u8 pad_00[0x4];
    /* 4 */ s32 mUnk_04;
    /* 8 */ u8 pad_08[0x4];
    /* c */ s32 mUnk_0c;
};

struct Unk0206d3c4Z {
    /* 00 */ struct Unk020849fcB mUnk_00;
    /* 10 */ s32 pad_10[6];
};

struct Unk0206d580 {
    /* 00 */ u8 pad_00[0x20];
    /* 20 */ s32 mUnk_20;
};

struct Unk0206d60cY {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0206d60cZ *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mUnk_24;
};

struct Unk0206d60cZ {
    /* 0 */ s32 pad_00[3];
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk0206d6a4X {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk0206d6a4Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0206d6a4Z *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s32 mUnk_2c;
};

struct Unk0206d6a4Z {
    /* 0 */ s32 pad_00[3];
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk0206da04 {
    /* 00 */ u8 pad_00[0x20];
    /* 20 */ u8 mUnk_20[0xc];
    /* 2c */ s32 mUnk_2c;
};

struct Unk0206da44 {
    /* 00 */ u8 pad_00[0x20];
    /* 20 */ u8 mUnk_20[0xc];
    /* 2c */ s32 mUnk_2c;
};

struct Unk020849fc {
    /* 0 */ struct Unk020849fcB mUnk_00;
};

struct Unk02113844B {
    /* 00 */ s32 pad_00[5];
    /* 14 */ s32 (*mUnk_14)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ void *mUnk_1c;
    /* 20 */ struct Unk0206dd7c *mUnk_20;
    /* 24 */ struct Unk02113844B **mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
};

extern struct Unk020849fc data_020849fc;
extern s32 data_020bedb8;
extern u8 data_020bee5c[];
extern u8 data_020bee70[];
extern u8 data_020bee84[];
extern struct Unk0202f35c *data_02113798;
extern u8 data_0211379c[];
extern struct Unk02113804 *data_02113804[];
extern struct Unk02113844B *data_02113844[];
extern u8 data_0211386c[];

s32 func_0206ce88(void);
void func_0206d0bc(void);
void func_0206d0c0(void);
void func_0206d384(void);
void func_0206d3b0(void);
void func_0206d3c4(s32 a0);
void func_0206d4c8(void);
void func_0206d4f0(s32 a0, s32 a1, s32 a2);
void func_0206d550(s32 a0, s32 a1);
void func_0206d580(struct Unk0206d580 *a0);
void func_0206d598(void);
void func_0206d60c(void);
void func_0206d6a4(void);
void func_0206d734(void);
void func_0206d76c(s32 a0);
void func_0206d788(s32 a0);
s32 func_0206d7c8(void);
s32 func_0206d878(s32 a0);
void func_0206d8ac(s32 a0, void *a1, s32 a2, s32 a3, s32 a4);
struct Unk02113804 *func_0206d8e0(s32 a0, void *a1, s32 a2, s32 a3, s32 a4);
void func_0206d914(s32 a0, void *a1, s32 a2, s32 a3, s32 a4);
void func_0206da04(struct Unk0206da04 *a0);
void func_0206da44(struct Unk0206da44 *a0);
