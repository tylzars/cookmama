#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk02042e20Z;
struct Unk02043188Z;
struct Unk020434f0Z;
struct Unk02043758X;
struct Unk02043758Y;
struct Unk020438c4Z;
struct Unk0204395cY;
struct Unk0204395cZ;
struct Unk020439f0Z;
struct Unk020d34c4;

struct Unk02042e20Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ u8 pad_28[0x6];
    /* 2e */ s16 mUnk_2e;
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mUnk_32;
    /* 34 */ u8 pad_34[0x2];
    /* 36 */ s16 mUnk_36;
};

struct Unk02043188Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s16 mUnk_2c;
    /* 2e */ u8 pad_2e[0x2];
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mUnk_32;
    /* 34 */ s16 mUnk_34;
};

struct Unk020434f0Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s16 mUnk_2c;
    /* 2e */ s16 mUnk_2e;
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mUnk_32;
    /* 34 */ s16 mUnk_34;
    /* 36 */ s16 mUnk_36;
};

struct Unk02043758X {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x12];
};

struct Unk02043758Y {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x12];
};

struct Unk020438c4Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 pad_2c[1];
    /* 30 */ u16 mUnk_30;
    /* 32 */ u16 mUnk_32;
    /* 34 */ u16 mUnk_34;
    /* 36 */ u16 mUnk_36;
};

struct Unk0204395cY {
    /* 0 */ s32 mUnk_00[2];
};

struct Unk0204395cZ {
    /* 0 */ s32 mUnk_00[4];
};

struct Unk020439f0Z {
    /* 0 */ s32 mUnk_00[14];
};

extern u8 data_02082bf0[];
extern u8 data_02082c28[];
extern struct Unk02043758Y data_020b84a0[];
extern struct Unk02043758X data_020b84a2[];
extern u8 data_020b84ac[];
extern u8 data_020b84ae[];
extern u8 data_020b84d8[];
extern struct Unk020d34c4 data_0210e69c;
extern u8 data_0210e704[];
extern u8 data_0210e76c[];

void func_02042e20(void);
void func_02043188(void);
void func_020434f0(void);
void func_02043758(void);
s32 func_02043880(void);
void func_02043894(void);
void func_020438c4(void);
void func_02043928(void);
void func_0204395c(void);
s32 func_020439f0(void);
void func_02043ac0(void);
