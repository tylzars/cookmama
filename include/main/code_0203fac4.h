#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct PictureFileNames;
struct Unk0203feccZ;
struct PictureFiles;
struct Unk0210bc6c;

struct Unk0203feccZ {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ u16 mUnk_28;
    /* 2a */ u16 mUnk_2a;
    /* 2c */ u16 mUnk_2c;
    /* 2e */ u16 mUnk_2e;
};

extern u8 data_020b7aa8[];
extern struct PictureFiles data_0210de50;
extern struct PictureFiles data_0210df20;
extern struct PictureFiles data_0210df88;
extern struct PictureFiles data_0210dff0;
extern s32 data_0210e058;
extern struct Unk0210bc6c *data_0210e0b4[0x20];

void func_0203fac4(void);
s32 func_0203fe88(void);
void func_0203fe9c(void);
void func_0203fecc(void);
void func_0203ff08(void);
void func_0203ff3c(void);
s32 func_0203fff4(void);
void func_020400b0(void);
void func_020400ec(void);
s32 func_0204017c(s32 a0, s32 a1);
void func_02040258(void);
