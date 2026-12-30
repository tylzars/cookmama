#include "steps/separate_yolk.h"
#include "steps/place_on_stick.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "file_path_and_open_close_commands.h"
#include "system/task_and_memory_block.h"
#include "menu/step_select.h"
#include "steps/separate_sprouts.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "graphics/picture.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "graphics/text.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "steps/tenderize.h"
#include "steps/melt_butter.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "steps/beat_egg.h"
#include "steps/coat.h"
#include "system/touch.h"
#include "registers.h"
#include "fixed_arctangent.h"
#include "wireless/wireless_session.h"
#include "steps/peel_egg.h"
#include "steps/pour_pot.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/roll_sushi.h"
#include "widgets/meter.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"

s16 gSeparateYolkClockFrameCounts[6] = {0x5dc, 0x3e8, 0x2bc, 0x1c2, 0x168, 0};

// 0: Sp00
// 1: Up00
// 2: MainFont
// 3: Font
struct PictureFiles gSeparateYolkFiles[4];

struct Picture *gSeparateYolkSprites[4];

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s32 gSeparateYolkUnused;

struct StageProgress *gSeparateYolkStage;

void SeparateYolkInit(void) {
    struct SceneTask *task;
    struct StageProgress *stage;

    task = GetCurrentTask();
    GetCooking();
    stage = &GetCooking()->mStage;
    gSeparateYolkStage = stage;
    stage->mStageCount = 5;
    SeparateYolkLoadScreen();
    SeparateYolkLoad();
    LoadYaji();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    RequestNextScene(NULL);
    AddTask(SeparateYolkStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = SeparateYolkExit;
    SetDisplaysOn(TRUE);
}

void SeparateYolkExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 4; i++) {
        gSeparateYolkSprites[i] = NULL;
    }
    SeparateYolkRelease();
}

