#include "steps/saute.h"
#include "fixed_arctangent.h"
#include "steps/add_ingredients.h"
#include "file_path_and_open_close_commands.h"
#include "system/task_and_memory_block.h"
#include "menu/step_select.h"
#include "graphics/picture.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "graphics/text.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/tear_leaf.h"
#include "steps/rice_timer.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "system/touch.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "formatted_print_and_word_locking.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "registers.h"
#include "wireless/wireless_session.h"
#include "steps/pan_fry_roll_egg.h"
#include "steps/remove_foam.h"
#include "steps/weigh_meat.h"
#include "widgets/piece_counter.h"
#include "widgets/button.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/slice.h"
#include "steps/tenderize.h"
#include "steps/stew.h"
#include "steps/pan_fry.h"
#include "widgets/caption_and_heat_knob.h"

s32 gSauteRecipeIndex = 1;
struct SauteRecipe gSauteRecipes[24] = {
    {1, 0, 19, {2, 0, 3, 1}, {0, 0, 0, 1, 0}, {"", "", "", ""}},
    {0, 1, 10, {0, -1, -1, -1}, {3, 2, 2, 2, 0}, {"", "", "", ""}},
    {0, 2, 11, {3, 0, 2, 32}, {1, 2, 3, 2, 0}, {"", "", "", "\x82\xbd\x82\xea"}},
    {0, 3, 16, {1, 3, 0, -1}, {1, 2, 2, 2, 0}, {"", "", "", ""}},
    {0, 4, 20, {0, 1, 3, 32}, {1, 3, 3, 2, 0}, {"", "", "", "\x82\xbd\x82\xea"}},
    {1, 5, 21, {0, 1, 2, 3}, {0, 0, 0, 0, 0}, {"", "", "", ""}},
    {1, 6, 12, {4, 0, 2, -1}, {0, 0, 0, 2, 0}, {"", "", "", ""}},
    {1, 7, 12, {0, 1, 2, 3}, {0, 0, 0, 1, 0}, {"", "", "", ""}},
    {1, 8, 15, {1, 3, 2, -1}, {0, 2, 2, 2, 0}, {"", "", "", ""}},
    {0, 9, 18, {0, 2, -1, -1}, {0, 2, 2, 2, 0}, {"", "", "", ""}},
    {0,
     10,
     13,
     {0, 31, 30, -1},
     {1, 2, 2, 2, 0},
     {"", "\x82\xb5\x82\xa8\x81\x41\x82\xb1\x82\xb5\x82\xe5\x82\xa4", "\x83\x8f\x83\x43\x83\x93", ""}},
    {0, 11, 16, {4, 2, 0, -1}, {1, 2, 2, 2, 0}, {"", "", "", ""}},
    {0, 12, 14, {1, 3, -1, -1}, {3, 3, 2, 2, 0}, {"", "", "", ""}},
    {0, 15, 23, {1, 0, 2, 31}, {0, 3, 3, 2, 0}, {"", "", "", "\x82\xb5\x82\xa8"}},
    {0, 16, 14, {1, 4, -1, -1}, {3, 3, 2, 2, 0}, {"", "", "", ""}},
    {0, 17, 14, {2, 1, -1, -1}, {2, 3, 2, 2, 0}, {"", "", "", ""}},
    {0, 19, 25, {0, 1, 2, -1}, {1, 3, 3, 2, 0}, {"", "", "", ""}},
    {0, 20, 17, {2, 3, 0, -1}, {2, 2, 3, 2, 0}, {"", "", "", ""}},
    {0,
     23,
     22,
     {0, 1, 31, 30},
     {2, 2, 2, 2, 0},
     {"", "", "\x82\xb5\x82\xa8\x81\x41\x82\xb1\x82\xb5\x82\xe5\x82\xa4", "\x83\x8f\x83\x43\x83\x93"}},
    {0,
     24,
     24,
     {1, 0, 31, -1},
     {0, 2, 2, 2, 0},
     {"", "", "\x82\xb5\x82\xa8\x81\x41\x82\xb1\x82\xb5\x82\xe5\x82\xa4", ""}},
    {0, 25, 18, {2, -1, -1, -1}, {2, 2, 2, 2, 0}, {"", "", "", ""}},
    {1, 26, 26, {0, 1, 2, 3}, {0, 0, 0, 3, 0}, {"", "", "", ""}},
    {0, 27, 12, {2, 5, -1, -1}, {0, 1, 2, 2, 0}, {"", "", "", ""}},
    {0, 28, 25, {0, 1, -1, -1}, {1, 3, 2, 2, 0}, {"", "", "", ""}},
};
char *gSauteSeasoningNames[1][24][4] = {
    {
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", "Sauce"},
        {"", "", "", ""},
        {"", "", "", "Sauce"},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "Salt & Pepper", "Wine", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", "Salt"},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "Salt & Pepper", "Wine"},
        {"", "", "Salt & Pepper", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
    },
};
s32 gSauteCookFrameCounts[4] = {0x2d0, 0x258, 0x1e0, 0x168};

void SauteInit(void) {
    struct SceneTask *task;
    struct CookingState *scene;
    s32 row;

    task = GetCurrentTask();
    scene = GetCooking();
    row = 0;
    gSauteRecipeIndex = 1;
    gSauteNextScene = NULL;
    for (; row < 0x18; row++) {
        if (scene->mStepVariant == gSauteRecipes[row].mVariant) {
            gSauteRecipeIndex = row;
        }
    }
    gSauteRecipe = &gSauteRecipes[gSauteRecipeIndex];
    SauteLoadScreen();
    SauteLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(SauteStart, 0x10);
    task->mUpdateCallback = SauteUpdate;
    task->mExitCallback = SauteExit;
    SetDisplaysOn(1);
}

void SauteUpdate(void) {
    struct SceneTask *task;
    void (*next)();

    task = GetCurrentTask();
    next = gSauteNextScene;
    if (next != NULL) {
        task->mNextSceneFunc = next;
        task->mUpdateCallback = FadeOutToNextScene;
        gSauteNextScene = NULL;
    }
}

void SauteExit(void) {
    ReleaseCaption();
    DeleteAllTexts();
    FreeAllPictures();
    SauteRelease();
}

s32 SauteLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg02_a00a.NCGR", "data/com/bg/MG_bg02_a00a.NCLR", "data/com/bg/MG_bg02_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_a00b.NCGR", 0, "data/com/bg/MG_bg02_a00b.NSCR"}, 0, 2, 4}};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadCookUBackgrounds();
    LoadPaletteRange(0, 1, 5, 4, "data/com/bg/MG_bg02_a00b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                     (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void SauteLoad(void) {
    struct PictureFileNames names[4] = {
        {{0, 0, "data/com/obj/MG_a_ksp00*.NCBR", "data/com/obj/MG_a_ksp00.NCER", "data/com/obj/MG_a_ksp00.NANR",
          "data/com/obj/MG_a_ksp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG003_sp10.NCBR", "data/yama/sp/MG003_sp10.NCER", "data/yama/sp/MG003_sp10.NANR",
          "data/yama/sp/MG003_sp10.NCLR"}},
        {{2, "data/yama/obj/MG003_up10.NCGR", 0, "data/yama/obj/MG003_up10.NCER", 0, "data/yama/obj/MG003_up10.NCLR"}},
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", 0, "data/com/obj/MG_b_ksp00.NCLR"}}};

    if (gSauteRecipe->mPanKind == 1) {
        names[0].mSource.mNcbrName[0x16] = '4';
        names[0].mSource.mCellsName[0x16] = '4';
        names[0].mSource.mCellAnimsName[0x16] = '4';
        names[0].mSource.mPaletteName[0x16] = '4';
    } else {
        names[0].mSource.mNcbrName[0x16] = '0';
        names[0].mSource.mCellsName[0x16] = '0';
        names[0].mSource.mCellAnimsName[0x16] = '0';
        names[0].mSource.mPaletteName[0x16] = '0';
    }
    OS_SPrintf((char *) (names[1].mSource.mNcbrName + 0x15), "%02d.NCBR", gSauteRecipe->mFileNumber);
    OS_SPrintf((char *) (names[1].mSource.mCellsName + 0x15), "%02d.NCER", gSauteRecipe->mFileNumber);
    OS_SPrintf((char *) (names[1].mSource.mCellAnimsName + 0x15), "%02d.NANR", gSauteRecipe->mFileNumber);
    OS_SPrintf((char *) (names[1].mSource.mPaletteName + 0x15), "%02d.NCLR", gSauteRecipe->mFileNumber);
    OS_SPrintf((char *) (names[2].mSource.mCharsName + 0x16), "%02d.NCGR", gSauteRecipe->mFileNumber);
    OS_SPrintf((char *) (names[2].mSource.mCellsName + 0x16), "%02d.NCER", gSauteRecipe->mFileNumber);
    OS_SPrintf((char *) (names[2].mSource.mPaletteName + 0x16), "%02d.NCLR", gSauteRecipe->mFileNumber);
    LoadPictureFiles(&names[0], &gSauteFiles[0]);
    LoadPictureFiles(&names[1], &gSauteFiles[1]);
    LoadPictureFiles(&names[2], &gSauteFiles[2]);
    LoadPictureFiles(&names[3], &gSauteFiles[4]);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gSauteFiles[3]);
    LoadFontFiles(FONT_SCREEN_MAIN, &gSauteFiles[5]);
}

struct PictureFiles gSauteFiles[6];
// The picture files of this step:
// 0: AKsp00
// 1: Sp10
// 2: Up10
// 3: Font
// 4: BKsp00
// 5: MainFont
void (*gSauteNextScene)();

struct SauteRecipe *gSauteRecipe;
s32 gSauteIngredientCount;

void SauteRelease(void) {
    s32 index;
    struct PictureFiles *files;

    files = gSauteFiles;
    index = 0;
    do {
        ReleasePictureFiles(files);
        index++;
        files++;
    } while (index < 6);
}

void SauteStart(void) {
    struct SauteWork *work;
    s32 index;
    struct SauteRecipe *recipe;
    s32 ingredient;
    s32 piece;
    struct SautePieceWork *pieceWork;
    s32 owner;

    work = GetCurrentTask();
    PrintStepTitle(&gSauteFiles[3]);
    CreateCaption(&gSauteFiles[4], &gSauteFiles[5]);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0xe10);
    index = 0;
    recipe = gSauteRecipe;
    gSauteIngredientCount = index;
    gSauteSeasoningCount = index;
    do {
        ingredient = recipe->mIngredients[index];
        if (ingredient != -1) {
            index++;
            if (ingredient >= 8) {
                gSauteSeasoningCount = gSauteSeasoningCount + 1;
            } else {
                gSauteIngredientCount = gSauteIngredientCount + 1;
            }
        } else {
            break;
        }
    } while (index < 4);
    SauteCreatePictures();
    piece = 0;
    do {
        if (gSauteIngredientCount == 0) {
            break;
        }
        pieceWork = (struct SautePieceWork *) AddTask(SautePieceInit, 0x11);
        pieceWork->mSauteWork = work;
        pieceWork->mPieceIndex = piece;
        owner = piece % gSauteIngredientCount;
        piece++;
        pieceWork->mIngredientIndex = owner;
    } while (piece < 0x1e);
    work->mUpdateCallback = SauteWaitStart;
}

