#include "steps/fold_dumpling.h"
#include "steps/peel_shrimp.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "file_path_and_open_close_commands.h"
#include "fixed_arctangent.h"
#include "system/task_and_memory_block.h"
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
#include "steps/chop.h"
#include "steps/cut_squid.h"
#include "steps/peel_potato.h"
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
#include "steps/stuff_cabbage.h"
#include "steps/peel.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/slice.h"

// The picture files of this step:
// 0: Sp01
// 1: Ksp01
// 2: Font
struct PictureFiles gFoldDumplingFiles[3];

void FoldDumplingInit(void) {
    struct SceneTask *task;
    struct CookingState *cooking;
    s32 variant;

    task = GetCurrentTask();
    cooking = GetCooking();
    gFoldDumplingNextScene = NULL;
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        cooking->mStage.mStageCount = 0xa;
        gFoldDumplingVariant = 0;
    } else {
        variant = cooking->mStepVariant;
        gFoldDumplingVariant = variant;
        if (variant >= 4) {
            gFoldDumplingVariant = 0;
        }
    }
    FoldDumplingLoadScreen();
    FoldDumplingLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(FoldDumplingStart, 0x10);
    task->mUpdateCallback = FoldDumplingUpdate;
    task->mExitCallback = FoldDumplingExit;
    SetDisplaysOn(1);
}

void FoldDumplingUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gFoldDumplingNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gFoldDumplingNextScene = NULL;
    }
}

void FoldDumplingExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    FoldDumplingRelease();
}
void (*gFoldDumplingStateFuncs[8])() = {AdvanceFoldDumplingPlaceWrap, AdvanceFoldDumplingAddFilling,
                                        AdvanceFoldDumplingFoldRound, AdvanceFoldDumplingFoldTriangle,
                                        AdvanceFoldDumplingDragUp,    AdvanceFoldDumplingPressArc,
                                        AdvanceFoldDumplingSlideOut,  NopFoldDumplingState};

s32 FoldDumplingLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b01a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&background, NULL);
    LoadCookUBackgrounds();
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void FoldDumplingLoad(void) {
    struct PictureFileNames names[2] = {
        {{0, 0, "data/yama/sp/MG038_sp01.NCBR", "data/yama/sp/MG038_sp01.NCER", "data/yama/sp/MG038_sp01.NANR",
          "data/yama/sp/MG038_sp01.NCLR"}},
        {{0, 0, "data/com/obj/MG_b_ksp01.NCBR", "data/com/obj/MG_b_ksp01.NCER", 0, "data/com/obj/MG_b_ksp01.NCLR"}},
    };

    names[0].mSource.mNcbrName[0x16] = gFoldDumplingVariant + 0x30;
    names[0].mSource.mCellsName[0x16] = gFoldDumplingVariant + 0x30;
    names[0].mSource.mCellAnimsName[0x16] = gFoldDumplingVariant + 0x30;
    names[0].mSource.mPaletteName[0x16] = gFoldDumplingVariant + 0x30;
    LoadPictureFiles(&names[0], &gFoldDumplingFiles[0]);
    LoadPictureFiles(&names[1], &gFoldDumplingFiles[1]);
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(FONT_SCREEN_SUB, &gFoldDumplingFiles[2]);
}

void FoldDumplingRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gFoldDumplingFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 3);
}

void FoldDumplingStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    PrintStepTitle(&gFoldDumplingFiles[2]);
    AddTask(InitClock, 0x15);
    if (GetCooking()->mCookMode == COOK_MODE_SINGLE_STEP) {
        SetClockFrameCount(0xe10);
    } else {
        SetClockFrameCount(0x708);
    }
    ShowPieceCounter(0x26, 5);
    FoldDumplingCreatePictures();
    *updateCallback = FoldDumplingWaitStart;
}

void (*gFoldDumplingNextScene)();

