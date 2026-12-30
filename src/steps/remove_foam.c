#include "steps/remove_foam.h"
#include "steps/weigh_meat.h"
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
#include "steps/charcoal_grill.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "system/touch.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "registers.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "steps/tear_leaf.h"
#include "steps/rice_timer.h"
#include "steps/peel.h"
#include "widgets/piece_counter.h"
#include "widgets/button.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/slice.h"

// The picture files of this step:
// 0: Sp00
// 1: Sp10
// 2: Ksp01
// 3: Font
struct PictureFiles gRemoveFoamFiles[4];

void RemoveFoamInit(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    gRemoveFoamNextScene = NULL;
    RemoveFoamLoadScreen();
    RemoveFoamLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(RemoveFoamStart, 0x10);
    task->mUpdateCallback = RemoveFoamUpdate;
    task->mExitCallback = RemoveFoamExit;
    SetDisplaysOn(1);
}

void RemoveFoamUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gRemoveFoamNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gRemoveFoamNextScene = NULL;
    }
}

void RemoveFoamExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    RemoveFoamRelease();
}

s32 RemoveFoamLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg02_a00a.NCGR", "data/com/bg/MG_bg02_a00a.NCLR", "data/com/bg/MG_bg02_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_a00b.NCGR", NULL, "data/com/bg/MG_bg02_a00b.NSCR"}, 0, 2, 4},
    };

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

void RemoveFoamLoad(void) {
    struct PictureFileNames names[3] = {
        {{0, 0, "data/yama/sp/MG032_sp00.NCBR", "data/yama/sp/MG032_sp00.NCER", "data/yama/sp/MG032_sp00.NANR",
          "data/yama/sp/MG032_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG032_sp10.NCBR", "data/yama/sp/MG032_sp10.NCER", "data/yama/sp/MG032_sp10.NANR",
          "data/yama/sp/MG032_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", NULL, "data/com/obj/MG_a_ksp01.NCLR"}},
    };

    LoadPictureFiles(&names[0], &gRemoveFoamFiles[0]);
    LoadPictureFiles(&names[1], &gRemoveFoamFiles[1]);
    LoadPictureFiles(&names[2], &gRemoveFoamFiles[2]);
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(FONT_SCREEN_SUB, &gRemoveFoamFiles[3]);
}

void RemoveFoamRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gRemoveFoamFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void RemoveFoamStart(void) {
    void (**updateCallback)();
    struct CookingState *cooking;

    updateCallback = GetCurrentTask();
    cooking = GetCooking();
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        cooking->mStage.mStageCount = 5;
    }
    PrintStepTitle(&gRemoveFoamFiles[3]);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0x708);
    RemoveFoamCreatePictures();
    *updateCallback = RemoveFoamWaitStart;
}

void RemoveFoamCreatePictures(void) {
    struct RemoveFoamWork *work;
    struct Picture *picture;
    s32 i;
    struct RandomState *animState;
    struct Picture *piece;
    struct RandomState *angleState;
    u16 angle;
    struct RandomState *radiusState;
    s32 radius;
    s32 scaledX;
    s32 scaledY;
    s32 pieceY;

    work = GetCurrentTask();
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gRemoveFoamFiles[2], 2, -1, 0);
    picture->mX = 0x80;
    picture->mY = 0x60;
    picture->mPriority = 0x16;
    work->mSpinPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRemoveFoamFiles[1], 0, -1, PICTURE_ROTATED);
    work->mSpinPicture->mX = 0x80;
    work->mSpinPicture->mY = 0x60;
    work->mSpinPicture->mPriority = 0x15;
    work->mFrontPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRemoveFoamFiles[0], 1, -1, 0);
    work->mFrontPicture->mX = 0x80;
    work->mFrontPicture->mY = 0x60;
    work->mFrontPicture->mPriority = 0x14;
    for (i = 0; i < 0x10; i++) {
        animState = GetRandomState();
        animState->mValue = animState->mMultiplier * animState->mValue + animState->mIncrement;
        piece = CreatePicture(PICTURE_KIND_3D_CELL, &gRemoveFoamFiles[1], 0,
                              (u16) (((animState->mValue >> 0x10) * 3) >> 0x10), 0);
        angleState = GetRandomState();
        angleState->mValue = angleState->mMultiplier * angleState->mValue + angleState->mIncrement;
        angle = ((angleState->mValue >> 0x10) * 0xffff) >> 0x10;
        radiusState = GetRandomState();
        radiusState->mValue = radiusState->mMultiplier * radiusState->mValue + radiusState->mIncrement;
        radius = (u16) (((radiusState->mValue >> 0x10) * 0x28) >> 0x10) + 0x10;
        scaledX = radius * FX_SinIdx(angle);
        piece->mX = scaledX / 0x1000 + 0x80;
        scaledY = radius * FX_CosIdx(angle);
        pieceY = scaledY / 0x1000 + 0x60;
        piece->mY = pieceY;
        piece->mPriority = 0xf;
    }
}

