#include "steps/peel_potato.h"
#include "fixed_arctangent.h"
#include "steps/fold_dumpling.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "file_path_and_open_close_commands.h"
#include "system/task_and_memory_block.h"
#include "menu/step_select.h"
#include "steps/pour_pot.h"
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
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/chop.h"
#include "steps/cut_squid.h"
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
#include "cell_data_lookup.h"
#include "wireless/wireless_session.h"
#include "steps/tear_leaf.h"
#include "steps/rice_timer.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/slice.h"

// The picture files of this step:
// 0: Ksp03
// 1: Sp00
// 2: Sp01
// 3: Sp10
// 4: Font
struct PictureFiles gPeelPotatoFiles[5];

void (*gPeelPotatoStateFuncs[4])(void) = {AdvancePeelPotatoPlace, AdvancePeelPotatoPeel, AdvancePeelPotatoPeeled,
                                          AdvancePeelPotatoBurned};
void (*gPeelPotatoNextScene)();

void PeelPotatoInit(void) {
    struct SceneTask *task;
    struct CookingState *cooking;

    task = GetCurrentTask();
    cooking = GetCooking();
    gPeelPotatoNextScene = NULL;
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        cooking->mStage.mStageCount = 5;
    }
    PeelPotatoLoadScreen();
    PeelPotatoLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(PeelPotatoStart, 0x10);
    task->mUpdateCallback = PeelPotatoUpdate;
    task->mExitCallback = PeelPotatoExit;
    SetDisplaysOn(1);
}

void PeelPotatoUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gPeelPotatoNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gPeelPotatoNextScene = NULL;
    }
}

void PeelPotatoExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    PeelPotatoRelease();
}

s32 PeelPotatoLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg02_a00a.NCGR", "data/com/bg/MG_bg02_a00a.NCLR", "data/com/bg/MG_bg02_a00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&background, NULL);
    LoadCookUBackgrounds();
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 9, 0, 0);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void PeelPotatoLoad(void) {
    struct PictureFileNames names[4] = {
        {{0, 0, "data/com/obj/MG_a_ksp03.NCBR", "data/com/obj/MG_a_ksp03.NCER", NULL, "data/com/obj/MG_a_ksp03.NCLR"}},
        {{0, 0, "data/yama/sp/MG036_sp00.NCBR", "data/yama/sp/MG036_sp00.NCER", NULL, "data/yama/sp/MG036_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG036_sp01.NCBR", "data/yama/sp/MG036_sp01.NCER", "data/yama/sp/MG036_sp01.NANR",
          "data/yama/sp/MG036_sp01.NCLR"}},
        {{0, 0, "data/yama/sp/MG036_sp10.NCBR", "data/yama/sp/MG036_sp10.NCER", "data/yama/sp/MG036_sp10.NANR",
          "data/yama/sp/MG036_sp10.NCLR"}},
    };

    LoadPictureFiles(&names[0], &gPeelPotatoFiles[0]);
    LoadPictureFiles(&names[1], &gPeelPotatoFiles[1]);
    LoadPictureFiles(&names[2], &gPeelPotatoFiles[2]);
    LoadPictureFiles(&names[3], &gPeelPotatoFiles[3]);
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(FONT_SCREEN_SUB, &gPeelPotatoFiles[4]);
}

void PeelPotatoRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gPeelPotatoFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 5);
}

void PeelPotatoStart(void) {
    struct PeelPotatoWork *task = GetCurrentTask();
    struct CookingState *cooking = GetCooking();
    s32 stageFrames[5] = {40, 30, 25, 20, 15};

    PrintStepTitle(&gPeelPotatoFiles[4]);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0x4b0);
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        gPeelPotatoStageFrameCount = stageFrames[cooking->mStage.mStageIndex];
    } else {
        gPeelPotatoStageFrameCount = 0x28;
    }
    ShowPieceCounter(0x24, 4);
    PeelPotatoCreatePictures();
    task->mUpdateCallback = PeelPotatoWaitStart;
}