void FoldDumplingCreatePictures(void) {
    struct FoldDumplingWork *work;
    struct Picture *leftPicture;
    struct Picture *rightPicture;
    s32 i;

    work = GetCurrentTask();
    work->mWrapPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gFoldDumplingFiles[0], 0, -1, 0);
    work->mWrapPicture->mX = 0x80;
    work->mWrapPicture->mY = 0x80;
    work->mWrapPicture->mPriority = 0x16;
    work->mWrapPicture->mAlpha = 0;
    work->mFillingPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gFoldDumplingFiles[0], 1, -1, 0);
    work->mFillingPicture->mX = 0x80;
    work->mFillingPicture->mY = 0x80;
    work->mFillingPicture->mPriority = 0x14;
    work->mFillingPicture->mAlpha = 0;
    work->mMeatPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gFoldDumplingFiles[0], 9, -1, 0);
    work->mMeatPicture->mX = 0x40;
    work->mMeatPicture->mY = 0x30;
    work->mMeatPicture->mPriority = 0x1e;
    leftPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gFoldDumplingFiles[1], 0, -1, 0);
    leftPicture->mX = 0x40;
    leftPicture->mY = 0x30;
    leftPicture->mPriority = 0x28;
    rightPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gFoldDumplingFiles[1], 4, -1, 0);
    rightPicture->mX = 0xc0;
    rightPicture->mY = 0x30;
    rightPicture->mPriority = 0x28;
    for (i = 0; i < 5; i++) {
        work->mWrapTasks[i] = (struct FoldDumplingWrapWork *) AddTask(FoldDumplingWrapInit, 0x10);
        work->mWrapTasks[i]->mIndex = i;
    }
}

void FoldDumplingWrapInit(void) {
    struct FoldDumplingWrapWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gFoldDumplingFiles[0], 4, -1, 0);
    work->mPicture->mX = (work->mIndex << 2) + 0xb8;
    work->mPicture->mY = 0x30;
    work->mPicture->mPriority = work->mIndex + 0x1e;
    work->mExitCallback = FoldDumplingWrapExit;
    work->mUpdateCallback = AdvanceFoldDumplingWrap;
}

void AdvanceFoldDumplingWrap(void) {
    struct FoldDumplingWrapWork *work;

    work = GetCurrentTask();
    if (work->mHideRequested == TRUE) {
        work->mPicture->mAlpha = 0;
        work->mHideRequested = FALSE;
    }
}

void FoldDumplingWrapExit(struct FoldDumplingWrapWork *work) {
    FreePictureAndClearPointer(&work->mPicture);
}

void FoldDumplingWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateCallback = FoldDumplingPlay;
}

void FoldDumplingPlay(void) {
    struct FoldDumplingWork *work;

    work = GetCurrentTask();
    gFoldDumplingStateFuncs[work->mState]();
    if (work->mState == FOLD_DUMPLING_STATE_SLIDE_OUT || GetClockState() != CLOCK_TIME_UP) {
        if (GetCooking()->mCookMode == COOK_MODE_SINGLE_STEP) {
            return;
        }
        if (work->mDoneCount != 5) {
            return;
        }
    }
    work->mStateFrames = 0;
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = FoldDumplingWaitEnd;
}

void FoldDumplingWaitEnd(void) {
    struct FoldDumplingWork *work;
    struct CookingState *cooking;
    s32 doneCount;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mStateFrames == 0) {
        if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
            cooking->mStage.mPoints = work->mDoneCount;
            cooking->mStage.mOutcome = STAGE_OUTCOME_CLEARED;
            RecordStepResult(STEP_RESULT_GOOD);
        } else {
            doneCount = work->mDoneCount;
            if (doneCount == 5) {
                RecordStepResult(STEP_RESULT_GOOD);
            } else if (doneCount >= 4) {
                RecordStepResult(STEP_RESULT_FAIR);
            } else {
                RecordStepResult(STEP_RESULT_POOR);
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gFoldDumplingNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void AdvanceFoldDumplingPlaceWrap(void) {
    struct FoldDumplingWork *work;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        ShowYajiAnim0(0xc0, 0x30);
        work->mStateFrames = 1;
    }
    if (IsPicturePressed(work->mWrapTasks[0]->mPicture, 0) == 0) {
        return;
    }
    PlaySoundEffect(0xb);
    work->mStateFrames = 0;
    if (GetCooking()->mCookMode != COOK_MODE_SINGLE_STEP) {
        work->mWrapTasks[work->mDoneCount]->mHideRequested = TRUE;
    }
    work->mWrapPicture->mAlpha = 0x1f;
    work->mState = FOLD_DUMPLING_STATE_ADD_FILLING;
}

void AdvanceFoldDumplingAddFilling(void) {
    struct FoldDumplingWork *work;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        ShowYajiAnim0(0x40, 0x30);
        work->mStateFrames = 1;
    }
    if (IsPicturePressed(work->mMeatPicture, 0) == 0) {
        return;
    }
    PlaySoundEffect(0xb);
    work->mStateFrames = 0;
    SetYajiState(YAJI_STATE_HIDE4);
    work->mFillingPicture->mAlpha = 0x1f;
    work->mGuideTask = (struct GuideWork *) AddTask(FoldDumplingGuideInit, 0x10);
    if (gFoldDumplingVariant != 2) {
        work->mState = FOLD_DUMPLING_STATE_FOLD_ROUND;
    } else {
        work->mState = FOLD_DUMPLING_STATE_FOLD_TRIANGLE;
    }
}

