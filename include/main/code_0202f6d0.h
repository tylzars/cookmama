#pragma once

#include "types.h"
#include "code_02008ea4.h"
#include "code_02009990.h"
#include "code_02073e2c.h"
#include "system/task_and_memory_block.h"

BOOL WriteChangedSaveData(void);
s32 GetLanguage(void);

extern u8 gLanguagePlusOne;
extern u8 gSavedSaveData[];
