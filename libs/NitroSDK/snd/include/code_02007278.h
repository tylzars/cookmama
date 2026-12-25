#pragma once

#include "types.h"

struct Unk020c2f6c;
struct Unk020c4a28;
struct Unk020c4aa0B;

struct Unk020c2f6c {
    /* 00 */ struct Unk020c2f6c *mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ struct Unk020c4aa0B *mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
};

struct Unk020c4a28 {
    /* 0 */ struct Unk020c4a28 *mUnk_00;
    /* 4 */ u8 pad_04[0x14];
};

struct Unk020c4aa0B {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ u16 mUnk_08;
    /* a */ u16 mUnk_0a;
};

extern struct Unk020c4a28 sFreeList;
extern struct Unk020c2f6c *sReserveList;

s32 SND_CountReservedCommand(void);
s32 SND_CountFreeCommand(void);
