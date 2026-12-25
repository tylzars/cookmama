#pragma once

#include "main/code_0201c690.h"
#include "types.h"

struct Unk0203ac90Z;
struct Unk0203ad5cX;
struct Unk0203af38Z;
struct PictureFiles;
struct Unk0210bc6c;

struct Unk0203ac90Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk0203ad5cX {
    /* 00 */ u8 pad_00[0x2e];
    /* 2e */ s16 mUnk_2e;
    /* 30 */ u16 mUnk_30;
};

struct Unk0203af38Z {
    /* 00 */ s32 pad_00[15];
    /* 3c */ s16 mUnk_3c;
};

extern struct PictureFiles data_0210d024;
extern struct PictureFiles data_0210d08c;
extern struct Unk0210bc6c *data_0210d114[0x2b];

void func_0203ac18(void);
s32 func_0203ac90(void);
void func_0203acfc(void);
void func_0203ad38(void);
void func_0203ad5c(void);
void func_0203af04(void);
void func_0203af38(s32 a0);
