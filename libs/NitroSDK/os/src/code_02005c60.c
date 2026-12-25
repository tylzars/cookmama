#include "code_02005c60.h"
#include "types.h"
#include "console_type_detection.h"

void OS_SetArenaLo(OSArenaId id, void *newLo);
void *func_0200599c(u32 arenaId);
void OS_SetArenaHi(OSArenaId id, void *newHi);
void *func_02005a88(s32 arenaId);
extern u32 OSi_Initialized;

void OS_InitArena(void) {
    if (OSi_Initialized != 0) {
        return;
    }
    OSi_Initialized = 1;
    OS_SetArenaHi(0, func_02005a88(0));
    OS_SetArenaLo(0, func_0200599c(0));
    OS_SetArenaLo(2, 0);
    OS_SetArenaHi(2, 0);
    OS_SetArenaHi(3, func_02005a88(3));
    OS_SetArenaLo(3, func_0200599c(3));
    OS_SetArenaHi(4, func_02005a88(4));
    OS_SetArenaLo(4, func_0200599c(4));
    OS_SetArenaHi(5, func_02005a88(5));
    OS_SetArenaLo(5, func_0200599c(5));
    OS_SetArenaHi(6, func_02005a88(6));
    OS_SetArenaLo(6, func_0200599c(6));
}
