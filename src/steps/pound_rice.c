#include "steps/pound_rice.h"
#include "fixed_arctangent.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "file_path_and_open_close_commands.h"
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
#include "steps/saute_toss.h"
#include "steps/stuff.h"
#include "steps/roll_sushi.h"
#include "widgets/meter.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "system/touch.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "registers.h"
#include "steps/make_shape.h"
#include "steps/draw_sauce.h"
#include "widgets/piece_counter.h"
#include "widgets/button.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/slice.h"

#define POUND_RICE_HAND_WAIT 0
#define POUND_RICE_HAND_REACH 1
#define POUND_RICE_HAND_IN_RICE 2
#define POUND_RICE_HAND_PULL_BACK 3

#define POUND_RICE_MALLET_READY 0
#define POUND_RICE_MALLET_SWING 1
#define POUND_RICE_MALLET_SQUASH 2
#define POUND_RICE_MALLET_LIFT 3

#define POUND_RICE_STRUCK_NOTHING 0
#define POUND_RICE_STRUCK_RICE 1
#define POUND_RICE_STRUCK_HAND 2

void (*gPoundRiceNextScene)();
// The picture files of this step:
// 0: Sp00
// 1: Font
struct PictureFiles gPoundRiceFiles[2];

void PoundRiceInit(void) {
    struct SceneTask *task;
    struct CookingState *cooking;

    task = GetCurrentTask();
    cooking = GetCooking();
    gPoundRiceNextScene = NULL;
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        cooking->mStage.mStageCount = 5;
    }
    PoundRiceLoadScreen();
    PoundRiceLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(PoundRiceStart, 0x10);
    task->mUpdateCallback = PoundRiceUpdate;
    task->mExitCallback = PoundRiceExit;
    SetDisplaysOn(1);
}

void PoundRiceUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gPoundRiceNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gPoundRiceNextScene = NULL;
    }
}

void PoundRiceExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    PoundRiceRelease();
}

s32 PoundRiceLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/yama/bg/MG_bg60_b00.NCGR", "data/yama/bg/MG_bg60_b00.NCLR", "data/yama/bg/MG_bg60_b00.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&background, NULL);
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void PoundRiceLoad(void) {
    struct PictureFileNames names = {{0, 0, "data/yama/sp/MG060_sp00.NCBR", "data/yama/sp/MG060_sp00.NCER",
                                      "data/yama/sp/MG060_sp00.NANR", "data/yama/sp/MG060_sp00.NCLR"}};

    LoadPictureFiles(&names, &gPoundRiceFiles[0]);
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(FONT_SCREEN_SUB, &gPoundRiceFiles[1]);
}

void PoundRiceRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gPoundRiceFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 2);
}

void PoundRiceStart(void) {
    struct PoundRiceWork *work = GetCurrentTask();
    struct CookingState *cooking = GetCooking();
    s16 clockFrameCounts[5] = {0x0e10, 0x0bb8, 0x0960, 0x0708, 0x05dc};

    PrintStepTitle(&gPoundRiceFiles[1]);
    ShowMeter(&work->mPoundCount, 0x1e);
    AddTask(InitClock, 0x15);
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        SetClockFrameCount(clockFrameCounts[cooking->mStage.mStageIndex]);
    } else {
        SetClockFrameCount(0xe10);
    }
    PoundRiceCreatePictures();
    work->mUpdateCallback = PoundRiceWaitStart;
}

void PoundRiceCreatePictures(void) {
    struct PoundRiceWork *work;
    struct Picture *frontPicture;

    work = GetCurrentTask();
    frontPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPoundRiceFiles[0], 7, -1, 0);
    frontPicture->mX = 0x80;
    frontPicture->mY = 0x60;
    frontPicture->mPriority = 0xa;
    work->mRicePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPoundRiceFiles[0], 1, -1, PICTURE_SCALED);
    work->mRicePicture->mX = 0x80;
    work->mRicePicture->mY = 0x60;
    work->mRicePicture->mPriority = 0x28;
    work->mMalletPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPoundRiceFiles[0], 0, -1, 0);
    work->mMalletPicture->mX = 0x80;
    work->mMalletPicture->mY = -0x20;
    work->mMalletPicture->mPriority = 0x1e;
    work->mHandPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPoundRiceFiles[0], 5, -1, 0);
    work->mHandPicture->mX = 0x80;
    work->mHandPicture->mY = -0x30;
    work->mHandPicture->mPriority = 0x23;
}

