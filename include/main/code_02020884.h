#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk0201fbf8Z;
struct Unk020226d0;
struct Unk02020a80Z;
struct Unk02020b74X;
struct Unk02020b74Y;
struct Unk02020b74Z;
struct Unk020d34c4;

struct Unk02020a80Z {
    /* 0 */ struct Unk020226d0 mUnk_00[5];
};

struct Unk02020b74Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk02020b74X {
    /* 0 */ struct Unk02020b74Z mUnk_00;
};

struct Unk02020b74Y {
    /* 00 */ struct Unk02020b74Z mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

extern struct Unk02020b74X data_02081104;
extern struct Unk02020a80Z data_02081120;
extern s32 data_020d414c;
extern s32 data_020d4150;
extern s32 (*data_020d4154)();
extern struct Unk020d34c4 data_020d4158[];
extern u8 data_020d41c0[];
extern u8 data_020d4290[];
extern u8 data_020d42f8[];

void func_02020884(void);
void func_020208a8(struct Unk0201fbf8Z *a0);
void func_02020960(void);
void func_02020a80(void);
void func_02020b74(void);
s32 func_02020bb4(void);
void func_02020c10(void);
void func_02020c50(void);
