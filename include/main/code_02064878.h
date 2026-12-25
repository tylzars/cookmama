#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk0205ba0cY;
struct Unk020651b4X;
struct PictureFiles;
struct Unk0210bc6c;

struct Unk020651b4X {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0210bc6c *mUnk_1c[7];
    /* 38 */ struct Unk0205ba0cY *mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ u16 mUnk_50;
    /* 52 */ u8 pad_52[0x2];
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 mUnk_58;
    /* 5c */ s32 mUnk_5c;
};

extern struct PictureFiles data_02112a64[];
extern void (*data_02112acc)();
extern s32 data_02112ad0;
extern struct PictureFiles data_02112ad4;
extern struct PictureFiles data_02112b3c;

void func_02064878(void);
void func_020648e8(void);
void func_0206491c(void);
s32 func_020649d0(void);
void func_02064a58(void);
void func_02064a74(void);
void func_02064ab0(void);
void func_02064b7c(struct Unk0205ba0cY *a0);
void func_02064b8c(void);
void func_02064cc0(void);
void func_02064d30(void);
void func_02064fa4(void);
s32 func_02065170(s32 a0, s32 a1);
void func_020651b4(void);
void func_02065420(void);
