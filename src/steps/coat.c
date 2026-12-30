#include "steps/coat.h"
#include "steps/toss_pan.h"
#include "file_path_and_open_close_commands.h"
#include "fixed_arctangent.h"
#include "system/task_and_memory_block.h"
#include "wireless/wireless_session.h"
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
#include "steps/melt_butter.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "steps/place_on_stick.h"
#include "widgets/piece_counter.h"
#include "system/touch.h"
#include "registers.h"
#include "steps/separate_yolk.h"
#include "steps/pour_pot.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "widgets/yaji.h"
#include "widgets/button.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"

struct CoatVariant gCoatVariants[9] = {{2, 10, 0}, {2, 10, 0}, {1, 11, 0}, {1, 12, 0}, {2, 10, 0},
                                       {1, 13, 0}, {1, 14, 1}, {1, 15, 1}, {2, 16, 0}};
struct CoatIngredient gCoatIngredients[2];
struct CoatPictures gCoatPictures;
struct PictureFiles gCoatFiles[5];
#define COAT_DRAGGING 4

void CoatInit(void) {
    struct SceneTask *task;
    s32 variant;

    task = GetCurrentTask();
    variant = GetCooking()->mStepVariant;
    if (variant >= 9) {
        variant = 8;
    }
    gCoatVariant = variant;
    if (variant == 0 || variant == 4) {
        gCoatVariant = 8;
    }
    CoatLoadScreen();
    CoatLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    RequestNextScene(NULL);
    AddTask(CoatStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = CoatExit;
    SetDisplaysOn(TRUE);
}

void CoatExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0xf; i++) {
        gCoatPictures.mPictures[i] = NULL;
    }
    CoatRelease();
}