void (*gRemoveFoamNextScene)();

s32 gRemoveFoamSpawnFrameCounts[5] = {0x32, 0x28, 0x1e, 0x14, 0xf};

void RemoveFoamPieceInit(void) {
    struct RemoveFoamPieceWork *work;
    struct RandomState *state;
    s32 scaledX;
    s32 scaledY;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRemoveFoamFiles[0], 0, 0, PICTURE_ROTATED);
    state = GetRandomState();
    state->mValue = state->mMultiplier * state->mValue + state->mIncrement;
    work->mAngle = (u16) (((state->mValue >> 0x10) * 0x8000) >> 0x10) * 2;
    scaledX = -FX_SinIdx(work->mAngle) * 0x28;
    work->mPicture->mX = scaledX / 0x1000 + 0x80;
    scaledY = FX_CosIdx(work->mAngle) * 0x28;
    work->mPicture->mY = scaledY / 0x1000 + 0x60;
    work->mPicture->mPriority = 6;
    work->mPicture->mAngle = work->mAngle;
    SetPictureAnimSpeed(work->mPicture, 0x400);
    work->mUpdateCallback = AdvanceRemoveFoamDrift;
}

void AdvanceRemoveFoamDrift(void) {
    struct RemoveFoamPieceWork *work;
    s32 frames;
    s32 radius;
    s32 scaledX;
    s32 scaledY;

    work = GetCurrentTask();
    work->mStateFrames++;
    frames = work->mStateFrames;
    if (frames <= 0x3c) {
        radius = frames * 0x12 / 0x3c + 0x28;
        scaledX = radius * -FX_SinIdx(work->mAngle);
        work->mPicture->mX = scaledX / 0x1000 + 0x80;
        scaledY = radius * FX_CosIdx(work->mAngle);
        work->mPicture->mY = scaledY / 0x1000 + 0x60;
        return;
    }
    work->mWork->mFoamCount++;
    SetPictureAnim(work->mPicture, 1);
    SetPictureAnimSpeed(work->mPicture, 0x400);
    work->mAngle = 0;
    work->mStateFrames = work->mAngle;
    work->mUpdateCallback = AdvanceRemoveFoamCircle;
}

