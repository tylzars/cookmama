#pragma once

#include "types.h"
#include "code_020091a8.h"

#define ARCHIVE_RESULT_RUNNING_IN_BACKGROUND 6

FSResult FSi_ReadRomCallback(FSArchive *archive, void *dst, u32 src, u32 len);
