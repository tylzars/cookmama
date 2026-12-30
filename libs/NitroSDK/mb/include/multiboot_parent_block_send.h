#pragma once

#include "types.h"

u32 MBi_calc_nextsendblock(u32 first, u32 second);
void MBi_calc_sendblock(u32 entryIndex);
s32 MBi_CommParentSendData(void);

extern u32 gNextSendBlockSetMask;
