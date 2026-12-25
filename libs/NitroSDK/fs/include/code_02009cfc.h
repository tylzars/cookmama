#pragma once

#include "types.h"
#include "code_02008ea4.h"

struct MemoryBlock;

extern FSArchive fsi_arc_rom;

s32 FS_TryLoadTable(struct MemoryBlock *mem, s32 size);
