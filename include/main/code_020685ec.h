#pragma once

#include "types.h"
#include "main/code_0201c690.h"
#include "main/code_020194b8.h"
#include "main/code_02067940.h"

struct Unk02068688Z;
struct Unk020687c0Z;
struct Unk02068ae4X;
struct Unk020be37c;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk02068688Z {
    /* 00 */ struct Unk020226d0 mUnk_00[3];
};

struct Unk020687c0Z {
    /* 0 */ s32 mUnk_00[2][7];
};

struct Unk02068ae4X {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ struct Unk020693dcZ *mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
};

extern struct Unk020687c0Z data_020846b0;
extern struct Unk02068688Z data_020846e8;
extern struct Unk020be37c data_020be37c[];
extern u8 data_020be64c[];
extern struct Unk020d34c4 data_02113030[];
extern struct Unk020d34c4 data_02113098[];
extern s32 data_02113104;
extern struct Unk020d34c4 data_02113170;

void func_020685ec(void);
void func_02068654(void);
void func_02068688(void);
s32 func_020687c0(void);
void func_02068868(void);
void func_02068888(void);
void func_020688c4(void);
void func_020689c4(void);
void func_020689d0(void);
void func_02068a54(void);
void func_02068ae4(void);
void func_02068be8(void);
void func_02068d80(void);
void func_02068ddc(void);
void func_02068f84(void);
void func_020690b8(void);
void func_02069114(void);
