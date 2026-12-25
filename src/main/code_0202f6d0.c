#include "main/code_0202f6d0.h"
#include "main/code_0202ec14.h"
#include "main/code_0202f000.h"
#include "main/code_0202f74c.h"
#include "main/code_02053788.h"

u8 gLanguagePlusOne;

u8 gSavedSaveData[272];

BOOL WriteChangedSaveData(void) {
    s32 error;

    error = 0;
    if (MemcmpWrapper(&gSaveData.mCrc, gSavedSaveData, SAVE_DATA_SIZE) != 0) {
        gSaveData.mCrc = GetCRC16(error, ((struct SaveData *) &gSaveData)->mUnk_02, 0x106);
        error = WriteSaveData();
        CopySaveData(&gSaveData, gSavedSaveData);
    }
    return error;
}

s32 GetLanguage(void) {
    return (gLanguagePlusOne - 1) & 0xff;
}
