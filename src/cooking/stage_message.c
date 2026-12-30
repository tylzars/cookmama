#include "cooking/stage_message.h"
#include "fixed_arctangent.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "terminate_by_endless_halt.h"
#include "file_path_and_open_close_commands.h"
#include "microphone_last_sample_address.h"
#include "microphone_init_and_sampling.h"
#include "power_management_commands.h"
#include "system/task_and_memory_block.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "graphics/picture.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "widgets/piece_counter.h"
#include "widgets/button.h"
#include "system/touch.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "registers.h"

void (*gStageMessageNextScene)();
struct PictureFiles gStageMessageFiles;

void StageMessageInit(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    gStageMessageNextScene = NULL;
    StageMessageInitDisplay();
    StageMessageLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(FALSE);
    AddTask(StageMessageStart, 0x10);
    task->mUpdateCallback = StageMessageUpdate;
    task->mExitCallback = StageMessageExit;
    SetDisplaysOn(1);
}

void StageMessageUpdate(void) {
    struct SceneTask *task;
    void (*next)();

    task = GetCurrentTask();
    next = gStageMessageNextScene;
    if (next != NULL) {
        task->mNextSceneFunc = next;
        task->mUpdateCallback = FadeOutToNextScene;
        gStageMessageNextScene = NULL;
    }
}

void StageMessageExit(void) {
    FreeAllPictures();
    StageMessageRelease();
}

s32 StageMessageInitDisplay(void) {
    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_OBJ);
    reg_GX_POWCNT = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    ((vu16 *) HW_BG_PLTT)[0] = 0xffff;
    ((vu16 *) HW_DB_BG_PLTT)[0] = 0xffff;
    return HW_DB_BG_PLTT;
}

void StageMessageLoad(void) {
    struct PictureFileNames names = {
        {0, 0, "data/yama/sp/MG_mess00*.NCBR", "data/yama/sp/MG_mess000.NCER", 0, "data/yama/sp/MG_mess000.NCLR"}};

    LoadPictureFiles(&names, &gStageMessageFiles);
}

void StageMessageRelease(void) {
    ReleasePictureFiles(&gStageMessageFiles);
}

void StageMessageStart(void) {
    void (**handler)();

    handler = GetCurrentTask();
    StageMessageCreatePictures();
    *handler = StageMessageWaitFadeIn;
}

void StageMessageCreatePictures(void) {
    struct StageMessageWork *work;
    struct CookingState *scene;

    work = GetCurrentTask();
    scene = GetCooking();
    work->mCell0Picture = CreatePicture(PICTURE_KIND_3D_CELL, &gStageMessageFiles, 0, -1, PICTURE_SCALED);
    work->mCell0Picture->mX = 0x80;
    work->mCell0Picture->mY = 0x60;
    work->mCell0Picture->mScaleX = 0;
    work->mCell0Picture->mScaleY = 0;
    work->mRemainingPicture =
        CreatePicture(PICTURE_KIND_3D_CELL, &gStageMessageFiles,
                      scene->mStage.mStageCount + 2 - scene->mStage.mStageIndex, -1, PICTURE_SCALED);
    work->mRemainingPicture->mX = 0x80;
    work->mRemainingPicture->mY = 0x60;
    work->mRemainingPicture->mScaleX = 0;
    work->mRemainingPicture->mScaleY = 0;
    work->mCell1Picture = CreatePicture(PICTURE_KIND_3D_CELL, &gStageMessageFiles, 1, -1, PICTURE_SCALED);
    work->mCell1Picture->mX = 0x80;
    work->mCell1Picture->mY = 0x60;
    work->mCell1Picture->mScaleX = 0;
    work->mCell1Picture->mScaleY = 0;
}

void StageMessageWaitFadeIn(void) {
    void (**handler)();

    handler = GetCurrentTask();
    if (IsFadingIn() == 0) {
        *handler = StageMessagePopIn;
    }
}

void StageMessagePopIn(void) {
    struct StageMessageWork *work;
    u16 scale;
    s32 frame;
    s32 shrink;
    s32 grow;
    struct Picture *cell1;
    struct Picture *remaining;
    struct Picture *cell0;

    work = GetCurrentTask();
    scale = 0x1000;
    work->mStateFrames = work->mStateFrames + 1;
    frame = work->mStateFrames;
    if (frame <= 9) {
        grow = frame * 0x1800;
        scale = grow / 9;
    } else if (frame <= 0xc) {
        shrink = frame - 9 << 0xb;
        scale = 0x1800 - shrink / 3;
    }
    work->mCell1Picture->mScaleY = scale;
    cell1 = work->mCell1Picture;
    cell1->mScaleX = cell1->mScaleY;
    work->mRemainingPicture->mScaleY = work->mCell1Picture->mScaleX;
    remaining = work->mRemainingPicture;
    remaining->mScaleX = remaining->mScaleY;
    work->mCell0Picture->mScaleY = work->mRemainingPicture->mScaleX;
    cell0 = work->mCell0Picture;
    cell0->mScaleX = cell0->mScaleY;
    if (work->mStateFrames != 0x3c) {
        return;
    }
    gStageMessageNextScene = GetCooking()->mStepInfo->mSceneFunc;
    work->mRemoveRequested = TRUE;
}
