#include "steps/charcoal_grill.h"
#include "steps/remove_foam.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "file_path_and_open_close_commands.h"
#include "fixed_arctangent.h"
#include "system/task_and_memory_block.h"
#include "wireless/wireless_session.h"
#include "menu/step_select.h"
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
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/tear_leaf.h"
#include "steps/rice_timer.h"
#include "steps/peel.h"
#include "widgets/piece_counter.h"
#include "widgets/yaji.h"
#include "widgets/button.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "system/touch.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "registers.h"
#include "steps/slice_up.h"
#include "steps/stuff_cabbage.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/slice.h"

// The picture files of this step:
// 0: Sp00
// 1: Sp01
// 2: Sp10
// 3: Font
struct PictureFiles gCharcoalGrillFiles[4];

void CharcoalGrillInit(void) {
    struct SceneTask *task;
    struct CookingState *cooking;
    s32 variant;

    task = GetCurrentTask();
    cooking = GetCooking();
    gCharcoalGrillNextScene = NULL;
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        cooking->mStage.mStageCount = 0x28;
        gCharcoalGrillVariant = 0;
    } else {
        variant = cooking->mStepVariant;
        gCharcoalGrillVariant = variant;
        if (variant >= 2) {
            gCharcoalGrillVariant = 0;
        }
    }
    CharcoalGrillLoadScreen();
    CharcoalGrillLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(CharcoalGrillStart, 0x10);
    task->mUpdateCallback = CharcoalGrillUpdate;
    task->mExitCallback = CharcoalGrillExit;
    SetDisplaysOn(1);
}

void CharcoalGrillUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gCharcoalGrillNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gCharcoalGrillNextScene = NULL;
    }
}

void CharcoalGrillExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    CharcoalGrillRelease();
}

s32 CharcoalGrillLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/yama/bg/MG_bg30_b00.NCGR", "data/yama/bg/MG_bg30_b00.NCLR", "data/yama/bg/MG_bg30_b00.NSCR"},
        0,
        0,
        1,
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&background, NULL);
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0xc, 0, 0);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void CharcoalGrillLoad(void) {
    struct PictureFileNames names[3] = {
        {{0, 0, "data/yama/sp/MG030_sp00.NCBR", "data/yama/sp/MG030_sp00.NCER", "data/yama/sp/MG030_sp00.NANR",
          "data/yama/sp/MG030_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG030_sp01.NCBR", "data/yama/sp/MG030_sp01.NCER", "data/yama/sp/MG030_sp01.NANR",
          "data/yama/sp/MG030_sp01.NCLR"}},
        {{0, 0, "data/yama/sp/MG030_sp10.NCBR", "data/yama/sp/MG030_sp10.NCER", NULL, "data/yama/sp/MG030_sp10.NCLR"}},
    };

    names[2].mSource.mNcbrName[0x16] = gCharcoalGrillVariant + 0x30;
    names[2].mSource.mCellsName[0x16] = gCharcoalGrillVariant + 0x30;
    names[2].mSource.mPaletteName[0x16] = gCharcoalGrillVariant + 0x30;
    LoadPictureFiles(&names[0], &gCharcoalGrillFiles[0]);
    LoadPictureFiles(&names[1], &gCharcoalGrillFiles[1]);
    LoadPictureFiles(&names[2], &gCharcoalGrillFiles[2]);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gCharcoalGrillFiles[3]);
}

void CharcoalGrillRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gCharcoalGrillFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void CharcoalGrillStart(void) {
    struct CharcoalGrillWork *work;
    s32 i;
    struct RandomState *state;

    work = GetCurrentTask();
    PrintStepTitle(&gCharcoalGrillFiles[3]);
    AddTask(InitClock, 0x15);
    if (GetCooking()->mCookMode == COOK_MODE_SINGLE_STEP) {
        SetClockFrameCount(0xe10);
    } else {
        SetClockFrameCount(0x960);
    }
    if (gCharcoalGrillVariant == 1) {
        work->mFoodCount = 0xa;
    } else {
        work->mFoodCount = 0x14;
    }
    ShowPieceCounter(0x1e, work->mFoodCount);
    CharcoalGrillCreatePictures();
    for (i = 0; i < 4; i++) {
        state = GetRandomState();
        state->mValue = state->mMultiplier * state->mValue + state->mIncrement;
        work->mFireLevels[i] = (u16) (((state->mValue >> 0x10) * 0x12c) >> 0x10);
    }
    work->mHighestFireIndex = 0;
    for (i = 1; i < 4; i++) {
        if (work->mFireLevels[work->mHighestFireIndex] < work->mFireLevels[i]) {
            work->mHighestFireIndex = i;
        }
    }
    work->mUpdateCallback = CharcoalGrillWaitStart;
}

