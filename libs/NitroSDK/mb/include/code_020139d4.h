#pragma once

#include "types.h"

struct Unk020139d4;

struct Unk020139d4 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
};

void MBi_ChildPortCallback(struct Unk020139d4 *portMessage);
