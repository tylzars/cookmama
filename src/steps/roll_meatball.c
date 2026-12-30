#include "steps/roll_meatball.h"
#include "steps/spring_roll.h"
#include "steps/saute_toss.h"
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
#include "steps/make_shape.h"
#include "steps/draw_sauce.h"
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
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/slice.h"

void (*gRollMeatballStateFuncs[2])() = {AdvanceRollMeatballRoll, AdvanceRollMeatballSlideOut};
void (*gRollMeatballNextScene)();
// The picture files of this step:
// 0: Sp00
// 1: Sp10
// 2: Ksp01
// 3: Font
struct PictureFiles gRollMeatballFiles[4];

void RollMeatballInit(void) {
    struct SceneTask *task;
    struct CookingState *cooking;

    task = GetCurrentTask();
    cooking = GetCooking();
    gRollMeatballNextScene = NULL;
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        cooking->mStage.mStageCount = 0x14;
    }
    RollMeatballLoadScreen();
    RollMeatballLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(RollMeatballStart, 0x10);
    task->mUpdateCallback = RollMeatballUpdate;
    task->mExitCallback = RollMeatballExit;
    SetDisplaysOn(1);
}

void RollMeatballUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gRollMeatballNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gRollMeatballNextScene = NULL;
    }
}

void RollMeatballExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    RollMeatballRelease();
}

s32 RollMeatballLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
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

void RollMeatballLoad(void) {
    struct PictureFileNames names[3] = {
        {{0, 0, "data/yama/sp/MG048_sp00.NCBR", "data/yama/sp/MG048_sp00.NCER", 0, "data/yama/sp/MG048_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG048_sp10.NCBR", "data/yama/sp/MG048_sp10.NCER", 0, "data/yama/sp/MG048_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", 0, "data/com/obj/MG_a_ksp01.NCLR"}},
    };

    LoadPictureFiles(&names[0], &gRollMeatballFiles[0]);
    LoadPictureFiles(&names[1], &gRollMeatballFiles[1]);
    LoadPictureFiles(&names[2], &gRollMeatballFiles[2]);
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(FONT_SCREEN_SUB, &gRollMeatballFiles[3]);
}

void RollMeatballRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gRollMeatballFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void RollMeatballStart(void) {
    struct RollMeatballWork *work;
    s32 i;
    struct RollMeatballPieceWork *piece;

    work = GetCurrentTask();
    PrintStepTitle(&gRollMeatballFiles[3]);
    AddTask(InitClock, 0x15);
    if (GetCooking()->mCookMode == COOK_MODE_SINGLE_STEP) {
        SetClockFrameCount(0xe10);
    } else {
        SetClockFrameCount(0x708);
    }
    ShowPieceCounter(0x30, 0xa);
    RollMeatballCreatePictures();
    for (i = 0; i < 0xa; i++) {
        piece = (struct RollMeatballPieceWork *) AddTask(RollMeatballPieceInit, 0x11);
        piece->mWork = work;
        piece->mIndex = i;
    }
    work->mUpdateCallback = RollMeatballWaitStart;
}

void RollMeatballCreatePictures(void) {
    struct RollMeatballWork *work;
    struct Picture *bowlPicture;

    work = GetCurrentTask();
    work->mHandPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRollMeatballFiles[0], 0, -1, 0);
    work->mHandPicture->mX = 0x40;
    work->mHandPicture->mY = 0x68;
    work->mHandPicture->mPriority = 0x1e;
    work->mBallPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRollMeatballFiles[1], 3, -1, PICTURE_ROTATED);
    work->mBallPicture->mX = 0x40;
    work->mBallPicture->mY = 0x62;
    work->mBallPicture->mPriority = 0x17;
    work->mBallPicture->mAlpha = 0;
    bowlPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRollMeatballFiles[2], 0, -1, 0);
    bowlPicture->mX = 0xb8;
    bowlPicture->mY = 0x60;
    bowlPicture->mPriority = 0x28;
}

void RollMeatballWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    ShowYajiAnim0(0xb8, 0x60);
    *updateCallback = RollMeatballPlay;
}

