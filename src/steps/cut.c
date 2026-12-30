#include "steps/cut.h"
#include "steps/saute.h"
#include "file_path_and_open_close_commands.h"
#include "fixed_arctangent.h"
#include "system/task_and_memory_block.h"
#include "wireless/wireless_session.h"
#include "menu/step_select.h"
#include "graphics/picture.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "system/touch.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "graphics/text.h"
#include "steps/chop.h"
#include "steps/cut_squid.h"
#include "steps/roll_sushi.h"
#include "widgets/meter.h"
#include "registers.h"
#include "terminate_by_endless_halt.h"
#include "touch_panel_init_and_auto_sampling.h"
#include "touch_panel_calibration_and_sampling.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/slice.h"

#define PUFF_BURST_STEP_START 0
#define PUFF_BURST_STEP_DELAY 1
#define PUFF_BURST_STEP_EMIT 2

s32 gCutStageKinds[5] = {0, 3, 1, 2, 7};
struct CutParams gCutStageParams[5] = {{0x258, 0, 0, 0x70, 0x38, 0, 0x38, 0x70, 0x10, 0, 8, {0, 0}, 0x40, 0, 0xd, 0xa},
                                       {0x384, 0, 0, 0x90, 0x40, 0, 0x40, 0x90, 0x10, 0, 0x10, {0, 0}, 0xd0, 1, 8, 8},
                                       {0x4b0, 0, 0, 0xa0, 0x40, 0, 0x40, 0xa0, 0x28, 0, 0x10, {0, 0}, 0x140, 1, 9, 6},
                                       {0x4b0, 0, 0, 0x78, 0x28, 0, 0x28, 0x78, 0x18, 0, 8, {0, 0}, 0xb0, 1, 0xe, 0xc},
                                       {0x5dc, 0, 0, 0x80, 0x20, 0, 0, 0, 0, 0, 4, {0, 0}, 0xc0, 0, 0x1c, 0}};
struct CutParams gCutKindParams[9] = {{0x258, 0, 0, 0x70, 0x38, 0, 0x38, 0x70, 0x10, 0, 8, {0, 0}, 0x40, 0, 0xd, 0xa},
                                      {0x4b0, 0, 0, 0xa0, 0x40, 0, 0x40, 0xa0, 0x28, 0, 0x10, {0, 0}, 0x100, 1, 9, 6},
                                      {0x4b0, 0, 0, 0x78, 0x28, 0, 0x28, 0x78, 0x18, 0, 8, {0, 0}, 0x90, 1, 0xe, 0xc},
                                      {0x384, 0, 0, 0x90, 0x40, 0, 0x40, 0x90, 0x10, 0, 0x10, {0, 0}, 0xc0, 1, 8, 8},
                                      {0x12c, 0, 0, 0x40, 0x38, 0, 0, 0, 0, 0, 8, {0, 0}, 0x40, 0, 7, 0},
                                      {0x258, 0, 0, 0x50, 0x50, 0, 0, 0, 0, 0, 8, {0, 0}, 0x80, 0, 9, 0},
                                      {0x4b0, 0, 0, 0x78, 0x38, 0, 0x38, 0x78, 8, 0, 8, {0, 0}, 0x90, 1, 0xe, 4},
                                      {0x834, 0, 0, 0x80, 0x20, 0, 0, 0, 0, 0, 4, {0, 0}, 0xc0, 0, 0x1c, 0},
                                      {0x834, 0, 0, 0xa0, 0x40, 0, 0x40, 0xa0, 0x28, 0, 8, {0, 0}, 0xe0, 1, 0x11, 6}};

void CutInit(void) {
    struct SceneTask *task;
    struct CookingState *scene;
    s32 kind;

    task = GetCurrentTask();
    scene = GetCooking();
    gCutNextScene = NULL;
    scene->mHoldIntro = 1;
    if (scene->mCookMode == COOK_MODE_SINGLE_STEP) {
        scene->mStage.mStageCount = 5;
        gCutKind = gCutStageKinds[scene->mStage.mStageIndex];
        gCutParams = &gCutStageParams[scene->mStage.mStageIndex];
    } else {
        kind = scene->mStepVariant;
        if (kind < 9) {
            gCutKind = kind;
        } else {
            gCutKind = 0;
        }
        gCutParams = &gCutKindParams[gCutKind];
    }
    CutLoadScreen();
    CutLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(CutStart, 0x10);
    task->mUpdateCallback = CutUpdate;
    task->mExitCallback = CutExit;
    SetDisplaysOn(1);
}

