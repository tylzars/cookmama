#pragma once

#include "types.h"

u16 MBi_calc_cksum(const u16 *data, s32 byteCount);
s32 MBi_BlockHeaderEnd(s32 size, u16 childMask, void *data);
