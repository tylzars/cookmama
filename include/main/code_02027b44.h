#pragma once

#include "types.h"
#include "main/code_0201d884.h"
#include "main/code_0201c690.h"

struct TitlePictureWork;
struct PictureSource;
struct Unk02027e18Z;

struct Unk02027e18Z {
    /* 0 */ s32 pad_00[1];
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 pad_08[2];
};

extern u8 data_020af340[];
extern u8 data_020af364[];
extern u8 data_020af388[];
extern s32 data_020d4eec;
extern s32 data_020d4ef0;
extern s32 data_020d4ef4;
extern s32 data_020d4f08;
extern s16 data_020d4f14[];
extern u8 data_020d51c0[];

void func_02027b44(void);
void func_02027bac(s32 a0);
s32 func_02027c80(void);
void func_02027cf0(void);
void func_02027d30(void);
void func_02027d70(void);
void *func_02027e0c(void);
s32 func_02027e18(void);
s32 func_02027ee8(s32 a0);
s32 func_02027f38(struct TitlePictureWork *a0);
