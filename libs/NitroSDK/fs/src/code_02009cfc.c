#include "code_02009cfc.h"
#include "code_02008ea4.h"
#include "system/task_and_memory_block.h"

s32 FS_TryLoadTable(struct MemoryBlock *mem, s32 size) {
    return FS_LoadArchiveTables(&fsi_arc_rom, (s32) mem, size);
}
