#pragma once

#include "types.h"
#include "code_02008ea4.h"
#include "code_02076fc8.h"
#include "main/code_0202bb04.h"

struct Unk020098f8;
struct Unk0202c610;
struct Unk0202caf0Z;
struct Unk0202e6ac;
struct Unk020e835c;
struct Unk020e8360;
struct Unk020e8fe6;
struct Unk020e8fe6B;

struct Unk0202caf0Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 (*mUnk_14)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ s16 mUnk_1c;
    /* 1e */ u8 pad_1e[0x4];
    /* 22 */ s16 mUnk_22;
};

struct Unk020e835c {
    /* 00 */ s32 mUnk_00;
    /* 04 */ NNSG2dBinaryFileHeader *mUnk_04;
    /* 08 */ struct Unk020098f8 mUnk_08;
    /* 44 */ u8 pad_44[0xc];
};

struct Unk020e8360 {
    /* 0 */ void *mUnk_00;
    /* 4 */ u8 pad_04[0x4c];
};

struct Unk020e8fe6B {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0x96a];
};

struct Unk020e8fe6 {
    /* 0 */ struct Unk020e8fe6B mUnk_00[20];
};

extern u8 data_020afa4c[];
extern struct Unk0202c610 *data_020e82a4;
extern s8 *data_020e82a8;
extern struct Unk0202c610 data_020e82ac;
extern s8 data_020e834c;
extern s8 data_020e8350;
extern s32 data_020e8354;
extern struct Unk0202e6ac *data_020e8358;
extern struct Unk020e835c data_020e835c[];
extern struct Unk020e8360 data_020e8360[];
extern u8 data_020e8370[];
extern u8 data_020e8388[];
extern u8 data_020e838c[];
extern u8 data_020e8fdc[];
extern struct Unk020e8fe6 data_020e8fe6[];

void func_0202c648(struct Unk0202c610 *a0);
void func_0202c890(void);
void func_0202c918(void);
s32 func_0202c950(s32 a0);
s32 func_0202ca14(void);
s32 func_0202cab4(void);
void func_0202cac4(void);
void func_0202caf0(void);
void func_0202cbd8(s32 a0);
void func_0202cbfc(s32 a0);
void func_0202cc20(s32 a0);
s32 func_0202cc38(NNSG2dBinaryFileHeader *a0);
s32 func_0202cc6c(void);
void func_0202cc9c(s32 *a0);
void func_0202cd08(void *a0);
NNSG2dBinaryFileHeader *func_0202cd5c(NNSG2dBinaryFileHeader *a0);
NNSG2dBinaryFileHeader *func_0202cdc0(u8 *a0, s32 a1);
NNSG2dBinaryFileHeader *func_0202cefc(u8 *a0, s32 a1);
s32 func_0202cf28(void);
s32 func_0202cf70(u8 *a0);
void func_0202cfb4(s32 a0, s32 a1, s32 a2, s32 a3, void *a4, void *a5, s32 a6, s32 a7, s32 a8, s32 a9);
