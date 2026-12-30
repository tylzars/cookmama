#pragma once

#include "registers.h"
#include "fixed_divide_async_and_result.h"

// Four rows of four words.
typedef struct MtxFx44 {
    /* 00 */ Vec4 mRows[4];
} MtxFx44;

void G3_RotZ(fx32 sine, fx32 cosine);
void MultRotationY(s32 sine, s32 cosine);
void MultRotationX(s32 sine, s32 cosine);
void G3i_OrthoW_(s32 top, s32 bottom, s32 left, s32 right, s32 nearPlane, s32 farPlane, s32 scaleW, int draw,
                 MtxFx44 *mtx);
