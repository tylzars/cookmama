#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk0206ce88X;
struct Unk0206d6a4X;
struct Unk0206dd7c;
struct Unk020849fc;
struct Unk0210bc6c;
struct Unk02113804;
struct Unk02113844B;

struct Unk0206ce88X {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[4];
    /* 14 */ void (*mUnk_14)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ struct Unk0210bc6c *mUnk_1c[20];
    /* 6c */ s32 mUnk_6c;
    /* 70 */ s32 mUnk_70;
    /* 74 */ s32 mUnk_74;
};

struct Unk0206d6a4X {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk020849fc {
    /* 0 */ struct Unk020226d0 mUnk_00[2];
};

struct Unk02113844B {
    /* 00 */ s32 pad_00[5];
    /* 14 */ void (*mUnk_14)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ void *mUnk_1c;
    /* 20 */ struct Unk0206dd7c *mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
};

extern struct Unk020849fc data_020849fc;
extern char *data_020bedb8;
extern char data_020bee5c[];
extern char data_020bee70[];
extern char data_020bee84[];
extern struct Unk0206ce88X *data_02113798;
extern struct Unk020d34c4 data_0211379c[];
extern struct Unk02113804 *data_02113804[0x10];
extern struct Unk02113844B *data_02113844[0xa];
extern struct Unk020d34c4 data_0211386c[];

void func_0206ce88(void);
void func_0206d0bc(void);
void func_0206d0c0(void);
void func_0206d384(void);
void func_0206d3b0(void);
void func_0206d3c4(s32 a0);
void func_0206d4c8(void);
void func_0206d4f0(s32 a0, s32 a1, s32 a2);
void func_0206d550(s32 a0, s32 a1);
void func_0206d580(struct Unk02113804 *a0);
void func_0206d598(void);
void func_0206d60c(void);
void func_0206d6a4(void);
void func_0206d734(void);
void func_0206d76c(s32 a0);
void func_0206d788(s32 a0);
s32 func_0206d7c8(void);
s32 func_0206d878(s32 a0);
void func_0206d8ac(s32 a0, void *a1, s32 a2, s32 a3, s32 a4);
struct Unk02113804 *func_0206d8e0(s32 a0, void *a1, s32 a2, s32 a3, s32 a4);
void func_0206d914(s32 a0, void *a1, s32 a2, s32 a3, s32 a4);
void func_0206da04(struct Unk02113844B *a0);
void func_0206da44(struct Unk02113844B *a0);
