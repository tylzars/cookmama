#pragma once

#include "types.h"
#include "archive_lookup_by_name.h"

extern s32 (*const data_02080a84[9])();

s32 FSi_TranslateCommand(FSFile *file, u32 command);
