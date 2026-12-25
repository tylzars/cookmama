#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_02031cc4.h"

struct Unk02038748W;
struct Unk02038748Z;
struct Unk020389a0X;
struct Unk02038cd4Z;
struct Unk02038e60Z;
struct Unk02038f70Z;
struct Unk020390acZ;
struct Unk02039284Z;
struct Unk02039d00;
struct Unk02081d30B;
struct Unk02082284;
struct Unk020b5eb2;
struct Unk020b6438;
struct Unk020b6648;
struct Unk020d34c4;
struct Unk0210bc6c;
struct Unk0210ca5c;
struct Unk0210cc2c;
struct Unk0210cc34;

struct Unk02038748W {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
    /* 4 */ s16 mUnk_04;
    /* 6 */ s16 mUnk_06;
};

struct Unk02038748Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mUnk_24;
};

struct Unk020389a0X {
    /* 00 */ struct Unk0210bc6c *mUnk_00[7];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
};

struct Unk02038cd4Z {
    /* 0 */ s32 mUnk_00[14];
};

struct Unk02038e60Z {
    /* 00 */ s32 pad_00[10];
    /* 28 */ s32 mUnk_28;
};

struct Unk02038f70Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[14];
    /* 3c */ s16 mUnk_3c;
};

struct Unk020390acZ {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s16 mUnk_34;
    /* 36 */ u8 pad_36[0x4];
    /* 3a */ s16 mUnk_3a;
    /* 3c */ s16 mUnk_3c;
};

struct Unk02039284Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[9];
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
};

struct Unk02039d00 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
};

struct Unk02082284 {
    /* 0 */ struct Unk02081d30B mUnk_00;
};

struct Unk020b5eb2 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x6];
};

struct Unk020b6438 {
    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
    /* 04 */ s16 mUnk_04[2];
    /* 08 */ s16 mUnk_08[2];
    /* 0c */ s16 mUnk_0c[2];
    /* 10 */ s16 mUnk_10;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ s32 mUnk_14;
};

struct Unk020b6648 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04[1];
    /* 08 */ u8 pad_08[0x24];
    /* 2c */ struct Unk02039d00 mUnk_2c[1];
    /* 30 */ u8 pad_30[0x24];
};

struct Unk0210ca5c {
    /* 00 */ struct Unk0210bc6c *mUnk_00[7];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
};

struct Unk0210cc2c {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u16 mUnk_02[1];
};

struct Unk0210cc34 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
    /* 4 */ s16 mUnk_04;
    /* 6 */ s16 mUnk_06;
};

extern u8 data_0208224c[];
extern struct Unk02082284 data_02082284;
extern u8 data_020b5eac[];
extern u8 data_020b5eae[];
extern u8 data_020b5eb0[];
extern struct Unk020b5eb2 data_020b5eb2[];
extern u8 data_020b60e4[];
extern s32 data_0210ca50;
extern struct Unk02038748W data_0210ca54;
extern struct Unk020d34c4 data_0210cae8;
extern struct Unk020d34c4 data_0210cb50;
extern u8 data_0210cbb8[];
extern struct Unk020b6438 *data_0210cc20;
extern struct Unk020b6648 *data_0210cc24;
extern s32 data_0210cc28;
extern struct Unk0210cc2c data_0210cc2c;
extern struct Unk0210cc34 data_0210cc34;
extern struct Unk0210bc6c *data_0210cc3c[0x1b];
extern struct Unk020d34c4 data_0210ce48;

void func_02038748(void);
void func_020389a0(void);
s32 func_02038b48(void);
void func_02038b5c(void);
void func_02038b8c(void);
void func_02038c04(void);
void func_02038c38(void);
s32 func_02038cd4(void);
void func_02038d7c(void);
void func_02038db8(void);
void func_02038e60(s32 a0);
void func_02038f70(void);
void func_02038fa8(void);
void func_02038fdc(void);
void func_020390ac(void);
void func_02039284(void);
