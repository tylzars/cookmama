#pragma once

#include "types.h"
#include "multiboot_beacon_and_game_info.h"

void MB_AddGameInfo(GameInfoEntry *newEntry);
s32 mystrlen(const u16 *string);
void MB_UpdateGameInfoMember(GameInfoEntry *entry, const void *records, u32 recordMask, u16 value);
