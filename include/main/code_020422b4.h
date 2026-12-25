#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk020226d0;
struct Unk020422b4W;
struct Unk020422b4Y;
struct Unk020422b4Z;
struct Unk0204270cZ;
struct Unk020429d8Y;
struct Unk02042a8cX;
struct Unk02042b48X;
struct Unk02042b48Y;
struct Unk02042b48Z;
struct Unk020b849c;
struct Unk020b849e;
struct Unk020b84a4;
struct Unk020d34c4;
struct Unk0210bc6c;
struct Unk0210e68c;

struct Unk020422b4W {
    /* 00 */ struct Unk020422b4Y *mUnk_00[10];
    /* 28 */ void *mUnk_28;
    /* 2c */ s32 pad_2c[7];
    /* 48 */ struct Unk0210bc6c *mUnk_48;
};

struct Unk020422b4Y {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ s32 pad_0c[1];
    /* 10 */ u16 mUnk_10;
};

struct Unk020422b4Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ u16 mUnk_28;
    /* 2a */ s16 mUnk_2a;
    /* 2c */ s16 mUnk_2c;
    /* 2e */ u16 mUnk_2e;
    /* 30 */ s16 mUnk_30[4];
    /* 38 */ u16 mUnk_38;
    /* 3a */ u16 mUnk_3a;
    /* 3c */ u16 mUnk_3c;
    /* 3e */ u16 mUnk_3e;
    /* 40 */ u16 mUnk_40;
};

struct Unk0204270cZ {
    /* 00 */ struct Unk0210bc6c *mUnk_00[1];
    /* 04 */ struct Unk0210bc6c *mUnk_04;
    /* 08 */ struct Unk0210bc6c *mUnk_08;
    /* 0c */ struct Unk0210bc6c *mUnk_0c;
    /* 10 */ struct Unk0210bc6c *mUnk_10;
    /* 14 */ struct Unk0210bc6c *mUnk_14;
    /* 18 */ s32 pad_18[4];
    /* 28 */ struct Unk0210bc6c *mUnk_28;
    /* 2c */ s32 pad_2c[7];
    /* 48 */ struct Unk0210bc6c *mUnk_48;
};

struct Unk020429d8Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ u16 mUnk_2c;
    /* 2e */ u8 pad_2e[0x2];
    /* 30 */ s16 mUnk_30[4];
    /* 38 */ u8 pad_38[0x14];
    /* 4c */ u16 mUnk_4c;
};

struct Unk02042a8cX {
    /* 0 */ struct Unk020226d0 mUnk_00[6];
};

struct Unk02042b48Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk02042b48X {
    /* 0 */ struct Unk02042b48Z mUnk_00;
};

struct Unk02042b48Y {
    /* 00 */ struct Unk02042b48Z mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

struct Unk020b849c {
    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
    /* 04 */ s16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ s16 mUnk_0c;
    /* 0e */ s16 mUnk_0e;
    /* 10 */ s16 mUnk_10;
    /* 12 */ s16 mUnk_12;
};

struct Unk020b849e {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x12];
};

struct Unk020b84a4 {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0x12];
};

struct Unk0210e68c {
    /* 0 */ struct Unk0210bc6c *mUnk_00;
    /* 4 */ struct Unk0210bc6c *mUnk_04;
    /* 8 */ struct Unk0210bc6c *mUnk_08;
    /* c */ struct Unk0210bc6c *mUnk_0c;
};

extern struct Unk02042b48X data_02082ae4;
extern struct Unk02042a8cX data_02082b00;
extern u8 data_020b82d4[];
extern struct Unk020b849c data_020b849c[];
extern struct Unk020b849e data_020b849e[];
extern struct Unk020b84a4 data_020b84a4[];
extern struct Unk020b84a4 data_020b84a6[];
extern struct Unk020b849e data_020b84a8[];
extern struct Unk020b849e data_020b84aa[];
extern s32 data_0210e3a4;
extern struct Unk020d34c4 data_0210e4e8;
extern struct Unk020d34c4 data_0210e550;
extern struct Unk020d34c4 data_0210e5b8;
extern u8 data_0210e620[];
extern s16 data_0210e688;
extern struct Unk0210e68c data_0210e68c;

void func_020422b4(void);
void func_0204270c(void);
s32 func_02042994(void);
void func_020429a8(void);
void func_020429d8(void);
void func_02042a58(void);
void func_02042a8c(void);
s32 func_02042b48(void);
void func_02042bd4(void);
void func_02042c10(void);
void func_02042cc8(void);
void func_02042cfc(void);
