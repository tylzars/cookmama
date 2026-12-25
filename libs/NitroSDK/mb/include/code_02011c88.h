#pragma once

#include "types.h"
#include "multiboot_beacon_and_game_info.h"

struct Unk020c6090;

extern u8 data_020c6088[];
extern s32 (*data_020c608c)();
extern u8 data_020c60c8[];
extern u8 data_020c60d0[];
extern u8 gGameInfoBlock[];
extern struct Unk020c6090 mbss;

void MBi_SendVolatBeacon(u32 a0, u16 a1, u32 a2);