s32 SeparateYolkLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg00_c00a.NCGR", "data/com/bg/MG_bg00_c00a.NCLR", "data/com/bg/MG_bg00_c00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&background, NULL);
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0x18, 0, 0);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void SeparateYolkLoad(void) {
    struct PictureFileNames names[4] = {
        {{0, 0, "data/tonaki/obj/MG037_sp00.NCBR", "data/tonaki/obj/MG037_sp00.NCER", "data/tonaki/obj/MG037_sp00.NANR",
          "data/tonaki/obj/MG037_sp00.NCLR"}},
        {{2, "data/tonaki/obj/MG037_up00.NCGR", 0, "data/tonaki/obj/MG037_up00.NCER", "data/tonaki/obj/MG037_up00.NANR",
          "data/tonaki/obj/MG037_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    LoadPictureFiles(&names[0], &gSeparateYolkFiles[0]);
    LoadPictureFiles(&names[1], &gSeparateYolkFiles[1]);
    LoadPictureFiles(&names[2], &gSeparateYolkFiles[2]);
    LoadPictureFiles(&names[3], &gSeparateYolkFiles[3]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void SeparateYolkRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gSeparateYolkFiles[0];
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void SeparateYolkStart(void) {
    struct SeparateYolkWork *work;
    struct CookingState *cooking;

    work = GetCurrentTask();
    cooking = GetCooking();
    work->mStateFrames = 0;
    work->mFlags = 0;
    work->mAmount = 0;
    work->mGoal = 0x40;
    SeparateYolkPrintTitle();
    SeparateYolkCreatePictures();
    ShowMeter(&work->mAmount, work->mGoal);
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    if (cooking->mCookMode != COOK_MODE_SINGLE_STEP) {
        SetClockFrameCount(0x5dc);
    } else {
        SetClockFrameCount(gSeparateYolkClockFrameCounts[gSeparateYolkStage->mStageIndex]);
    }
    work->mUpdateCallback = SeparateYolkWaitStart;
}

void SeparateYolkWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateCallback = SeparateYolkPlay;
}

s32 SeparateYolkPrintTitle(void) {
    return PrintStepTitle(&gSeparateYolkFiles[3]);
}

void SeparateYolkCreatePictures(void) {
    s32 i;
    s32 xPos;

    i = 0;
    xPos = 0x5a;
    do {
        gSeparateYolkSprites[i] = CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateYolkFiles[0], i, -1, PICTURE_ROTATED);
        PlacePicture(gSeparateYolkSprites[i], (s16) xPos, 0x60, 0xc);
        i++;
        xPos += 0x3c;
    } while (i < 2);
    ShowYaji((s16) (gSeparateYolkSprites[0]->mX - 0x32), 0x7d, 0, 5);
}

void SeparateYolkPlay(void) {
    struct SeparateYolkWork *work;
    struct TouchState *touch;
    struct TouchPoint *press;
    s32 side;
    s16 shellX;
    s16 shellY;
    s16 newX;

    work = GetCurrentTask();
    touch = GetTouch();
    press = GetPressedTouch();
    side = work->mSide;
    if (GetClockState() == CLOCK_TIME_UP || work->mAmount >= work->mGoal) {
        if (work->mAmount >= work->mGoal) {
            SetYajiState(YAJI_STATE_HIDE2);
        }
        SeparateYolkSetResult();
        return;
    }
    if (work->mSide == 0) {
        shellX = gSeparateYolkSprites[side]->mX - 0x30;
    } else {
        shellX = gSeparateYolkSprites[side]->mX + 0x30;
    }
    shellY = gSeparateYolkSprites[side]->mY + 0x20;
    if (press->mPressed == 1 && shellX - 0x30 <= touch->mX && touch->mX <= shellX + 0x30 &&
        shellY - 0x20 <= touch->mY && touch->mY <= shellY + 0x20) {
        work->mFlags = work->mFlags | SEPARATE_YOLK_DRAGGING;
        SetYajiState(YAJI_STATE_HIDE2);
    }
    if (touch->mTouch != 1 && (work->mFlags & SEPARATE_YOLK_DRAGGING) != 0) {
        work->mStateFrames = 0;
        work->mFlags = work->mFlags & (0xffff & ~SEPARATE_YOLK_DRAGGING);
        work->mUpdateCallback = SeparateYolkPour;
        PlaySoundEffect(0x1a);
        return;
    }
    if ((work->mFlags & SEPARATE_YOLK_DRAGGING) == 0) {
        return;
    }
    if ((work->mSide == 0 && touch->mX + 0x30 < gSeparateYolkSprites[1]->mX) ||
        (work->mSide == 1 && touch->mX - 0x30 > gSeparateYolkSprites[0]->mX)) {
        if (work->mSide == 0) {
            newX = touch->mX + 0x30;
        } else {
            newX = touch->mX - 0x30;
        }
        gSeparateYolkSprites[side]->mX = newX;
    } else {
        gSeparateYolkSprites[side]->mX = gSeparateYolkSprites[work->mSide ^ 1]->mX;
    }
}

void SeparateYolkPour(void) {
    s32 side;
    u16 flags;
    struct SeparateYolkWork *work;
    s32 distance;
    s16 gap;
    s16 xPos;
    s16 midX;

    work = GetCurrentTask();
    side = work->mSide;
    if (work->mStateFrames <= 0x10) {
        if (work->mStateFrames % 4 == 0) {
            gSeparateYolkSprites[side]->mAngle += side == 0 ? 0xccc : -0xccc;
            gSeparateYolkSprites[side]->mY -= 4;
        }
    } else {
        work->mStateFrames = 0;
        gSeparateYolkSprites[side]->mY = 0x50;
        flags = 0;
        if (work->mSide != 0) {
            flags = PICTURE_FLIP_X;
        }
        distance = gSeparateYolkSprites[1]->mX - gSeparateYolkSprites[0]->mX;
        if (distance <= 0xa) {
            if (work->mSide == 0) {
                xPos = gSeparateYolkSprites[side]->mX + 0x10;
            } else {
                xPos = gSeparateYolkSprites[side]->mX - 0x10;
            }
            gSeparateYolkSprites[2] = CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateYolkFiles[0], -1, 3, flags);
            PlacePicture(gSeparateYolkSprites[2], xPos, 0x5d, 0xd);
            gSeparateYolkSprites[3] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateYolkFiles[0], -1, work->mSide, flags);
            PlacePicture(gSeparateYolkSprites[3], xPos, 0x60, 0xe);
            PlaySoundEffect(0x32);
        } else if (distance <= 0x20) {
            gap = distance;
            if (work->mSide == 0) {
                midX = gSeparateYolkSprites[side]->mX + gap / 2;
            } else {
                midX = gSeparateYolkSprites[side]->mX - gap / 2;
            }
            gSeparateYolkSprites[2] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateYolkFiles[0], -1, 2, (u16) (flags | PICTURE_SCALED));
            PlacePicture(gSeparateYolkSprites[2], midX, 0x5d, 0xd);
            gSeparateYolkSprites[2]->mScaleX = (gap << 0xc) / 0x20;
            gSeparateYolkSprites[3] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateYolkFiles[0], -1, work->mSide, flags);
            PlacePicture(gSeparateYolkSprites[3], midX, 0x60, 0xe);
            work->mAmount += gSeparateYolkSprites[1]->mX - gSeparateYolkSprites[0]->mX;
            if (work->mAmount >= work->mGoal) {
                work->mAmount = work->mGoal;
                SetClockState(CLOCK_STOPPED);
            }
            PlaySoundEffect(0x32);
        } else {
            if (work->mSide == 0) {
                xPos = gSeparateYolkSprites[side]->mX + 0x10;
            } else {
                xPos = gSeparateYolkSprites[side]->mX - 0x10;
            }
            gSeparateYolkSprites[2] = CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateYolkFiles[0], -1, 6, flags);
            PlacePicture(gSeparateYolkSprites[2], xPos, 0x5d, 0xc);
            gSeparateYolkSprites[3] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateYolkFiles[0], -1, work->mSide + 4, flags);
            PlacePicture(gSeparateYolkSprites[3], xPos, 0x60, 0xd);
            work->mFlags = work->mFlags | SEPARATE_YOLK_DROPPED;
            PlaySoundEffect(0x19);
        }
        work->mUpdateCallback = SeparateYolkWaitPour;
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
}