void PoundRiceWaitStart(void) {
    struct PoundRiceWork *work;

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    ShowYajiAnim0(0x80, 0x60);
    work->mUpdateCallback = PoundRicePlay;
}

void PoundRicePlay(void) {
    struct PoundRiceWork *work;
    struct Picture *hand;
    s32 handFrames;
    s32 shakePhase;
    s32 shakeOffset;
    struct Picture *raisedHand;

    work = GetCurrentTask();
    PoundRiceUpdateMallet();
    if (work->mStruckTarget != POUND_RICE_STRUCK_HAND) {
        PoundRiceUpdateHand();
    } else {
        hand = work->mHandPicture;
        if (hand->mY > -0x30) {
            work->mHandFrames = work->mHandFrames + 1;
            if (work->mHandFrames == 0x18) {
                PlaySoundEffect(0x20);
            }
            handFrames = work->mHandFrames;
            shakePhase = handFrames % 0x1e;
            shakeOffset = FX_SinIdx((shakePhase << 0x10) / 0x1e) << 4;
            work->mHandPicture->mX = shakeOffset / 0x1000 + 0x80;
            raisedHand = work->mHandPicture;
            raisedHand->mY = raisedHand->mY - 2;
        } else {
            hand->mX = 0x80;
            work->mHandPicture->mY = -0x30;
            work->mStruckTarget = POUND_RICE_STRUCK_NOTHING;
            work->mHandState = POUND_RICE_HAND_WAIT;
            work->mHandFrames = 0;
            work->mPaceLevel = 0;
        }
    }
    if (work->mHandState != POUND_RICE_HAND_WAIT) {
        return;
    }
    if (work->mMalletState != POUND_RICE_MALLET_READY) {
        return;
    }
    if (GetClockState() != CLOCK_TIME_UP && work->mPoundCount != 0x1e) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = PoundRiceWaitEnd;
}

