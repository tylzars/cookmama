#pragma once

#include "types.h"
#include "archive_register_load_and_async_end.h"
#include "file_lookup_open_and_read_request.h"
#include "sound_capture_effect.h"
#include "system/task_and_memory_block.h"

BOOL WriteChangedSaveData(void);
s32 GetLanguage(void);

extern u8 gLanguagePlusOne;
extern u8 gSavedSaveData[];