void FoldDumplingGuideInit(void) {
    struct GuideWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gFoldDumplingFiles[0], 8, -1, 0);
    work->mPicture->mX = 0x80;
    work->mPicture->mY = 0x80;
    work->mPicture->mAlpha = 0;
    work->mExitCallback = FoldDumplingGuideExit;
    work->mUpdateCallback = AdvanceFoldDumplingGuide;
}

void AdvanceFoldDumplingGuide(void) {
    struct GuideWork *work;
    s32 state;
    s32 angle;
    s32 alpha;

    work = GetCurrentTask();
    state = work->mState;
    if (state > FOLD_DUMPLING_GUIDE_BLINK) {
        if (state == FOLD_DUMPLING_GUIDE_HIDE) {
            work->mPicture->mAlpha = 0;
            work->mState = work->mState + 1;
            return;
        }
        if (state == FOLD_DUMPLING_GUIDE_SHOW) {
            work->mBlinkFrames = 0;
            work->mState = FOLD_DUMPLING_GUIDE_BLINK;
            return;
        }
        if (state != FOLD_DUMPLING_GUIDE_DRAG_UP) {
            return;
        }
        SetPictureCell(work->mPicture, 6);
        work->mPicture->mX = 0x80;
        work->mPicture->mY = 0x80;
        work->mBlinkFrames = 0;
        work->mState = FOLD_DUMPLING_GUIDE_BLINK;
        return;
    }
    work->mBlinkFrames = work->mBlinkFrames + 1;
    if (work->mBlinkFrames >= 0x20) {
        work->mBlinkFrames = 0;
    }
    angle = work->mBlinkFrames << 0xf;
    alpha = FX_SinIdx(angle / 0x20) * 0x1f;
    work->mPicture->mAlpha = alpha / 0x1000;
}

void FoldDumplingGuideExit(struct GuideWork *work) {
    FreePictureAndClearPointer(&work->mPicture);
}