void PoundRiceWaitEnd(void) {
    struct PoundRiceWork *work;
    struct CookingState *cooking;
    s32 poundCount;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mMalletFrames == 0) {
        if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
            cooking->mStage.mPoints = cooking->mStage.mStageIndex;
            if (work->mPoundCount == 0x1e) {
                if (cooking->mStage.mStageIndex == cooking->mStage.mStageCount - 1) {
                    cooking->mStage.mOutcome = STAGE_OUTCOME_CLEARED;
                }
                RecordStepResult(STEP_RESULT_GOOD);
            } else {
                cooking->mStage.mOutcome = STAGE_OUTCOME_OVER;
                RecordStepResult(STEP_RESULT_POOR);
            }
        } else {
            poundCount = work->mPoundCount;
            if (poundCount == 0x1e && work->mHandHitCount == 0) {
                RecordStepResult(STEP_RESULT_GOOD);
            } else if (poundCount >= 0x18) {
                RecordStepResult(STEP_RESULT_FAIR);
            } else {
                RecordStepResult(STEP_RESULT_POOR);
            }
        }
    }
    work->mMalletFrames = work->mMalletFrames + 1;
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gPoundRiceNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void PoundRiceUpdateHand(void) {
    struct PoundRiceWork *work;
    s32 handState;
    s32 durationCut;
    s32 frames;
    s32 paceLevel;
    s32 malletState;
    s32 scaledFrames;
    s32 reachFrameCount;
    s32 reachOffset;
    s32 scaledReturnFrames;
    s32 returnFrameCount;
    s32 returnOffset;

    work = GetCurrentTask();
    handState = work->mHandState;
    switch (handState) {
        case POUND_RICE_HAND_WAIT:
            if (work->mStruckTarget == POUND_RICE_STRUCK_RICE) {
                work->mHandFrames = 0;
                work->mHandState = POUND_RICE_HAND_REACH;
                durationCut = work->mPaceLevel * 0x50;
                work->mHandDurationPercent = 0x64 - durationCut / 0xa;
                return;
            }
            if (work->mMalletState != POUND_RICE_MALLET_READY) {
                return;
            }
            frames = work->mHandFrames;
            if (frames % 0x3c == 0 && (paceLevel = work->mPaceLevel) != 0) {
                work->mPaceLevel = paceLevel - 1;
            }
            work->mHandFrames = work->mHandFrames + 1;
            if (work->mHandFrames != 0x78) {
                return;
            }
            work->mPaceLevel = 0;
            work->mHandFrames = 0;
            work->mHandState = POUND_RICE_HAND_REACH;
            work->mHandDurationPercent = 0x64;
            break;
        case POUND_RICE_HAND_REACH:
            if (work->mHandFrames < 0xf) {
                malletState = work->mMalletState;
                if (malletState == POUND_RICE_MALLET_SWING) {
                    return;
                }
                if (malletState == POUND_RICE_MALLET_SQUASH) {
                    return;
                }
            }
            work->mHandFrames = work->mHandFrames + 1;
            scaledFrames = work->mHandDurationPercent * 0x1e;
            reachFrameCount = scaledFrames / 0x64;
            reachOffset = FX_SinIdx((work->mHandFrames << 0xe) / reachFrameCount) * 0x90;
            work->mHandPicture->mY = reachOffset / 0x1000 - 0x30;
            if (work->mHandFrames != reachFrameCount) {
                return;
            }
            SetPictureAnim(work->mHandPicture, 1);
            SetPictureAnim(work->mRicePicture, 0);
            SetPictureAnimSpeed(work->mHandPicture, 0x64000 / work->mHandDurationPercent);
            SetPictureAnimSpeed(work->mRicePicture, 0x64000 / work->mHandDurationPercent);
            work->mHandFrames = 0;
            work->mHandState = POUND_RICE_HAND_IN_RICE;
            PlaySoundEffect(0x1a);
            break;
        case POUND_RICE_HAND_IN_RICE:
            if (IsPictureAnimFinished(work->mHandPicture) != 0) {
                work->mStruckTarget = POUND_RICE_STRUCK_NOTHING;
                work->mHandState = POUND_RICE_HAND_PULL_BACK;
            }
            break;
        case POUND_RICE_HAND_PULL_BACK:
            work->mHandFrames = work->mHandFrames + 1;
            scaledReturnFrames = work->mHandDurationPercent * 0x1e;
            returnFrameCount = scaledReturnFrames / 0x64;
            returnOffset = FX_SinIdx((work->mHandFrames << 0xe) / returnFrameCount) * 0x90;
            work->mHandPicture->mY = 0x60 - returnOffset / 0x1000;
            if (work->mHandFrames == returnFrameCount) {
                work->mHandFrames = 0;
                work->mHandState = POUND_RICE_HAND_WAIT;
            }
            break;
    }
}