void SauteCreatePictures(void) {
    struct SauteWork *work;
    s32 count;
    s32 index;
    s32 free;
    s32 x;
    struct Picture *icon;

    work = GetCurrentTask();
    work->mPictures[0] = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteFiles[0], 2, -1, 0);
    work->mPictures[0]->mX = 0x80;
    work->mPictures[0]->mY = 0x58;
    work->mPictures[0]->mPriority = 0x3f;
    work->mPictures[1] = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteFiles[0], 3, -1, 0);
    work->mPictures[1]->mX = 0x28;
    work->mPictures[1]->mY = 0xa8;
    work->mPictures[1]->mPriority = 0xa;
    count = gSauteIngredientCount;
    index = 0;
    free = 0x20 - count * 6;
    x = free / 2 + 3 << 3;
    if (count <= 0) {
        return;
    }
    do {
        icon = CreatePicture(PICTURE_KIND_SUB, &gSauteFiles[2], gSauteRecipe->mIngredients[index], -1, 0);
        icon->mX = x;
        icon->mY = 0xa8;
        icon->mPriority = 1;
        index++;
        x += 0x30;
    } while (index < gSauteIngredientCount);
}

void SauteWaitStart(void) {
    struct SauteWork *work;
    s32 piece;
    s32 y;
    s32 seasoning;
    s32 slot;
    s32 anim;

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    piece = 0;
    if (gSauteIngredientCount > 0) {
        y = 0x20;
        do {
            ShowButton(piece, &gSauteFiles[1], 0xe0, y, gSauteRecipe->mIngredients[piece]);
            piece++;
            y += 0x20;
        } while (piece < gSauteIngredientCount);
    }
    for (seasoning = 0; seasoning < gSauteSeasoningCount; seasoning++) {
        slot = seasoning + gSauteIngredientCount;
        anim = gSauteRecipe->mIngredients[slot] != 0x1f ? 6 : 7;
        ShowDisabledButton(slot, &gSauteFiles[1], 0xe0, (slot << 5) + 0x20, anim);
    }
    SetClockState(CLOCK_RUNNING);
    PlaySoundEffect(0x35);
    work->mUpdateCallback = SautePlay;
}

