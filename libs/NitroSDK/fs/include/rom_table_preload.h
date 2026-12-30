#pragma once

#include "types.h"
#include "archive_register_load_and_async_end.h"

struct MemoryBlock;

extern FSArchive fsi_arc_rom;

s32 FS_TryLoadTable(struct MemoryBlock *mem, s32 size);
