#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk020553c0Y;
struct Unk02060ab8Y;
struct Unk02060d5cY;
struct Unk02060de0Z;
struct Unk02060f74Z;
struct Unk02060fd0V;
struct Unk02060fd0W;
struct Unk02061218Y;
struct Unk020612c8W;
struct Unk020612c8X;
struct Unk020612c8Y;
struct Unk020612c8Z;
struct Unk02061374W;
struct Unk02061374X;
struct Unk02061374Y;
struct Unk02061374Z;
struct Unk020613f4X;
struct Unk020613f4Y;
struct Unk020613f4Z;
struct Unk020614ecV;
struct Unk020614ecW;
struct Unk020614ecX;
struct Unk020614ecY;
struct Unk020614ecZ;
struct Unk02061590V;
struct Unk02061590W;
struct Unk02061590X;
struct Unk02061590Y;
struct Unk02061590Z;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk02060ab8Y {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk020553c0Y *mUnk_1c;
    /* 20 */ struct Unk020553c0Y *mUnk_20;
};

struct Unk02060d5cY {
    /* 0 */ struct Unk020226d0 mUnk_00[3];
};

struct Unk02060de0Z {
    /* 0 */ s32 mUnk_00[14];
};

struct Unk02060f74Z {
    /* 00 */ s32 pad_00[10];
    /* 28 */ u16 mUnk_28;
    /* 2a */ u16 mUnk_2a;
    /* 2c */ s32 pad_2c[1];
    /* 30 */ s32 mUnk_30;
};

struct Unk02060fd0V {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ struct Unk02060fd0W *mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
};

struct Unk02060fd0W {
    /* 00 */ s32 pad_00[8];
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[4];
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
};

struct Unk02061218Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk020553c0Y *mUnk_1c[3];
};

struct Unk020612c8W {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk020612c8Z *mUnk_1c;
    /* 20 */ struct Unk020612c8Y *mUnk_20;
    /* 24 */ struct Unk020612c8X *mUnk_24;
    /* 28 */ s32 pad_28[5];
    /* 3c */ s32 mUnk_3c;
};

struct Unk020612c8X {
    /* 00 */ s32 pad_00[16];
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 pad_44[1];
    /* 48 */ s32 mUnk_48;
};

struct Unk020612c8Y {
    /* 00 */ s32 pad_00[2];
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 pad_0a[0x10];
    /* 1a */ u16 mUnk_1a;
};

struct Unk020612c8Z {
    /* 00 */ s32 pad_00[2];
    /* 08 */ s16 mUnk_08;
    /* 0a */ u8 pad_0a[0x10];
    /* 1a */ u16 mUnk_1a;
};

struct Unk02061374W {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk02061374Z *mUnk_1c;
    /* 20 */ struct Unk02061374Y *mUnk_20;
    /* 24 */ struct Unk02061374X *mUnk_24;
};

struct Unk02061374X {
    /* 00 */ s32 pad_00[11];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 pad_30[3];
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 pad_40[2];
    /* 48 */ s32 mUnk_48;
};

struct Unk02061374Y {
    /* 0 */ u8 pad_00[0xa];
    /* a */ u16 mUnk_0a;
};

struct Unk02061374Z {
    /* 0 */ u8 pad_00[0xa];
    /* a */ u16 mUnk_0a;
};

struct Unk020613f4X {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk020613f4Z *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ struct Unk020613f4Y *mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
};

struct Unk020613f4Y {
    /* 00 */ s32 pad_00[11];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 pad_30[6];
    /* 48 */ s32 mUnk_48;
};

struct Unk020613f4Z {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
};

struct Unk020614ecV {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk020614ecW {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk020614ecZ *mUnk_1c;
    /* 20 */ struct Unk020614ecY *mUnk_20;
    /* 24 */ struct Unk020614ecX *mUnk_24;
    /* 28 */ s32 pad_28[4];
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
};

struct Unk020614ecX {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 mUnk_24;
};

struct Unk020614ecY {
    /* 0 */ s32 pad_00[2];
    /* 8 */ u16 mUnk_08;
};

struct Unk020614ecZ {
    /* 0 */ s32 pad_00[2];
    /* 8 */ s16 mUnk_08;
};

struct Unk02061590V {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk02061590W {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk02061590Z *mUnk_1c;
    /* 20 */ struct Unk02061590Y *mUnk_20;
    /* 24 */ struct Unk02061590X *mUnk_24;
    /* 28 */ s32 pad_28[4];
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
};

struct Unk02061590X {
    /* 00 */ s32 pad_00[12];
    /* 30 */ s32 mUnk_30;
};

struct Unk02061590Y {
    /* 0 */ s32 pad_00[2];
    /* 8 */ u16 mUnk_08;
};

struct Unk02061590Z {
    /* 0 */ s32 pad_00[2];
    /* 8 */ s16 mUnk_08;
};

extern u8 data_02084230[];
extern struct Unk02060d5cY data_02084268;
extern u8 data_020bd024[];
extern u8 data_02112460[];
extern u8 data_021124c8[];
extern u8 data_02112530[];
extern struct Unk020d34c4 data_021125dc;

void func_02060ab8(void);
void func_02060ccc(void);
void func_02060d28(void);
void func_02060d5c(void);
s32 func_02060de0(void);
void func_02060e88(void);
void func_02060ea4(void);
void func_02060ee0(void);
void func_02060f74(void);
void func_02060fd0(void);
void func_02061218(void);
void func_020612bc(void);
void func_020612c8(void);
void func_02061374(void);
void func_020613f4(void);
void func_020614ec(void);
void func_02061590(void);
