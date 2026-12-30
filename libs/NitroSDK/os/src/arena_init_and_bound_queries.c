#include "arena_init_and_bound_queries.h"
#include "interrupt_stack_checker_setup.h"
#include "memory_arena_bounds_and_init.h"
#include "memory_protection.h"

s32 OSi_MainExArenaEnabled;
u32 OSi_Initialized;

void OS_InitArena(void) {
    if (OSi_Initialized != 0) {
        return;
    }
    OSi_Initialized = 1;
    OS_SetArenaHi(0, OS_GetInitArenaHi(0));
    OS_SetArenaLo(0, OS_GetInitArenaLo(0));
    OS_SetArenaLo(2, 0);
    OS_SetArenaHi(2, 0);
    OS_SetArenaHi(3, OS_GetInitArenaHi(3));
    OS_SetArenaLo(3, OS_GetInitArenaLo(3));
    OS_SetArenaHi(4, OS_GetInitArenaHi(4));
    OS_SetArenaLo(4, OS_GetInitArenaLo(4));
    OS_SetArenaHi(5, OS_GetInitArenaHi(5));
    OS_SetArenaLo(5, OS_GetInitArenaLo(5));
    OS_SetArenaHi(6, OS_GetInitArenaHi(6));
    OS_SetArenaLo(6, OS_GetInitArenaLo(6));
}

void OS_InitArenaEx(void) {
    OS_SetArenaHi(2, OS_GetInitArenaHi(2));
    OS_SetArenaLo(2, OS_GetInitArenaLo(2));
    if (OSi_MainExArenaEnabled != 0 && (OS_GetConsoleType() & 3) != 1) {
        return;
    }
    OS_SetProtectionRegion1(0x0200002b);
    OS_SetProtectionRegion2(0x023e0021);
}

void *OS_GetArenaHi(OSArenaId id) {
    return SYSTEM_WORK_PTR->mArenaInfo.hi[id];
}

// Returns the Lo bound of the arena.
void *OS_GetArenaLo(OSArenaId id) {
    return SYSTEM_WORK_PTR->mArenaInfo.lo[id];
}

void *OS_GetInitArenaHi(s32 arenaId) {
    switch (arenaId) {
        case ARENA_SLOT_MAIN_RAM:
            return (void *) 0x23e0000;
        case ARENA_SLOT_MAIN_RAM_EXTRA:
            if (OSi_MainExArenaEnabled == 0 || (OS_GetConsoleType() & 3) == 1) {
                return (void *) 0;
            }
            return (void *) 0x2700000;
        case ARENA_SLOT_ITCM:
            return (void *) 0x2000000;
        case ARENA_SLOT_DTCM: {
            u32 irqStackBottom = (u32) &OSi_IrqThreadQueue + 0x3f80 - (u32) SDK_IRQ_STACKSIZE;
            s32 sysStackSize = (s32) SDK_SYS_STACKSIZE;

            if (sysStackSize == 0) {
                u32 dtcmStart = (u32) &OSi_IrqThreadQueue;

                if (dtcmStart < 0x27e0060) {
                    dtcmStart = 0x27e0060;
                }
                return (void *) dtcmStart;
            }
            if (sysStackSize < 0) {
                return (void *) (0x27e0060 - sysStackSize);
            }
            return (void *) (irqStackBottom - sysStackSize);
        }
        case ARENA_SLOT_SHARED:
            return (void *) 0x27ff680;
        case ARENA_SLOT_WRAM:
            return (void *) 0x37f8000;
    }
    return (void *) 0;
}

void *OS_GetInitArenaLo(u32 id) {
    switch (id) {
        case ARENA_SLOT_MAIN_RAM:
            return (void *) 0x2117500;
        case ARENA_SLOT_MAIN_RAM_EXTRA:
            if (OSi_MainExArenaEnabled == 0 || (OS_GetConsoleType() & 3) == 1) {
                return (void *) 0;
            }
            return (void *) 0x23e0000;
        case ARENA_SLOT_ITCM:
            return (void *) 0x1ff8320;
        case ARENA_SLOT_DTCM:
            return (void *) 0x27e0060;
        case ARENA_SLOT_SHARED:
            return (void *) 0x27ff000;
        case ARENA_SLOT_WRAM:
            return (void *) 0x37f8000;
    }
    return (void *) 0;
}
