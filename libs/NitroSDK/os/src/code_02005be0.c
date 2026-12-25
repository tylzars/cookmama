#include "code_02005be0.h"
#include "console_type_detection.h"
#include "memory_arena_bounds_and_init.h"

void OS_SetProtectionRegion1(u32 region);
void *OS_GetInitArenaLo(u32 arenaId);
void *OS_GetInitArenaHi(s32 arenaId);
extern u32 OSi_MainExArenaEnabled;
void OS_SetProtectionRegion2(u32 region);

void OS_InitArenaEx(void) {
    OS_SetArenaHi(2, OS_GetInitArenaHi(2));
    OS_SetArenaLo(2, OS_GetInitArenaLo(2));
    if (OSi_MainExArenaEnabled != 0 && (OS_GetConsoleType() & 3) != 1) {
        return;
    }
    OS_SetProtectionRegion1(0x0200002b);
    OS_SetProtectionRegion2(0x023e0021);
}
