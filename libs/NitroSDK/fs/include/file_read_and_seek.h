#pragma once

#include "types.h"
#include "archive_lookup_by_name.h"

BOOL FS_SeekFile(FSFile *file, s32 offset, s32 origin);
s32 FS_ReadFile(void *file, void *dst, s32 len);
