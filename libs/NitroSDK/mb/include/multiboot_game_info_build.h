#pragma once

#include "multiboot_file_register_and_segment_copy.h"
#include "multiboot_beacon_and_game_info.h"

void MBi_MakeGameInfo(GameInfoEntry *entry, MBGameRegistry *params, void *record);