void SautePlay(void) {
    struct SauteWork *work;
    struct TouchState *touch;
    s32 finished;
    s32 button;
    s32 seasonings;
    s32 seasoning;
    s32 anim;
    struct Picture *picture;
    struct SautePuffBurstWork *burst;
    s32 isSecond;
    s32 offsetY;
    s32 offsetX;
    s32 moveY;
    s32 moveX;
    s32 moved;
    s32 added;
    struct RandomState *random;
    s32 speed;
    s32 shake;
    s32 state;
    s32 frames;
    s32 levelFrames;
    s32 cookLevel;
    s32 index;

    work = GetCurrentTask();
    touch = GetTouch();
    finished = 0;
    button = GetAndClosePressedButton();
    if (button >= 0) {
        if (button < gSauteIngredientCount) {
            work->mIngredientStates[button] = SAUTE_INGREDIENT_COOKING;
            work->mLastAddedHandle = button + 1;
            work->mAddStep = SAUTE_ADD_NEW;
            work->mAddedCount = work->mAddedCount + 1;
            seasonings = gSauteSeasoningCount;
            if (seasonings != 0 && work->mAddedCount == gSauteIngredientCount) {
                seasoning = 0;
                if (seasonings > 0) {
                    do {
                        EnableButton(seasoning + gSauteIngredientCount);
                        seasoning++;
                    } while (seasoning < gSauteSeasoningCount);
                }
            }
        } else {
            work->mAddedCount = work->mAddedCount + 1;
            anim = gSauteRecipe->mIngredients[button] == 0x1f ? 0x1f : 0x1e;
            picture = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteFiles[1], 0, anim, PICTURE_FREE_AT_END);
            picture->mX = 0x80;
            picture->mY = 0x60;
            picture->mPriority = 0xa;
            if (gSauteRecipe->mIngredients[button] != 0x1f) {
                burst = (struct SautePuffBurstWork *) AddTask(SautePuffBurst, 0x11);
                isSecond = gSauteRecipe->mIngredients[button] == 0x20;
                burst->mStep = isSecond;
            } else {
                PlaySoundEffect(0x33);
            }
            ShowCaptionAt((u8 *) gSauteSeasoningNames[GetLanguage()][gSauteRecipeIndex][button], 0x18);
        }
    }
    if (touch->mTouch == 1) {
        if (work->mTouching == FALSE) {
            work->mTouching = TRUE;
            offsetX = touch->mX - 0x80;
            offsetY = touch->mY - work->mPictures[0]->mY;
            if (offsetX * offsetX + offsetY * offsetY < 0x1000) {
                PlaySoundEffect(0x48);
            }
        } else {
            moveX = work->mPrevTouchX - touch->mX;
            moveY = work->mPrevTouchY - touch->mY;
            moved = (moveX * moveX + moveY * moveY) * 0x64;
            work->mTouchSpeedSquared = moved / 0x40;
        }
        work->mPrevTouchX = touch->mX;
        work->mPrevTouchY = touch->mY;
    } else {
        work->mTouching = FALSE;
    }
    if (gSauteRecipe->mPanKind == 0 &&
        ((added = work->mAddedCount) > 1 || (added == 1 && work->mAddStep == SAUTE_ADD_NONE))) {
        if (work->mBobAngle == 0) {
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            speed = (u16) (((random->mValue >> 0x10) * 2) >> 0x10) == 0 ? 0x800 : 0x1000;
            work->mBobAnglePerFrame = speed;
        }
        work->mBobAngle = work->mBobAngle + work->mBobAnglePerFrame;
        work->mPanMoveY = work->mPictures[0]->mY;
        shake = FX_SinIdx(work->mBobAngle) << 3;
        work->mPictures[0]->mY = shake / 0x1000 + 0x58;
        work->mPanMoveY = work->mPictures[0]->mY - work->mPanMoveY;
    }
    for (index = 0; index < gSauteIngredientCount; index++) {
        state = work->mIngredientStates[index];
        if (state != SAUTE_INGREDIENT_NONE) {
            if (state == SAUTE_INGREDIENT_COOKING) {
                work->mCookFrames[index] = work->mCookFrames[index] + 1;
                frames = work->mCookFrames[index];
                levelFrames = gSauteCookFrameCounts[gSauteRecipe->mCookTimeIndices[index]];
                if (frames > levelFrames << 2) {
                    if (frames >= (levelFrames << 2) + 0x14) {
                        work->mCookFrames[index] = levelFrames << 2;
                    }
                } else if (frames % levelFrames == 0 && (cookLevel = frames / levelFrames) >= 2) {
                    SauteShowCookMark(index, cookLevel - 2);
                }
            } else {
                work->mIngredientStates[index] = SAUTE_INGREDIENT_COOKING;
            }
        }
    }
    if (IsPicturePressed(work->mPictures[1], 0) != 0) {
        PlaySoundEffect(1);
        SetPictureCell(work->mPictures[1], 4);
        finished = 1;
    }
    if (GetClockState() != CLOCK_TIME_UP && finished != 1) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = SauteWaitEnd;
}