void AdvanceFoldDumplingFoldRound(void) {
    struct FoldDumplingWork *work;
    s32 step;
    struct TouchState *touch;
    s32 startDy;
    s32 startDx;
    s32 startDistanceSquared;
    u16 startAngle;
    struct FoldDumplingTrailWork *startTrail;
    s32 middleDy;
    s32 middleDx;
    s32 distanceSquared;
    u16 angle;
    s32 moveX;
    s32 moveY;
    s32 moveSquared;
    s32 moveAngle;
    s32 covered;
    s32 cosine;
    s32 sine;
    s32 stepX;
    s32 stepY;
    s32 offsetX;
    s32 offsetY;
    s32 priority;
    u16 trailX;
    u16 trailY;
    struct FoldDumplingTrailWork *trail;

    work = GetCurrentTask();
    touch = GetTouch();
    step = work->mStep;
    if (step == FOLD_DUMPLING_STEP_IDLE) {
        if (GetPressedTouch()->mPressed != 1) {
            return;
        }
        startDx = touch->mX - 0x80;
        startDy = touch->mY - 0x80;
        startDistanceSquared = startDx * startDx + startDy * startDy;
        if (startDistanceSquared > 0xe10) {
            return;
        }
        if (startDistanceSquared < 0x400) {
            return;
        }
        startAngle = FX_Atan2Idx(startDy, startDx) + 0x8000;
        if (startAngle > 0x1000) {
            return;
        }
        PlaySoundEffect(0x1c);
        startTrail = (struct FoldDumplingTrailWork *) AddTask(FoldDumplingTrailInit, 0x10);
        startTrail->mX = touch->mX;
        startTrail->mY = touch->mY;
        work->mStep = FOLD_DUMPLING_STEP_HELD;
        work->mPrevStrokeAngle = startAngle;
        work->mPrevTouchX = touch->mX;
        work->mPrevTouchY = touch->mY;
        work->mGuideTask->mState = FOLD_DUMPLING_GUIDE_HIDE;
        return;
    }
    if (step == FOLD_DUMPLING_STEP_HELD) {
        if (touch->mTouch != 1) {
            work->mStep = FOLD_DUMPLING_STEP_IDLE;
            work->mGuideTask->mState = FOLD_DUMPLING_GUIDE_SHOW;
        } else {
            middleDx = touch->mX - 0x80;
            middleDy = touch->mY - 0x80;
            distanceSquared = middleDx * middleDx + middleDy * middleDy;
            if (distanceSquared <= 0xe10 && distanceSquared >= 0x400) {
                angle = FX_Atan2Idx(middleDy, middleDx) + 0x8000;
                if (angle < work->mPrevStrokeAngle - 0x400 || angle - work->mPrevStrokeAngle > 0x8000) {
                    work->mStep = FOLD_DUMPLING_STEP_IDLE;
                    work->mGuideTask->mState = FOLD_DUMPLING_GUIDE_SHOW;
                } else {
                    if (angle >= 0x7800 && angle <= 0x9000) {
                        work->mStep = FOLD_DUMPLING_STEP_DONE;
                    }
                    work->mPrevStrokeAngle = angle;
                    moveX = touch->mX - work->mPrevTouchX;
                    moveY = touch->mY - work->mPrevTouchY;
                    moveSquared = moveX * moveX + moveY * moveY;
                    moveAngle = FX_Atan2Idx(moveY, moveX);
                    covered = 0;
                    if (moveSquared > 0) {
                        cosine = FX_CosIdx(moveAngle);
                        sine = FX_SinIdx(moveAngle);
                        if (moveSquared > 0) {
                            stepX = cosine << 2;
                            stepY = sine << 2;
                            offsetX = 0;
                            offsetY = 0;
                            priority = 0x10;
                            do {
                                trailX = work->mPrevTouchX + offsetX / 0x1000;
                                trailY = work->mPrevTouchY + offsetY / 0x1000;
                                trail = (struct FoldDumplingTrailWork *) AddTask(FoldDumplingTrailInit, priority);
                                covered += 4;
                                trail->mX = trailX;
                                trail->mY = trailY;
                                offsetX += stepX;
                                offsetY += stepY;
                            } while (moveSquared > covered * covered);
                        }
                    }
                    work->mPrevTouchX = touch->mX;
                    work->mPrevTouchY = touch->mY;
                }
            } else {
                work->mStep = FOLD_DUMPLING_STEP_IDLE;
                work->mGuideTask->mState = FOLD_DUMPLING_GUIDE_SHOW;
            }
        }
        if (work->mStep == FOLD_DUMPLING_STEP_HELD) {
            return;
        }
        StopSound(0x1c);
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStateFrames != 0x20) {
        return;
    }
    work->mStateFrames = 0;
    work->mStep = FOLD_DUMPLING_STEP_IDLE;
    work->mGuideTask->mState = FOLD_DUMPLING_GUIDE_DRAG_UP;
    work->mState = FOLD_DUMPLING_STATE_DRAG_UP;
}