void PeelPotatoCreatePictures(void) {
    struct PeelPotatoWork *work;
    struct Picture *picture;
    s32 i;

    work = GetCurrentTask();
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelPotatoFiles[0], 0, -1, 0);
    picture->mX = 0xb8;
    picture->mY = 0x60;
    picture->mPriority = 0x32;
    work->mPictures[0] = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelPotatoFiles[1], 3, -1, 0);
    work->mPictures[0]->mX = 0x40;
    work->mPictures[0]->mY = 0x60;
    work->mPictures[0]->mPriority = 0x2d;
    work->mPictures[1] = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelPotatoFiles[1], 2, -1, 0);
    work->mPictures[1]->mX = 0x40;
    work->mPictures[1]->mY = 0x60;
    work->mPictures[1]->mPriority = 0x2d;
    work->mPictures[2] = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelPotatoFiles[3], 3, -1, 0);
    work->mPictures[2]->mX = 0x44;
    work->mPictures[2]->mY = 0x58;
    work->mPictures[2]->mPriority = 0x28;
    work->mPictures[2]->mAlpha = 0;
    for (i = 0; i < 4; i++) {
        work->mPictures[i + 3] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gPeelPotatoFiles[3], i * 7 + 6, -1, PICTURE_CELL_BOUNDS);
        work->mPictures[i + 3]->mX = 0x44;
        work->mPictures[i + 3]->mY = 0x58;
        work->mPictures[i + 3]->mPriority = 0x23;
        work->mPictures[i + 3]->mAlpha = 0;
        work->mPictures[i + 7] = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelPotatoFiles[3], 0, -1, PICTURE_CELL_BOUNDS);
        work->mPictures[i + 7]->mX = ((i & 1) != 0 ? 0x18 : -0x20) + 0xc0;
        work->mPictures[i + 7]->mY = i * 0x24 + 0x29;
        work->mPictures[i + 7]->mPriority = 0x23;
    }
}

void PeelPotatoWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    ShowYaji(0x88, 0x60, 0, 4);
    *updateCallback = PeelPotatoPlay;
}

void PeelPotatoPlay(void) {
    struct PeelPotatoWork *work;
    s32 i;
    s32 index;
    s32 state;

    work = GetCurrentTask();
    gPeelPotatoStateFuncs[work->mState]();
    for (i = 0; i < 4; i++) {
        index = i + 7;
        if (work->mPictures[index]->mAlpha != 0) {
            PeelPotatoAddPuffs(index);
        }
    }
    if (work->mPictures[2]->mAlpha != 0) {
        PeelPotatoAddPuffs(2);
    }
    state = work->mState;
    if (state == PEEL_POTATO_STATE_PEELED) {
        return;
    }
    if (state == PEEL_POTATO_STATE_BURNED) {
        return;
    }
    if (GetClockState() != CLOCK_TIME_UP && work->mPeeledCount + work->mBurnedCount != 4) {
        if (GetCooking()->mCookMode != COOK_MODE_SINGLE_STEP) {
            return;
        }
        if (work->mBurnedCount == 0) {
            return;
        }
    }
    work->mStateFrames = 0;
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = PeelPotatoWaitEnd;
}

