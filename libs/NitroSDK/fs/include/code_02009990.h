#pragma once

#include "types.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"

struct Unk020098f8;
struct Unk02009c90;
struct Unk0207468c;

struct Unk0207468c {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
};

u32 func_02009990();
s32 func_02009a0c(struct Unk020098f8 *a0, void *a1, s32 a2, s32 a3, s32 a4);
u32 func_02009a64(FSFileID *a0, const char *a1);
s32 func_02009aa8(FSFile *a0, void *a1, s32 a2, u32 a3);
u32 func_02009b30(FSFile *a0, const u8 *a1, FileCommandData *a2, FileCommandData *a3);
void func_02009c90(struct Unk02009c90 *a0);