#define CUT_SOUND_DOWN 1
#define CUT_SOUND_UP 2

#define CUT_DRAG_IDLE 0
#define CUT_DRAG_ACTIVE 1
#define CUT_DRAG_DONE 2

// The picture files of this step:
// 0: Sp00
// 1: Sp10
// 2: Font
struct PictureFiles gCutFiles[3];

void CutUpdate(void) {
    struct SceneTask *task;
    void (*next)();

    task = GetCurrentTask();
    next = gCutNextScene;
    if (next != NULL) {
        task->mNextSceneFunc = next;
        task->mUpdateCallback = FadeOutToNextScene;
        gCutNextScene = NULL;
    }
}

void CutExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    CutRelease();
}

s32 CutLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_b00b.NCGR", 0, "data/com/bg/MG_bg01_b00b.NSCR"}, 0, 1, 3}};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 5, "data/com/bg/MG_bg01_b00b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                     (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0xc, 0, 0);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void CutLoad(void) {
    struct PictureFileNames names[2] = {{{0, 0, "data/yama/sp/MG000_sp00.NCBR", "data/yama/sp/MG000_sp00.NCER",
                                          "data/yama/sp/MG000_sp00.NANR", "data/yama/sp/MG000_sp00.NCLR"}},
                                        {{0, 0, "data/yama/sp/MG000_sp10.NCBR", "data/yama/sp/MG000_sp10.NCER",
                                          "data/yama/sp/MG000_sp10.NANR", "data/yama/sp/MG000_sp10.NCLR", 0, 97280}}};

    names[1].mSource.mNcbrName[0x16] = gCutKind + 0x30;
    names[1].mSource.mCellsName[0x16] = gCutKind + 0x30;
    names[1].mSource.mCellAnimsName[0x16] = gCutKind + 0x30;
    names[1].mSource.mPaletteName[0x16] = gCutKind + 0x30;
    LoadPictureFiles(&names[0], &gCutFiles[0]);
    LoadPictureFiles(&names[1], &gCutFiles[1]);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gCutFiles[2]);
}

void CutRelease(void) {
    s32 index;
    struct PictureFiles *files;

    files = gCutFiles;
    index = 0;
    do {
        ReleasePictureFiles(files);
        index++;
        files++;
    } while (index < 3);
}

void CutStart(void) {
    void (**handler)();

    handler = GetCurrentTask();
    PrintStepTitle(&gCutFiles[2]);
    ShowMeter(handler + 18, gCutParams->mCutLimit);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(gCutParams->mClockFrameCount);
    CreateFirstYaji(&gCutFiles[0]);
    CutCreatePictures();
    *handler = CutWaitStart;
}

void CutCreatePictures(void) {
    struct CutWork *work;
    struct CutParams *first;
    s32 kind;
    struct CutParams *second;
    struct CutParams *cutter;
    struct CutParams *grip;

    work = GetCurrentTask();
    work->mFoodPicture = CreatePicture(PICTURE_KIND_3D_IMAGE, &gCutFiles[1], 0, -1, 0);
    work->mFoodPicture->mX = 0x68 - gCutParams->mWidth / 2;
    work->mFoodPicture->mY = 0x54 - gCutParams->mHeight / 2;
    work->mFoodPicture->mPriority = 0x14;
    first = gCutParams;
    SetImagePictureRect(work->mFoodPicture, first->mX, first->mY, first->mWidth, first->mHeight);
    work->mFoodPicture->mQuad->mPaletteNumber = gCutParams->mPaletteNumber;
    if (gCutParams->mSecondWidth != 0) {
        work->mSecondFoodPicture = CreatePicture(PICTURE_KIND_3D_IMAGE, &gCutFiles[1], 0, -1, 0);
        work->mSecondFoodPicture->mX = work->mFoodPicture->mX;
        kind = gCutKind;
        if (kind == 1 || kind == 8) {
            work->mSecondFoodPicture->mY = 0x56;
        } else {
            work->mSecondFoodPicture->mY = gCutParams->mHeight / 2 + 0x54;
        }
        work->mSecondFoodPicture->mPriority = 0x19;
        second = gCutParams;
        SetImagePictureRect(work->mSecondFoodPicture, second->mSecondX, second->mSecondY, second->mSecondWidth,
                            second->mSecondHeight);
        work->mSecondFoodPicture->mQuad->mPaletteNumber = gCutParams->mPaletteNumber;
    }
    work->mCutterPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCutFiles[0], 0, -1, 0);
    cutter = gCutParams;
    work->mCutterPicture->mX = cutter->mWidth / 2 + 0x4c - cutter->mSliceWidth;
    work->mCutterPicture->mY = 0x4c;
    work->mCutterPicture->mPriority = 0xb;
    work->mCutterShadowPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCutFiles[0], 1, -1, 0);
    work->mCutterShadowPicture->mX = work->mCutterPicture->mX + 4;
    work->mCutterShadowPicture->mY = work->mCutterPicture->mY + 4;
    work->mCutterShadowPicture->mPriority = 0xc;
    work->mCutterShadowPicture->mAlpha = 8;
    work->mGripPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCutFiles[0], 2, -1, 0);
    grip = gCutParams;
    work->mGripPicture->mX = grip->mWidth / 2 + 0x68 - grip->mSliceWidth;
    work->mGripPicture->mY = 0x80;
    work->mGripPicture->mPriority = 0xb;
}

