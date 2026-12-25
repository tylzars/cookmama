#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk0206491cX;
struct Unk020649d0X;
struct Unk020649d0Y;
struct Unk020649d0Z;
struct Unk02064b8cX;
struct Unk02064d30X;
struct Unk02064d30Y;
struct Unk02064fa4X;
struct Unk02064fa4Y;
struct Unk02064fa4Z;
struct Unk020651b4X;
struct Unk020651b4Y;
struct Unk02065420Z;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk0206491cX {
    /* 0 */ struct Unk020226d0 mUnk_00[2];
};

struct Unk020649d0Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk020649d0X {
    /* 0 */ struct Unk020649d0Z mUnk_00;
};

struct Unk020649d0Y {
    /* 00 */ struct Unk020649d0Z mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

struct Unk02064b8cX {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk02064d30X {
    /* 00 */ s32 pad_00[13];
    /* 34 */ struct Unk02064d30Y *mUnk_34;
    /* 38 */ s32 pad_38[3];
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 pad_4c[1];
    /* 50 */ u16 mUnk_50;
    /* 52 */ u8 pad_52[0x6];
    /* 58 */ s32 mUnk_58;
};

struct Unk02064d30Y {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ u8 pad_0a[0x6];
    /* 10 */ u16 mUnk_10;
    /* 12 */ u8 pad_12[0x8];
    /* 1a */ u16 mUnk_1a;
};

struct Unk02064fa4X {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk02064fa4Z *mUnk_1c[7];
    /* 38 */ struct Unk02064fa4Y *mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 pad_40[1];
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 pad_48[1];
    /* 4c */ s32 mUnk_4c;
    /* 50 */ s32 pad_50[2];
    /* 58 */ s32 mUnk_58;
};

struct Unk02064fa4Y {
    /* 00 */ s32 pad_00[8];
    /* 20 */ s32 mUnk_20;
};

struct Unk02064fa4Z {
    /* 00 */ s32 pad_00[2];
    /* 08 */ s16 mUnk_08;
    /* 0a */ u8 pad_0a[0x10];
    /* 1a */ u16 mUnk_1a;
};

struct Unk020651b4X {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ s32 pad_24[5];
    /* 38 */ struct Unk020651b4Y *mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 pad_48[2];
    /* 50 */ u16 mUnk_50;
    /* 52 */ u8 pad_52[0x6];
    /* 58 */ s32 mUnk_58;
};

struct Unk020651b4Y {
    /* 00 */ s32 pad_00[8];
    /* 20 */ s32 mUnk_20;
};

struct Unk02065420Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[16];
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 mUnk_58;
    /* 5c */ s32 mUnk_5c;
};

extern struct Unk020649d0X data_02084490;
extern struct Unk0206491cX data_020844ac;
extern u8 data_02112a64[];
extern s32 (*data_02112acc)();
extern s32 data_02112ad0;
extern struct Unk020d34c4 data_02112ad4;
extern struct Unk020d34c4 data_02112b3c;

void func_02064878(void);
void func_020648e8(void);
void func_0206491c(void);
s32 func_020649d0(void);
void func_02064a58(void);
void func_02064a74(void);
void func_02064ab0(void);
void func_02064b7c(s32 a0);
void func_02064b8c(void);
void func_02064cc0(void);
void func_02064d30(void);
void func_02064fa4(void);
s32 func_02065170(s32 a0, s32 a1);
void func_020651b4(void);
void func_02065420(void);