void PeelPotatoWaitEnd(void) {
    struct PeelPotatoWork *work;
    struct CookingState *cooking;
    s32 peeled;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mStateFrames == 0) {
        if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
            cooking->mStage.mPoints = cooking->mStage.mStageIndex;
            if (work->mPeeledCount == 4) {
                if (cooking->mStage.mStageIndex == cooking->mStage.mStageCount - 1) {
                    cooking->mStage.mOutcome = STAGE_OUTCOME_CLEARED;
                }
                RecordStepResult(STEP_RESULT_GOOD);
            } else {
                cooking->mStage.mOutcome = STAGE_OUTCOME_OVER;
                RecordStepResult(STEP_RESULT_POOR);
            }
        } else {
            peeled = work->mPeeledCount;
            if (peeled == 4) {
                RecordStepResult(STEP_RESULT_GOOD);
            } else if (peeled == 3) {
                RecordStepResult(STEP_RESULT_FAIR);
            } else {
                RecordStepResult(STEP_RESULT_POOR);
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gPeelPotatoNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

s32 gPeelPotatoStageFrameCount;

void AdvancePeelPotatoPlace(void) {
    struct PeelPotatoWork *work;
    s32 grabbed;
    struct TouchState *touch;
    s32 i;
    s32 index;
    struct Picture *picture;
    s32 heldIndex;
    struct Picture *held;
    s32 deltaY;
    s32 deltaX;
    s32 offsetX;

    work = GetCurrentTask();
    touch = GetTouch();
    grabbed = work->mGrabbedHandle;
    if (grabbed == 0) {
        for (i = 0; i < 4; i++) {
            index = i + 7;
            picture = work->mPictures[index];
            if (picture->mAlpha != 0 && IsPicturePressed(picture, 0) != 0) {
                SetYajiState(YAJI_STATE_HIDE2);
                PlaySoundEffect(0xb);
                work->mGrabbedHandle = i + 1;
                work->mGripOffsetX = work->mPictures[index]->mX - touch->mX;
                work->mGripOffsetY = work->mPictures[index]->mY - touch->mY;
                work->mPictures[index]->mPriority = 0xa;
            }
        }
        return;
    }
    heldIndex = grabbed + 6;
    if (touch->mTouch == 1) {
        work->mPictures[heldIndex]->mX = touch->mX + work->mGripOffsetX;
        work->mPictures[heldIndex]->mY = touch->mY + work->mGripOffsetY;
        return;
    }
    held = work->mPictures[heldIndex];
    deltaX = held->mX - 0x44;
    deltaY = held->mY - 0x58;
    if (deltaX * deltaX + deltaY * deltaY <= 0x400) {
        held->mX = 0x44;
        work->mPictures[heldIndex]->mY = 0x44;
        work->mPictures[heldIndex]->mAlpha = 0;
        work->mPictures[6]->mAlpha = 0x1f;
        work->mPictures[5]->mAlpha = work->mPictures[6]->mAlpha;
        work->mPictures[4]->mAlpha = work->mPictures[5]->mAlpha;
        work->mPictures[3]->mAlpha = work->mPictures[4]->mAlpha;
        work->mPictures[2]->mAlpha = work->mPictures[3]->mAlpha;
        work->mPictures[0]->mFiles = &gPeelPotatoFiles[2];
        SetPictureCell(work->mPictures[0], 0);
        work->mState = PEEL_POTATO_STATE_PEEL;
    } else {
        SetYajiState(YAJI_STATE_BLINK_LATER);
        offsetX = ((work->mGrabbedHandle - 1) & 1) != 0 ? 0x18 : -0x20;
        work->mPictures[heldIndex]->mX = offsetX + 0xc0;
        work->mPictures[heldIndex]->mY = (work->mGrabbedHandle - 1) * 0x24 + 0x29;
        work->mPictures[heldIndex]->mPriority = 0x23;
    }
    work->mGrabbedHandle = 0;
}

void AdvancePeelPotatoPeel(void) {
    struct PeelPotatoWork *work;
    s32 frames;
    struct TouchState *touch;
    s32 stageLength;
    s32 elapsed;
    s32 stage;
    s32 grabbed;
    s32 i;
    s32 skinIndex;
    s32 fromY;
    s32 fromX;
    s32 angle;
    BOOL inDirection;
    s32 deltaY;
    s32 deltaX;

    work = GetCurrentTask();
    touch = GetTouch();
    frames = work->mStateFrames;
    if (frames < gPeelPotatoStageFrameCount * 5) {
        work->mStateFrames = frames + 1;
        stageLength = gPeelPotatoStageFrameCount;
        elapsed = work->mStateFrames;
        if (elapsed % stageLength == 0) {
            stage = elapsed / stageLength;
            if (stage < 5) {
                SetPictureCell(work->mPictures[0], stage);
            } else {
                work->mPeeledBits = 0;
                work->mState = PEEL_POTATO_STATE_BURNED;
                work->mStateFrames = 0;
                work->mGrabbedHandle = 0;
                return;
            }
        }
        PeelPotatoAddStagePuffs(work->mStateFrames);
    }
    grabbed = work->mGrabbedHandle;
    if (grabbed == 0) {
        for (i = 0; i < 4; i++) {
            if ((work->mPeeledBits & (1 << i)) == 0 && IsPictureDown(work->mPictures[i + 3], 0) != 0) {
                work->mGrabbedHandle = i + 1;
                work->mGrabX = touch->mX;
                work->mGripOffsetX = work->mGrabX;
                work->mGrabY = touch->mY;
                work->mGripOffsetY = work->mGrabY;
            }
        }
        return;
    }
    skinIndex = grabbed + 2;
    if (touch->mTouch == 1) {
        fromY = touch->mY - 0x58;
        fromX = touch->mX - 0x44;
        if (fromX * fromX + fromY * fromY < 9) {
            return;
        }
        angle = (u16) (FX_Atan2Idx(fromY, fromX) + 0x4000);
        switch (work->mGrabbedHandle) {
            case 2:
                inDirection = angle >= 0x1000 && angle <= 0x3000;
                break;
            case 4:
                inDirection = angle >= 0x5000 && angle <= 0x7000;
                break;
            case 3:
                inDirection = angle >= 0x9000 && angle <= 0xb000;
                break;
            case 1:
                inDirection = angle >= 0xd000 && angle <= 0xf000;
                break;
        }
        if (inDirection == TRUE) {
            deltaY = touch->mY - work->mGrabY;
            deltaX = touch->mX - work->mGrabX;
            if (deltaX * deltaX + deltaY * deltaY >= 0x240) {
                PlaySoundEffect(0x23);
                PeelPotatoAddPuffs(-skinIndex);
                SetPictureAnim(work->mPictures[skinIndex], work->mGrabbedHandle - 1);
                work->mPeeledBits = work->mPeeledBits | (1 << work->mGrabbedHandle - 1);
                work->mGrabbedHandle = 0;
                if (work->mPeeledBits == 0xf) {
                    work->mPeeledBits = 0;
                    work->mState = PEEL_POTATO_STATE_PEELED;
                    work->mStateFrames = 0;
                }
            }
            work->mGripOffsetX = touch->mX;
            work->mGripOffsetY = touch->mY;
            return;
        }
        work->mGrabbedHandle = 0;
        return;
    }
    work->mGrabbedHandle = 0;
}

void AdvancePeelPotatoPeeled(void) {
    struct PeelPotatoWork *work;
    s32 frames;
    s32 slideFrames;
    s32 i;
    s32 cell;
    s32 index;
    s32 wave;
    s32 offset;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    if (frames < 0x28) {
        return;
    }
    slideFrames = frames - 0x28;
    if (slideFrames <= 0x3c) {
        if (slideFrames == 0x1e) {
            IncrementPieceCounter();
            i = 0;
            cell = 6;
            do {
                index = i + 3;
                FreePictureAnim(work->mPictures[index]);
                SetPictureCell(work->mPictures[index], cell);
                i++;
                work->mPictures[index]->mAlpha = 0;
                cell += 7;
            } while (i < 4);
            work->mPictures[2]->mAlpha = 0;
            work->mPictures[0]->mFiles = &gPeelPotatoFiles[1];
            SetPictureCell(work->mPictures[0], 3);
        }
        wave = FX_SinIdx((slideFrames << 0xf) / 0x3c) << 7;
        offset = wave / 0x1000;
        work->mPictures[1]->mX = 0x40 - offset;
        work->mPictures[0]->mX = work->mPictures[1]->mX;
        work->mPictures[6]->mX = 0x44 - offset;
        work->mPictures[5]->mX = work->mPictures[6]->mX;
        work->mPictures[4]->mX = work->mPictures[5]->mX;
        work->mPictures[3]->mX = work->mPictures[4]->mX;
        work->mPictures[2]->mX = work->mPictures[3]->mX;
        return;
    }
    work->mPeeledCount = work->mPeeledCount + 1;
    work->mState = PEEL_POTATO_STATE_PLACE;
    work->mStateFrames = work->mState;
    if (work->mPeeledCount + work->mBurnedCount == 4) {
        return;
    }
    SetYajiState(YAJI_STATE_START_BLINK);
}

void AdvancePeelPotatoBurned(void) {
    struct PeelPotatoWork *work;
    s32 i;
    s32 cell;
    s32 index;
    s32 frames;
    s32 nextFrames;
    s32 phase;
    s32 wave;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        PlaySoundEffect(0x25);
        SetPictureCell(work->mPictures[1], 4);
        work->mPictures[1]->mPriority = 0;
        SetPictureCell(work->mPictures[2], 1);
        work->mPictures[2]->mX = 0x64;
        i = 0;
        work->mPictures[0]->mAlpha = i;
        cell = 6;
        do {
            index = i + 3;
            FreePictureAnim(work->mPictures[index]);
            SetPictureCell(work->mPictures[index], cell);
            i++;
            work->mPictures[index]->mAlpha = 0;
            cell += 7;
        } while (i < 4);
    }
    frames = work->mStateFrames;
    if (frames % 0x12 == 0) {
        PlaySoundEffect(0x1a);
    }
    work->mStateFrames = work->mStateFrames + 1;
    nextFrames = work->mStateFrames;
    if (nextFrames <= 0xb4) {
        phase = nextFrames * 0xa0000;
        wave = FX_SinIdx((u16) (phase / 0xb4)) << 6;
        work->mPictures[1]->mX = wave / 0x1000 + 0x40;
        return;
    }
    SetPictureCell(work->mPictures[1], 2);
    work->mPictures[1]->mPriority = 0x2d;
    SetPictureCell(work->mPictures[2], 3);
    work->mPictures[2]->mX = 0x44;
    work->mPictures[2]->mAlpha = 0;
    work->mPictures[0]->mFiles = &gPeelPotatoFiles[1];
    SetPictureCell(work->mPictures[0], 3);
    work->mPictures[0]->mAlpha = 0x1f;
    work->mBurnedCount = work->mBurnedCount + 1;
    work->mState = PEEL_POTATO_STATE_PLACE;
    work->mStateFrames = work->mState;
    if (work->mPeeledCount + work->mBurnedCount == 4) {
        return;
    }
    SetYajiState(YAJI_STATE_START_BLINK);
}

void PeelPotatoAddStagePuffs(s32 frames) {
    s32 stage;
    s32 i;
    s32 speed;
    struct Picture *picture;
    s16 positionsX[4] = {0x68, 0x10, 0x78, 0x30};
    s16 positionsY[4] = {0x78, 0x70, 0x40, 0x30};

    stage = frames / gPeelPotatoStageFrameCount;
    if (stage == 2) {
        if (frames % 0x1e != 0) {
            return;
        }
    } else if (stage == 3) {
        if (frames % 0x14 != 0) {
            return;
        }
    } else {
        if (stage != 4) {
            return;
        }
        if (frames % 0xa != 0) {
            return;
        }
    }
    speed = stage - 1 << 0xc;
    i = 0;
    do {
        picture = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelPotatoFiles[2], 0, i, PICTURE_FREE_AT_END);
        picture->mX = positionsX[i];
        picture->mY = positionsY[i];
        picture->mPriority = 0x28;
        SetPictureAnimSpeed(picture, speed);
        i++;
    } while (i < 4);
}

