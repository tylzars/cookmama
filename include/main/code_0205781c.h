#pragma once

#include "types.h"
#include "main/code_020187d8.h"
#include "main/code_0201c690.h"

struct Unk02025f2cZ;
struct Unk02057874X;
struct Unk02057ae0Z;
struct Unk02057b18X;
struct Unk02057b18Z;
struct Unk02080cd0B;
struct Unk02083d6c;
struct Unk0210bc6c;

struct Unk02057874X {
    /* 0 */ struct Unk02025f2cZ mUnk_00;
};

struct Unk02057ae0Z {
    /* 00 */ s32 pad_00[27];
    /* 6c */ u16 mUnk_6c;
    /* 6e */ u8 pad_6e[0x12];
    /* 80 */ s32 mUnk_80;
};

struct Unk02057b18X {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk02057b18Z *mUnk_1c[1];
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ s32 pad_24[17];
    /* 68 */ s32 mUnk_68;
    /* 6c */ u16 mUnk_6c;
    /* 6e */ u8 pad_6e[0x2];
    /* 70 */ s32 mUnk_70;
    /* 74 */ s32 mUnk_74;
    /* 78 */ s32 mUnk_78;
    /* 7c */ s32 mUnk_7c;
    /* 80 */ s32 mUnk_80;
};

struct Unk02057b18Z {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
    /* a */ u8 pad_0a[0x2];
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk02083d6c {
    /* 0 */ struct Unk02080cd0B mUnk_00;
};

extern struct Unk02057874X data_02083d44;
extern struct Unk02083d6c data_02083d6c;
extern u8 data_021118ac[];

void func_0205781c(void);
void func_02057860(void);
void func_02057874(void);
s32 func_020578d4(void);
void func_0205799c(void);
void func_020579f4(void);
void func_02057a30(void);
s32 func_02057ae0(void);
s32 func_02057b18(void);
s32 func_02057fd8(void);