void AdvanceRemoveFoamCircle(void) {
    struct RemoveFoamPieceWork *work;
    struct TouchState *touch;
    struct Picture *picture;
    s32 deltaX;
    s32 deltaY;
    s32 touchAngle;
    s32 turn;
    s32 turned;
    struct RemoveFoamWork *foamWork;
    struct RemoveFoamWork *countWork;

    work = GetCurrentTask();
    touch = GetTouch();
    if (work->mWork->mStroking == 0) {
        work->mHasPrevAngle = FALSE;
        work->mAngle = 0;
        return;
    }
    picture = work->mPicture;
    deltaX = picture->mX - touch->mX;
    deltaY = picture->mY - touch->mY;
    if (deltaX * deltaX + deltaY * deltaY > 0x10) {
        touchAngle = FX_Atan2Idx(deltaY, deltaX);
        if (work->mHasPrevAngle == FALSE) {
            work->mHasPrevAngle = TRUE;
        } else {
            turn = touchAngle - work->mPrevAngle;
            if (turn > 0x8000) {
                work->mAngle = work->mAngle + (turn - 0x10000);
            } else if (turn < -0x8000) {
                work->mAngle = work->mAngle + (turn + 0x10000);
            } else {
                work->mAngle = work->mAngle + turn;
            }
        }
        turned = work->mAngle;
        if (turned < 0) {
            turned = -turned;
        }
        if (turned > 0xe000) {
            PlaySoundEffect(0x6d);
            foamWork = work->mWork;
            foamWork->mFoamCount = foamWork->mFoamCount - 1;
            countWork = work->mWork;
            countWork->mRemovedCount = countWork->mRemovedCount + 1;
            work->mUpdateCallback = AdvanceRemoveFoamFade;
        }
        work->mPrevAngle = touchAngle;
        return;
    }
    work->mHasPrevAngle = FALSE;
    work->mAngle = 0;
}

void AdvanceRemoveFoamFade(void) {
    struct RemoveFoamPieceWork *work;
    s32 frames;
    s32 faded;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    if (frames <= 0x1e) {
        faded = frames * 0x1f;
        work->mPicture->mAlpha = 0x1f - faded / 0x1e;
        return;
    }
    FreePictureAndClearPointer(&work->mPicture);
    work->mRemoveRequested = TRUE;
}

void RemoveFoamWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    PlaySoundEffect(0x2d);
    ShowYajiAnim8(0x80, 0x60);
    *updateCallback = RemoveFoamPlay;
}

