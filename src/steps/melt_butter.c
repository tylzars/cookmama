#include "steps/melt_butter.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "cell_data_lookup.h"
#include "formatted_print_and_word_locking.h"
#include "file_path_and_open_close_commands.h"
#include "fixed_arctangent.h"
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
#include "steps/stew.h"
#include "steps/pan_fry.h"
#include "steps/slice.h"
#include "steps/deep_fry.h"
#include "system/touch.h"
#include "registers.h"
#include "wireless/wireless_session.h"
#include "steps/pan_fry_roll_egg.h"
#include "widgets/caption_and_heat_knob.h"
#include "steps/pour_pot.h"
#include "system/memory_and_string_wrappers.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"

struct MeltButterFileNumbers gMeltButterFileNumbers[3] = {{0, 0}, {0, 1}, {4, 0}};
struct MeltButterSprites gMeltButterSprites;
struct Picture *gMeltButterMarkSprites[0x12];
s32 gMeltButterVariant;
struct PictureFiles gMeltButterFiles[4];

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s32 gMeltButterUnused;

s16 gMeltButterCells[0x50];
struct Picture *gMeltButterTrailSprites[0x168];

void MeltButterInit(void) {
    struct SceneTask *task;
    s32 variant;

    task = GetCurrentTask();
    variant = GetCooking()->mStepVariant;
    if (variant >= 3) {
        variant = 2;
    }
    gMeltButterVariant = variant;
    MeltButterLoadScreen();
    MeltButterLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    RequestNextScene(NULL);
    AddTask(MeltButterStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = MeltButterExit;
    SetDisplaysOn(TRUE);
}

void MeltButterExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 3; i++) {
        (&gMeltButterSprites.mButterSprite)[i] = NULL;
    }
    for (i = 0; i < 0x168; i++) {
        gMeltButterTrailSprites[i] = NULL;
    }
    for (i = 0; i < 0x12; i++) {
        gMeltButterMarkSprites[i] = NULL;
    }
    MeltButterRelease();
}

