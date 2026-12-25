#pragma once

#include "types.h"
#include "main/code_020187d8.h"
#include "main/code_0201c690.h"

struct Unk0201e150X;
struct Unk0202274c;
struct Unk02080cd0;
struct Unk02080c80;
struct Unk02080b68;
struct Unk02080cd0B;
struct Unk020812e8B;
struct Unk0210bc6c;

struct Unk0201e150X {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ struct Unk0210bc6c *mUnk_28;
};

struct Unk0202274c {
    /* 00 */ struct Unk020812e8B mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

struct Unk02080cd0 {
    /* 0 */ struct Unk02019338 mUnk_00[3];
};
struct Unk02080c80 {
    /* 0 */ struct Unk020226d0 mUnk_00[2];
};

extern struct Unk02080c80 data_02080c80;
extern struct Unk02080cd0 data_02080cd0;
extern struct Unk02080b68 data_02080d24;
extern u8 data_020a9e14[];
extern s32 (*data_020d379c)();
extern u8 data_020d3874[];
extern u8 data_020d38dc[];
extern s32 data_020d3ae4;

void func_0201d884(void);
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
