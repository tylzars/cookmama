#include "steps/mash_potato.h"
#include "animation_controller_frame_playback.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "graphics/picture.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "graphics/text.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "system/touch.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "registers.h"

struct MashPotatoPosition gMashPotatoPiecePositions[16] = {
    {0x7f, 0x70}, {0x8b, 0x63}, {0x91, 0x78}, {0x7f, 0x85}, {0x6e, 0x7b}, {0x6b, 0x67}, {0x78, 0x59}, {0x9d, 0x68},
    {0x94, 0x54}, {0x9f, 0x89}, {0x66, 0x8f}, {0x5b, 0x73}, {0x60, 0x5c}, {0x8e, 0x8b}, {0x75, 0x90}, {0xa8, 0x78}};

// [0] sp00
// [1] font
// [2] ksp01
struct PictureFiles gMashPotatoFiles[3];

void MashPotatoInit(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    gMashPotatoNextScene = NULL;
    MashPotatoLoadScreen();
    MashPotatoLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(MashPotatoStart, 0x10);
    task->mUpdateCallback = MashPotatoUpdate;
    task->mExitCallback = MashPotatoExit;
    SetDisplaysOn(1);
}

void MashPotatoUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gMashPotatoNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gMashPotatoNextScene = NULL;
    }
}

void MashPotatoExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    MashPotatoRelease();
}

s32 MashPotatoLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&background, NULL);
    LoadPaletteRange(0, 1, 5, 5, "data/com/bg/MG_bg01_b00b.NCLR");
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void MashPotatoLoad(void) {
    struct PictureFileNames fileNames[2] = {
        {{0, 0, "data/yama/sp/MG007_sp00.NCBR", "data/yama/sp/MG007_sp00.NCER", 0, "data/yama/sp/MG007_sp00.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", 0, "data/com/obj/MG_a_ksp01.NCLR"}},
    };

    LoadPictureFiles(&fileNames[0], &gMashPotatoFiles[0]);
    LoadPictureFiles(&fileNames[1], &gMashPotatoFiles[2]);
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(FONT_SCREEN_SUB, &gMashPotatoFiles[1]);
}

void MashPotatoRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gMashPotatoFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 3);
}

void MashPotatoStart(void) {
    void (**update)();

    update = GetCurrentTask();
    PrintStepTitle(&gMashPotatoFiles[1]);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0x4b0);
    MashPotatoCreatePictures();
    *update = MashPotatoWaitStart;
}

void MashPotatoCreatePictures(void) {
    struct MashPotatoWork *work;
    struct Picture *backPicture;
    s32 i;

    work = GetCurrentTask();
    backPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMashPotatoFiles[2], 0, -1, 0);
    backPicture->mX = 0x80;
    backPicture->mY = 0x60;
    backPicture->mPriority = 0x3f;
    for (i = 0; i < 0x10; i++) {
        work->mPieces[i] = (struct MashPotatoPieceWork *) AddTask(MashPotatoPieceInit, 0x10);
        work->mPieces[i]->mX = gMashPotatoPiecePositions[i].mX;
        work->mPieces[i]->mY = gMashPotatoPiecePositions[i].mY - 0x10;
        work->mPieces[i]->mPriority = i + 0xa;
    }
}

void MashPotatoPieceInit(void) {
    struct MashPotatoPieceWork *work;
    struct RandomState *random;

    work = GetCurrentTask();
    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    work->mBaseCell = (u16) ((u32) ((random->mValue >> 0x10) * 3) >> 0x10) * 5;
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMashPotatoFiles[0], work->mBaseCell, -1, 0);
    work->mPicture->mX = work->mX;
    work->mPicture->mY = work->mY;
    work->mPicture->mPriority = work->mPriority;
    work->mMashedPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMashPotatoFiles[0], work->mBaseCell + 4, -1, 0);
    work->mMashedPicture->mX = work->mX;
    work->mMashedPicture->mY = work->mY;
    work->mMashedPicture->mPriority = 0x3e;
    work->mMashedPicture->mAlpha = 0;
    work->mUpdateCallback = NopMashPotatoPiece;
}

void (*gMashPotatoNextScene)();

void NopMashPotatoPiece(void) {
    GetCurrentTask();
}

void MashPotatoWaitStart(void) {
    void (**update)();

    update = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    ShowYajiAnim0(0x80, 0x60);
    *update = MashPotatoPlay;
}

void MashPotatoPlay(void) {
    struct MashPotatoWork *work;

    work = GetCurrentTask();
    MashPotatoMashPiece();
    if (GetClockState() != CLOCK_TIME_UP && work->mMashCount != 0x30) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = MashPotatoWaitEnd;
}

void MashPotatoWaitEnd(void) {
    struct MashPotatoWork *work;
    s32 mashCount;

    work = GetCurrentTask();
    if (work->mEndFrames == 0) {
        mashCount = work->mMashCount;
        if (mashCount >= 0x30) {
            RecordStepResult(STEP_RESULT_GOOD);
        } else if (mashCount >= 0x26) {
            RecordStepResult(STEP_RESULT_FAIR);
        } else {
            RecordStepResult(STEP_RESULT_POOR);
        }
    }
    work->mEndFrames = work->mEndFrames + 1;
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gMashPotatoNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

// Mashes one touched piece, the least mashed ones first.
void MashPotatoMashPiece(void) {
    struct MashPotatoWork *work;
    s32 j;
    s32 i;

    work = GetCurrentTask();
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 0x10; j++) {
            if (i == work->mPieces[j]->mMashLevel && IsPicturePressed(work->mPieces[j]->mPicture, 0) != 0) {
                SetYajiState(YAJI_STATE_HIDE4);
                PlaySoundEffect(0x4b);
                work->mPieces[j]->mMashLevel++;
                work->mMashCount++;
                SetPictureCell(work->mPieces[j]->mPicture, work->mPieces[j]->mBaseCell + work->mPieces[j]->mMashLevel);
                work->mPieces[j]->mPicture->mPriority += 0xa;
                if (work->mPieces[j]->mMashLevel == 3) {
                    work->mPieces[j]->mMashedPicture->mAlpha = 0x1f;
                }
                return;
            }
        }
    }
}
