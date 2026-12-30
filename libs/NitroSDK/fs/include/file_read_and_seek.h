#pragma once

#include "types.h"
#include "archive_lookup_by_name.h"

// Where the offset of a seek counts from.
enum {
    FILE_SEEK_START = 0,
    FILE_SEEK_CURRENT = 1,
    FILE_SEEK_END = 2,
};

BOOL FS_SeekFile(FSFile *file, s32 offset, s32 origin);
s32 FS_ReadFile(void *file, void *dst, s32 len);
