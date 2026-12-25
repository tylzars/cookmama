#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0206b714V;
struct Unk0206b714W;
struct Unk0206b714Y;
struct Unk0206b714Z;
struct Unk0206b854Y;
struct Unk0206b854Z;
struct Unk0206b8d4X;
struct Unk0206b8d4Y;
struct Unk0206b8d4Z;
struct Unk0206ba6cX;
struct Unk0206bc1cV;
struct Unk0206bc1cW;
struct Unk0206bc1cX;
struct Unk0206bc1cY;
struct Unk0206bc1cZ;
struct Unk0206bcf4X;
struct Unk0206bcf4Z;
struct Unk0206be8cX;
struct Unk0206be8cZ;
struct Unk0206c030V;
struct Unk0206c030W;
struct Unk0206c030X;
struct Unk0206c030Z;
struct Unk0206c124V;
struct Unk0206c124X;
struct Unk0206c124Y;
struct Unk0206c124Z;
struct Unk0206c1fcW;
struct Unk0206c1fcX;
struct Unk0206c2b8Z;
struct Unk0206c338Z;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk0206b714V {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
};

struct Unk0206b714W {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
    /* a */ u8 pad_0a[0x2];
};

struct Unk0206b714Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ struct Unk0206b714Z *mUnk_24;
};

struct Unk0206b714Z {
    /* 00 */ s32 pad_00[9];
    /* 24 */ void *mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk0206b854Y {
    /* 0 */ s32 mUnk_00[2];
};

struct Unk0206b854Z {
    /* 0 */ s32 mUnk_00[4];
};

struct Unk0206b8d4Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk0206b8d4X {
    /* 0 */ struct Unk0206b8d4Z mUnk_00;
};

struct Unk0206b8d4Y {
    /* 00 */ struct Unk0206b8d4Z mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

struct Unk0206ba6cX {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk0206bc1cX {
    /* 0 */ s32 pad_00[1];
};

struct Unk0206bc1cV {
    /* 00 */ struct Unk0206bc1cX mUnk_00[13];
    /* 34 */ struct Unk0206bc1cW *mUnk_34;
    /* 38 */ s32 pad_38[2];
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
    /* 48 */ u8 pad_48[0xe];
    /* 56 */ u16 mUnk_56;
};

struct Unk0206bc1cW {
    /* 0 */ s32 pad_00[2];
    /* 8 */ s16 mUnk_08;
};

struct Unk0206bc1cY {
    /* 00 */ s32 pad_00[2];
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 pad_0a[0x10];
    /* 1a */ u16 mUnk_1a;
};

struct Unk0206bc1cZ {
    /* 0 */ s32 pad_00[2];
    /* 8 */ u16 mUnk_08;
};

struct Unk0206bcf4X {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0206bcf4Z *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ struct Unk0210bc6c *mUnk_2c;
    /* 30 */ s32 pad_30[5];
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 pad_48[2];
    /* 50 */ u16 mUnk_50;
    /* 52 */ u16 mUnk_52;
    /* 54 */ u8 pad_54[0x2];
    /* 56 */ u16 mUnk_56;
};

struct Unk0206bcf4Z {
    /* 00 */ s32 pad_00[8];
    /* 20 */ s32 mUnk_20;
};

struct Unk0206be8cX {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0206be8cZ *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ s32 pad_24[1];
    /* 28 */ struct Unk0210bc6c *mUnk_28;
    /* 2c */ s32 pad_2c[6];
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 pad_48[2];
    /* 50 */ u16 mUnk_50;
    /* 52 */ u16 mUnk_52;
    /* 54 */ u8 pad_54[0x2];
    /* 56 */ u16 mUnk_56;
};

struct Unk0206be8cZ {
    /* 00 */ s32 pad_00[8];
    /* 20 */ s32 mUnk_20;
};

struct Unk0206c030V {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0206c030Z *mUnk_1c;
    /* 20 */ s32 pad_20[5];
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ struct Unk0206c030X *mUnk_38;
    /* 3c */ struct Unk0206c030W *mUnk_3c;
    /* 40 */ s32 pad_40[1];
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ u8 pad_50[0x6];
    /* 56 */ u16 mUnk_56;
};

struct Unk0206c030W {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 pad_0a[0x10];
    /* 1a */ u16 mUnk_1a;
};

struct Unk0206c030X {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 pad_0a[0x10];
    /* 1a */ u16 mUnk_1a;
};

struct Unk0206c030Z {
    /* 00 */ s32 pad_00[8];
    /* 20 */ s32 mUnk_20;
};

struct Unk0206c124V {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
    /* 8 */ s32 pad_08[1];
};

struct Unk0206c124X {
    /* 00 */ s32 pad_00[12];
    /* 30 */ struct Unk0206c124Z *mUnk_30;
    /* 34 */ s32 pad_34[1];
    /* 38 */ struct Unk0206c124Y *mUnk_38;
    /* 3c */ s32 pad_3c[2];
    /* 44 */ s32 mUnk_44;
    /* 48 */ u8 pad_48[0xe];
    /* 56 */ u16 mUnk_56;
};

struct Unk0206c124Y {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
};

struct Unk0206c124Z {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk0206c1fcW {
    /* 00 */ s32 pad_00[10];
    /* 28 */ struct Unk0210bc6c *mUnk_28;
    /* 2c */ struct Unk0210bc6c *mUnk_2c;
    /* 30 */ s32 pad_30[2];
    /* 38 */ struct Unk0206c1fcX *mUnk_38;
    /* 3c */ s32 pad_3c[2];
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ u8 pad_50[0x6];
    /* 56 */ u16 mUnk_56;
};

struct Unk0206c1fcX {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 pad_0a[0x10];
    /* 1a */ u16 mUnk_1a;
};

struct Unk0206c2b8Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[11];
    /* 40 */ s32 mUnk_40;
    /* 44 */ u8 pad_44[0x12];
    /* 56 */ u16 mUnk_56;
};

struct Unk0206c338Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[15];
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 pad_48[2];
    /* 50 */ u16 mUnk_50;
    /* 52 */ u8 pad_52[0x4];
    /* 56 */ u16 mUnk_56;
};

extern struct Unk0206b714V data_0208486c;
extern struct Unk0206b8d4X data_02084878;
extern u8 data_02084894[];
extern s32 (*data_020beb1c[])();
extern u8 data_021134b8[];
extern s32 (*data_02113520)();
extern struct Unk020d34c4 data_021135f4;

void func_0206b714(void);
void func_0206b820(void);
void func_0206b854(void);
s32 func_0206b8d4(void);
void func_0206b95c(void);
void func_0206b978(void);
void func_0206b9b4(void);
void func_0206ba5c(s32 a0);
void func_0206ba6c(void);
void func_0206bb90(void);
void func_0206bc10(void);
void func_0206bc1c(void);
void func_0206bcf4(void);
void func_0206be8c(void);
void func_0206c030(void);
void func_0206c124(void);
void func_0206c1fc(void);
void func_0206c2b8(void);
void func_0206c338(void);
void func_0206c3a4(void);