void CutWaitStart(void) {
    struct CutWork *work;
    s32 frame;
    struct CutParams *params;
    struct Picture *cutter;
    s32 remaining;
    s32 dropY;
    s32 alpha;
    struct RandomState *random;
    s32 extra;
    struct RandomState *stageRandom;
    s32 stageExtra;

    work = GetCurrentTask();
    frame = work->mStateFrames;
    if (frame < 0x1e) {
        work->mStateFrames = frame + 1;
        params = gCutParams;
        work->mCutterPicture->mX = params->mWidth / 2 + 0x4c - params->mSliceWidth;
        cutter = work->mCutterPicture;
        remaining = 0x1e - work->mStateFrames;
        cutter->mX = cutter->mX - (remaining << 7) / 0x1e;
        dropY = (0x1e - work->mStateFrames) * 0x94;
        work->mCutterPicture->mY = dropY / 0x1e + 0x4c;
        work->mCutterShadowPicture->mX = work->mCutterPicture->mX + 4;
        work->mCutterShadowPicture->mY = work->mCutterPicture->mY + 4;
        alpha = work->mStateFrames * 0x1f;
        work->mGripPicture->mAlpha = alpha / 0x1e;
        return;
    }
    GetCooking()->mHoldIntro = 0;
    if (IsIntroPlaying() != 0) {
        return;
    }
    work->mStateFrames = 0;
    SetClockState(CLOCK_RUNNING);
    work->mDistanceLimit = gCutParams->mDistancePerCut;
    if (GetCooking()->mCookMode == COOK_MODE_SINGLE_STEP) {
        if (gCutParams->mUseRandomDistance != 0) {
            stageRandom = GetRandomState();
            stageRandom->mValue = stageRandom->mMultiplier * stageRandom->mValue + stageRandom->mIncrement;
            stageExtra = gCutParams->mDistancePerCut * ((u16) (((stageRandom->mValue >> 0x10) * 2) >> 0x10) + 1);
            work->mDistanceLimit = work->mDistanceLimit + stageExtra / 2;
        }
    } else if (gCutParams->mUseRandomDistance != 0) {
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        extra = gCutParams->mDistancePerCut * (u16) (((random->mValue >> 0x10) * 3) >> 0x10);
        work->mDistanceLimit = work->mDistanceLimit + extra / 2;
    }
    ShowYaji(work->mGripPicture->mX, 0x80, 0, 0);
    work->mUpdateCallback = CutPlay;
}

