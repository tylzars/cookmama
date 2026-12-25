#pragma once

#include "types.h"
#include "main/code_0202dfd8.h"
#include "cell_data_unpack.h"

struct Unk0202e848;
struct Unk0202e848B;
struct Unk0207754c;
struct Unk020780bcB;
struct Unk020781c0B;
struct Unk02079c14;
struct Unk02079c14B;
struct Unk0207b900;
struct Unk0207ba00;
struct Unk0207bd88T;
struct Unk0207bd88X;
struct Unk0207bd88Y;
struct Unk021165d4;
struct Unk02116cd4;
struct Unk021170d4;

struct Unk021165d4 {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u8 pad_06[0x2];
};

struct Unk02079c14B {
    /* 0 */ s32 mUnk_00;
    /* 4 */ union {
        u32 w;
        u16 h;
        struct {
            u32 mUnk_00 : 10;
            u32 mUnk_0a : 2;
            u32 mUnk_0c : 4;
            u32 mUnk_10 : 16;
        } b;
    } mUnk_04;
};

struct Unk02079c14 {
    /* 00 */ u8 pad_00[0x38];
    /* 38 */ struct Unk02079c14B mUnk_38;
};

struct Unk0207bd88X {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
    /* 4 */ struct Unk0207bd88Y *mUnk_04;
};

struct Unk0207bd88Y {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
};

struct Unk021170d4 {
    /* 000 */ u16 mUnk_00;
    /* 002 */ u8 pad_02[0x2];
    /* 004 */ struct Unk02116cd4 *mUnk_04[256];
    /* 404 */ s32 mUnk_404;
};

extern u16 data_020c2b10;
extern u16 data_02116544;
extern s32 data_02116548;
extern s32 data_02116550;
extern s32 data_02116554[];
extern struct Unk021165d4 data_021165d4[];
extern struct Unk0207bd88T data_021166d4[];
extern struct Unk0207bd88T data_021169d4[];
extern s32 data_020c2b14;
extern struct Unk0207bd88T data_020c2b18[];
extern u16 data_02116540;
extern struct Unk0202e848 *data_0211654c;
extern struct Unk02116cd4 data_02116cd4[];
extern struct Unk021170d4 data_021170d4;

void func_02078b2c(struct Unk0207ba00 *a0, struct Unk020781c0B *a1, struct Unk020780bcB *a2);
u16 *func_02078b38(struct Unk0202e848 *a0);
void func_02078b40(struct Unk0207b900 *a0, s32 a1, s32 a2);
void func_02078b4c(s32 a0, s32 a1);
void func_02078c70();
void func_02078dc8(s32 a0, s32 a1, s32 a2);
void func_02078ed0();
void func_02078f20(void);
void func_02079170(struct Unk0207754c *a0);
void func_020791ec(NNSG2dCellDataWithBR *a0);
void func_02079268(void);
void func_020792e8(struct Unk0202e848 *a0);
void func_020793b4(struct Unk0202e848B *a0);
void func_02079414(struct Unk0202e848 *a0, struct Unk0202e848B *a1);
void func_02079424(struct Unk0202e848 *a0);
void func_020794fc(struct Unk0207754c *a0);
void func_02079674(void *a0);
