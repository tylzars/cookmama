#pragma once

#include "types.h"
#include "main/code_020187d8.h"

struct Unk0201d884Z;
struct Unk0201dd98Z;
struct Unk0201de04Y;
struct Unk0201de04Z;
struct Unk0201e150X;
struct Unk0202274c;
struct Unk02080cd0;
struct Unk02080cd0B;
struct Unk020812e8B;
struct Unk0210bc6c;

struct Unk0201d884Z {
    /* 00 */ s32 pad_00[5];
    /* 14 */ s8 mUnk_14;
};

struct Unk0201dd98Z {
    /* 0 */ s32 mUnk_00[4];
};

struct Unk0201de04Y {
    /* 0 */ s32 mUnk_00[2];
};

struct Unk0201de04Z {
    /* 0 */ s32 mUnk_00[4];
};

struct Unk0201e150X {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ struct Unk0210bc6c *mUnk_28;
};

struct Unk020812e8B {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u8 pad_10[0xc];
};

struct Unk0202274c {
    /* 00 */ struct Unk020812e8B mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

struct Unk02080cd0 {
    /* 0 */ struct Unk02080cd0B mUnk_00;
};

extern u8 data_02080c80[];
extern struct Unk02080cd0 data_02080cd0;
extern u8 data_02080d24[];
extern u8 data_020a9e14[];
extern s32 (*data_020d379c)();
extern u8 data_020d3874[];
extern u8 data_020d38dc[];
extern s32 data_020d3ae4;

s32 func_0201d884(void);
void func_0201dd98(void);
void func_0201de04(void);
void func_0201de94(void);
s32 func_0201df2c(void);
void func_0201dfd0(void);
void func_0201e03c(void);
void func_0201e07c(void);
void func_0201e130(s32 a0);
s32 func_0201e140(void);
void func_0201e150(void);
void func_0201e490(void);