void SauteWaitEnd(void) {
    struct SauteWork *work;
    s32 done;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        if (work->mAddedCount == gSauteIngredientCount + gSauteSeasoningCount) {
            done = work->mDoneCount;
            if (done == 0x1e) {
                RecordStepResult(STEP_RESULT_GOOD);
            } else if (done + work->mOverdoneCount == 0x1e) {
                RecordStepResult(STEP_RESULT_FAIR);
            } else {
                RecordStepResult(STEP_RESULT_POOR);
            }
        } else {
            RecordStepResult(STEP_RESULT_POOR);
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gSauteNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void SauteShowCookMark(s32 index, s32 cookLevel) {
    struct SauteWork *work;
    s32 column;

    work = GetCurrentTask();
    FreePictureAndClearPointer(&work->mPictures[index + 2]);
    if (cookLevel == 0) {
        cookLevel = 6;
        PlaySoundEffect(9);
    } else if (cookLevel == 1) {
        cookLevel = 7;
        PlaySoundEffect(8);
    } else {
        cookLevel = 8;
        PlaySoundEffect(0xa);
    }
    column = 0x20 - gSauteIngredientCount * 6;
    column = column / 2 + 3;
    work->mPictures[index + 2] = CreatePicture(PICTURE_KIND_SUB, GetCookUFiles(), 0, cookLevel, 0);
    work->mPictures[index + 2]->mX = index * 0x30 + (column << 3) - 8;
    work->mPictures[index + 2]->mY = 0xc0;
    work->mPictures[index + 2]->mPriority = 0;
}

void SautePieceInit(void) {
    struct SautePieceWork *work;
    s32 ingredient;
    struct RandomState *pickRandom;
    s32 variant;
    struct RandomState *radiusRandom;
    u16 radius;
    struct RandomState *bigRandom;
    struct RandomState *angleRandom;
    s32 angle;
    s32 cosX;
    s32 sinY;
    struct RandomState *frameRandom;
    struct RandomState *spinRandom;
    s32 spin;

    work = GetCurrentTask();
    if (gSauteIngredientCount + gSauteSeasoningCount == 1) {
        pickRandom = GetRandomState();
        pickRandom->mValue = pickRandom->mMultiplier * pickRandom->mValue + pickRandom->mIncrement;
        ingredient =
            gSauteRecipe->mIngredients[work->mIngredientIndex] + (u16) (((pickRandom->mValue >> 0x10) * 3) >> 0x10);
    } else {
        ingredient = gSauteRecipe->mIngredients[work->mIngredientIndex];
    }
    work->mIngredient = ingredient;
    variant = gSauteRecipe->mVariant;
    if (variant == 0xa || (variant == 0x13 && work->mIngredientIndex == 0)) {
        work->mPicture =
            CreatePicture(PICTURE_KIND_3D_CELL, &gSauteFiles[1], 0x21, -1, PICTURE_SCALED | PICTURE_ROTATED);
        bigRandom = GetRandomState();
        bigRandom->mValue = bigRandom->mMultiplier * bigRandom->mValue + bigRandom->mIncrement;
        radius = ((bigRandom->mValue >> 0x10) * 0x10) >> 0x10;
    } else {
        work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteFiles[1], work->mIngredient * 5 + 8, -1,
                                       PICTURE_SCALED | PICTURE_ROTATED);
        radiusRandom = GetRandomState();
        radiusRandom->mValue = radiusRandom->mMultiplier * radiusRandom->mValue + radiusRandom->mIncrement;
        radius = ((radiusRandom->mValue >> 0x10) * 0x30) >> 0x10;
    }
    angleRandom = GetRandomState();
    angleRandom->mValue = angleRandom->mMultiplier * angleRandom->mValue + angleRandom->mIncrement;
    angle = (u16) (((angleRandom->mValue >> 0x10) * 0xffff) >> 0x10);
    cosX = radius * FX_CosIdx(angle);
    work->mPicture->mX = cosX / 0x1000 + 0x80;
    sinY = radius * FX_SinIdx(angle);
    work->mPicture->mY = sinY / 0x1000 + 0x58;
    work->mPicture->mPriority = 0xf;
    frameRandom = GetRandomState();
    frameRandom->mValue = frameRandom->mMultiplier * frameRandom->mValue + frameRandom->mIncrement;
    work->mPicture->mAngle = (u16) (((frameRandom->mValue >> 0x10) * 8) >> 0x10) * 0x2000;
    work->mPicture->mAlpha = 0;
    work->mShadowPicture =
        CreatePicture(PICTURE_KIND_3D_CELL, &gSauteFiles[1], 0, work->mIngredient * 6 + 5, PICTURE_ROTATED);
    work->mShadowPicture->mX = work->mPicture->mX;
    work->mShadowPicture->mY = work->mPicture->mY;
    work->mShadowPicture->mPriority = 0x3e;
    work->mShadowPicture->mAngle = work->mPicture->mAngle;
    work->mShadowPicture->mAlpha = 0;
    spinRandom = GetRandomState();
    spinRandom->mValue = spinRandom->mMultiplier * spinRandom->mValue + spinRandom->mIncrement;
    spin = (u16) (((spinRandom->mValue >> 0x10) * 2) >> 0x10) == 0 ? 1 : -1;
    work->mSpinDirection = spin;
    work->mUpdateCallback = SautePieceAppear;
}

#define PUFF_BURST_STEP_START 0
#define PUFF_BURST_STEP_DELAY 1
#define PUFF_BURST_STEP_EMIT 2

s32 gSauteSeasoningCount;

void SautePieceAppear(void) {
    struct SautePieceWork *work;
    s32 frames;
    struct SauteWork *waiting;
    s32 alpha;
    s32 age;
    struct Picture *piece;
    struct SauteWork *parent;
    s32 variant;

    work = GetCurrentTask();
    frames = work->mStateFrames;
    if (frames == 0) {
        waiting = work->mSauteWork;
        if (waiting->mLastAddedHandle - 1 != work->mIngredientIndex) {
            return;
        }
        if (waiting->mAddStep == SAUTE_ADD_NEW) {
            PlaySoundEffect(0x19);
            work->mSauteWork->mAddStep = SAUTE_ADD_SOUNDED;
        }
        work->mStateFrames = work->mStateFrames + 1;
        return;
    }
    alpha = frames * 0x1f;
    work->mPicture->mAlpha = alpha / 0x1e;
    age = work->mStateFrames;
    work->mPicture->mScaleY = 0x2000 - (age << 0xc) / 0x1e;
    piece = work->mPicture;
    piece->mScaleX = piece->mScaleY;
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStateFrames <= 0x1e) {
        return;
    }
    parent = work->mSauteWork;
    if (parent->mAddStep != SAUTE_ADD_NONE) {
        if (parent->mAddedCount == 1) {
            StopSound(0x35);
            PlaySoundEffect(0x27);
        }
        PlaySoundEffect(0x29);
        work->mSauteWork->mAddStep = SAUTE_ADD_NONE;
    }
    variant = gSauteRecipe->mVariant;
    if (variant == 0xa || (variant == 0x13 && work->mIngredientIndex == 0)) {
        SetPictureCell(work->mPicture, work->mIngredient * 5 + 8);
    }
    work->mStateFrames = 0;
    work->mPicture->mFlags = PICTURE_ROTATED;
    work->mPicture->mPriority = work->mPieceIndex + 0x14;
    work->mShadowPicture->mAlpha = 0x10;
    work->mUpdateCallback = SautePieceCook;
}

