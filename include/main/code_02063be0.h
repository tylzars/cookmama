#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0202f35c;
struct Unk020552c0Z;
struct Unk020553c0Y;
struct Unk02063be0Y;
struct Unk02063c4cY;
struct Unk02063c4cZ;
struct Unk0206425cX;
struct Unk020643b8Y;
struct Unk020643b8Z;
struct Unk02064454X;
struct Unk02064454Y;
struct Unk02064454Z;
struct Unk020644e0Z;
struct Unk0206458cZ;
struct Unk02064668Y;
struct Unk020646ecX;
struct Unk020d34c4;

struct Unk02063be0Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk020553c0Y *mUnk_1c;
    /* 20 */ s32 pad_20[2];
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
};

struct Unk02063c4cY {
    /* 00 */ s32 pad_00[12];
    /* 30 */ struct Unk02063c4cZ *mUnk_30;
    /* 34 */ s32 pad_34[12];
    /* 64 */ s32 mUnk_64;
    /* 68 */ u16 mUnk_68;
    /* 6a */ u16 mUnk_6a;
    /* 6c */ u16 mUnk_6c;
    /* 6e */ u16 mUnk_6e;
    /* 70 */ u16 mUnk_70;
};

struct Unk02063c4cZ {
    /* 00 */ s32 pad_00[8];
    /* 20 */ s32 mUnk_20;
};

struct Unk0206425cX {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk020643b8Y {
    /* 00 */ s32 pad_00[12];
    /* 30 */ struct Unk0202f35c *mUnk_30;
    /* 34 */ s32 pad_34[9];
    /* 58 */ struct Unk020643b8Z *mUnk_58;
    /* 5c */ void *mUnk_5c;
    /* 60 */ s32 pad_60[1];
    /* 64 */ s32 mUnk_64;
    /* 68 */ s32 pad_68[2];
    /* 70 */ u16 mUnk_70;
};

struct Unk020643b8Z {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk02064454X {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk02064454Z *mUnk_1c[14];
    /* 54 */ struct Unk02064454Y *mUnk_54;
    /* 58 */ s32 pad_58[2];
    /* 60 */ s32 mUnk_60;
    /* 64 */ s32 mUnk_64;
    /* 68 */ s32 pad_68[2];
    /* 70 */ u16 mUnk_70;
};

struct Unk02064454Y {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk02064454Z {
    /* 00 */ s32 pad_00[7];
    /* 1c */ void *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mUnk_24;
};

struct Unk020644e0Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[19];
    /* 60 */ s32 mUnk_60;
    /* 64 */ s32 pad_64[3];
    /* 70 */ u16 mUnk_70;
};

struct Unk0206458cZ {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[23];
    /* 60 */ s32 mUnk_60;
    /* 64 */ s32 mUnk_64;
    /* 68 */ s32 pad_68[2];
    /* 70 */ u16 mUnk_70;
};

struct Unk02064668Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[4];
    /* 14 */ s32 (*mUnk_14)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ struct Unk020553c0Y *mUnk_1c;
    /* 20 */ s32 mUnk_20;
};

struct Unk020646ecX {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0202f35c *mUnk_1c[14];
    /* 54 */ struct Unk020552c0Z *mUnk_54;
    /* 58 */ struct Unk020552c0Z *mUnk_58;
    /* 5c */ struct Unk020552c0Z *mUnk_5c;
};

extern s32 (*data_020bd638[])();
extern s32 (*data_0211298c)();
extern struct Unk020d34c4 data_021129fc;

void func_02063be0(void);
void func_02063c4c(void);
void func_02063f5c(void);
void func_0206424c(s32 a0);
void func_0206425c(void);
void func_02064344(void);
void func_020643b8(void);
void func_02064454(void);
void func_020644e0(void);
void func_0206458c(void);
void func_020645fc(void);
void func_0206462c(s32 a0);
void func_0206463c(void);
void func_02064668(void);
void func_020646ec(void);
