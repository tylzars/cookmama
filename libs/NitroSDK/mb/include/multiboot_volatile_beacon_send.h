#pragma once

#include "types.h"
#include "multiboot_beacon_and_game_info.h"

extern s32 data_020c6088;
extern s32 (*data_020c608c)();
extern GameInfoBlock gGameInfoBlock;
extern GameInfoList mbss;

void MBi_SendVolatBeacon(u32 ggid, u16 tgid, u32 attr);
