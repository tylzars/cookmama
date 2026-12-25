#pragma once

#include "types.h"
#include "cell_data_unpack.h"
#include "main/code_0201d884.h"
#include "main/code_0201c690.h"

struct Unk0202a2a0Z;
struct Unk0202add4;
struct Unk0202ae20;
struct Unk0202ae20B;
struct Unk02076ee4;
struct Unk0210bc6c;

struct Unk0202a2a0Z {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ struct Unk0210bc6c *mUnk_28;
    /* 2c */ struct Unk0210bc6c *mUnk_2c;
    /* 30 */ s32 pad_30[5];
    /* 44 */ struct Unk0210bc6c *mUnk_44;
    /* 48 */ struct Unk0210bc6c *mUnk_48;
    /* 4c */ struct Unk0210bc6c *mUnk_4c;
};

struct Unk0202add4 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
    /* 4 */ s16 mUnk_04;
    /* 6 */ s16 mUnk_06;
};

struct Unk020817a0 {
    /* 0 */ struct Unk020226d0 mUnk_00[2];
};

struct Unk020817f0 {
    /* 0 */ struct Unk020812e8B mUnk_00[5];
};

struct Unk0208187c {
    /* 0 */ struct Unk020226d0 mUnk_00[7];
};

struct Unk0202ae20 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ u8 pad_0a[0xa];
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
    /* 18 */ u16 mUnk_18;
    /* 1a */ u8 pad_1a[0x6];
    /* 20 */ struct Unk0202ae20B *mUnk_20;
};

struct Unk0202ae20B {
    /* 00 */ u8 pad_00[0x20];
    /* 20 */ NNSG2dCellDataBank *mUnk_20;
};

extern struct Unk020817a0 data_020817a0;
extern struct Unk020817f0 data_020817f0;
extern struct Unk0208187c data_0208187c;
extern u8 data_020af9fc[];
extern char data_020afa20[];
extern u8 data_020d5158[];

void func_0202a2a0(struct Unk0202a2a0Z *a0);
void func_0202a458(void);
void func_0202a824(void);
void func_0202a888(void);
void func_0202a970(void);
s32 func_0202aa1c(void);
void func_0202aa90(void);
void func_0202aad0(void);
void func_0202ab04(void);
void func_0202abf8(void);
void func_0202ac14(void);
s32 func_0202ac30(void *a0, s32 a1);
s32 func_0202acbc(void *a0, s32 a1);
void func_0202ad48(u8 *a0, u32 a1, u32 a2);
void func_0202ad64(s8 *a0, s32 a1, s32 a2);
void func_0202ad80(u16 *a0, u32 a1, u32 a2);
void func_0202ad9c(s16 *a0, s32 a1, s32 a2);
void func_0202adb8(s32 *a0, s32 a1, s32 a2);
s32 func_0202add4(struct Unk0202add4 *a0, struct Unk0202add4 *a1);
