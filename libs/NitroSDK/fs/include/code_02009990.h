#pragma once

#include "types.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"

struct Unk020098f8;
struct Unk02009aa8Z;
struct Unk02009b30;
struct Unk02009b30Z;
struct Unk02009c90;
struct Unk0207468c;
struct Unk020c4b28;
struct Unk020c4b2cB;

struct Unk02009b30 {
    /* 00 */ u8 pad_00[0x8];
    /* 08 */ struct Unk020c4b28 *mUnk_08;
    /* 0c */ u8 pad_0c[0x24];
    /* 30 */ struct Unk020c4b2cB mUnk_30;
    /* 3c */ u8 *mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ struct Unk0207468c *mUnk_44;
};

struct Unk02009b30Z {
    /* 0 */ struct Unk020c4b2cB mUnk_00;
    /* c */ s32 pad_0c[1];
};

struct Unk0207468c {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
};

u32 func_02009990();
s32 func_02009a0c(struct Unk020098f8 *a0, void *a1, s32 a2, s32 a3, s32 a4);
u32 func_02009a64(FSFileID *a0, const char *a1);
s32 func_02009aa8(struct Unk02009aa8Z *a0, void *a1, s32 a2, s32 a3);
s32 func_02009b30(struct Unk02009b30 *a0, u8 *a1, struct Unk0207468c *a2, struct Unk0207468c *a3);
void func_02009c90(struct Unk02009c90 *a0);
