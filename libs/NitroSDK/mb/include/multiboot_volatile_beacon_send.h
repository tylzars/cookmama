#pragma once

#include "types.h"
#include "multiboot_beacon_and_game_info.h"

extern s32 sSendVolatCallbackTimming;
extern s32 (*sSendVolatCallback)();
extern GameInfoBlock gGameInfoBlock;
extern GameInfoList mbss;

void MBi_SendVolatBeacon(u32 ggid, u16 tgid, u32 attr);