struct Task *CharcoalGrillCreatePictures(void) {
    void *work;
    struct Picture *picture;
    s32 foodSlotCount;
    s32 i;
    struct CharcoalGrillFanWork *fanTask;
    struct CharcoalGrillFoodWork *foodTask;
    struct CharcoalGrillFireWork *fireTask;

    work = GetCurrentTask();
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gCharcoalGrillFiles[0], 0, -1, 0);
    picture->mX = 0x80;
    picture->mY = 0x60;
    picture->mPriority = 0x14;
    foodSlotCount = gCharcoalGrillVariant == 1 ? 2 : 4;
    for (i = 0; i < 4; i++) {
        if (i < foodSlotCount) {
            fanTask = (struct CharcoalGrillFanWork *) AddTask(CharcoalGrillFanInit, 0x10);
            fanTask->mWork = work;
            fanTask->mSlotIndex = i;
            foodTask = (struct CharcoalGrillFoodWork *) AddTask(CharcoalGrillFoodInit, 0x10);
            foodTask->mWork = work;
            foodTask->mSlotIndex = i;
        }
        fireTask = (struct CharcoalGrillFireWork *) AddTask(CharcoalGrillFireInit, 0x10);
        fireTask->mWork = work;
        fireTask->mSpotIndex = i;
    }
    return (struct Task *) fireTask;
}

s32 gCharcoalGrillVariant;

void CharcoalGrillFanInit(void) {
    struct CharcoalGrillFanWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCharcoalGrillFiles[1], 6, -1, 0);
    if (gCharcoalGrillVariant == 1) {
        work->mPicture->mX = (work->mSlotIndex << 7) + 0x48;
    } else {
        work->mPicture->mX = (work->mSlotIndex << 6) + 0x28;
    }
    work->mPicture->mY = 0x90;
    work->mPicture->mPriority = 5;
    work->mPicture->mAlpha = 0x10;
    work->mUpdateCallback = AdvanceCharcoalGrillFan;
}

void AdvanceCharcoalGrillFan(void) {
    struct CharcoalGrillFanWork *work;
    struct TouchPoint *touch;
    s32 slot;
    struct CharcoalGrillWork *grill;
    s32 *levels;
    struct CharcoalGrillWork *grillAgain;
    struct Picture *picture;
    s32 pictureX;
    s32 touchX;
    s32 pictureY;
    s32 touchY;
    s32 fanSlot;
    s32 *fireLevels;

    work = GetCurrentTask();
    touch = GetPressedTouch();
    if (GetClockState() == CLOCK_STOPPED) {
        return;
    }
    slot = work->mSlotIndex;
    grill = work->mWork;
    if (grill->mFireLevels[slot] > 0) {
        levels = grill->mFireLevels;
        levels[slot] = levels[slot] - 1;
    }
    grillAgain = work->mWork;
    if (grillAgain->mFanHandle != 0) {
        return;
    }
    if (touch->mPressed != 1) {
        return;
    }
    picture = work->mPicture;
    pictureX = picture->mX;
    touchX = touch->mX;
    if (touchX < pictureX - 0x20) {
        return;
    }
    if (touchX > pictureX + 0x20) {
        return;
    }
    pictureY = picture->mY;
    touchY = touch->mY;
    if (touchY < pictureY - 0x30) {
        return;
    }
    if (touchY > pictureY + 0x30) {
        return;
    }
    fanSlot = work->mSlotIndex;
    fireLevels = grillAgain->mFireLevels;
    fireLevels[fanSlot] = fireLevels[fanSlot] + 0x96;
    if (work->mWork->mFireLevels[work->mSlotIndex] >= 0x384) {
        work->mWork->mFireLevels[work->mSlotIndex] = 0x383;
    }
    work->mWork->mFanHandle = work->mSlotIndex + 1;
    SetPictureAnim(work->mPicture, 0);
    PlaySoundEffect(0x3d);
    work->mPicture->mAlpha = 0x1f;
    work->mUpdateCallback = AdvanceCharcoalGrillFanAnim;
}

