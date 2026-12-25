#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"
#include "main/code_02031cc4.h"

struct Unk020434f0Z;
struct PictureFiles;

struct Unk020434f0Z {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s16 mUnk_2c;
    /* 2e */ s16 mUnk_2e;
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mUnk_32;
    /* 34 */ s16 mUnk_34;
    /* 36 */ s16 mUnk_36;
};

extern u8 data_020b84d8[];
extern struct PictureFiles data_0210e69c;
extern struct PictureFiles data_0210e704;
extern struct PictureFiles data_0210e76c;

void func_02042e20(void);
void func_02043188(void);
void func_020434f0(void);
void func_02043758(void);
s32 func_02043880(void);
void func_02043894(void);
void func_020438c4(void);
void func_02043928(void);
void func_0204395c(void);
s32 func_020439f0(void);
void func_02043ac0(void);
