#pragma once

#include "types.h"

extern const s16 FX_SinCosTable_[8192];

static inline s16 FX_SinIdx(int idx) {
    return SIN_OF_ANGLE(idx);
}

static inline s16 FX_CosIdx(int idx) {
    return COS_OF_ANGLE(idx);
}

u16 FX_Atan2Idx(s32 y, s32 x);
