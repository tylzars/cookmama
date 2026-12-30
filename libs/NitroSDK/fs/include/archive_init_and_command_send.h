#pragma once

#include "types.h"
#include "archive_register_load_and_async_end.h"
#include "archive_lookup_by_name.h"

void FS_InitArchive(FSArchive *archive);
u32 FSi_SendCommand(FSFile *file, u32 command);
