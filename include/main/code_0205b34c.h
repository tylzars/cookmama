#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"
#include "main/code_02059c34.h"

struct Unk0205b34cX;
struct Unk0205b6ccX;
struct Unk0205b7b8Z;
struct Unk0205ba0cY;
struct Unk020bc3f8;
struct Unk020d34c4;
struct Unk0210bc6c;
struct Unk0210c0bc;

struct Unk0205b34cX {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210c0bc *mUnk_1c;
    /* 20 */ struct Unk0210c0bc *mUnk_20;
    /* 24 */ struct Unk0210c0bc *mUnk_24;
    /* 28 */ struct Unk0210c0bc *mUnk_28;
    /* 2c */ struct Unk0210c0bc *mUnk_2c;
};

struct Unk0205b6ccX {
    /* 0 */ struct Unk020226d0 mUnk_00[2];
};

struct Unk0205b7b8Z {
    /* 0 */ s32 mUnk_00[2][7];
};

struct Unk0205ba0cY {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ void (*mUnk_14)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
};

extern struct Unk0205b7b8Z data_02083f34;
extern struct Unk0205b6ccX data_02083f6c;
extern s32 data_020bc244[];
extern struct Unk020bc3f8 data_020bc3f8[];
extern struct Unk020bc3f8 data_020bc45c[];
extern char data_020bc5d8[];
extern char data_020bc5e4[];
extern char data_020bc5f0[];
extern char data_020bc5fc[];
extern u8 data_020bc608[];
extern struct Unk020d34c4 data_02111cf4;
extern struct Unk020d34c4 data_02111dc4;
extern struct Unk020d34c4 data_02111e98;

void func_0205b34c(void);
void func_0205b630(void);
void func_0205b698(void);
void func_0205b6cc(void);
s32 func_0205b7b8(void);
void func_0205b87c(void);
void func_0205b898(void);
void func_0205b8d4(void);
void func_0205b9fc(struct Unk0205ba0cY *a0);
void func_0205ba0c(void);
void func_0205bba8(void);
void func_0205bc1c(s32 a0);
void func_0205bc78(void);
