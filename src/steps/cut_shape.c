#include "steps/cut_shape.h"
#include "file_path_and_open_close_commands.h"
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
#include "widgets/piece_counter.h"
#include "system/touch.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "widgets/yaji.h"
#include "widgets/button.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "steps/tenderize.h"
#include "steps/stew.h"
#include "steps/melt_butter.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "registers.h"

// [0] sp10
// [1] oj00
// [2] font
struct PictureFiles gCutShapeFiles[3];
struct CutShapePictures gCutShapePictures;

void CutShapeInit(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    CutShapeLoadScreen();
    CutShapeLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    RequestNextScene(NULL);
    AddTask(CutShapeStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = CutShapeExit;
    SetDisplaysOn(1);
}

void CutShapeExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0xcb; i++) {
        ((s32 *) &gCutShapePictures)[i] = 0;
    }
    CutShapeRelease();
}

s32 CutShapeLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/tonaki/bg/MG_bg54_a00b.NCGR", 0, "data/tonaki/bg/MG_bg54_a00b.NSCR"}, 0, 1, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 8, "data/tonaki/bg/MG_bg54_a00b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                     (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void CutShapeLoad(void) {
    struct PictureFileNames pictureNames[3] = {
        {{0, 0, "data/tonaki/obj/MG054_sp10.NCBR", "data/tonaki/obj/MG054_sp10.NCER", 0,
          "data/tonaki/obj/MG054_sp10.NCLR"}},
        {{1, "data/tonaki/obj/MG054_oj00.NCGR", 0, "data/tonaki/obj/MG054_oj00.NCER", 0,
          "data/tonaki/obj/MG054_oj00.NCLR"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    LoadPictureFiles(&pictureNames[0], &gCutShapeFiles[0]);
    LoadPictureFiles(&pictureNames[1], &gCutShapeFiles[1]);
    LoadPictureFiles(&pictureNames[2], &gCutShapeFiles[2]);
    CreateCookUPictures(0);
    InitBubble(&gCutShapeFiles[2]);
    LoadFontPalette(3);
}

void CutShapeRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gCutShapeFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 3);
}

void CutShapeStart(void) {
    struct CutShapeWork *work;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mUnk_28 = 0;
    work->mCutCount = 0;
    work->mCleanCount = 0;
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(0x258);
    ShowPieceCounter(0x36, 0xf);
    CutShapePrintTitle();
    CutShapeCreatePictures();
    work->mUpdateCallback = CutShapeWaitStart;
}

void CutShapeWaitStart(void) {
    struct CutShapeWork *work;
    char *bubbleTexts[5] = {"How many $can you take?", "How many $can you take?", "How many $can you take?",
                            "How many $can you take?", "How many $can you take?"};

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    work->mUpdateCallback = CutShapePlay;
    ShowBubble(bubbleTexts[GetLanguage()]);
}

s32 CutShapePrintTitle(void) {
    return PrintStepTitle(&gCutShapeFiles[2]);
}

void CutShapeCreatePictures(void) {
    u32 windowBits;

    gCutShapePictures.mPictures[0] = CreatePicture(PICTURE_KIND_MAIN, &gCutShapeFiles[1], 0, -1, PICTURE_CELL_BOUNDS);
    PlacePicture(gCutShapePictures.mPictures[0], 0x80, 0x60, 2);
    gCutShapePictures.mPictures[1] = CreatePicture(PICTURE_KIND_MAIN, &gCutShapeFiles[1], 1, -1, 0);
    PlacePicture(gCutShapePictures.mPictures[1], 0x80, 0x60, 0);
    SetPictureWindowMode(gCutShapePictures.mPictures[1]);
    gCutShapePictures.mCutterPicture = CreatePicture(PICTURE_KIND_MAIN, &gCutShapeFiles[1], 3, -1, 0);
    PlacePicture(gCutShapePictures.mCutterPicture, -0x32, 0x60, 0);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_WINDOWS_MASK) | DISPLAY_WINDOW_OBJ;
    windowBits = (reg_G2_WINOUT & ~0x3f00) | 0x1f00;
    reg_G2_WINOUT = windowBits | 0x2000;
    windowBits = (reg_G2_WINOUT & ~0x3f) | 0x1e;
    reg_G2_WINOUT = windowBits | 0x20;
}

void CutShapePlay(void) {
    struct CutShapeWork *work;
    struct TouchState *touch;
    struct Picture *cutter;
    struct Picture *cutterAgain;

    work = GetCurrentTask();
    touch = GetTouch();
    if (GetClockState() == CLOCK_TIME_UP || work->mCutCount >= 0x64 || work->mCleanCount >= 0xf) {
        CutShapeSetResult();
        return;
    }
    if (IsPicturePressed(gCutShapePictures.mPictures[0], FALSE) != FALSE) {
        if ((work->mFlags & CUT_SHAPE_FLAG_BUBBLE_HIDDEN) == 0) {
            HideBubble();
            work->mFlags = work->mFlags | CUT_SHAPE_FLAG_BUBBLE_HIDDEN;
        }
        gCutShapePictures.mCutterPicture->mX = touch->mX;
        gCutShapePictures.mCutterPicture->mY = touch->mY;
        if (CutShapeFits(8) == 0) {
            gCutShapePictures.mCutterPicture->mX = -0x32;
        } else {
            PlaySoundEffect(0x79);
            gCutShapePictures.mPictures[work->mCutCount + 2] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gCutShapeFiles[0], 0, -1, 0);
            cutter = gCutShapePictures.mCutterPicture;
            PlacePicture(gCutShapePictures.mPictures[work->mCutCount + 2], cutter->mX, cutter->mY, 9);
            gCutShapePictures.mPictures[work->mCutCount + 0x66] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gCutShapeFiles[0], 1, -1, 0);
            cutterAgain = gCutShapePictures.mCutterPicture;
            PlacePicture(gCutShapePictures.mPictures[work->mCutCount + 0x66], cutterAgain->mX, cutterAgain->mY, 0xa);
            if (CutShapeFits(0xe) != 0) {
                IncrementPieceCounter();
                work->mCleanCount = work->mCleanCount + 1;
            }
            work->mCutCount = work->mCutCount + 1;
        }
        work->mFlags = work->mFlags | CUT_SHAPE_FLAG_CUT_STARTED;
    }
    if ((work->mFlags & CUT_SHAPE_FLAG_CUT_STARTED) == 0) {
        return;
    }
    if (IsPictureDown(gCutShapePictures.mCutterPicture, FALSE) != FALSE && touch->mTouch == 1) {
        return;
    }
    gCutShapePictures.mCutterPicture->mX = -0x32;
}