static inline u16 PeelPotatoRandomBelow(struct RandomState *state, u16 limit) {
    state->mValue = state->mMultiplier * state->mValue + state->mIncrement;
    if (limit == 0) {
        return state->mValue >> 0x10;
    }
    return (u32) ((state->mValue >> 0x10) * limit) >> 0x10;
}

void PeelPotatoAddPuffs(s32 signedIndex) {
    s32 index;
    struct PeelPotatoWork *work;
    struct Picture *puff;
    s32 i;
    s32 count;
    s16 *bounds;
    struct Picture *picture;
    s32 taskPriority;
    s32 pictureFlags;
    s32 cell;
    s32 zero;
    s32 noAnim;

    index = signedIndex;
    work = GetCurrentTask();
    if (index >= 0) {
        if (PeelPotatoRandomBelow(GetRandomState(), 0x64) != 0) {
            return;
        }
        count = 1;
    } else {
        index *= -1;
        count = 5;
    }
    picture = work->mPictures[index];
    bounds = &NNS_G2dGetCellDataByIdx(picture->mFiles->mCells, picture->mImageIndex)->mMaxX;
    i = 0;
    if (count <= 0) {
        return;
    }
    taskPriority = 0x11;
    pictureFlags = 1;
    cell = 0x20;
    zero = 0;
    noAnim = -1;
    do {
        puff = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelPotatoFiles[2], cell, noAnim, PICTURE_SCALED);
        puff->mX = bounds[2] + work->mPictures[index]->mX +
                   PeelPotatoRandomBelow(GetRandomState(), work->mPictures[index]->mWidth);
        puff->mY = bounds[3] + work->mPictures[index]->mY +
                   PeelPotatoRandomBelow(GetRandomState(), work->mPictures[index]->mHeight);
        puff->mPriority = 0;
        puff->mScaleY = 0;
        puff->mScaleX = puff->mScaleY;
        ((struct PeelPotatoPuffWork *) AddTask(AdvancePeelPotatoPuff, 0x11))->mPicture = puff;
        i++;
    } while (i < count);
}

void AdvancePeelPotatoPuff(void) {
    struct PeelPotatoPuffWork *work;
    s32 frames;
    struct Picture *picture;
    s32 fade;
    s32 priority;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    if (frames < 0x3c) {
        work->mPicture->mScaleY = (frames << 0xc) / 0x3c;
        picture = work->mPicture;
        picture->mScaleX = picture->mScaleY;
        fade = work->mStateFrames * 0x1f;
        work->mPicture->mAlpha = 0x1f - fade / 0x3c;
        priority = work->mStateFrames * 5;
        work->mPicture->mPriority = priority / 0x3c;
        return;
    }
    FreePictureAndClearPointer(&work->mPicture);
    work->mRemoveRequested = TRUE;
}
