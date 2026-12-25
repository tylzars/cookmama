#pragma once

#include "types.h"
#include "cell_data_unpack.h"
#include "code_02076fc8.h"
#include "code_0207705c.h"

struct Unk02076ed4 {
    /* 00 */ u8 mUnk_00[8];
    /* 08 */ Unk0207705c mUnk_08;
};

s32 func_02076e84(NNSG2dBinaryFileHeader *a0, NNSG2dCellDataBank **a1);
void func_02076ed4(struct Unk02076ed4 *a0);
