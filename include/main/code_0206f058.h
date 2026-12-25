#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk0206f058U;
struct PictureFiles;
struct Unk0210bc6c;

struct Unk0206f058U {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ struct Unk0210bc6c *mUnk_28;
    /* 2c */ struct Unk0210bc6c *mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ s32 mUnk_50;
};

extern u8 data_020bf374[];
extern struct PictureFiles data_02113a24;
extern struct PictureFiles data_02113af4[];

void func_0206f058(void);
void func_0206f56c(void);
void func_0206f7c4(void);
void func_0206fa5c(void);
void func_0206facc(void);
void func_0206fb00(void);
s32 func_0206fbb0(void);
void func_0206fc74(void);
void func_0206fc90(void);