void CutPlay(void) {
    struct CutWork *work;
    struct TouchState *touch;
    s32 finished;
    s32 moved;
    s32 drag;
    s32 touchY;
    s32 lastY;
    struct RandomState *random;
    s32 extra;
    struct RandomState *stageRandom;
    s32 stageExtra;
    s32 limit;
    s32 cuts;
    struct CutParams *params;
    struct CutParams *grip;
    s32 nudge;
    s32 eased;
    s32 state;
    s32 settle;
    s32 settled;
    s32 offset;
    struct CutParams *picture;
    s32 kind;
    struct CutParams *second;
    s32 push;
    s32 shade;

    work = GetCurrentTask();
    touch = GetTouch();
    finished = 0;
    moved = 0;
    if (touch->mTouch == 1) {
        if (touch->mX >= work->mGripPicture->mX - 0x20 && touch->mX <= work->mGripPicture->mX + 0x20 &&
            (drag = work->mDragState) <= 1) {
            if (drag == CUT_DRAG_IDLE) {
                SetYajiState(YAJI_STATE_HIDE2);
                work->mPrevTouchY = touch->mY;
                work->mNudgeY = 0;
                work->mDragState = CUT_DRAG_ACTIVE;
                work->mGripOffsetY = touch->mY - 0x80;
                work->mCutSoundDirection = 0;
            } else {
                touchY = touch->mY;
                lastY = work->mPrevTouchY;
                if (lastY != touchY) {
                    work->mGripOffsetY = work->mGripOffsetY + (touchY - lastY);
                    work->mNudgeY = work->mNudgeY + (touch->mY - work->mPrevTouchY);
                    if (work->mNudgeY > 4) {
                        work->mNudgeY = 4;
                    }
                    if (work->mNudgeY < -4) {
                        work->mNudgeY = -4;
                    }
                    if (work->mPrevTouchY < touch->mY && work->mGripOffsetY < 0x10) {
                        moved = touch->mY - work->mPrevTouchY;
                        if (moved >= 4 && work->mCutSoundDirection != CUT_SOUND_DOWN) {
                            PlaySoundEffect(0x43);
                            work->mCutSoundDirection = CUT_SOUND_DOWN;
                        }
                    } else if (work->mPrevTouchY > touch->mY && work->mGripOffsetY > -0x10 &&
                               (moved = work->mPrevTouchY - touch->mY) >= 4 &&
                               work->mCutSoundDirection != CUT_SOUND_UP) {
                        PlaySoundEffect(0x43);
                        work->mCutSoundDirection = CUT_SOUND_UP;
                    }
                    work->mDragDistance = work->mDragDistance + moved;
                    work->mPrevTouchY = touch->mY;
                }
                if (work->mDragDistance >= work->mDistanceLimit) {
                    work->mDragDistance = 0;
                    work->mDistanceLimit = gCutParams->mDistancePerCut;
                    if (GetCooking()->mCookMode == COOK_MODE_SINGLE_STEP) {
                        if (gCutParams->mUseRandomDistance != 0) {
                            stageRandom = GetRandomState();
                            stageRandom->mValue =
                                stageRandom->mMultiplier * stageRandom->mValue + stageRandom->mIncrement;
                            stageExtra =
                                gCutParams->mDistancePerCut * ((u16) (((stageRandom->mValue >> 0x10) * 2) >> 0x10) + 1);
                            work->mDistanceLimit = work->mDistanceLimit + stageExtra / 2;
                        }
                    } else if (gCutParams->mUseRandomDistance != 0) {
                        random = GetRandomState();
                        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                        extra = gCutParams->mDistancePerCut * (u16) (((random->mValue >> 0x10) * 3) >> 0x10);
                        work->mDistanceLimit = work->mDistanceLimit + extra / 2;
                    }
                    CutSlice();
                    limit = gCutParams->mCutLimit;
                    cuts = work->mCutCount;
                    if (cuts >= limit) {
                        finished = 1;
                    } else {
                        work->mDragState = CUT_DRAG_DONE;
                        params = gCutParams;
                        work->mCutterPicture->mX =
                            params->mWidth / 2 + 0x4c - params->mSliceWidth * (work->mCutCount + 1);
                        work->mCutterShadowPicture->mX = work->mCutterPicture->mX + 4;
                        grip = gCutParams;
                        work->mGripPicture->mX = grip->mWidth / 2 + 0x68 - grip->mSliceWidth * (work->mCutCount + 1);
                    }
                }
            }
            if (work->mGripOffsetY > 0x10) {
                work->mGripOffsetY = 0x10;
            }
            if (work->mGripOffsetY < -0x10) {
                work->mGripOffsetY = -0x10;
            }
        } else {
            nudge = work->mNudgeY;
            if (nudge < 0) {
                work->mNudgeY = nudge + 1;
            }
            eased = work->mNudgeY;
            if (eased > 0) {
                work->mNudgeY = eased - 1;
            }
        }
    } else {
        state = work->mDragState;
        if (state == CUT_DRAG_DONE) {
            ShowYaji(work->mGripPicture->mX, 0x80, finished, finished);
        } else if (state == CUT_DRAG_ACTIVE) {
            SetYajiState(YAJI_STATE_BLINK_LATER);
        }
        work->mDragState = CUT_DRAG_IDLE;
        settle = work->mNudgeY;
        if (settle < 0) {
            work->mNudgeY = settle + 1;
        }
        settled = work->mNudgeY;
        if (settled > 0) {
            work->mNudgeY = settled - 1;
        }
    }
    work->mGripPicture->mY = work->mGripOffsetY + 0x80;
    offset = work->mNudgeY;
    work->mCutterPicture->mY = offset / 2 + 0x4c;
    work->mCutterShadowPicture->mY = work->mCutterPicture->mY + 4;
    work->mFoodPicture->mY = 0x54 - gCutParams->mHeight / 2 + work->mNudgeY;
    picture = gCutParams;
    if (picture->mSecondWidth != 0) {
        kind = gCutKind;
        if (kind == 1 || kind == 8) {
            work->mSecondFoodPicture->mY = work->mNudgeY + 0x56;
        } else {
            work->mSecondFoodPicture->mY = picture->mHeight / 2 + 0x54 + work->mNudgeY;
        }
    }
    second = gCutParams;
    if (second->mSecondWidth != 0) {
        work->mSecondFoodPicture->mHeight = second->mSecondHeight - work->mNudgeY;
        push = work->mNudgeY;
        if (push >= 0) {
            shade = (0x1f - push) & 0xff;
            SetPictureColor(work->mSecondFoodPicture, shade, shade, shade);
        }
    }
    if (finished != 1 && GetClockState() != CLOCK_TIME_UP) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = CutWaitEnd;
}

