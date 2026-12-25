#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk0201fbf8Z;
struct PictureFileNames;
struct PictureFiles;
struct Unk0210bc6c;

struct Unk0201fbf8Z {
    /* 00 */ s32 pad_00[8];
    /* 20 */ s32 mUnk_20;
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ struct Unk0210bc6c *mUnk_28;
    /* 2c */ struct Unk0210bc6c *mUnk_2c;
};

extern s32 data_020d3f04;
extern void (*data_020d3f08)();
extern s32 data_020d3f0c;
extern s32 data_020d3f10;
extern s32 data_020d3f14[];
extern struct PictureFiles data_020d3f3c[];
extern u8 data_020d3fa4[];
extern u8 data_020d4074[];
extern u8 data_020d40dc[];

void func_0201fbd4(void);
void func_0201fbf8(struct Unk0201fbf8Z *a0);
void func_0201fcb0(void);
void func_0201fe1c(void);
void func_0201fea8(void);
s32 func_0201fee8(void);
void func_0201ff44(void);
void func_0201ff84(void);
void func_0201ffb8(void);