void SeparateYolkWaitPour(void) {
    struct SeparateYolkWork *work;

    work = GetCurrentTask();
    if (IsPictureAnimFinished(gSeparateYolkSprites[2]) == 0) {
        return;
    }
    work->mStateFrames = 0;
    FreePictureAndClearPointer(&gSeparateYolkSprites[2]);
    FreePictureAndClearPointer(&gSeparateYolkSprites[3]);
    if ((work->mFlags & SEPARATE_YOLK_DROPPED) == 0) {
        work->mUpdateCallback = SeparateYolkTiltBack;
        return;
    }
    SeparateYolkSetResult();
}

void SeparateYolkTiltBack(void) {
    struct SeparateYolkWork *work;
    s32 side;

    work = GetCurrentTask();
    side = work->mSide;
    if (work->mStateFrames <= 0x10) {
        if (work->mStateFrames % 4 == 0) {
            gSeparateYolkSprites[side]->mAngle -= side == 0 ? 0xccc : -0xccc;
            gSeparateYolkSprites[side]->mY += 4;
        }
    } else {
        work->mStateFrames = 0;
        gSeparateYolkSprites[side]->mAngle = 0;
        gSeparateYolkSprites[side]->mY = 0x60;
        work->mUpdateCallback = SeparateYolkSlideBack;
        return;
    }
    work->mStateFrames++;
}

void SeparateYolkSlideBack(void) {
    struct SeparateYolkWork *work;
    s32 side;
    s32 step;

    work = GetCurrentTask();
    side = work->mSide;
    step = side == 0 ? -4 : 4;
    if ((side == 0 && gSeparateYolkSprites[side]->mX > 0x5a) || (side == 1 && gSeparateYolkSprites[side]->mX < 0x96)) {
        gSeparateYolkSprites[side]->mX += step;
        return;
    }
    gSeparateYolkSprites[side]->mX = side * 0x3c + 0x5a;
    work->mSide = work->mSide ^ 1;
    if (work->mSide == 0) {
        ShowYaji((s16) (gSeparateYolkSprites[0]->mX - 0x32), 0x7d, 0, 5);
    } else {
        ShowYaji((s16) (gSeparateYolkSprites[1]->mX + 0x32), 0x7d, 0, 4);
    }
    SetYajiState(YAJI_STATE_START_BLINK);
    work->mUpdateCallback = SeparateYolkPlay;
}

void SeparateYolkWaitEnd(void) {
    struct SeparateYolkWork *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

void SeparateYolkSetResult(void) {
    struct SeparateYolkWork *work;
    s32 result;
    s32 goal;
    s32 amount;
    struct StageProgress *progress;
    s32 stageIndex;
    s32 lastStage;

    work = GetCurrentTask();
    if ((work->mFlags & SEPARATE_YOLK_DROPPED) != 0) {
        result = STEP_RESULT_POOR;
    } else {
        goal = work->mGoal;
        amount = work->mAmount;
        result = amount >= goal ? STEP_RESULT_GOOD : amount >= goal / 2 ? STEP_RESULT_FAIR : STEP_RESULT_POOR;
    }
    if (result == STEP_RESULT_GOOD) {
        progress = gSeparateYolkStage;
        stageIndex = progress->mStageIndex;
        lastStage = progress->mStageCount - 1;
        if (lastStage <= stageIndex) {
            progress->mOutcome = STAGE_OUTCOME_CLEARED;
        }
    } else {
        gSeparateYolkStage->mOutcome = STAGE_OUTCOME_OVER;
    }
    RecordStepResultWrapper(result);
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = SeparateYolkWaitEnd;
}
