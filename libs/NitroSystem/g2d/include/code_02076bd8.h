#pragma once

#include "types.h"
#include "animation_data_unpack.h"
#include "cell_data_unpack.h"
#include "code_02076fc8.h"

typedef struct Unk02076bd8 {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u32 *mUnk_04;
    /* 08 */ u32 *mUnk_08;
} Unk02076bd8;

typedef struct Unk02076bd8B {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ Unk02076bd8 *mUnk_04;
} Unk02076bd8B;

struct Unk02076bd8C {
    /* 00 */ u8 mUnk_00[8];
    /* 08 */ Unk02076bd8B mUnk_08;
};

void NNS_G2dUnpackNAN(AnimBank *bank);
void func_02076d50(NNSG2dBinaryFileHeader *a0, AnimBank **a1);
s32 func_02076d5c(NNSG2dBinaryFileHeader *a0, AnimBank **a1);
void NNS_G2dUnpackNCE(NNSG2dCellDataBank *bank);