void SautePieceCook(void) {
    struct SautePieceWork *work;
    struct TouchState *touch;
    s32 cookLevel;
    struct SauteWork *overdone;
    struct SauteWork *done;
    struct RandomState *drift;
    struct Picture *drifter;
    s32 driftStep;
    s32 touchDx;
    s32 touchDy;
    s32 touchAngle;
    s32 spread;
    struct RandomState *sideRandom;
    s32 side;
    struct RandomState *spreadRandom;
    const s16 *sinTable;
    s32 sinIndex;
    s32 cosX;
    s32 sinY;
    struct Picture *piece;
    s32 spin;
    struct RandomState *soundRandom;
    struct RandomState *turnRandom;
    s32 turn;
    struct Picture *picture;
    s32 panDx;
    s32 panDy;
    s32 edgeIndex;
    const s16 *edgeTable;
    s32 edgeX;
    s32 edgeY;
    s32 cooked;
    s32 levelFrames;

    work = GetCurrentTask();
    touch = GetTouch();
    if (GetClockState() == CLOCK_STOPPED) {
        cookLevel = work->mStateFrames / gSauteCookFrameCounts[gSauteRecipe->mCookTimeIndices[work->mIngredientIndex]];
        if (cookLevel == 2) {
            done = work->mSauteWork;
            done->mDoneCount = done->mDoneCount + 1;
        } else if (cookLevel == 3) {
            overdone = work->mSauteWork;
            overdone->mOverdoneCount = overdone->mOverdoneCount + 1;
        }
        work->mStateFrames = 0;
        work->mUpdateCallback = SautePieceRest;
        return;
    }
    drift = GetRandomState();
    drift->mValue = drift->mMultiplier * drift->mValue + drift->mIncrement;
    drifter = work->mPicture;
    driftStep = work->mSauteWork->mPanMoveY * ((u16) (((drift->mValue >> 0x10) * 3) >> 0x10) + 1);
    drifter->mY = drifter->mY + driftStep / 3;
    if (touch->mTouch == 1 && work->mSauteWork->mTouchSpeedSquared > 3) {
        touchDx = work->mPicture->mX - touch->mX;
        touchDy = work->mPicture->mY - touch->mY;
        if (touchDx * touchDx + touchDy * touchDy <= 0x400) {
            SetPictureAnim(work->mPicture,
                           work->mIngredient * 6 +
                               work->mStateFrames /
                                   gSauteCookFrameCounts[gSauteRecipe->mCookTimeIndices[work->mIngredientIndex]]);
            touchAngle = FX_Atan2Idx(touchDy, touchDx);
            sideRandom = GetRandomState();
            sideRandom->mValue = sideRandom->mMultiplier * sideRandom->mValue + sideRandom->mIncrement;
            side = (u16) (((sideRandom->mValue >> 0x10) * 2) >> 0x10) == 0 ? 1 : -1;
            spreadRandom = GetRandomState();
            sinTable = FX_SinCosTable_;
            spreadRandom->mValue = spreadRandom->mMultiplier * spreadRandom->mValue + spreadRandom->mIncrement;
            spread = (u16) (((spreadRandom->mValue >> 0x10) * 0x400) >> 0x10);
            sinIndex = (u16) (touchAngle + spread * side) >> 4 << 1;
            cosX = sinTable[sinIndex + 1] << 5;
            work->mPicture->mX = touch->mX + cosX / 0x1000;
            sinY = sinTable[sinIndex] << 5;
            work->mPicture->mY = touch->mY + sinY / 0x1000;
            piece = work->mPicture;
            piece->mAngle = piece->mAngle + (work->mSpinDirection << 9);
            spin = work->mPicture->mAngle;
            if (spin % 0x2000 == 0) {
                soundRandom = GetRandomState();
                soundRandom->mValue = soundRandom->mMultiplier * soundRandom->mValue + soundRandom->mIncrement;
                if ((u16) (((soundRandom->mValue >> 0x10) * 0xa) >> 0x10) == 0) {
                    PlaySoundEffect(0x2a);
                }
                turnRandom = GetRandomState();
                turnRandom->mValue = turnRandom->mMultiplier * turnRandom->mValue + turnRandom->mIncrement;
                turn = (u16) (((turnRandom->mValue >> 0x10) * 2) >> 0x10) == 0 ? 1 : -1;
                work->mSpinDirection = turn;
            }
            work->mSauteWork->mIngredientStates[work->mIngredientIndex] = SAUTE_INGREDIENT_TOUCHED;
            if (work->mStateFrames % gSauteCookFrameCounts[gSauteRecipe->mCookTimeIndices[work->mIngredientIndex]] >
                2) {
                work->mStateFrames = work->mStateFrames - 2;
            }
        }
    }
    picture = work->mPicture;
    panDx = picture->mX - 0x80;
    panDy = picture->mY - work->mSauteWork->mPictures[0]->mY;
    if (panDx * panDx + panDy * panDy > 0x900) {
        edgeIndex = FX_Atan2Idx(panDy, panDx) >> 4 << 1;
        edgeTable = FX_SinCosTable_;
        edgeX = edgeTable[edgeIndex + 1] * 0x30;
        work->mPicture->mX = edgeX / 0x1000 + 0x80;
        edgeY = edgeTable[edgeIndex] * 0x30;
        work->mPicture->mY = work->mSauteWork->mPictures[0]->mY + edgeY / 0x1000;
    }
    work->mShadowPicture->mX = work->mPicture->mX;
    work->mShadowPicture->mY = work->mPicture->mY;
    work->mShadowPicture->mAngle = work->mPicture->mAngle;
    if (work->mSauteWork->mIngredientStates[work->mIngredientIndex] != SAUTE_INGREDIENT_COOKING) {
        return;
    }
    work->mStateFrames = work->mSauteWork->mCookFrames[work->mIngredientIndex];
    SauteEmitPuff();
    cooked = work->mStateFrames;
    levelFrames = gSauteCookFrameCounts[gSauteRecipe->mCookTimeIndices[work->mIngredientIndex]];
    if (cooked > levelFrames << 2) {
        return;
    }
    if (cooked % levelFrames != 0) {
        return;
    }
    FreePictureAnim(work->mPicture);
    SetPictureCell(work->mPicture,
                   work->mIngredient * 5 + 8 +
                       work->mStateFrames /
                           gSauteCookFrameCounts[gSauteRecipe->mCookTimeIndices[work->mIngredientIndex]]);
}

