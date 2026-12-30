#include "rom_table_preload.h"
#include "archive_register_load_and_async_end.h"
#include "system/task_and_memory_block.h"

s32 FS_TryLoadTable(struct MemoryBlock *mem, s32 size) {
    return FS_LoadArchiveTables(&fsi_arc_rom, (s32) mem, size);
}
