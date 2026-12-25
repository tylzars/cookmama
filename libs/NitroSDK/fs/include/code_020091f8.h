#pragma once

#include "types.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"

void FS_InitArchive(FSArchive *archive);
u32 FSi_SendCommand(FSFile *file, u32 command);
