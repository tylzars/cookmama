#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk0201f3a8Z;
struct PictureFileNames;
struct TextParams;
struct Unk02080e90;

struct Unk0201f3a8Z {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mUnk_1c;
};

struct Unk02080e90 {
    /* 0 */ struct PictureFileNames mUnk_00[10];
};

extern const struct Unk02080e90 data_02080e90;
extern u8 data_020aa42c[];
extern char *data_020acf38[][5];
extern struct TextParams data_020ad4d8[];

void func_0201f1a4(void);
s32 func_0201f20c(void);
s32 func_0201f2b4(void);
void func_0201f368(void);
void func_0201f3a8(void);
void func_0201f3dc(void);
struct TextParams *func_0201f48c(s32 a0);
struct TextParams *func_0201f4a0(s32 a0);
s32 func_0201f4ec(s32 a0, void *a1);