void SautePieceRest(void) {
    struct SautePieceWork *work;
    s32 frames;

    work = GetCurrentTask();
    frames = work->mStateFrames + 1;
    work->mStateFrames = frames % 0x14;
    SauteEmitPuff();
}

void SauteEmitPuff(void) {
    struct SautePieceWork *work;
    s32 frames;
    u16 skip;
    s32 anim;
    s32 cookLevel;
    struct RandomState *random1;
    struct RandomState *random2;
    struct RandomState *random3;
    struct RandomState *random4;
    struct SautePuffWork *puff;

    work = GetCurrentTask();
    frames = work->mStateFrames;
    skip = 0;
    anim = 0;
    if (frames % 0x14 != 0) {
        return;
    }
    cookLevel = frames / gSauteCookFrameCounts[gSauteRecipe->mCookTimeIndices[work->mIngredientIndex]];
    switch (cookLevel) {
        case 0:
            skip = 1;
            break;
        case 1:
            random1 = GetRandomState();
            random1->mValue = random1->mMultiplier * random1->mValue + random1->mIncrement;
            anim = 0;
            skip = ((random1->mValue >> 0x10) * 0x64) >> 0x10;
            break;
        case 2:
            random2 = GetRandomState();
            random2->mValue = random2->mMultiplier * random2->mValue + random2->mIncrement;
            anim = 0;
            skip = ((random2->mValue >> 0x10) * 0x3c) >> 0x10;
            break;
        case 3:
            random3 = GetRandomState();
            random3->mValue = random3->mMultiplier * random3->mValue + random3->mIncrement;
            anim = 1;
            skip = ((random3->mValue >> 0x10) * 0x1e) >> 0x10;
            break;
        case 4:
            random4 = GetRandomState();
            random4->mValue = random4->mMultiplier * random4->mValue + random4->mIncrement;
            anim = 2;
            skip = ((random4->mValue >> 0x10) * 0x1e) >> 0x10;
            break;
    }
    if (skip != 0) {
        return;
    }
    puff = (struct SautePuffWork *) AddTask(SautePuffInit, 0x11);
    puff->mAnimIndex = anim;
    puff->mX = work->mPicture->mX;
    puff->mY = work->mPicture->mY;
}

