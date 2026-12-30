#pragma once

#include "types.h"
#include "code_02008ea4.h"
#include "code_02009990.h"
#include "code_02073e2c.h"
#include "system/task_and_memory_block.h"
#include "wireless/multiboot.h"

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