void AdvanceFoldDumplingFoldTriangle(void) {
    struct FoldDumplingWork *work;
    s32 step;
    struct TouchState *touch;
    s32 startDx;
    s32 startDy;
    s32 startAbsDx;
    s32 startEdge;
    u16 startAngle;
    struct FoldDumplingTrailWork *startTrail;
    s32 middleDx;
    s32 middleAbsDx;
    s32 middleDy;
    s32 edge;
    u16 angle;
    s32 minX;
    s32 touchX;
    s32 moveY;
    s32 moveX;
    s32 moveSquared;
    s32 moveAngle;
    s32 covered;
    s32 cosine;
    s32 sine;
    s32 stepX;
    s32 stepY;
    s32 offsetX;
    s32 offsetY;
    s32 priority;
    u16 trailX;
    u16 trailY;
    struct FoldDumplingTrailWork *trail;

    work = GetCurrentTask();
    touch = GetTouch();
    step = work->mStep;
    if (step == FOLD_DUMPLING_STEP_IDLE) {
        if (GetPressedTouch()->mPressed != 1) {
            return;
        }
        startDx = touch->mX - 0x80;
        startDy = touch->mY - 0x80;
        startAbsDx = startDx < 0 ? -startDx : startDx;
        startEdge = startAbsDx - 0x40;
        if (startDy > 0) {
            return;
        }
        if (startDy <= startEdge) {
            return;
        }
        if (startDx * startDx + startDy * startDy < 0x240) {
            return;
        }
        startAngle = FX_Atan2Idx(startDy, startDx) + 0x8000;
        if (startAngle > 0x1000) {
            return;
        }
        PlaySoundEffect(0x1c);
        startTrail = (struct FoldDumplingTrailWork *) AddTask(FoldDumplingTrailInit, 0x10);
        startTrail->mX = touch->mX;
        startTrail->mY = touch->mY;
        work->mStep = FOLD_DUMPLING_STEP_HELD;
        work->mPrevStrokeAngle = startAngle;
        work->mPrevTouchX = touch->mX;
        work->mPrevTouchY = touch->mY;
        work->mGuideTask->mState = FOLD_DUMPLING_GUIDE_HIDE;
        return;
    }
    if (step == FOLD_DUMPLING_STEP_HELD) {
        if (touch->mTouch != 1) {
            work->mStep = FOLD_DUMPLING_STEP_IDLE;
            work->mGuideTask->mState = FOLD_DUMPLING_GUIDE_SHOW;
        } else {
            middleDx = touch->mX - 0x80;
            middleDy = touch->mY - 0x80;
            middleAbsDx = middleDx < 0 ? -middleDx : middleDx;
            edge = middleAbsDx - 0x40;
            if (middleDy <= 0 && middleDy > edge && middleDx * middleDx + middleDy * middleDy >= 0x240) {
                angle = FX_Atan2Idx(middleDy, middleDx) + 0x8000;
                minX = work->mPrevTouchX - 2;
                touchX = touch->mX;
                if (touchX < minX) {
                    work->mStep = FOLD_DUMPLING_STEP_IDLE;
                    work->mGuideTask->mState = FOLD_DUMPLING_GUIDE_SHOW;
                } else {
                    if (middleDx >= 0x28) {
                        work->mStep = FOLD_DUMPLING_STEP_DONE;
                    }
                    work->mPrevStrokeAngle = angle;
                    moveX = touch->mX - work->mPrevTouchX;
                    moveY = touch->mY - work->mPrevTouchY;
                    moveSquared = moveX * moveX + moveY * moveY;
                    moveAngle = FX_Atan2Idx(moveY, moveX);
                    covered = 0;
                    if (moveSquared > 0) {
                        cosine = FX_CosIdx(moveAngle);
                        sine = FX_SinIdx(moveAngle);
                        if (moveSquared > 0) {
                            stepX = cosine << 2;
                            stepY = sine << 2;
                            offsetX = 0;
                            offsetY = 0;
                            priority = 0x10;
                            do {
                                trailX = work->mPrevTouchX + offsetX / 0x1000;
                                trailY = work->mPrevTouchY + offsetY / 0x1000;
                                trail = (struct FoldDumplingTrailWork *) AddTask(FoldDumplingTrailInit, priority);
                                covered += 4;
                                trail->mX = trailX;
                                trail->mY = trailY;
                                offsetX += stepX;
                                offsetY += stepY;
                            } while (moveSquared > covered * covered);
                        }
                    }
                    work->mPrevTouchX = touch->mX;
                    work->mPrevTouchY = touch->mY;
                }
            } else {
                work->mStep = FOLD_DUMPLING_STEP_IDLE;
                work->mGuideTask->mState = FOLD_DUMPLING_GUIDE_SHOW;
            }
        }
        if (work->mStep == FOLD_DUMPLING_STEP_HELD) {
            return;
        }
        StopSound(0x1c);
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStateFrames != 0x20) {
        return;
    }
    work->mStateFrames = 0;
    work->mStep = FOLD_DUMPLING_STEP_IDLE;
    work->mGuideTask->mState = FOLD_DUMPLING_GUIDE_DRAG_UP;
    work->mState = FOLD_DUMPLING_STATE_DRAG_UP;
}

