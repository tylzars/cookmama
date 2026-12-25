#pragma once

#include "types.h"
#include "main/code_0202dfd8.h"

struct Unk0202e848;
struct Unk0207b900;
struct Unk0207ba00;
struct Unk020780bcB;
struct Unk020781c0B;
struct Unk0207bd88T;
struct Unk021165d4;
struct Unk021166e4;
struct Unk021166e8;

struct Unk021165d4 {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u8 pad_06[0x2];
};

struct Unk021166e4 {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u8 pad_04[0x14];
};

struct Unk021166e8 {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u8 pad_04[0x14];
};

extern u16 data_020c2b10;
extern u16 data_02116544;
extern s32 data_02116548;
extern s32 data_02116550;
extern s32 data_02116554[];
extern struct Unk021165d4 data_021165d4[];
extern struct Unk0207bd88T data_021166d4[];
extern struct Unk021166e4 data_021166e4[];
extern struct Unk021166e8 data_021166e8[];
extern struct Unk0207bd88T data_021169d4[];

void func_02078b2c(struct Unk0207ba00 *a0, struct Unk020781c0B *a1, struct Unk020780bcB *a2);
u16 *func_02078b38(struct Unk0202e848 *a0);
void func_02078b40(struct Unk0207b900 *a0, s32 a1, s32 a2);
void func_02078b4c(s32 a0, s32 a1);
void func_02078c70();
void func_02078dc8(s32 a0, s32 a1, s32 a2);
void func_02078ed0();