s32 CoatLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg00_a01b.NCGR", 0, "data/com/bg/MG_bg00_a01b.NSCR"}, 0, 1, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 8, "data/com/bg/MG_bg00_a01b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                     (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void CoatLoad(void) {
    struct PictureFileNames names[5] = {
        {{0, 0, "data/tonaki/obj/MG009_sp00.NCBR", "data/tonaki/obj/MG009_sp00.NCER", "data/tonaki/obj/MG009_sp00.NANR",
          "data/tonaki/obj/MG009_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG009_sp10.NCBR", "data/tonaki/obj/MG009_sp10.NCER", "data/tonaki/obj/MG009_sp10.NANR",
          "data/tonaki/obj/MG009_sp10.NCLR"}},
        {{2, "data/tonaki/obj/MG009_sp10.NCGR", 0, "data/tonaki/obj/MG009_sp10.NCER", "data/tonaki/obj/MG009_sp10.NANR",
          "data/tonaki/obj/MG009_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    SetPictureFileNumber(&names[1], 0x18, gCoatVariants[gCoatVariant].mSp10FileNumber);
    SetPictureFileNumber(&names[0], 0x18, gCoatVariants[gCoatVariant].mSp00FileNumber);
    LoadPictureFiles(&names[0], &gCoatFiles[0]);
    LoadPictureFiles(&names[1], &gCoatFiles[1]);
    LoadPictureFiles(&names[3], &gCoatFiles[3]);
    LoadPictureFiles(&names[4], &gCoatFiles[4]);
    LoadPictureFiles(&names[2], &gCoatFiles[2]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void CoatRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gCoatFiles[0];
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 5);
}

void CoatStart(void) {
    struct CoatWork *work;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mDoneCount = 0;
    work->mDoneLimit = gCoatVariants[gCoatVariant].mIngredientCount << 2;
    work->mTurningCount = 0;
    CoatPrintTitleAndPictures();
    CoatCreatePictures();
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    if (gCoatVariants[gCoatVariant].mIngredientCount == 1) {
        SetClockFrameCount(0x384);
    } else {
        SetClockFrameCount(0x5dc);
    }
    ShowPieceCounter(9, work->mDoneLimit);
    work->mUpdateCallback = CoatWaitStart;
}

void CoatWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateCallback = CoatPlay;
}

void CoatPrintTitleAndPictures(void) {
    s32 i;

    PrintStepTitle(&gCoatFiles[4]);
    for (i = 0; i < 8; i++) {
        gCoatPictures.mPictures[i] = CreatePicture(PICTURE_KIND_SUB, &gCoatFiles[2], 4, -1, 0);
        PlacePicture(gCoatPictures.mPictures[i], -0x32, -0x50, 0);
    }
}

void CoatCreatePictures(void) {
    struct Picture *second;
    struct CoatIngredient *ingredient;
    struct Picture *first;
    s32 count;
    struct Picture *back;
    s32 slot;
    s32 total;
    s32 k;
    s32 i;

    back = CreatePicture(PICTURE_KIND_3D_CELL, &gCoatFiles[0], 0, -1, 0);
    gCoatPictures.mCoatingPicture = back;
    PlacePicture(back, 0x80, 0x60, 0xa);
    for (i = 0; i < 6; i++) {
        slot = i + 8;
        gCoatPictures.mPictures[slot] = CreatePicture(PICTURE_KIND_3D_CELL, &gCoatFiles[0], -1, 0, 0);
        PlacePicture(gCoatPictures.mPictures[slot], -0x32, 0x60, 4);
    }
    first = CreatePicture(PICTURE_KIND_3D_CELL, &gCoatFiles[1], 4, -1, 0);
    count = gCoatVariants[gCoatVariant].mIngredientCount;
    gCoatIngredients[0].mPicture = first;
    if (count == 2) {
        PlacePicture(first, 0x80, 0x42, 5);
        second = CreatePicture(PICTURE_KIND_3D_CELL, &gCoatFiles[1], 0x24, -1, 0);
        gCoatIngredients[1].mPicture = second;
        PlacePicture(second, 0x80, 0x7e, 5);
    } else {
        PlacePicture(first, 0x80, 0x60, 5);
    }
    total = gCoatVariants[gCoatVariant].mIngredientCount;
    k = 0;
    if (total <= 0) {
        return;
    }
    ingredient = gCoatIngredients;
    do {
        ingredient->mTurning = 0;
        k++;
        ingredient->mTurnCount = 0;
        ingredient++;
    } while (k < total);
}

void CoatPlay(void) {
    struct CoatWork *work;
    struct TouchState *touch;
    s32 result;
    s16 i;
    s16 held;
    struct Picture *picture;
    s32 base;
    s16 anim;
    struct CoatTurnWork *turn;

    work = GetCurrentTask();
    touch = GetTouch();
    if (work->mDoneCount == work->mDoneLimit || GetClockState() == CLOCK_TIME_UP) {
        if (work->mTurningCount != 0) {
            return;
        }
        if (work->mDoneCount == work->mDoneLimit) {
            result = STEP_RESULT_GOOD;
        } else if (work->mDoneCount > 1) {
            result = STEP_RESULT_FAIR;
        } else {
            result = STEP_RESULT_POOR;
        }
        RecordStepResultWrapper(result);
        SetClockState(CLOCK_STOPPED);
        work->mUpdateCallback = CoatWaitEnd;
        return;
    }
    for (i = 0; i < gCoatVariants[gCoatVariant].mIngredientCount; i++) {
        if (IsPictureDown(gCoatIngredients[i].mPicture, 0) != 0 && (work->mFlags & COAT_DRAGGING) == 0 &&
            gCoatIngredients[i].mTurning == 0) {
            work->mUnk_20 = 0;
            work->mDragStartX = touch->mX;
            work->mFlags |= COAT_DRAGGING;
            work->mHeldIndex = i;
        }
    }
    if ((work->mFlags & COAT_DRAGGING) == 0) {
        return;
    }
    if (touch->mTouch != 1) {
        work->mFlags &= (0xffff & ~COAT_DRAGGING);
        return;
    }
    if (gCoatIngredients[work->mHeldIndex].mTurning != 0) {
        return;
    }
    if (touch->mX > work->mDragStartX - 5 || gCoatIngredients[work->mHeldIndex].mPicture->mX < 0x80) {
        if (work->mDragStartX + 5 > touch->mX) {
            return;
        }
        if (gCoatIngredients[work->mHeldIndex].mPicture->mX > 0x80) {
            return;
        }
    }
    work->mFlags &= (0xffff & ~COAT_DRAGGING);
    gCoatIngredients[work->mHeldIndex].mTurningLeft = touch->mX <= work->mDragStartX - 5 ? 1 : 0;
    held = work->mHeldIndex;
    base = held == 0 ? 0 : 8;
    picture = gCoatIngredients[held].mPicture;
    if (picture->mX <= 0x76) {
        anim = base + (gCoatIngredients[held].mTurnCount + 4);
    } else if (picture->mX <= 0x8a) {
        if (touch->mX <= work->mDragStartX - 5) {
            anim = base + (gCoatIngredients[held].mTurnCount + 4);
        } else {
            anim = base + gCoatIngredients[held].mTurnCount;
        }
    } else {
        anim = base + gCoatIngredients[held].mTurnCount;
    }
    SetPictureAnim(picture, anim);
    gCoatIngredients[work->mHeldIndex].mTurning = 1;
    PlaySoundEffect(0x34);
    work->mTurningCount++;
    turn = (struct CoatTurnWork *) AddTask(CoatTurnIngredient, 0x15);
    turn->mIngredientIndex = work->mHeldIndex;
    turn->mStateFrames = 0;
    turn->mDoneCountPtr = &work->mDoneCount;
    turn->mDoneLimit = work->mDoneLimit;
    turn->mTurningCountPtr = &work->mTurningCount;
}

static inline u16 CoatRandom(struct RandomState *ctx, u32 max) {
    ctx->mValue = ctx->mMultiplier * ctx->mValue + ctx->mIncrement;
    return (u16) (((ctx->mValue >> 0x10) * max) >> 0x10);
}

void CoatTurnIngredient(void) {
    struct CoatTurnWork *work;
    s32 ingredient;
    s32 i;
    s32 slot;
    u16 xOffset;
    s32 *doneCount;

    work = GetCurrentTask();
    ingredient = work->mIngredientIndex;
    work->mStateFrames++;
    gCoatIngredients[ingredient].mPicture->mX += (s16) gCoatIngredients[ingredient].mTurningLeft == 1 ? -1 : 1;
    if (work->mStateFrames <= 0x1e) {
        return;
    }
    work->mStateFrames = 0;
    gCoatIngredients[ingredient].mTurnCount++;
    (*work->mTurningCountPtr)--;
    if (gCoatIngredients[ingredient].mTurnCount < 4) {
        for (i = ingredient * 6 / 2; i < (ingredient + 1) * 6 / 2; i++) {
            slot = i + 8;
            SetPictureAnim(gCoatPictures.mPictures[slot], 0);
            xOffset = CoatRandom(GetRandomState(), 0x20);
            PlacePicture(gCoatPictures.mPictures[slot], gCoatIngredients[ingredient].mPicture->mX - 0x10 + xOffset,
                         (gCoatIngredients[ingredient].mPicture->mY - 0x10 + CoatRandom(GetRandomState(), 0x20)), 2);
        }
        gCoatIngredients[ingredient].mTurning = 0;
        work->mRemoveRequested = TRUE;
        return;
    }
    if (*work->mDoneCountPtr < work->mDoneLimit) {
        if (GetClockState() != CLOCK_TIME_UP) {
            IncrementPieceCounter();
        }
        doneCount = work->mDoneCountPtr;
        *doneCount = *doneCount + 1;
    }
    work->mDoneCount = *work->mDoneCountPtr;
    gCoatIngredients[ingredient].mPicture->mPriority = 0;
    work->mUpdateCallback = CoatNextIngredient;
}

s32 gCoatVariant;

void CoatNextIngredient(void) {
    struct CoatTurnWork *work;
    s32 ingredient;

    work = GetCurrentTask();
    ingredient = work->mIngredientIndex;
    gCoatIngredients[ingredient].mPicture->mY -= 5;
    if (gCoatIngredients[ingredient].mPicture->mY >= -0x1e) {
        return;
    }
    FreePictureAndClearPointer(&gCoatIngredients[ingredient].mPicture);
    if (ingredient == 0) {
        gCoatIngredients[ingredient].mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCoatFiles[1], 4, -1, 0);
        if (gCoatVariants[gCoatVariant].mIngredientCount == 2) {
            PlacePicture(gCoatIngredients[ingredient].mPicture, 0x80, 0x42, 2);
        } else {
            PlacePicture(gCoatIngredients[ingredient].mPicture, 0x80, 0x60, 2);
        }
    } else {
        gCoatIngredients[ingredient].mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCoatFiles[1], 0x24, -1, 0);
        PlacePicture(gCoatIngredients[ingredient].mPicture, 0x80, 0x7e, 2);
    }
    if ((gCoatVariants[gCoatVariant].mIngredientCount == 2 && work->mDoneCount >= work->mDoneLimit - 1) ||
        (gCoatVariants[gCoatVariant].mIngredientCount == 1 && work->mDoneCount >= work->mDoneLimit)) {
        gCoatIngredients[ingredient].mPicture->mX = -0x32;
    }
    gCoatIngredients[ingredient].mTurnCount = 0;
    gCoatIngredients[ingredient].mTurning = 0;
    work->mRemoveRequested = TRUE;
}

void CoatWaitEnd(void) {
    struct CoatWork *task;

    task = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    task->mRemoveRequested = TRUE;
}
