#pragma once

#include "types.h"
#include "archive_lookup_by_name.h"

FSResult FSi_ReadMemoryCore(FSArchive *archive, void *dst, u32 pos, u32 size);