#define TOUCH_MOVE_Y_MINUS 1
#define TOUCH_MOVE_Y_PLUS 2
#define TOUCH_MOVE_X_MINUS 4
#define TOUCH_MOVE_X_PLUS 8

void (*gCutNextScene)();
struct CutParams *gCutParams;
s32 gCutKind;

void CutWaitEnd(void) {
    struct CutWork *work;
    struct CookingState *scene;
    s32 cuts;
    s32 limit;
    s32 tenfold;

    work = GetCurrentTask();
    scene = GetCooking();
    if (IsMeterCaughtUp() == FALSE) {
        return;
    }
    if (work->mStateFrames == 0xa) {
        if (scene->mCookMode == COOK_MODE_SINGLE_STEP) {
            scene->mStage.mPoints = scene->mStage.mStageIndex;
            if (work->mCutCount == gCutParams->mCutLimit) {
                if (scene->mStage.mStageIndex == scene->mStage.mStageCount - 1) {
                    scene->mStage.mOutcome = STAGE_OUTCOME_CLEARED;
                }
                RecordStepResult(STEP_RESULT_GOOD);
            } else {
                scene->mStage.mOutcome = STAGE_OUTCOME_OVER;
                RecordStepResult(STEP_RESULT_POOR);
            }
        } else {
            cuts = work->mCutCount;
            limit = gCutParams->mCutLimit;
            if (cuts == limit) {
                RecordStepResult(STEP_RESULT_GOOD);
            } else {
                tenfold = limit << 3;
                if (cuts >= tenfold / 0xa) {
                    RecordStepResult(STEP_RESULT_FAIR);
                } else {
                    RecordStepResult(STEP_RESULT_POOR);
                }
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gCutNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void CutSlice(void) {
    struct CutWork *work;
    s32 kind;
    s32 anim;
    struct Picture *piece;
    struct CutParams *params;
    struct CutParams *first;
    struct CutParams *second;
    s32 width;

    work = GetCurrentTask();
    work->mCutCount = work->mCutCount + 1;
    kind = gCutKind;
    if (kind == 3) {
        anim = work->mCutCount - 1;
        PlaySoundEffect(0x45);
    } else if (kind == 4 || kind == 1) {
        anim = work->mCutCount - 1;
        PlaySoundEffect(0x44);
    } else if (kind == 5) {
        anim = work->mCutCount <= 5 ? work->mCutCount - 1 : 0xa - work->mCutCount;
        PlaySoundEffect(0x44);
    } else if (kind == 7 || kind == 8) {
        anim = work->mCutCount <= 3 ? work->mCutCount - 1 : 3;
        PlaySoundEffect(0x44);
    } else {
        anim = work->mCutCount != 1;
        PlaySoundEffect(0x44);
    }
    piece = CreatePicture(PICTURE_KIND_3D_CELL, &gCutFiles[1], 0, anim, 0);
    params = gCutParams;
    piece->mX = params->mWidth / 2 + 0x68 - params->mSliceWidth * (work->mCutCount - 1);
    piece->mY = gCutParams->mPieceOffsetY + 0x54;
    piece->mPriority = 0x3e - work->mCutCount;
    first = gCutParams;
    SetImagePictureRect(work->mFoodPicture, first->mX, first->mY,
                        (u16) (first->mWidth - first->mSliceWidth * work->mCutCount), first->mHeight);
    second = gCutParams;
    width = second->mSecondWidth;
    if (width == 0) {
        return;
    }
    SetImagePictureRect(work->mSecondFoodPicture, second->mSecondX, second->mSecondY,
                        (u16) (width - second->mSliceWidth * work->mCutCount), second->mSecondHeight);
}
