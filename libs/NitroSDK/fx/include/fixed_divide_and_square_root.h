#pragma once

#include "registers.h"

#define MUL_Q12_TRUNC(a, b) ((s32) ((s64) (a) * (b) >> 12))
#define CROSS2_Q12_ROUNDED(leftFirst, rightFirst, leftSecond, rightSecond)                                             \
    (((s64) (leftFirst) * (rightFirst) - (s64) (leftSecond) * (rightSecond) + 0x800) >> 12)
#define DIVCNT_MODE_64_64 2
#define SQRTCNT_MODE_64 1
#define DOT3_Q12_ROUNDED(leftFirst, rightFirst, leftSecond, rightSecond, leftThird, rightThird)                        \
    (((s64) (leftFirst) * (rightFirst) + (s64) (leftSecond) * (rightSecond) + (s64) (leftThird) * (rightThird) +       \
      0x800) >>                                                                                                        \
     12)
#define DIVCNT_MODE_64_32 1
#define CROSS64(a, d, b, c) ((fx64) (a) * (d) - (fx64) (b) * (c))
#define ROUND12(x) ((fx32) (((x) + (fx64) 0x800) >> 12))
#define CROSS2_Q12_ROUNDED_S64LAST(leftFirst, rightFirst, leftSecond, rightSecond)                                \
    ((s32) (((s64) (leftFirst) * (rightFirst) - (leftSecond) * (s64) (rightSecond) + 0x800) >> 12))
#define CROSS2_Q12(leftFirst, rightFirst, leftSecond, rightSecond)                                                 \
    (((s64) (leftFirst) * (rightFirst) - (s64) (leftSecond) * (rightSecond)) >> 12)
#define DOT4_Q12(leftFirst, rightFirst, leftSecond, rightSecond, leftThird, rightThird, leftFourth, rightFourth)   \
    (((s64) (leftFirst) * (rightFirst) + (s64) (leftSecond) * (rightSecond) + (s64) (leftThird) * (rightThird) +       \
      (s64) (leftFourth) * (rightFourth)) >>                                                                           \
     12)
#define DOT3_Q12(leftFirst, rightFirst, leftSecond, rightSecond, leftThird, rightThird)                                \
    (((s64) (leftFirst) * (rightFirst) + (s64) (leftSecond) * (rightSecond) + (s64) (leftThird) * (rightThird)) >> 12)

typedef s32 fx32;

typedef s64 fx64;

void FX_DivAsync(fx32 numer, fx32 denom);
void FX_InvAsync(fx32 denom);
fx32 FX_GetDivResult(void);
fx64 FX_GetDivResultFx64c(void);
