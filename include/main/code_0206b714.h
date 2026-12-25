#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk0205ba0cY;
struct Unk0206b714V;
struct Unk0206b854X;
struct Unk0206b8d4X;
struct Unk0206b8d4Y;
struct Unk0206b8d4Z;
struct Unk0206c030V;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk0206b714V {
    /* 0 */ s16 mUnk_00[5];
};

struct Unk0206b854X {
    /* 0 */ struct Unk020226d0 mUnk_00[3];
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

struct Unk0206c030V {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0205ba0cY *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20[6];
    /* 38 */ struct Unk0210bc6c *mUnk_38;
    /* 3c */ struct Unk0210bc6c *mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ u16 mUnk_50;
    /* 52 */ u16 mUnk_52;
    /* 54 */ u8 pad_54[0x2];
    /* 56 */ u16 mUnk_56;
};

extern struct Unk0206b714V data_0208486c;
extern struct Unk0206b8d4X data_02084878;
extern struct Unk0206b854X data_02084894;
extern void (*data_020beb1c[])();
extern struct Unk020d34c4 data_021134b8[];
extern void (*data_02113520)();
extern struct Unk020d34c4 data_021135f4;

void func_0206b714(void);
void func_0206b820(void);
void func_0206b854(void);
s32 func_0206b8d4(void);
void func_0206b95c(void);
void func_0206b978(void);
void func_0206b9b4(void);
void func_0206ba5c(struct Unk0205ba0cY *a0);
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
