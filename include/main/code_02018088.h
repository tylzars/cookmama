#pragma once

#include "types.h"

struct Unk0201790cY;
struct Unk020187d8;
struct Unk020c8188;

struct Unk020187d8 {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0x8];
    /* a */ u8 mUnk_0a;
    /* b */ u8 mUnk_0b;
    /* c */ u8 mUnk_0c;
    /* d */ u8 mUnk_0d;
    /* e */ u8 mUnk_0e;
    /* f */ u8 mUnk_0f;
};

struct Unk020c8188 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
    /* a */ u16 mUnk_0a;
    /* c */ u16 mUnk_0c;
};

extern const u8 data_02080acc[];
extern s32 data_020c8180;
extern struct Unk020c8188 data_020c8188;
extern u8 data_020c8210[];

void func_02018088(void);
void func_020180a0(s32 a0, s32 a1);
void func_02018230(void);
void func_02018398(s32 a0);
s32 func_020184b4(s32 a0);
void func_020184d4(s32 a0);
s32 func_020185bc(s32 a0);
s32 func_020185f4(u8 *a0);
s32 func_02018708(struct Unk0201790cY *a0, s32 a1, s32 a2);
