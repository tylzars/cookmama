#pragma once

#include "types.h"
#include "console_type_detection.h"

extern s32 OSi_MainExArenaEnabled;

void *OS_GetInitArenaLo(u32 id);
void *OS_GetInitArenaHi(s32 arenaId);

#define OS_ARENA_INFO_BASE 0x27ffda0

void *OS_GetArenaLo(OSArenaId id);
void *OS_GetArenaHi(OSArenaId id);

void OS_InitArenaEx(void);

void OS_InitArena(void);
