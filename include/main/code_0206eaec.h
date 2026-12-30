#pragma once

#include "types.h"
#include "touch_panel_calibration_and_sampling.h"
#include "wireless/wireless_session.h"

struct VramBlock;

void InitVramPool(s32 pool, s32 count, s32 size);
void FreeVramPool(s32 pool);
void FreeAllVramPools(void);
struct VramBlock *AllocVramBlock(s32 pool, u32 size);
struct VramBlock *FindUnusedVramBlock(s32 pool);
void FreeVramBlock(struct VramBlock *block);
