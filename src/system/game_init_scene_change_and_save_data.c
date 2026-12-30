#include "system/game_init_scene_change_and_save_data.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "graphics/picture.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "system/sound_playback.h"
#include "system/task_list_save_and_start_up.h"
#include "system/changed_save_write_and_language.h"
#include "system/memory_and_string_wrappers.h"

struct SaveData gSaveData;

#define SAVE_DATA_MAGIC 0x218

void InitGame(void) {
    gLanguagePlusOne = 1;
    InitTaskList();
    InitSound();
    InitPictures();
    InitShapePointers();
}

void FadeOutToNextScene(void) {
    struct SceneTask *work;
    struct NextSceneTask *task;

    work = GetCurrentTask();
    if (IsFadingIn() != 0) {
        return;
    }
    if (work->mSkipFadeOut == FALSE && AdvanceFadeOut() != 0x10) {
        return;
    }
    SetBrightness(0x10);
    RequestRemoveAllTasks();
    if (work->mNextSceneFunc == NULL) {
        return;
    }
    task = (struct NextSceneTask *) AddTask(StartNextScene, 0xff02);
    task->mNextSceneFunc = work->mNextSceneFunc;
    if (WriteChangedSaveData() != 0) {
        task->mNextSceneFunc = SetupSaveWriteErrorScreen;
    }
}

void StartNextScene(void) {
    struct NextSceneTask *work;
    s32 frames;

    work = GetCurrentTask();
    frames = work->mWaitFrames;
    work->mWaitFrames = frames + 1;
    if (frames == 0) {
        return;
    }
    AddTask(work->mNextSceneFunc, 0xff02);
    work->mRemoveRequested = TRUE;
}

u16 *GetSaveDataBuffer(void) {
    return &gSaveData.mCrc;
}

struct SaveData *GetSaveData(void) {
    return &gSaveData;
}

void SetSaveDataMagic(void) {
    GetSaveData()->mMagic = SAVE_DATA_MAGIC;
}

BOOL IsSaveDataValid(void) {
    struct SaveData *save;
    s32 crc;

    save = GetSaveData();
    crc = GetCRC16(0, save->mCrcStart, GetSaveDataSize() - 2);
    if (GetSaveData()->mMagic == SAVE_DATA_MAGIC) {
        return crc == GetSaveData()->mCrc;
    }
    return FALSE;
}

s32 GetSaveDataSize(void) {
    return SAVE_DATA_SIZE;
}

void CopySaveData(struct SaveData *source, u8 *dest) {
    MemcpyWrapper(dest, source, SAVE_DATA_SIZE);
}
