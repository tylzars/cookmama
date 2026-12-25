#pragma once

#include "types.h"
#include "main/code_0201c690.h"

struct Unk020226d0;
struct Unk020716e8Z;
struct Unk02084b4cB;
struct Unk02084b84;

struct Unk02084b4cB {
    /* 0 */ s32 mUnk_00[7];
};

struct Unk020716e8Z {
    /* 00 */ struct Unk02084b4cB mUnk_00[2];
};

struct Unk02084b84 {
    /* 00 */ struct Unk020226d0 mUnk_00[4];
};

extern struct Unk020716e8Z data_02084b4c;
extern struct Unk02084b84 data_02084b84;
extern char data_020bfeb8[];
extern char data_020bfec4[];
extern char data_020bfed0[];
extern char data_020bfedc[];
extern char data_020bfee8[];
extern char data_020bfef4[];
extern char data_020bff00[];
extern u8 data_020bff0c[];

void func_0207150c(void);
s32 func_020716e8(void);