void AdvanceCharcoalGrillFanAnim(void) {
    struct CharcoalGrillFanWork *work;

    work = GetCurrentTask();
    if (work->mWork->mFanHandle != work->mSlotIndex + 1) {
        return;
    }
    if (IsPictureAnimFinished(work->mPicture) == 0) {
        return;
    }
    work->mWork->mFanHandle = 0;
    work->mPicture->mAlpha = 0x10;
    work->mUpdateCallback = AdvanceCharcoalGrillFan;
}

void CharcoalGrillFoodInit(void) {
    struct CharcoalGrillFoodWork *work;
    struct CharcoalGrillWork *grill;

    work = GetCurrentTask();
    if (gCharcoalGrillVariant == 1) {
        work->mFoodPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCharcoalGrillFiles[2], work->mSlotIndex * 6, -1, 0);
        work->mFoodPicture->mX = work->mSlotIndex * 0x66 + 0x4c;
        work->mFoodPicture->mY = 0x30;
        work->mFoodPicture->mPriority = 0xa;
    } else {
        work->mBackPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCharcoalGrillFiles[2],
                                           gCharcoalGrillFoodCells.mBackCells[work->mSlotIndex], -1, 0);
        work->mBackPicture->mX = (work->mSlotIndex + 1) * 0x33;
        work->mBackPicture->mY = 0x30;
        work->mBackPicture->mPriority = 0xb;
        work->mFoodPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCharcoalGrillFiles[2],
                                           gCharcoalGrillFoodCells.mFoodKinds[work->mSlotIndex] * 6 + 4, -1, 0);
        work->mFoodPicture->mX = (work->mSlotIndex + 1) * 0x33;
        work->mFoodPicture->mY = 0x30;
        work->mFoodPicture->mPriority = 0xa;
    }
    grill = work->mWork;
    grill->mPlacedCount = grill->mPlacedCount + 1;
    work->mUpdateCallback = AdvanceCharcoalGrillFood;
}

void AdvanceCharcoalGrillFood(void) {
    struct CharcoalGrillFoodWork *work;
    s32 fireLevel;
    s32 level;
    s32 stage;
    s32 cell;
    s32 otherLevel;
    struct Picture *picture;

    work = GetCurrentTask();
    if (GetClockState() == CLOCK_STOPPED) {
        return;
    }
    fireLevel = work->mWork->mFireLevels[work->mSlotIndex];
    if (fireLevel == 0) {
        work->mCookLevel = work->mCookLevel + 1;
    } else if (fireLevel < 0x12c) {
        work->mCookLevel = work->mCookLevel + 8;
    } else if (fireLevel < 0x258) {
        work->mCookLevel = work->mCookLevel + 0x20;
    } else {
        work->mCookLevel = work->mCookLevel + 0x40;
    }
    if (gCharcoalGrillVariant == 1) {
        if (work->mCookLevel >= 0x9600) {
            work->mCookLevel = 0x95ff;
        }
        level = work->mCookLevel;
        stage = level / 0x1e00;
        cell = stage + work->mSlotIndex * 6;
    } else {
        if (work->mCookLevel >= 0x4b00) {
            work->mCookLevel = 0x4aff;
        }
        otherLevel = work->mCookLevel;
        stage = otherLevel / 0xf00;
        cell = stage + (gCharcoalGrillFoodCells.mFoodKinds[work->mSlotIndex] * 6 + 4);
    }
    picture = work->mFoodPicture;
    if (cell != picture->mImageIndex) {
        SetPictureCell(picture, cell);
    }
    CharcoalGrillAddSmoke(stage);
    if (IsPicturePressed(work->mFoodPicture, 0) != 0) {
        work->mUpdateCallback = AdvanceCharcoalGrillLift;
    }
}