void RemoveFoamPlay(void) {
    struct RemoveFoamWork *work;
    BOOL isSpawnDue;
    struct TouchPoint *pressed;
    struct TouchState *touch;
    s32 touchY;
    s32 trailY;
    s32 touchX;
    s32 trailX;
    s32 distance;
    s32 distanceSquared;
    s32 deltaY;
    s32 deltaX;
    s32 cosine;
    s32 sine;
    s32 startX;
    s32 startY;
    s32 touchAngle;
    s32 stepX;
    s32 stepY;
    s32 *trailCount;

    work = GetCurrentTask();
    isSpawnDue = FALSE;
    work->mSpinPicture->mAngle += 0x24;
    if (work->mStroking == 0) {
        pressed = GetPressedTouch();
        if (GetPressedTouch()->mPressed == 1) {
            SetYajiState(YAJI_STATE_HIDE6);
            FreePicturesWithFlags(0x1000);
            work->mTrailX = pressed->mX;
            work->mTrailY = pressed->mY;
            RemoveFoamAddTrailPicture();
            work->mTrailCount = 1;
            work->mReleasedFrames = 0;
            work->mStroking++;
            PlaySoundEffect(0x1c);
        } else if (work->mTrailCount != 0) {
            work->mReleasedFrames++;
            if (work->mReleasedFrames > 0x3c) {
                FreePicturesWithFlags(0x1000);
                work->mTrailCount = 0;
                work->mReleasedFrames = 0;
            }
        }
    } else {
        touch = GetTouch();
        if (touch->mTouch == 1) {
            touchY = touch->mY;
            trailY = work->mTrailY;
            if (trailY < touchY + 2 && trailY > touchY - 2) {
                touchX = touch->mX;
                trailX = work->mTrailX;
                if (trailX >= touchX + 2 || trailX <= touchX - 2) {
                    goto strokeMoved;
                }
            } else {
            strokeMoved:;
                deltaY = touchY - trailY;
                deltaX = touch->mX - work->mTrailX;
                distanceSquared = deltaX * deltaX + deltaY * deltaY;
                touchAngle = FX_Atan2Idx(deltaY, deltaX);
                startX = work->mTrailX;
                startY = work->mTrailY;
                distance = 0;
                if (distanceSquared > 0) {
                    cosine = FX_CosIdx(touchAngle);
                    sine = FX_SinIdx(touchAngle);
                    trailCount = &work->mTrailCount;
                    do {
                        stepX = (s32) (u32) distance * cosine;
                        stepY = (s32) (u32) distance * sine;
                        work->mTrailX = startX + stepX / 0x1000;
                        work->mTrailY = startY + stepY / 0x1000;
                        RemoveFoamAddTrailPicture();
                        (*trailCount)++;
                        if (work->mTrailCount > 0x80) {
                            work->mStroking = 0;
                            break;
                        }
                        distance += 2;
                    } while (distanceSquared > distance * distance);
                }
                work->mTrailX = touch->mX;
                work->mTrailY = touch->mY;
            }
        } else {
            work->mStroking = 0;
        }
        if (work->mStroking == 0) {
            StopSound(0x1c);
        }
    }
    if (work->mFoamCount < 0xa && GetClockFrames() < 0x654) {
        work->mSpawnFrames++;
        if (GetCooking()->mCookMode == COOK_MODE_SINGLE_STEP) {
            if (work->mSpawnFrames == gRemoveFoamSpawnFrameCounts[GetCooking()->mStage.mStageIndex]) {
                isSpawnDue = TRUE;
            }
        } else if (work->mSpawnFrames == 0x3c) {
            isSpawnDue = TRUE;
        }
        if (isSpawnDue == TRUE) {
            work->mSpawnFrames = 0;
            ((struct RemoveFoamPieceWork *) AddTask(RemoveFoamPieceInit, 0x11))->mWork = work;
        }
    }
    if (GetClockState() != CLOCK_TIME_UP && work->mFoamCount < 0xa) {
        return;
    }
    FreePicturesWithFlags(0x1000);
    work->mSpawnFrames = 0;
    if (work->mFoamCount >= 0xa) {
        PlaySoundEffect(0x2f);
        SetPictureAnim(work->mFrontPicture, 2);
        work->mFrontPicture->mPriority = 2;
    }
    SetClockState(CLOCK_STOPPED);
    StopSound(0x1c);
    work->mUpdateCallback = RemoveFoamWaitEnd;
}

void RemoveFoamWaitEnd(void) {
    struct RemoveFoamWork *work;
    struct CookingState *cooking;
    s32 foamCount;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mSpawnFrames == 0) {
        if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
            if (work->mFoamCount == 0) {
                if (cooking->mStage.mStageIndex == cooking->mStage.mStageCount - 1) {
                    cooking->mStage.mOutcome = STAGE_OUTCOME_CLEARED;
                }
                RecordStepResult(STEP_RESULT_GOOD);
            } else {
                cooking->mStage.mOutcome = STAGE_OUTCOME_OVER;
                RecordStepResult(STEP_RESULT_POOR);
            }
        } else {
            foamCount = work->mFoamCount;
            if (foamCount >= 0xa) {
                RecordStepResult(STEP_RESULT_POOR);
            } else if (foamCount == 0) {
                RecordStepResult(STEP_RESULT_GOOD);
            } else if (foamCount <= 3) {
                RecordStepResult(STEP_RESULT_FAIR);
            } else {
                RecordStepResult(STEP_RESULT_POOR);
            }
        }
    }
    work->mSpawnFrames = work->mSpawnFrames + 1;
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gRemoveFoamNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void RemoveFoamAddTrailPicture(void) {
    struct RemoveFoamWork *work;
    struct Picture *picture;

    work = GetCurrentTask();
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gRemoveFoamFiles[0], 0, -1, 0x1000);
    picture->mX = work->mTrailX;
    picture->mY = work->mTrailY;
}
