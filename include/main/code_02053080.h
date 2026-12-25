#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_02031cc4.h"

struct Unk02053080X;
struct Unk02053080Y;
struct Unk02053080Z;
struct Unk02053408Z;
struct Unk02053608X;
struct Unk02053608Y;
struct Unk02053608Z;
struct Unk020537e8V;
struct Unk020537e8Y;
struct Unk020537e8Z;
struct Unk020546d8T;
struct Unk020546d8V;
struct Unk02081d30B;
struct Unk020839e8;
struct Unk020bb258;
struct Unk020bb25a;
struct Unk020d34c4;
struct Unk0210bc6c;
struct Unk021110bc;

struct Unk02053080X {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 pad_04[1];
    /* 08 */ struct Unk0210bc6c *mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ struct Unk0210bc6c *mUnk_30;
    /* 34 */ struct Unk0210bc6c *mUnk_34;
};

struct Unk02053080Y {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x6];
};

struct Unk02053080Z {
    /* 00 */ u8 pad_00[0x26];
    /* 26 */ s16 mUnk_26;
};

struct Unk02053408Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[7];
    /* 20 */ s32 mUnk_20;
    /* 24 */ u16 mUnk_24;
    /* 26 */ u16 mUnk_26;
    /* 28 */ u16 mUnk_28;
};

struct Unk02053608Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk02053608X {
    /* 0 */ struct Unk02053608Z mUnk_00;
};

struct Unk02053608Y {
    /* 0 */ struct Unk02053608Z mUnk_00;
};

struct Unk020537e8V {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s16 mUnk_08[2];
};

struct Unk020537e8Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s16 mUnk_28;
    /* 2a */ s16 mUnk_2a;
    /* 2c */ s16 mUnk_2c;
    /* 2e */ s16 mUnk_2e;
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mUnk_32;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s16 mUnk_38;
    /* 3a */ s16 mUnk_3a;
    /* 3c */ s16 mUnk_3c;
};

struct Unk020537e8Z {
    /* 0 */ s32 pad_00[3];
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk020546d8T {
    /* 00 */ struct Unk0210bc6c *mUnk_00[10];
    /* 28 */ struct Unk0210bc6c *mUnk_28;
    /* 2c */ struct Unk0210bc6c *mUnk_2c;
    /* 30 */ struct Unk0210bc6c *mUnk_30;
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ struct Unk0210bc6c *mUnk_38;
    /* 3c */ s32 pad_3c[20];
    /* 8c */ struct Unk0210bc6c *mUnk_8c;
    /* 90 */ struct Unk0210bc6c *mUnk_90;
    /* 94 */ struct Unk0210bc6c *mUnk_94;
    /* 98 */ struct Unk0210bc6c *mUnk_98;
    /* 9c */ struct Unk0210bc6c *mUnk_9c;
    /* a0 */ s32 pad_a0[2];
    /* a8 */ struct Unk0210bc6c *mUnk_a8;
    /* ac */ s32 pad_ac[1];
    /* b0 */ struct Unk0210bc6c *mUnk_b0;
    /* b4 */ struct Unk020546d8V *mUnk_b4;
    /* b8 */ struct Unk0210bc6c *mUnk_b8;
    /* bc */ struct Unk0210bc6c *mUnk_bc;
};

struct Unk020546d8V {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ u8 pad_0a[0xa];
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
};

struct Unk020839e8 {
    /* 0 */ struct Unk02081d30B mUnk_00;
};

struct Unk020bb258 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x6];
};

struct Unk020bb25a {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x6];
};

struct Unk021110bc {
    /* 00 */ struct Unk0210bc6c *mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s16 mUnk_0c;
    /* 0e */ s16 mUnk_0e;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s16 mUnk_14;
    /* 16 */ u8 pad_16[0x2];
};

extern struct Unk02053608X data_020839cc;
extern struct Unk020839e8 data_020839e8;
extern struct Unk020bb258 data_020bb258[];
extern struct Unk020bb25a data_020bb25a[];
extern struct Unk02053080Y data_020bb25c[];
extern struct Unk020537e8V data_020bb704[];
extern struct Unk020d34c4 data_02110eb8;
extern struct Unk020d34c4 data_02110f20;
extern u8 data_02110f88[];
extern s32 data_02110ff0;
extern struct Unk020546d8T data_02110ffc;
extern struct Unk021110bc data_021110bc[];
extern struct Unk020d34c4 data_02111214;

void func_02053080(void);
s32 func_020533b8(void);
void func_020533d8(void);
void func_02053408(void);
void func_020534f0(void);
void func_02053524(void);
s32 func_02053608(void);
void func_02053674(void);
void func_020536b0(void);
u8 *func_02053788(u8 *a0, u8 *a1);
void func_02053794(u8 *a0, u8 *a1, s32 a2);
s32 func_020537a0(char *a0);
void func_020537ac(u8 *a0, u8 *a1);
u8 *func_020537b8(u8 *a0, u8 *a1);
void *func_020537c4(void *a0, s32 a1, s32 a2);
s32 func_020537d0(u16 *a0, u8 *a1, s32 a2);
void func_020537dc(void *a0, void *a1, s32 a2);
void func_020537e8(void);
