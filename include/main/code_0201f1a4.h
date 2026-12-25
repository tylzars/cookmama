#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk0201f20cZ;
struct Unk0201f3a8Z;
struct Unk02025f2cZ;
struct Unk0202d4f8;
struct Unk02080e3c;
struct Unk02080e3cB;
struct Unk02080e90;
struct Unk020acf38;
struct Unk020ad4f0;

struct Unk02080e3cB {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u8 pad_04[0xc];
};

struct Unk0201f20cZ {
    /* 00 */ struct Unk02080e3cB mUnk_00;
    /* 10 */ s32 pad_10[3];
};

struct Unk0201f3a8Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mUnk_1c;
};

struct Unk02080e3c {
    /* 0 */ struct Unk02080e3cB mUnk_00;
};

struct Unk02080e90 {
    /* 0 */ struct Unk02025f2cZ mUnk_00;
};

struct Unk020acf38 {
    /* 0 */ s32 mUnk_00[5];
};

struct Unk020ad4f0 {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u8 pad_04[0x18];
};

extern struct Unk02080e3c data_02080e3c;
extern struct Unk02080e90 data_02080e90;
extern u8 data_020aa42c[];
extern struct Unk020acf38 data_020acf38[];
extern struct Unk0202d4f8 data_020ad4d8[];
extern struct Unk020ad4f0 data_020ad4f0[];

void func_0201f1a4(void);
s32 func_0201f20c(void);
s32 func_0201f2b4(void);
void func_0201f368(void);
void func_0201f3a8(void);
void func_0201f3dc(void);
struct Unk0202d4f8 *func_0201f48c(s32 a0);
struct Unk0202d4f8 *func_0201f4a0(s32 a0);
s32 func_0201f4ec(s32 a0, void *a1);