void SautePuffInit(void) {
    struct SautePuffWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSauteFiles[0], 0, work->mAnimIndex, 0);
    work->mPicture->mX = work->mX;
    work->mPicture->mY = work->mY;
    work->mPicture->mPriority = 0xe;
    work->mUpdateCallback = SautePuffUpdate;
}

void SautePuffUpdate(void) {
    struct SautePuffWork *work;
    s32 frames;
    s32 alpha;

    work = GetCurrentTask();
    frames = work->mFadeFrames;
    if (frames < 0x1c) {
        work->mFadeFrames = frames + 1;
        alpha = work->mFadeFrames * 0x1f;
        work->mPicture->mAlpha = 0x1f - alpha / 0x1c;
    }
    if (IsPictureAnimFinished(work->mPicture) != 1) {
        return;
    }
    FreePictureAndClearPointer((&work->mPicture));
    work->mRemoveRequested = TRUE;
}

void SautePuffBurst(void) {
    struct SautePuffBurstWork *work;
    s32 step;
    s32 frames;
    s32 count;
    struct SautePuffWork *puff;
    struct RandomState *randomX;
    struct RandomState *randomY;

    work = GetCurrentTask();
    step = work->mStep;
    if (step == PUFF_BURST_STEP_DELAY) {
        frames = work->mStepFrames;
        if (frames < 0xe) {
            work->mStepFrames = frames + 1;
        } else {
            work->mStepFrames = 0;
            work->mStep = PUFF_BURST_STEP_START;
        }
        return;
    }
    if (step == PUFF_BURST_STEP_START) {
        PlaySoundEffect(0x29);
        work->mStep = PUFF_BURST_STEP_EMIT;
        return;
    }
    work->mStepFrames = work->mStepFrames + 1;
    if (work->mStepFrames < 0x3c) {
        count = 0;
        do {
            puff = (struct SautePuffWork *) AddTask(SautePuffInit, 0x11);
            puff->mAnimIndex = 0;
            randomX = GetRandomState();
            randomX->mValue = randomX->mMultiplier * randomX->mValue + randomX->mIncrement;
            puff->mX = (u16) (((randomX->mValue >> 0x10) * 0x50) >> 0x10) + 0x58;
            randomY = GetRandomState();
            count++;
            randomY->mValue = randomY->mMultiplier * randomY->mValue + randomY->mIncrement;
            puff->mY = (u16) (((randomY->mValue >> 0x10) * 0x60) >> 0x10) + 0x30;
        } while (count < 2);
        return;
    }
    work->mRemoveRequested = TRUE;
}
