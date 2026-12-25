#pragma once

#include "types.h"
#include "multiboot_communication.h"

struct Unk0200fe88;
struct Unk0200fe88B;
struct Unk0200fe88C;

struct Unk0200fe88 {
    /* 00 */ u8 pad_00[0x10];
    /* 10 */ struct Unk0200fe88B *mUnk_10;
    /* 14 */ struct Unk0200fe88C *mUnk_14;
};

struct Unk0200fe88B {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ void *mUnk_08;
    /* c */ s32 mUnk_0c;
};

struct Unk0200fe88C {
    /* 00 */ u8 pad_00[0x10];
    /* 10 */ u8 mUnk_10[0x4];
    /* 14 */ s32 mUnk_14;
};

void MBi_ReloadCache(DataRangeLoadJob *a0);