void FoldDumplingTrailInit(void) {
    struct FoldDumplingTrailWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gFoldDumplingFiles[0], 7, -1, 0);
    work->mPicture->mX = work->mX;
    work->mPicture->mY = work->mY;
    work->mPicture->mPriority = 0xb;
    work->mUpdateCallback = AdvanceFoldDumplingTrail;
}

s32 gFoldDumplingVariant;

void AdvanceFoldDumplingTrail(void) {
    struct FoldDumplingTrailWork *work;
    s32 faded;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    faded = work->mStateFrames * 0x1f;
    work->mPicture->mAlpha = 0x1f - faded / 0x20;
    if (work->mStateFrames != 0x20) {
        return;
    }
    FreePictureAndClearPointer(&work->mPicture);
    work->mRemoveRequested = TRUE;
}

void AdvanceFoldDumplingDragUp(void) {
    struct FoldDumplingWork *work;
    s32 step;
    struct TouchState *touch;
    u32 startX;
    u32 startY;
    u32 touchY;
    u32 touchX;
    s32 i;

    work = GetCurrentTask();
    touch = GetTouch();
    step = work->mStep;
    if (step == FOLD_DUMPLING_STEP_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX < 0x68) {
            return;
        }
        if (startX > 0x98) {
            return;
        }
        startY = touch->mY;
        if (startY < 0x90) {
            return;
        }
        if (startY > 0xa0) {
            return;
        }
        work->mGuideTask->mState = FOLD_DUMPLING_GUIDE_HIDE;
        work->mStep = FOLD_DUMPLING_STEP_HELD;
        work->mPrevTouchY = touch->mY;
        return;
    }
    if (step == FOLD_DUMPLING_STEP_HELD) {
        if (touch->mTouch != 1) {
            work->mStep = FOLD_DUMPLING_STEP_IDLE;
            work->mGuideTask->mState = FOLD_DUMPLING_GUIDE_SHOW;
            return;
        }
        touchY = touch->mY;
        if (touchY > work->mPrevTouchY) {
            work->mStep = FOLD_DUMPLING_STEP_IDLE;
            work->mGuideTask->mState = FOLD_DUMPLING_GUIDE_SHOW;
            return;
        }
        touchX = touch->mX;
        if (touchX >= 0x68 && touchX <= 0x98) {
            if (touchY <= 0x68) {
                PlaySoundEffect(0x21);
                work->mFillingPicture->mAlpha = 0;
                SetPictureCell(work->mWrapPicture, 2);
                work->mStep = FOLD_DUMPLING_STEP_DONE;
            }
            work->mPrevTouchY = touch->mY;
            return;
        }
        work->mStep = FOLD_DUMPLING_STEP_IDLE;
        work->mGuideTask->mState = FOLD_DUMPLING_GUIDE_SHOW;
        return;
    }
    i = 0;
    work->mStep = i;
    work->mGuideTask->mRemoveRequested = TRUE;
    if (gFoldDumplingVariant != 2) {
        work->mState = FOLD_DUMPLING_STATE_PRESS_ARC;
        do {
            work->mArcTasks[i] = (struct FoldDumplingArcWork *) AddTask(FoldDumplingArcInit, 0x10);
            work->mArcTasks[i]->mIndex = i;
            i++;
        } while (i < 8);
        return;
    }
    work->mState = FOLD_DUMPLING_STATE_SLIDE_OUT;
}

