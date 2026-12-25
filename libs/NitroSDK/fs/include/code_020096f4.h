#pragma once

#include "types.h"
#include "code_020091a8.h"

FSResult FSi_WriteMemCallback(FSArchive *archive, const void *src, u32 pos, u32 size);
FSResult FSi_ReadMemCallback(FSArchive *archive, void *dst, u32 pos, u32 size);
