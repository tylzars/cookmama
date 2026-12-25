#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0202f35c;
struct Unk020552c0Z;
struct Unk020553c0Y;
struct Unk0205da78Y;
struct Unk0205da78Z;
struct Unk0205dc10V;
struct Unk0205dc10X;
struct Unk0205dc10Y;
struct Unk0205dc10Z;
struct Unk0205dd04W;
struct Unk0205dd04X;
struct Unk0205dd04Y;
struct Unk0205dd04Z;
struct Unk0205ddacZ;
struct Unk0205de58Z;
struct Unk0205df24Y;
struct Unk0205df24Z;
struct Unk0205df50Y;
struct Unk0205dfc4X;
struct Unk0205e204Y;
struct Unk0205e204Z;
struct Unk0205e284X;
struct Unk0205e284Y;
struct Unk0205e284Z;
struct Unk0205e40cZ;
struct Unk0205e4d8Y;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk0205da78Y {
    /* 00 */ s32 pad_00[12];
    /* 30 */ struct Unk0205da78Z *mUnk_30;
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ struct Unk0210bc6c *mUnk_38;
    /* 3c */ s32 pad_3c[2];
    /* 44 */ s32 mUnk_44;
    /* 48 */ u16 mUnk_48;
    /* 4a */ u16 mUnk_4a;
    /* 4c */ u8 pad_4c[0x2];
    /* 4e */ u16 mUnk_4e;
};

struct Unk0205da78Z {
    /* 00 */ s32 pad_00[8];
    /* 20 */ s32 mUnk_20;
};

struct Unk0205dc10V {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
    /* 8 */ s32 pad_08[1];
};

struct Unk0205dc10X {
    /* 00 */ s32 pad_00[12];
    /* 30 */ struct Unk0202f35c *mUnk_30;
    /* 34 */ s32 pad_34[1];
    /* 38 */ struct Unk0205dc10Z *mUnk_38;
    /* 3c */ struct Unk0205dc10Y *mUnk_3c;
    /* 40 */ s32 pad_40[1];
    /* 44 */ s32 mUnk_44;
    /* 48 */ u8 pad_48[0x6];
    /* 4e */ u16 mUnk_4e;
};

struct Unk0205dc10Y {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 pad_0a[0x10];
    /* 1a */ u16 mUnk_1a;
};

struct Unk0205dc10Z {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk0205dd04W {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0205dd04Z *mUnk_1c[6];
    /* 34 */ struct Unk0205dd04Y *mUnk_34;
    /* 38 */ s32 pad_38[1];
    /* 3c */ struct Unk0205dd04X *mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
    /* 48 */ u8 pad_48[0x6];
    /* 4e */ u16 mUnk_4e;
};

struct Unk0205dd04X {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 pad_0a[0x10];
    /* 1a */ u16 mUnk_1a;
};

struct Unk0205dd04Y {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk0205dd04Z {
    /* 00 */ s32 pad_00[7];
    /* 1c */ void *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mUnk_24;
};

struct Unk0205ddacZ {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[11];
    /* 40 */ s32 mUnk_40;
    /* 44 */ u8 pad_44[0xa];
    /* 4e */ u16 mUnk_4e;
};

struct Unk0205de58Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[15];
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
    /* 48 */ u16 mUnk_48;
    /* 4a */ u8 pad_4a[0x4];
    /* 4e */ u16 mUnk_4e;
};

struct Unk0205df24Y {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0205df24Z *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mUnk_24;
};

struct Unk0205df24Z {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk0205df50Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk020553c0Y *mUnk_1c;
    /* 20 */ s32 mUnk_20;
};

struct Unk0205dfc4X {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0202f35c *mUnk_1c[6];
    /* 34 */ struct Unk020552c0Z *mUnk_34;
    /* 38 */ struct Unk020552c0Z *mUnk_38;
    /* 3c */ struct Unk020552c0Z *mUnk_3c;
};

struct Unk0205e204Y {
    /* 0 */ s32 mUnk_00[2];
};

struct Unk0205e204Z {
    /* 0 */ s32 mUnk_00[4];
};

struct Unk0205e284Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk0205e284X {
    /* 0 */ struct Unk0205e284Z mUnk_00;
};

struct Unk0205e284Y {
    /* 00 */ struct Unk0205e284Z mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

struct Unk0205e40cZ {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[17];
    /* 58 */ s32 mUnk_58;
    /* 5c */ s32 mUnk_5c;
    /* 60 */ s32 mUnk_60;
};

struct Unk0205e4d8Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ s32 pad_20[15];
    /* 5c */ s32 mUnk_5c;
};

extern struct Unk0205e284X data_02084070;
extern u8 data_0208408c[];
extern s32 (*data_020bc9d0[])();
extern s32 (*data_02111f68)();
extern struct Unk020d34c4 data_02111f6c;
extern u8 data_0211203c[];
extern u8 data_021120a4[];
extern s32 (*data_02112110)();

void func_0205d8ec(void);
void func_0205da78(void);
void func_0205dc10(void);
void func_0205dd04(void);
void func_0205ddac(void);
void func_0205de58(void);
void func_0205def4(void);
void func_0205df24(void);
void func_0205df50(void);
void func_0205dfc4(void);
void func_0205e160(void);
void func_0205e1d0(void);
void func_0205e204(void);
s32 func_0205e284(void);
void func_0205e30c(void);
void func_0205e328(void);
void func_0205e364(void);
void func_0205e40c(void);
void func_0205e4d8(void);
