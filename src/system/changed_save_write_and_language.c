#include "system/changed_save_write_and_language.h"
#include "cooking/cooking_state_and_save_data.h"
#include "system/sound_playback.h"
#include "system/task_list_save_and_start_up.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/memory_and_string_wrappers.h"

u8 gLanguagePlusOne;

u8 gSavedSaveData[272];

BOOL WriteChangedSaveData(void) {
    s32 error;

    error = 0;
    if (MemcmpWrapper(&gSaveData.mCrc, gSavedSaveData, SAVE_DATA_SIZE) != 0) {
        gSaveData.mCrc = GetCRC16(error, ((struct SaveData *) &gSaveData)->mCrcStart, 0x106);
        error = WriteSaveData();
        CopySaveData(&gSaveData, gSavedSaveData);
    }
    return error;
}

s32 GetLanguage(void) {
    return (gLanguagePlusOne - 1) & 0xff;
}