void FoldDumplingArcInit(void) {
    struct FoldDumplingArcWork *work;
    s32 angleIndex;
    s32 value;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gFoldDumplingFiles[0], 0, 1, 0);
    angleIndex = (u16) ((work->mIndex << 0x10) / 0x10 + 0x8800) >> 4 << 1;
    work->mPicture->mX = FX_SinCosTable_[angleIndex + 1] * 0x30 / 0x1000 + 0x80;
    value = 5;
    work->mPicture->mY = FX_SinCosTable_[angleIndex] * 0x30 / 0x1000 + 0x80;
    work->mPicture->mPriority = value;
    value = work->mIndex == 0 ? 0x1f : 0;
    work->mPicture->mAlpha = value;
    work->mExitCallback = FoldDumplingArcExit;
    work->mUpdateCallback = NopFoldDumplingArc;
}

void NopFoldDumplingArc(void) {
    GetCurrentTask();
}

void FoldDumplingArcExit(struct FoldDumplingArcWork *work) {
    FreePictureAndClearPointer(&work->mPicture);
}

void AdvanceFoldDumplingPressArc(void) {
    struct FoldDumplingWork *work;
    struct FoldDumplingArcWork *arc;
    struct FoldDumplingArcWork *movedArc;
    u32 next;

    work = GetCurrentTask();
    if (IsPicturePressed(work->mArcTasks[work->mStep]->mPicture, 0) == 0) {
        return;
    }
    PlaySoundEffect(0xb);
    FreePictureAnim(work->mArcTasks[work->mStep]->mPicture);
    arc = work->mArcTasks[work->mStep];
    SetPictureCell(arc->mPicture, arc->mIndex + 0xa);
    work->mArcTasks[work->mStep]->mPicture->mX = 0x80;
    work->mArcTasks[work->mStep]->mPicture->mY = 0x80;
    movedArc = work->mArcTasks[work->mStep];
    movedArc->mPicture->mPriority = 0x12 - movedArc->mIndex;
    work->mStep = work->mStep + 1;
    next = work->mStep;
    if (next < 8) {
        work->mArcTasks[next]->mPicture->mAlpha = 0x1f;
    } else {
        work->mStep = 0;
        work->mState = FOLD_DUMPLING_STATE_SLIDE_OUT;
    }
}

void AdvanceFoldDumplingSlideOut(void) {
    struct FoldDumplingWork *work;
    s32 i;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStep == 0) {
        if (work->mStateFrames == 0x1e) {
            work->mStateFrames = 0;
            work->mStep = 1;
        }
        return;
    }
    work->mWrapPicture->mX = 0x80 - work->mStateFrames * 0xc0 / 0x20;
    if (gFoldDumplingVariant != 2) {
        for (i = 0; i < 8; i++) {
            work->mArcTasks[i]->mPicture->mX -= 6;
        }
    }
    if (work->mStateFrames != 0x20) {
        return;
    }
    IncrementPieceCounter();
    work->mStateFrames = 0;
    work->mStep = 0;
    SetPictureCell(work->mWrapPicture, 0);
    work->mWrapPicture->mX = 0x80;
    work->mWrapPicture->mAlpha = 0;
    if (gFoldDumplingVariant != 2) {
        for (i = 0; i < 8; i++) {
            work->mArcTasks[i]->mPicture->mAlpha = 0;
            work->mArcTasks[i]->mRemoveRequested = TRUE;
        }
    }
    work->mDoneCount = work->mDoneCount + 1;
    if (work->mDoneCount < 5 || GetCooking()->mCookMode == COOK_MODE_SINGLE_STEP) {
        work->mState = FOLD_DUMPLING_STATE_PLACE_WRAP;
        return;
    }
    work->mState = FOLD_DUMPLING_STATE_DONE;
}

void NopFoldDumplingState(void) {
    GetCurrentTask();
}
