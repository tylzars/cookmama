#include "code_02005be0.h"
#include "console_type_detection.h"
#include "memory_arena_bounds_and_init.h"

void OS_SetProtectionRegion1(u32 a);
void *func_0200599c(u32 arenaId);
void *func_02005a88(s32 arenaId);
extern u32 OSi_MainExArenaEnabled;
void OS_SetProtectionRegion2(u32 a);

void OS_InitArenaEx(void) {
    OS_SetArenaHi(2, func_02005a88(2));
    OS_SetArenaLo(2, func_0200599c(2));
    if (OSi_MainExArenaEnabled != 0 && (OS_GetConsoleType() & 3) != 1) {
        return;
    }
    OS_SetProtectionRegion1(0x0200002b);
    OS_SetProtectionRegion2(0x023e0021);
}