s32 MeltButterLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg02_a00a.NCGR", "data/com/bg/MG_bg02_a00a.NCLR", "data/com/bg/MG_bg02_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_a00b.NCGR", 0, "data/com/bg/MG_bg02_a00b.NSCR"}, 0, 1, 5},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadCookUBackgrounds();
    LoadPaletteRange(0, 1, 5, 8, "data/com/bg/MG_bg02_a00b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                     (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void MeltButterLoad(void) {
    struct PictureFileNames pictureNames[4] = {
        {{0, 0, "data/com/obj/MG_a_ksp00*.NCBR", "data/com/obj/MG_a_ksp00.NCER", "data/com/obj/MG_a_ksp00.NANR",
          "data/com/obj/MG_a_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG018_sp00.NCBR", "data/tonaki/obj/MG018_sp00.NCER", "data/tonaki/obj/MG018_sp00.NANR",
          "data/tonaki/obj/MG018_sp00.NCLR", 0, 97280}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    SetPictureFileNumber(&pictureNames[0], 0x15, gMeltButterFileNumbers[gMeltButterVariant].mKspNumber);
    SetPictureFileNumber(&pictureNames[1], 0x18, gMeltButterFileNumbers[gMeltButterVariant].mSpNumber);
    LoadPictureFiles(&pictureNames[0], &gMeltButterFiles[0]);
    LoadPictureFiles(&pictureNames[1], &gMeltButterFiles[1]);
    LoadPictureFiles(&pictureNames[2], &gMeltButterFiles[2]);
    LoadPictureFiles(&pictureNames[3], &gMeltButterFiles[3]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void MeltButterRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gMeltButterFiles[0];
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void MeltButterStart(void) {
    struct MeltButterWork *work;
    s32 i;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mMeltCount = 0;
    work->mTrailCount = 0;
    work->mMarkCount = 0;
    for (i = 0; i < 0x50; i++) {
        gMeltButterCells[i] = FALSE;
    }
    MeltButterPrintTitle();
    MeltButterCreatePictures();
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(0x12c);
    work->mUpdateCallback = MeltButterWaitStart;
}

void MeltButterWaitStart(void) {
    struct MeltButterWork *work;

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    PlaySoundEffect(0x35);
    PlaySoundEffect(0x27);
    work->mUpdateCallback = MeltButterPlay;
}

s32 MeltButterPrintTitle(void) {
    return PrintStepTitle(&gMeltButterFiles[3]);
}

void MeltButterCreatePictures(void) {
    struct Picture *butter;
    struct Picture *base;
    struct Picture *butterAnim;

    butter = CreatePicture(PICTURE_KIND_3D_CELL, &gMeltButterFiles[1], 2, -1, PICTURE_SCALED);
    gMeltButterSprites.mButterSprite = butter;
    PlacePicture(butter, 0x80, 0x60, 2);
    base = CreatePicture(PICTURE_KIND_3D_CELL, &gMeltButterFiles[0], 2, -1, 0);
    gMeltButterSprites.mBaseSprite = base;
    PlacePicture(base, 0x80, 0x58, 0xa);
    butterAnim = CreatePicture(PICTURE_KIND_3D_CELL, &gMeltButterFiles[1], -1, 2, 0);
    gMeltButterSprites.mButterAnimSprite = butterAnim;
    PlacePicture(butterAnim, 0x80, 0x60, 3);
}

void MeltButterPlay(void) {
    struct MeltButterWork *work;
    struct TouchState *touch;
    s32 distanceSquared;
    s32 i;
    s32 coveredCount;
    s32 angle;
    s32 offsetX;
    s32 offsetStepX;
    s32 offsetStepY;
    s32 offsetY;
    s32 startX;
    s32 startY;
    s16 x;
    s16 y;
    s16 deltaX;
    s16 deltaY;

    work = GetCurrentTask();
    touch = GetTouch();
    coveredCount = 0;
    if (IsPictureDown(gMeltButterSprites.mButterSprite, 0) != 0 && (work->mFlags & MELT_BUTTER_DRAGGING) == 0) {
        work->mTrailX = touch->mX;
        work->mTrailY = touch->mY;
        work->mFlags |= MELT_BUTTER_DRAGGING;
    }
    if (touch->mTouch != 1 && (work->mFlags & MELT_BUTTER_DRAGGING) != 0) {
        work->mFlags &= (0xffff & ~MELT_BUTTER_DRAGGING);
    }
    if (GetClockState() == CLOCK_TIME_UP) {
        for (i = 0; i < 0x50; i++) {
            if (gMeltButterCells[i] == TRUE) {
                coveredCount++;
            }
        }
        if (coveredCount >= 0x4f) {
            RecordStepResultWrapper(STEP_RESULT_GOOD);
        } else if (coveredCount >= 0x28) {
            RecordStepResultWrapper(STEP_RESULT_FAIR);
        } else {
            RecordStepResultWrapper(STEP_RESULT_POOR);
        }
        SetClockState(CLOCK_STOPPED);
        work->mUpdateCallback = MeltButterWaitEnd;
        return;
    }
    if ((work->mFlags & MELT_BUTTER_DRAGGING) == 0) {
        return;
    }
    deltaX = touch->mX - 0x80;
    deltaY = touch->mY - 0x58;
    if (deltaX * deltaX + deltaY * deltaY < 0xe10) {
        x = touch->mX;
        y = touch->mY;
    } else {
        angle = FX_Atan2Idx(deltaY, deltaX);
        x = FX_CosIdx(angle) * 0x3c / 0x1000 + 0x80;
        y = FX_SinIdx(angle) * 0x3c / 0x1000 + 0x58;
    }
    gMeltButterSprites.mButterSprite->mX = x;
    gMeltButterSprites.mButterSprite->mY = y;
    gMeltButterSprites.mButterAnimSprite->mX = x;
    gMeltButterSprites.mButterAnimSprite->mY = y;
    if (work->mTrailY < gMeltButterSprites.mButterSprite->mY + 6 &&
        work->mTrailY > gMeltButterSprites.mButterSprite->mY - 6 &&
        work->mTrailX < gMeltButterSprites.mButterSprite->mX + 6 &&
        work->mTrailX > gMeltButterSprites.mButterSprite->mX - 6) {
        return;
    }
    deltaX = gMeltButterSprites.mButterSprite->mX - work->mTrailX;
    deltaY = gMeltButterSprites.mButterSprite->mY - work->mTrailY;
    distanceSquared = deltaX * deltaX + deltaY * deltaY;
    angle = FX_Atan2Idx(deltaY, deltaX);
    startX = work->mTrailX;
    startY = work->mTrailY;
    i = 1;
    if (distanceSquared > 1) {
        offsetX = FX_CosIdx(angle);
        offsetY = FX_SinIdx(angle);
        if (i * i < distanceSquared) {
            offsetStepX = offsetX * 6;
            offsetStepY = offsetY * 6;
            do {
                work->mTrailX = startX + offsetX / 0x1000;
                work->mTrailY = startY + offsetY / 0x1000;
                MeltButterAddTrailSprite();
                i += 6;
                offsetX += offsetStepX;
                offsetY += offsetStepY;
            } while (i * i < distanceSquared);
        }
    }
    gMeltButterSprites.mButterSprite->mScaleY = 0x1000 - (work->mMeltCount << 0xc) / 0x168;
    gMeltButterSprites.mButterSprite->mScaleX = gMeltButterSprites.mButterSprite->mScaleY;
    if (work->mMeltCount >= 0x168) {
        for (i = 0; i < 0x50; i++) {
            if (gMeltButterCells[i] == TRUE) {
                coveredCount++;
            }
        }
        if (coveredCount >= 0x4f) {
            RecordStepResultWrapper(STEP_RESULT_GOOD);
        } else if (coveredCount >= 0x28) {
            RecordStepResultWrapper(STEP_RESULT_FAIR);
        } else {
            RecordStepResultWrapper(STEP_RESULT_POOR);
        }
        work->mFlags |= MELT_BUTTER_USED_UP;
        SetClockState(CLOCK_STOPPED);
        work->mUpdateCallback = MeltButterWaitEnd;
    }
    work->mTrailX = gMeltButterSprites.mButterSprite->mX;
    work->mTrailY = gMeltButterSprites.mButterSprite->mY;
}

void MeltButterWaitEnd(void) {
    struct MeltButterWork *work;
    struct Picture *picture;
    u32 scale;
    struct Picture *shrunk;

    work = GetCurrentTask();
    GetPressedTouch();
    if ((work->mFlags & MELT_BUTTER_USED_UP) != 0) {
        picture = gMeltButterSprites.mButterSprite;
        scale = picture->mScaleX;
        if (scale != 0) {
            if (scale >= 0x14) {
                picture->mScaleX = scale - 0x14;
            } else {
                picture->mScaleX = 0;
            }
            shrunk = gMeltButterSprites.mButterSprite;
            shrunk->mScaleY = shrunk->mScaleX;
        }
    }
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

void MeltButterAddTrailSprite(void) {
    s16 ringY;
    s16 ringX;
    s16 xFactor;
    s16 yFactor;
    s32 ring;
    s32 radius;
    s32 i;
    s32 isFree;
    s16 x;
    s16 y;
    struct MeltButterWork *work;

    work = GetCurrentTask();
    x = work->mTrailX - 0xc;
    y = work->mTrailY - 0xc;
    isFree = 1;
    if (work->mMeltCount >= 0x168) {
        return;
    }
    for (i = 0; i < work->mTrailCount; i++) {
        if (gMeltButterTrailSprites[i]->mX - 2 < x + 2 && x - 2 <= gMeltButterTrailSprites[i]->mX + 2 &&
            gMeltButterTrailSprites[i]->mY - 2 < y + 2 && y - 2 <= gMeltButterTrailSprites[i]->mY + 2) {
            isFree = 0;
        }
    }
    if (isFree == 1) {
        gMeltButterTrailSprites[work->mTrailCount] =
            CreatePicture(PICTURE_KIND_3D_IMAGE, &gMeltButterFiles[1], 3, -1, PICTURE_SUB_OBJ_MODE);
        gMeltButterTrailSprites[work->mTrailCount]->mX = x;
        gMeltButterTrailSprites[work->mTrailCount]->mY = y;
        gMeltButterTrailSprites[work->mTrailCount]->mPriority = 9;
        gMeltButterTrailSprites[work->mTrailCount]->mAlpha = 0x10;
        SetImagePictureRect(gMeltButterTrailSprites[work->mTrailCount], 0, 0, 0x18, 0x18);
        gMeltButterTrailSprites[work->mTrailCount]->mQuad->mPaletteNumber = 0;
        work->mTrailCount = work->mTrailCount + 1;
    }
    work->mMeltCount = work->mMeltCount + 1;
    if (work->mMeltCount % 0x14 == 0) {
        gMeltButterMarkSprites[work->mMarkCount] = CreatePicture(PICTURE_KIND_3D_CELL, &gMeltButterFiles[1], -1, 1, 0);
        gMeltButterMarkSprites[work->mMarkCount]->mX = work->mTrailX;
        gMeltButterMarkSprites[work->mMarkCount]->mY = work->mTrailY;
        gMeltButterMarkSprites[work->mMarkCount]->mPriority = 4;
        work->mMarkCount = work->mMarkCount + 1;
    }
    for (i = 0; i < 0x10; i++) {
        xFactor = FX_CosIdx(i * 0xffff / 16);
        yFactor = FX_SinIdx(i * 0xffff / 16);
        for (ring = 0; ring < 5; ring++) {
            radius = ring * 0x3c / 5;
            ringX = radius * xFactor / 0x1000 + 0x80;
            ringY = radius * yFactor / 0x1000 + 0x58;
            if (work->mTrailX - 0xc <= ringX && ringX <= work->mTrailX + 0xc && work->mTrailY - 0xc <= ringY &&
                ringY <= work->mTrailY + 0xc && gMeltButterCells[i + ring * 0x10] == FALSE) {
                gMeltButterCells[i + ring * 0x10] = TRUE;
            }
        }
    }
}