void RollMeatballPlay(void) {
    struct RollMeatballWork *work;

    work = GetCurrentTask();
    gRollMeatballStateFuncs[work->mState]();
    if (GetClockState() != CLOCK_TIME_UP || work->mState != 0) {
        if (GetCooking()->mCookMode == COOK_MODE_SINGLE_STEP) {
            return;
        }
        if (work->mDoneCount != 0xa) {
            return;
        }
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = RollMeatballWaitEnd;
}

void RollMeatballWaitEnd(void) {
    struct RollMeatballWork *work;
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
            if (doneCount == 0xa) {
                RecordStepResult(STEP_RESULT_GOOD);
            } else if (doneCount >= 8) {
                RecordStepResult(STEP_RESULT_FAIR);
            } else {
                RecordStepResult(STEP_RESULT_POOR);
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gRollMeatballNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void AdvanceRollMeatballRoll(void) {
    struct RollMeatballWork *work;
    struct TouchState *touch;
    s32 middleDx;
    s32 middleDy;
    s32 prevAngle;
    s32 angle;
    s32 turn;
    s32 turned;
    struct Picture *ball;
    s32 ballAngle;

    work = GetCurrentTask();
    if (work->mPieceHandle == 0) {
        return;
    }
    touch = GetTouch();
    if (touch->mTouch == 1) {
        middleDx = 0x40 - touch->mX;
        middleDy = 0x68 - touch->mY;
        if (middleDx * middleDx + middleDy * middleDy <= 0x1000) {
            SetYajiState(YAJI_STATE_HIDE2);
            angle = FX_Atan2Idx(middleDy, middleDx);
            prevAngle = work->mPrevAngle;
            if (prevAngle != 0) {
                turn = angle - prevAngle;
                if (turn > 0x8000) {
                    PlaySoundEffect(0x1e);
                    work->mAngleSum = work->mAngleSum + (turn - 0x10000);
                } else if (turn >= -0x8000) {
                    work->mAngleSum = work->mAngleSum + turn;
                } else {
                    PlaySoundEffect(0x1e);
                    work->mAngleSum = work->mAngleSum + (turn + 0x10000);
                }
            }
            turned = work->mAngleSum;
            if (turned < 0) {
                turned = -turned;
            }
            if (turned > 0xe000) {
                work->mAngleSum = 0;
                work->mPrevAngle = work->mAngleSum;
                work->mBallPicture->mX = 0x40;
                work->mBallPicture->mY = 0x62;
                work->mBallPicture->mAngle = 0;
                ball = work->mBallPicture;
                SetPictureCell(ball, ball->mImageIndex + 1);
                work->mTurnCount = work->mTurnCount + 1;
                if (work->mTurnCount == 3) {
                    work->mTurnCount = 0;
                    work->mState = 1;
                }
                return;
            }
            work->mPrevAngle = angle;
            ballAngle = work->mAngleSum;
            if (ballAngle < 0) {
                ballAngle += 0x1001b;
            }
            work->mBallPicture->mX = FX_SinIdx(ballAngle) * 6 / 0x1000 + 0x40;
            work->mBallPicture->mY = -FX_CosIdx(ballAngle) * 6 / 0x1000 + 0x68;
            if (ballAngle < 0) {
                ballAngle += 0x1001b;
            }
            work->mBallPicture->mAngle = ballAngle;
            return;
        }
        work->mPrevAngle = 0;
        return;
    }
    SetYajiState(YAJI_STATE_BLINK_LATER);
    work->mPrevAngle = 0;
}

void AdvanceRollMeatballSlideOut(void) {
    struct RollMeatballWork *work;
    s32 frames;
    s32 slideFrames;
    struct Picture *hand;
    s32 offset;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    if (frames < 0x14) {
        return;
    }
    slideFrames = frames - 0x14;
    if (slideFrames <= 0x3c) {
        if (slideFrames == 0x1e) {
            IncrementPieceCounter();
            work->mBallPicture->mX = 0x40;
            work->mBallPicture->mY = 0x62;
            work->mBallPicture->mAlpha = 0;
            SetPictureCell(work->mBallPicture, 3);
        }
        hand = work->mHandPicture;
        offset = (hand->mWidth + 8) * FX_SinIdx((slideFrames << 0xf) / 0x3c);
        hand->mX = 0x40 - offset / 0x1000;
        work->mBallPicture->mX = work->mHandPicture->mX;
        return;
    }
    work->mDoneCount = work->mDoneCount + 1;
    work->mState = 0;
    work->mStateFrames = work->mState;
    work->mPieceHandle = work->mStateFrames;
    if (GetCooking()->mCookMode != COOK_MODE_SINGLE_STEP && work->mDoneCount >= 0xa) {
        return;
    }
    ShowYajiAnim0(0xb8, 0x60);
}

void RollMeatballPieceInit(void) {
    struct RollMeatballPieceWork *work;
    s32 index;
    s32 radius;
    s32 spot;
    s32 spotCount;
    struct RandomState *random;
    s32 offsetX;
    s32 offsetY;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRollMeatballFiles[1], 0, -1, 0);
    work->mSecondPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRollMeatballFiles[1], 1, -1, 0);
    index = work->mIndex;
    if (index == 0) {
        spot = 0;
        radius = 0;
        spotCount = 0x14;
    } else {
        spot = index - 1;
        spotCount = 9;
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        radius = (u16) (((random->mValue >> 0x10) * 8) >> 0x10) + 0x10;
    }
    offsetX = radius * FX_SinIdx((u16) ((spot << 0x10) / spotCount));
    work->mPicture->mX = offsetX / 0x1000 + 0xb8;
    offsetY = radius * FX_CosIdx((u16) ((spot << 0x10) / spotCount));
    work->mPicture->mY = offsetY / 0x1000 + 0x60;
    work->mPicture->mPriority = 0x17;
    work->mSecondPicture->mX = work->mPicture->mX;
    work->mSecondPicture->mY = work->mPicture->mY;
    work->mSecondPicture->mPriority = 0x18;
    work->mUpdateCallback = AdvanceRollMeatballPiece;
}

void AdvanceRollMeatballPiece(void) {
    struct RollMeatballPieceWork *work;

    work = GetCurrentTask();
    if (GetClockState() == CLOCK_STOPPED) {
        return;
    }
    if (work->mWork->mPieceHandle != 0) {
        return;
    }
    if (IsPicturePressed(work->mPicture, 0) == 0) {
        return;
    }
    PlaySoundEffect(0xb);
    work->mWork->mPieceHandle = work->mIndex + 1;
    ShowYaji(0x40, 0x68, 4, -1);
    work->mWork->mBallPicture->mAlpha = 0x1f;
    if (GetCooking()->mCookMode == COOK_MODE_SINGLE_STEP) {
        return;
    }
    work->mPicture->mAlpha = 0;
    work->mSecondPicture->mAlpha = 0;
    work->mUpdateCallback = NopRollMeatballPiece;
}

void NopRollMeatballPiece(void) {
    GetCurrentTask();
}
