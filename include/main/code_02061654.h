#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk0210bc6c;
struct Unk0206191cZ;

struct Unk0206191cZ {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ u16 mUnk_28;
    /* 2a */ u16 mUnk_2a;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
};

extern void (*data_02112598)();
extern char data_0211259c[];
extern struct PictureFiles data_02112644[];
extern struct PictureFiles data_021126ac[];
extern struct PictureFiles data_02112714[];

void func_02061654(void);
void func_02061814(void);
void func_0206191c(void);
void func_02061bec(void);
void func_02061d6c(void);
void func_02061dd4(void);
void func_02061eac(void);
void func_0206203c(void);
void func_02062070(void);
s32 func_020620fc(void);
void func_02062184(void);
void func_020621a0(void);
void func_020621dc(void);