void PoundRiceUpdateMallet(void) {
    struct PoundRiceWork *work;
    s32 malletState;
    s32 handState;
    s32 paceLevel;
    s32 durationCut;
    s32 swingOffset;
    s32 scaledFrames;
    s32 squashFrameCount;
    s32 frames;
    s32 bounceFrameCount;
    s32 bounceOffset;
    s32 scale;
    struct Picture *rice;
    s32 scaledLiftFrames;
    s32 liftFrameCount;
    s32 liftOffset;

    work = GetCurrentTask();
    malletState = work->mMalletState;
    switch (malletState) {
        case POUND_RICE_MALLET_READY:
            if (GetClockState() == CLOCK_TIME_UP) {
                return;
            }
            if (work->mPoundCount == 0x1e) {
                return;
            }
            if (work->mStruckTarget == POUND_RICE_STRUCK_HAND) {
                return;
            }
            if (IsPicturePressed(work->mRicePicture, 0) == 0) {
                return;
            }
            SetYajiState(YAJI_STATE_HIDE4);
            handState = work->mHandState;
            if (handState == POUND_RICE_HAND_PULL_BACK) {
                paceLevel = work->mPaceLevel;
                if (paceLevel < 0xa) {
                    work->mPaceLevel = paceLevel + 1;
                }
            } else if (handState == POUND_RICE_HAND_IN_RICE ||
                       (handState == POUND_RICE_HAND_REACH && work->mHandFrames >= 0xf)) {
                work->mHandFrames = 0;
                FreePictureAnim(work->mHandPicture);
                SetPictureCell(work->mHandPicture, 5);
                work->mStruckTarget = POUND_RICE_STRUCK_HAND;
                work->mHandHitCount++;
            }
            durationCut = work->mPaceLevel * 0x50;
            work->mMalletDurationPercent = 0x64 - durationCut / 0xa;
            work->mMalletState = POUND_RICE_MALLET_SWING;
            break;
        case POUND_RICE_MALLET_SWING:
            work->mMalletFrames++;
            swingOffset = FX_CosIdx((work->mMalletFrames << 0xe) / 2) * 0x18;
            work->mMalletPicture->mY = 0x58 - swingOffset / 0x1000;
            if (work->mMalletFrames != 2) {
                return;
            }
            if (work->mStruckTarget != POUND_RICE_STRUCK_HAND) {
                PlaySoundEffect(0x7a);
                PoundRiceCreateImpact(FALSE);
                work->mPoundCount++;
            } else {
                PlaySoundEffect(0x7b);
                PoundRiceCreateImpact(TRUE);
            }
            work->mMalletFrames = 0;
            work->mMalletState = POUND_RICE_MALLET_SQUASH;
            break;
        case POUND_RICE_MALLET_SQUASH:
            work->mMalletFrames++;
            scaledFrames = work->mMalletDurationPercent * 0x1e;
            squashFrameCount = scaledFrames / 0x64;
            frames = work->mMalletFrames;
            bounceFrameCount = squashFrameCount / 4;
            if (frames <= bounceFrameCount) {
                bounceOffset = FX_SinIdx((u16) ((frames << 0x10) / bounceFrameCount)) << 2;
                work->mRicePicture->mY = 0x60 - bounceOffset / 0x1000;
            }
            scale = FX_SinIdx((work->mMalletFrames << 0xf) / squashFrameCount) + 0x1000;
            work->mRicePicture->mScaleY = scale > 0x1200 ? 0x1200 : scale;
            rice = work->mRicePicture;
            rice->mScaleX = rice->mScaleY;
            if (work->mMalletFrames != squashFrameCount) {
                return;
            }
            if (work->mStruckTarget != POUND_RICE_STRUCK_HAND) {
                work->mStruckTarget = POUND_RICE_STRUCK_RICE;
            }
            work->mMalletFrames = 0;
            work->mMalletState = POUND_RICE_MALLET_LIFT;
            break;
        case POUND_RICE_MALLET_LIFT:
            work->mMalletFrames++;
            scaledLiftFrames = work->mMalletDurationPercent * 0x1e;
            liftFrameCount = scaledLiftFrames / 0x64;
            liftOffset = FX_SinIdx((work->mMalletFrames << 0xe) / liftFrameCount) * 0x78;
            work->mMalletPicture->mY = 0x58 - liftOffset / 0x1000;
            if (work->mMalletFrames == liftFrameCount) {
                work->mMalletFrames = 0;
                work->mMalletState = POUND_RICE_MALLET_READY;
            }
            break;
    }
}

void PoundRiceCreateImpact(BOOL handHit) {
    struct Picture *riceImpact;
    struct Picture *mirroredRiceImpact;
    struct Picture *handImpact;

    GetCurrentTask();
    if (handHit == FALSE) {
        riceImpact = CreatePicture(PICTURE_KIND_3D_CELL, &gPoundRiceFiles[0], 0, 2, PICTURE_FREE_AT_END);
        riceImpact->mX = 0x80;
        riceImpact->mY = 0x60;
        mirroredRiceImpact =
            CreatePicture(PICTURE_KIND_3D_CELL, &gPoundRiceFiles[0], 0, 2, PICTURE_FLIP_X | PICTURE_FREE_AT_END);
        mirroredRiceImpact->mX = 0x80;
        mirroredRiceImpact->mY = 0x60;
        return;
    }
    handImpact = CreatePicture(PICTURE_KIND_3D_CELL, &gPoundRiceFiles[0], 0, 3, PICTURE_FREE_AT_END);
    handImpact->mX = 0x80;
    handImpact->mY = 0x60;
    handImpact->mPriority = 0x21;
}
