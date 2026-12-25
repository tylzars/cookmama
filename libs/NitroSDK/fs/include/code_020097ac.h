#pragma once

#include "types.h"
#include "code_020091a8.h"

BOOL FS_SeekFile(FSFile *file, s32 offset, s32 origin);
s32 FS_ReadFile(void *file, void *dst, s32 len);
