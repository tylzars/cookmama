#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk02021928Z;
struct Unk020226d0;
struct Unk02081298;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk02021928Z {
    /* 00 */ s32 pad_00[15];
    /* 3c */ struct Unk0210bc6c *mUnk_3c;
    /* 40 */ struct Unk0210bc6c *mUnk_40;
};

struct Unk02081298 {
    /* 0 */ struct Unk020226d0 mUnk_00[2];
};

extern struct Unk02081298 data_02081298;
extern u8 data_020ae538[];
extern struct Unk020d34c4 data_020d44a8;

void func_02021928(struct Unk02021928Z *a0);
void func_020219f4(void);
void func_02021ae8(s32 a0);
