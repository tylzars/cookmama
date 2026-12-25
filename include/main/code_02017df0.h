#pragma once

#include "types.h"
#include "main/code_0201662c.h"

struct Unk0201116cC;
struct Unk0201116cD;
struct Unk02011324B;
struct Unk020113a8;
struct Unk020113a8B;
struct Unk020c6274B;
struct Unk020c8184;

struct Unk0201116cC {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
};

struct Unk0201116cD {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
};

struct Unk02011324B {
    /* 0 */ u8 pad_00[0x1];
};

struct Unk020113a8 {
    /* 00 */ u8 pad_00[0x6c];
    /* 6c */ s32 mUnk_6c;
};

struct Unk020113a8B {
    /* 0 */ u8 pad_00[0x1];
};

struct Unk020c8184 {
    /* 000 */ struct Unk020c8184 *mUnk_00;
    /* 004 */ u8 pad_04[0x20];
    /* 024 */ s32 mUnk_24;
    /* 028 */ struct Unk0201116cC mUnk_28;
    /* 030 */ u8 pad_30[0x4];
    /* 034 */ s32 mUnk_34;
    /* 038 */ struct Unk0201116cD mUnk_38;
    /* 040 */ u8 pad_40[0x120];
    /* 160 */ struct Unk02011324B mUnk_160;
    /* 161 */ u8 pad_161[0x87];
    /* 1e8 */ struct Unk020113a8 mUnk_1e8;
    /* 258 */ struct Unk020113a8B mUnk_258;
};

extern s32 data_020c6278;
extern u16 data_020c627c[];
extern u16 data_020c628c[];
extern struct Unk020c6274B data_020c62a0;
extern u8 data_020c7280[];
extern struct Unk020c8184 data_020c8184;

void func_02017df0(void);
void func_02017e64(void);
s32 func_02017fa4(u8 *a0, u8 *a1, s32 a2);
void func_02017fec(void *a0, u8 *a1, s32 a2);
void func_02018004(void);
void func_0201801c(void);
struct Unk020c8184 *func_0201803c(void);
