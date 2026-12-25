#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"
#include "main/code_02038748.h"

struct Unk02025f2cZ;
struct Unk02039430Z;
struct Unk02039550Z;
struct Unk02039ad4Z;
struct Unk02039d00Z;
struct Unk02039e84Z;
struct Unk02039ef0Y;
struct Unk02082324;
struct Unk020b6648;
struct Unk020d34c4;

struct Unk02039430Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 *mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
};

struct Unk02039550Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ u8 pad_30[0x6];
    /* 36 */ s16 mUnk_36;
    /* 38 */ s16 mUnk_38;
};

struct Unk02039ad4Z {
    /* 00 */ s32 pad_00[12];
    /* 30 */ s32 mUnk_30;
};

struct Unk02039d00Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[10];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 pad_30[1];
    /* 34 */ s16 mUnk_34;
};

struct Unk02039e84Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ u16 mUnk_34;
};

struct Unk02039ef0Y {
    /* 00 */ u8 pad_00[0x3a];
    /* 3a */ s16 mUnk_3a;
};

struct Unk02082324 {
    /* 0 */ struct Unk02025f2cZ mUnk_00;
};

extern struct Unk02082324 data_02082324;
extern struct Unk020b6648 data_020b6648[];
extern s16 data_0210cc2e[];
extern struct Unk020d34c4 data_0210cca8;

void func_02039334(void);
void func_02039430(void);
void func_02039550(void);
void func_02039ad4(void);
s32 func_02039cfc();
void func_02039d00(void);
void func_02039e84(void);
void func_02039ef0(void);