void CharcoalGrillAddSmoke(s32 stage) {
    struct CharcoalGrillFoodWork *work;
    struct RandomState *state;
    s32 multiplierOrAnim;
    struct Picture *picture;
    s32 width;
    struct RandomState *xState;
    u16 randomX;
    struct Picture *foodPicture;
    s32 height;
    struct RandomState *yState;
    u16 randomY;
    struct Picture *yPicture;
    s32 left;
    s32 top;

    work = GetCurrentTask();
    if (stage < 2) {
        return;
    }
    state = GetRandomState();
    multiplierOrAnim = state->mMultiplier;
    state->mValue = multiplierOrAnim * state->mValue + state->mIncrement;
    if ((u16) (((state->mValue >> 0x10) * 0x14) >> 0x10) != 0) {
        return;
    }
    if (stage == 4) {
        multiplierOrAnim = 2;
    } else {
        multiplierOrAnim = 1;
    }
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gCharcoalGrillFiles[1], 0, multiplierOrAnim, PICTURE_FREE_AT_END);
    width = work->mFoodPicture->mWidth;
    xState = GetRandomState();
    xState->mValue = xState->mMultiplier * xState->mValue + xState->mIncrement;
    if (width == 0) {
        randomX = xState->mValue >> 0x10;
    } else {
        randomX = ((xState->mValue >> 0x10) * width) >> 0x10;
    }
    foodPicture = work->mFoodPicture;
    left = foodPicture->mX - foodPicture->mWidth / 2;
    picture->mX = left + randomX;
    height = work->mFoodPicture->mHeight;
    yState = GetRandomState();
    yState->mValue = yState->mMultiplier * yState->mValue + yState->mIncrement;
    if (height == 0) {
        randomY = yState->mValue >> 0x10;
    } else {
        randomY = ((yState->mValue >> 0x10) * height) >> 0x10;
    }
    yPicture = work->mFoodPicture;
    top = yPicture->mY - yPicture->mHeight / 2;
    picture->mY = top + randomY;
    picture->mPriority = 0;
}

void AdvanceCharcoalGrillLift(void) {
    struct CharcoalGrillFoodWork *work;
    s32 frames;
    s32 wave;
    s32 elapsed;
    s32 level;
    s32 stage;
    s32 otherLevel;
    struct CharcoalGrillWork *grill;
    struct CharcoalGrillWork *doneGrill;
    struct CharcoalGrillWork *nextGrill;
    s32 placed;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    wave = FX_SinIdx((frames << 0xf) / 0x3c) * 0x70;
    work->mFoodPicture->mY = 0x30 - wave / 0x1000;
    if (gCharcoalGrillVariant != 1) {
        work->mBackPicture->mY = work->mFoodPicture->mY;
    }
    elapsed = work->mStateFrames;
    if (elapsed == 1) {
        if (gCharcoalGrillVariant == 1) {
            level = work->mCookLevel;
            stage = level / 0x1e00;
        } else {
            otherLevel = work->mCookLevel;
            stage = otherLevel / 0xf00;
        }
        if ((u32) (stage - 2) <= 1) {
            CharcoalGrillShowJudge(0);
            IncrementPieceCounter();
            grill = work->mWork;
            grill->mGrilledCount = grill->mGrilledCount + 1;
            return;
        }
        CharcoalGrillShowJudge(1);
        return;
    }
    if (elapsed == 0x1e) {
        if (gCharcoalGrillVariant == 1) {
            SetPictureCell(work->mFoodPicture, work->mSlotIndex * 6);
        } else {
            SetPictureCell(work->mFoodPicture, gCharcoalGrillFoodCells.mFoodKinds[work->mSlotIndex] * 6 + 4);
        }
        doneGrill = work->mWork;
        doneGrill->mFinishedCount = doneGrill->mFinishedCount + 1;
        if (GetCooking()->mCookMode == COOK_MODE_SINGLE_STEP) {
            return;
        }
        nextGrill = work->mWork;
        placed = nextGrill->mPlacedCount;
        if (placed < nextGrill->mFoodCount) {
            nextGrill->mPlacedCount = placed + 1;
        } else {
            work->mRemoveRequested = TRUE;
        }
        return;
    }
    if (elapsed == 0x3c) {
        work->mStateFrames = 0;
        work->mCookLevel = 0;
        work->mUpdateCallback = AdvanceCharcoalGrillFood;
    }
}

struct Picture *CharcoalGrillShowJudge(s32 isMiss) {
    struct CharcoalGrillFoodWork *work;
    s32 anim;
    struct Picture *picture;

    work = GetCurrentTask();
    if (isMiss == 0) {
        anim = 0;
        PlaySoundEffect(8);
    } else {
        anim = 1;
        PlaySoundEffect(0xa);
    }
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gCharcoalGrillFiles[0], 0, anim, PICTURE_FREE_AT_END);
    if (gCharcoalGrillVariant == 1) {
        picture->mX = work->mSlotIndex * 0x66 + 0x4c;
    } else {
        picture->mX = (work->mSlotIndex + 1) * 0x33;
    }
    picture->mY = 0x30;
    picture->mPriority = 0;
    return picture;
}

