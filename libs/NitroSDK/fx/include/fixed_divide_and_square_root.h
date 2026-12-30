#pragma once

#include "registers.h"

typedef s32 fx32;

typedef s64 fx64;

void FX_DivAsync(fx32 numer, fx32 denom);
void FX_InvAsync(fx32 denom);
fx32 FX_GetDivResult(void);
fx64 FX_GetDivResultFx64c(void);