void CutShapeSetResult(void) {
    struct CutShapeWork *work;
    s32 cleanCount;
    s32 result;

    work = GetCurrentTask();
    cleanCount = work->mCleanCount;
    result = cleanCount >= 6 ? STEP_RESULT_GOOD : cleanCount >= 3 ? STEP_RESULT_FAIR : STEP_RESULT_POOR;
    RecordStepResultWrapper(result);
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = CutShapeWaitEnd;
}

void CutShapeWaitEnd(void) {
    struct CutShapeWork *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

// TRUE when a square of this radius at the cutter is on the dough and no earlier cut is within twice the radius.
BOOL CutShapeFits(s32 radius) {
    struct CutShapeWork *work;
    s32 i;

    work = GetCurrentTask();
    if (gCutShapePictures.mCutterPicture->mX - radius < gCutShapePictures.mPictures[0]->mX - 0x60 ||
        gCutShapePictures.mPictures[0]->mX + 0x60 < gCutShapePictures.mCutterPicture->mX + radius ||
        gCutShapePictures.mCutterPicture->mY - radius < gCutShapePictures.mPictures[0]->mY - 0x30 ||
        gCutShapePictures.mPictures[0]->mY + 0x30 < gCutShapePictures.mCutterPicture->mY + radius) {
        return FALSE;
    }
    for (i = 0; i < work->mCutCount; i++) {
        if (i != work->mCutCount && CutShapeIsOverlapping(gCutShapePictures.mPictures[i + 0x66],
                                                          gCutShapePictures.mCutterPicture, radius, radius) != 0) {
            return FALSE;
        }
    }
    return TRUE;
}

BOOL CutShapeIsOverlapping(struct Picture *first, struct Picture *second, s32 firstRadius, s32 secondRadius) {
    s16 offsetY;
    s16 offsetX;
    s32 reach;

    offsetY = first->mY - second->mY;
    offsetX = first->mX - second->mX;
    reach = firstRadius + secondRadius;
    return offsetX * offsetX + offsetY * offsetY <= reach * reach;
}
