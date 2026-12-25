#pragma once

#include "types.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"

struct Unk02009230Z;
struct Unk02009828;

struct Unk02009230Z {
    /* 00 */ s32 pad_00[8];
    /* 20 */ struct Unk02009828 mUnk_20;
};

void func_020091f8(FSArchive *a0);
u32 func_02009230(FSFile *a0, u32 a1);