void CharcoalGrillFireInit(void) {
    struct CharcoalGrillFireWork *work;
    s32 spot;

    work = GetCurrentTask();
    spot = work->mSpotIndex;
    work->mCellPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCharcoalGrillFiles[0], spot % 3 * 5 + 4, -1, 0);
    work->mCellPicture->mX = work->mSpotIndex * 0x38 + 0x2c;
    work->mCellPicture->mY = 0x60;
    work->mCellPicture->mPriority = 0xf;
    work->mAnimPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCharcoalGrillFiles[1], 0, 3, 0);
    work->mAnimPicture->mX = (work->mSpotIndex + 1) * 0x33;
    work->mAnimPicture->mY = 0x30;
    work->mAnimPicture->mPriority = 0xe;
    work->mUpdateCallback = AdvanceCharcoalGrillFire;
}

void AdvanceCharcoalGrillFire(void) {
    struct CharcoalGrillFireWork *work = GetCurrentTask();
    s32 anim;
    s32 soundIndex;
    s32 slot;
    s32 level;
    s32 levelStep;
    struct CharcoalGrillWork *grill;
    s32 fireSounds[4] = {106, 106, 107, 108};

    anim = 3;
    if (gCharcoalGrillVariant == 1) {
        slot = work->mSpotIndex / 2;
    } else {
        slot = work->mSpotIndex;
    }
    level = work->mWork->mFireLevels[slot];
    soundIndex = 0;
    if (level != 0) {
        levelStep = level / 0x12c;
        anim = levelStep + 4;
        soundIndex = levelStep + 1;
    }
    if (anim == work->mAnimPicture->mImageIndex) {
        return;
    }
    if ((gCharcoalGrillVariant != 1 || (work->mSpotIndex & 1) != 1) && GetClockState() != CLOCK_STOPPED &&
        IsIntroPlaying() == 0) {
        grill = work->mWork;
        if (grill->mHighestFireIndex == slot) {
            StopSound(0x6a);
            StopSound(0x6b);
            StopSound(0x6c);
            PlaySoundEffect(fireSounds[soundIndex]);
        } else if (grill->mFireLevels[grill->mHighestFireIndex] < grill->mFireLevels[slot]) {
            grill->mHighestFireIndex = slot;
            StopSound(0x6a);
            StopSound(0x6b);
            StopSound(0x6c);
            PlaySoundEffect(fireSounds[soundIndex]);
        }
    }
    SetPictureAnim(work->mAnimPicture, anim);
    SetPictureCell(work->mCellPicture, (work->mSpotIndex % 3 + 1) * 5 + work->mWork->mFireLevels[slot] / 0x12c);
}

struct CharcoalGrillFoodCells gCharcoalGrillFoodCells = {{2, 0, 0, 1}, {3, 0, 1, 2}};

void (*gCharcoalGrillNextScene)();

void CharcoalGrillWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    PlaySoundEffect(0x6a);
    SetClockState(CLOCK_RUNNING);
    *updateCallback = CharcoalGrillPlay;
}

void CharcoalGrillPlay(void) {
    struct CharcoalGrillWork *work;
    BOOL isOver;

    work = GetCurrentTask();
    GetTouch();
    isOver = FALSE;
    if (GetCooking()->mCookMode != COOK_MODE_SINGLE_STEP && work->mFinishedCount == work->mFoodCount) {
        isOver = TRUE;
    }
    if (GetClockState() != CLOCK_TIME_UP && isOver != TRUE) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = CharcoalGrillWaitEnd;
}

void CharcoalGrillWaitEnd(void) {
    struct CharcoalGrillWork *work;
    struct CookingState *cooking;
    s32 target;
    s32 grilled;
    s32 scaled;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mStateFrames == 0) {
        if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
            cooking->mStage.mPoints = work->mGrilledCount;
            cooking->mStage.mOutcome = STAGE_OUTCOME_CLEARED;
            RecordStepResult(STEP_RESULT_GOOD);
        } else {
            target = work->mFoodCount;
            grilled = work->mGrilledCount;
            if (grilled == target) {
                RecordStepResult(STEP_RESULT_GOOD);
            } else {
                scaled = target << 3;
                if (grilled >= scaled / 0xa) {
                    RecordStepResult(STEP_RESULT_FAIR);
                } else {
                    RecordStepResult(STEP_RESULT_POOR);
                }
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gCharcoalGrillNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}
