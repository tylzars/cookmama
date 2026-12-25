#pragma once

#include "types.h"

struct Unk0204a5b4Z;
struct Unk0210bc6c;

struct Unk0204a5b4Z {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ u8 pad_28[0x16];
    /* 3e */ s16 mUnk_3e;
};

extern s32 data_0210faa8;
extern s32 data_0210faac;
extern struct Unk0210bc6c *data_0210fbcc[5];

void func_0204a240(void);
void func_0204a3c8(void);
void func_0204a5b4(void);
