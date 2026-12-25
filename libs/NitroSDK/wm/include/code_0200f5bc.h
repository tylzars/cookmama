#pragma once

#include "types.h"
#include "wireless_library_init_and_messaging.h"
#include "code_0200f4ac.h"

typedef struct Unk0200f5bc {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u8 mUnk_02[2];
    /* 04 */ void *mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u32 mUnk_0c;
    /* 10 */ u32 mUnk_10;
    /* 14 */ Unk0200f518 mUnk_14;
} Unk0200f5bc;

s32 StartMpFromParameterBlock(WirelessMessageCallback a0, void *a1, s32 a2, u32 a3, u16 a4, Unk0200f518 *a5);
