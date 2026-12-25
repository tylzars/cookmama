#pragma once

#include "types.h"
#include "multiboot_communication.h"

extern MBiParam *p_mbi_param;

u32 MBi_CommEnd(void);
void MBi_OnReset(void);
s32 MBi_CallReset(void);
