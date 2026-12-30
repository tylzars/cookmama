#pragma once

#include "types.h"
#include "archive_register_load_and_async_end.h"
#include "file_lookup_open_and_read_request.h"
#include "sound_capture_effect.h"
#include "system/task_and_memory_block.h"
#include "cooking/cooking_state_and_save_data.h"

struct SaveData;
void InitGame(void);
void FadeOutToNextScene(void);
void StartNextScene(void);
u16 *GetSaveDataBuffer(void);
struct SaveData *GetSaveData(void);
void SetSaveDataMagic(void);
BOOL IsSaveDataValid(void);
s32 GetSaveDataSize(void);
void CopySaveData(struct SaveData *source, u8 *dest);

extern struct SaveData gSaveData;
