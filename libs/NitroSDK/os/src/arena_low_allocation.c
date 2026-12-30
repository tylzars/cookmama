#include "arena_low_allocation.h"
#include "arena_init_and_bound_queries.h"
#include "memory_arena_bounds_and_init.h"

void *OS_AllocFromArenaLo(OSArenaId id, u32 size, u32 align) {
    u32 arenaLo = (u32) OS_GetArenaLo(id);
    u32 block;
    u32 newArenaLo;

    if (arenaLo == 0) {
        return 0;
    }
    block = ~(align - 1) & (arenaLo + align - 1);
    newArenaLo = block + size;
    newArenaLo = ~(align - 1) & (newArenaLo + align - 1);
    if (newArenaLo > (u32) OS_GetArenaHi(id)) {
        return 0;
    }
    OS_SetArenaLo(id, (void *) newArenaLo);
    return (void *) block;
}
