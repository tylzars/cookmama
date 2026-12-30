#pragma once

#include "types.h"
#include "archive_lookup_by_name.h"

extern s32 (*const fsi_default_command[9])();

s32 FSi_TranslateCommand(FSFile *file, u32 command);
