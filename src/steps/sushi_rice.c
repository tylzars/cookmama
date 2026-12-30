#include "steps/sushi_rice.h"
#include "fixed_arctangent.h"
#include "steps/roll_sushi.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "file_path_and_open_close_commands.h"
#include "system/task_and_memory_block.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/step_select.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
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
#include "steps/slice.h"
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
#include "steps/tear_leaf.h"
#include "steps/rice_timer.h"

#define ROLL_SUSHI_FOLD_IDLE 0
#define ROLL_SUSHI_FOLD_DRAGGING 1
#define ROLL_SUSHI_FOLD_FOLDING 2

#define ROLL_SUSHI_STATE_SEAWEED 0
#define ROLL_SUSHI_STATE_SLIDE_OUT 5

// The picture files of this step:
// 0: Sp00
// 1: Sp01
// 2: Sp10
// 3: Font
struct PictureFiles gSushiRiceFiles[4];

void SushiRiceInit(void) {
    struct SceneTask *work;
    struct CookingState *cooking;

    work = GetCurrentTask();
    cooking = GetCooking();
    gSushiRiceNextScene = NULL;
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        cooking->mStage.mStageCount = 5;
    }
    SushiRiceLoadScreen();
    SushiRiceLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(SushiRiceStart, 0x10);
    work->mUpdateCallback = SushiRiceUpdate;
    work->mExitCallback = SushiRiceExit;
    SetDisplaysOn(1);
}

void SushiRiceUpdate(void) {
    struct SceneTask *work;
    void (*nextScene)();

    work = GetCurrentTask();
    nextScene = gSushiRiceNextScene;
    if (nextScene != NULL) {
        work->mNextSceneFunc = nextScene;
        work->mUpdateCallback = FadeOutToNextScene;
        gSushiRiceNextScene = NULL;
    }
}

void SushiRiceExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    SushiRiceRelease();
}
void (*gSushiRicePlayFuncs[6])() = {AdvanceSushiRiceCircle, AdvanceSushiRiceFanIn,  AdvanceSushiRiceWaitBlow,
                                    AdvanceSushiRiceStroke, AdvanceSushiRiceFanOut, NopSushiRiceDone};

s32 SushiRiceLoadScreen(void) {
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

void SushiRiceLoad(void) {
    struct PictureFileNames names[3] = {
        {{0, 0, "data/yama/sp/MG065_sp00.NCBR", "data/yama/sp/MG065_sp00.NCER", 0, "data/yama/sp/MG065_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG065_sp01.NCBR", "data/yama/sp/MG065_sp01.NCER", "data/yama/sp/MG065_sp01.NANR",
          "data/yama/sp/MG065_sp01.NCLR"}},
        {{0, 0, "data/yama/sp/MG065_sp10*.NCBR", "data/yama/sp/MG065_sp10.NCER", 0, "data/yama/sp/MG065_sp10.NCLR"}}};

    LoadPictureFiles(&names[0], &gSushiRiceFiles[0]);
    LoadPictureFiles(&names[1], &gSushiRiceFiles[1]);
    LoadPictureFiles(&names[2], &gSushiRiceFiles[2]);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gSushiRiceFiles[3]);
}

void SushiRiceRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gSushiRiceFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void SushiRiceStart(void) {
    struct SushiRiceWork *work = GetCurrentTask();
    struct CookingState *cooking = GetCooking();
    s32 i;
    struct SushiRicePieceWork *piece;
    s16 clockSeconds[5] = {0x0032, 0x0028, 0x001e, 0x0014, 0x000f};

    PrintStepTitle(&gSushiRiceFiles[3]);
    AddTask(InitClock, 0x15);
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        SetClockFrameCount((s16) (clockSeconds[cooking->mStage.mStageIndex] * 0x3c));
    } else {
        SetClockFrameCount(0xe10);
    }
    SushiRiceCreatePictures();
    for (i = 0; i < 0xc; i++) {
        piece = (struct SushiRicePieceWork *) AddTask(SushiRicePieceInit, 0x11);
        piece->mRiceWork = work;
        piece->mIndex = i;
    }
    work->mGuideTask = (struct SushiRiceGuideWork *) AddTask(SushiRiceGuideInit, 0x10);
    AddTask(StartMicTask, 0x15);
    work->mUpdateCallback = SushiRiceWaitStart;
}

#define SUSHI_RICE_GUIDE_BLINK 0
#define SUSHI_RICE_GUIDE_HIDE 1
#define SUSHI_RICE_GUIDE_HIDDEN 2
#define SUSHI_RICE_GUIDE_SHOW 3
#define SUSHI_RICE_GUIDE_FIRST_COLUMN 4

#define SUSHI_RICE_STATE_FAN_IN 1
#define SUSHI_RICE_STATE_WAIT_BLOW 2
#define SUSHI_RICE_STATE_STROKE 3
#define SUSHI_RICE_STATE_FAN_OUT 4
#define SUSHI_RICE_STATE_DONE 5

#define SUSHI_RICE_STROKE_IDLE 0
#define SUSHI_RICE_STROKE_DRAGGING 1
#define SUSHI_RICE_STROKE_DONE 2

void (*gSushiRiceNextScene)();

void SushiRiceCreatePictures(void) {
    struct SushiRiceWork *work;
    struct Picture *backPicture;

    work = GetCurrentTask();
    backPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSushiRiceFiles[0], 0, -1, 0);
    backPicture->mX = 0x80;
    backPicture->mY = 0x60;
    backPicture->mPriority = 0x3c;
    work->mFanPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSushiRiceFiles[1], 6, -1, PICTURE_FLIP_X);
    work->mFanPicture->mX = -0x18;
    work->mFanPicture->mY = 0x80;
    work->mFanPicture->mPriority = 0xf;
    work->mFanPicture->mAlpha = 0;
    work->mBlowPromptPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSushiRiceFiles[2], 0x11, -1, 0);
    work->mBlowPromptPicture->mX = 0x80;
    work->mBlowPromptPicture->mY = 0x60;
    work->mBlowPromptPicture->mPriority = 0xa;
    work->mBlowPromptPicture->mAlpha = 0;
}

void SushiRiceWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateCallback = SushiRicePlay;
}

void SushiRicePlay(void) {
    struct SushiRiceWork *work;

    work = GetCurrentTask();
    gSushiRicePlayFuncs[work->mState]();
    if (work->mState == SUSHI_RICE_STATE_FAN_OUT) {
        return;
    }
    if (GetClockState() != CLOCK_TIME_UP && work->mState != SUSHI_RICE_STATE_DONE) {
        return;
    }
    work->mStateFrames = 0;
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = SushiRiceWaitEnd;
}

void SushiRiceWaitEnd(void) {
    struct SushiRiceWork *work;
    struct CookingState *cooking;
    s32 roundCount;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mStateFrames == 0) {
        if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
            cooking->mStage.mPoints = cooking->mStage.mStageIndex;
            if (work->mRoundCount == 4) {
                if (cooking->mStage.mStageIndex == cooking->mStage.mStageCount - 1) {
                    cooking->mStage.mOutcome = STAGE_OUTCOME_CLEARED;
                }
                RecordStepResult(STEP_RESULT_GOOD);
            } else {
                cooking->mStage.mOutcome = STAGE_OUTCOME_OVER;
                RecordStepResult(STEP_RESULT_POOR);
            }
        } else {
            roundCount = work->mRoundCount;
            if (roundCount == 4) {
                RecordStepResult(STEP_RESULT_GOOD);
            } else if (roundCount >= 3) {
                RecordStepResult(STEP_RESULT_FAIR);
            } else {
                RecordStepResult(STEP_RESULT_POOR);
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gSushiRiceNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void AdvanceSushiRiceCircle(void) {
    struct SushiRiceWork *work;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        ((struct SushiRiceButtonWork *) AddTask(AdvanceSushiRiceButtonShow, 0x11))->mRiceWork = work;
        work->mStateFrames = 1;
    }
    if (work->mStrokeCount != 0) {
        work->mStrokeCount = 0;
        work->mStateFrames = 0;
        work->mState = SUSHI_RICE_STATE_FAN_IN;
    }
}

void AdvanceSushiRiceFanIn(void) {
    struct SushiRiceWork *work;
    s32 frames;
    s32 offset;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        work->mFanPicture->mAlpha = 0x10;
    }
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    offset = FX_SinIdx((frames << 0xe) / 0x1e) * 0x58;
    work->mFanPicture->mX = offset / 0x1000 - 0x18;
    if (work->mStateFrames != 0x1e) {
        return;
    }
    work->mStateFrames = 0;
    work->mState = SUSHI_RICE_STATE_WAIT_BLOW;
    work->mBlowPromptPicture->mAlpha = 0x1f;
}

void AdvanceSushiRiceWaitBlow(void) {
    struct SushiRiceWork *work;

    work = GetCurrentTask();
    if (GetMicSample() < 0xa) {
        return;
    }
    work->mCircleAngle = 0;
    work->mBlowPromptPicture->mAlpha = 0;
    SetPictureAnim(work->mFanPicture, 1);
    PlaySoundEffect(0x3e);
    work->mFanPicture->mAlpha = 0x1f;
    work->mState = SUSHI_RICE_STATE_STROKE;
}

void AdvanceSushiRiceStroke(void) {
    struct SushiRiceWork *work;
    struct TouchState *touch;
    s32 strokeState;
    s32 startX;
    s32 columnX;
    u32 startY;
    s32 dragY;
    s32 dragColumnX;
    s32 dragX;

    work = GetCurrentTask();
    touch = GetTouch();
    if (work->mStateFrames == 0) {
        work->mGuideTask->mState = work->mStrokeCount + SUSHI_RICE_GUIDE_FIRST_COLUMN;
    }
    work->mStateFrames = work->mStateFrames + 1;
    strokeState = work->mStrokeState;
    if (strokeState == SUSHI_RICE_STROKE_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        columnX = (work->mStrokeCount << 4) + 0x60;
        startX = touch->mX;
        if (startX < columnX - 0x18) {
            return;
        }
        if (startX > columnX + 0x18) {
            return;
        }
        startY = touch->mY;
        if (startY > 0x30) {
            return;
        }
        if (startY < 0x20) {
            return;
        }
        work->mGuideTask->mState = SUSHI_RICE_GUIDE_HIDE;
        work->mStrokeState = SUSHI_RICE_STROKE_DRAGGING;
        work->mLastTouchY = touch->mY;
        return;
    }
    if (strokeState == SUSHI_RICE_STROKE_DRAGGING) {
        if (touch->mTouch != 1) {
            work->mStrokeState = SUSHI_RICE_STROKE_IDLE;
            work->mGuideTask->mState = SUSHI_RICE_GUIDE_SHOW;
            return;
        }
        dragColumnX = (work->mStrokeCount << 4) + 0x60;
        dragY = touch->mY;
        if (dragY < work->mLastTouchY) {
            work->mStrokeState = SUSHI_RICE_STROKE_IDLE;
            work->mGuideTask->mState = SUSHI_RICE_GUIDE_SHOW;
            return;
        }
        dragX = touch->mX;
        if (dragX >= dragColumnX - 0x18 && dragX <= dragColumnX + 0x18) {
            if ((u32) dragY >= 0x98) {
                PlaySoundEffect(0x7d);
                work->mStrokeState = SUSHI_RICE_STROKE_DONE;
                work->mCircleAngle = 1;
            }
            work->mLastTouchY = touch->mY;
            return;
        }
        work->mStrokeState = SUSHI_RICE_STROKE_IDLE;
        work->mGuideTask->mState = SUSHI_RICE_GUIDE_SHOW;
        return;
    }
    work->mStateFrames = 0;
    work->mStrokeState = SUSHI_RICE_STROKE_IDLE;
    work->mCircleAngle = 0;
    FreePictureAnim(work->mFanPicture);
    StopSound(0x3e);
    SetPictureCell(work->mFanPicture, 6);
    work->mFanPicture->mAlpha = 0x10;
    work->mState = SUSHI_RICE_STATE_WAIT_BLOW;
    work->mStrokeCount = work->mStrokeCount + 1;
    if (work->mStrokeCount == 5) {
        work->mStrokeCount = 0;
        work->mRoundCount = work->mRoundCount + 1;
        if (work->mRoundCount == 4) {
            work->mState = SUSHI_RICE_STATE_FAN_OUT;
        } else {
            work->mBlowPromptPicture->mAlpha = 0x1f;
        }
        return;
    }
    work->mBlowPromptPicture->mAlpha = 0x1f;
}

void AdvanceSushiRiceFanOut(void) {
    struct SushiRiceWork *work;
    s32 frames;
    s32 offset;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        work->mFanPicture->mAlpha = 0x10;
    }
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    offset = FX_SinIdx((frames << 0xe) / 0x1e) * 0x58;
    work->mFanPicture->mX = 0x40 - offset / 0x1000;
    if (work->mStateFrames == 0x1e) {
        work->mStateFrames = 0;
        work->mState = SUSHI_RICE_STATE_DONE;
    }
}

void NopSushiRiceDone(void) {
    GetCurrentTask();
}

void SushiRicePieceInit(void) {
    struct SushiRicePieceWork *work;
    s32 index;
    s32 ringCount;
    s32 radius;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSushiRiceFiles[2], 0, -1, 0);
    work->mBackPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSushiRiceFiles[2], 1, -1, 0);
    index = work->mIndex;
    if (index >= 4) {
        index -= 4;
        ringCount = 8;
        radius = 0x20;
    } else {
        ringCount = 4;
        radius = 0x10;
    }
    work->mPicture->mX = radius * FX_SinIdx((u16) ((index << 0x10) / ringCount)) / 0x1000 + 0x80;
    work->mPicture->mY = radius * FX_CosIdx((u16) ((index << 0x10) / ringCount)) / 0x1000 + 0x60;
    work->mPicture->mPriority = 0x28;
    work->mBackPicture->mX = work->mPicture->mX;
    work->mBackPicture->mY = work->mPicture->mY;
    work->mBackPicture->mPriority = 0x32;
    work->mUpdateCallback = AdvanceSushiRicePieceWaitCircle;
}

void AdvanceSushiRicePieceWaitCircle(void) {
    struct SushiRicePieceWork *work;
    struct Picture *picture;

    work = GetCurrentTask();
    picture = work->mPicture;
    if (0x10000 - FX_Atan2Idx(picture->mY - 0x60, picture->mX - 0x80) > work->mRiceWork->mCircleAngle) {
        return;
    }
    SetPictureCell(work->mPicture, 3);
    SetPictureCell(work->mBackPicture, 4);
    work->mUpdateCallback = AdvanceSushiRicePieceWaitStroke;
}

void AdvanceSushiRicePieceWaitStroke(void) {
    struct SushiRicePieceWork *work;
    BOOL reached;
    struct SushiRiceWork *riceWork;
    s32 column;
    s32 secondIndex;
    s32 thirdIndex;
    s32 fourthIndex;

    work = GetCurrentTask();
    riceWork = work->mRiceWork;
    reached = FALSE;
    if (riceWork->mState < SUSHI_RICE_STATE_STROKE) {
        return;
    }
    if (riceWork->mCircleAngle == 0) {
        return;
    }
    column = riceWork->mStrokeCount;
    switch (column) {
        case 0:
            if (work->mIndex == 0xa) {
                reached = TRUE;
            }
            break;
        case 1:
            secondIndex = work->mIndex;
            if (secondIndex == 9 || secondIndex == 3 || secondIndex == 0xb) {
                reached = TRUE;
            }
            break;
        case 2:
            thirdIndex = work->mIndex;
            if (thirdIndex == 8 || thirdIndex == 2 || thirdIndex == 0 || thirdIndex == 4) {
                reached = TRUE;
            }
            break;
        case 3:
            fourthIndex = work->mIndex;
            if (fourthIndex == 7 || fourthIndex == 1 || fourthIndex == 5) {
                reached = TRUE;
            }
            break;
        case 4:
            if (work->mIndex == 6) {
                reached = TRUE;
            }
            break;
    }
    if (reached == FALSE) {
        return;
    }
    SetPictureCell(work->mPicture, riceWork->mRoundCount * 3 + 6);
    SetPictureCell(work->mBackPicture, work->mRiceWork->mRoundCount * 3 + 7);
    work->mUpdateCallback = AdvanceSushiRicePieceWaitStroke;
}

void SushiRiceGuideInit(void) {
    struct SushiRiceGuideWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSushiRiceFiles[0], 7, -1, 0);
    work->mPicture->mX = 0x60;
    work->mPicture->mY = 0x60;
    work->mPicture->mAlpha = 0;
    work->mState = SUSHI_RICE_GUIDE_HIDDEN;
    work->mUpdateCallback = AdvanceSushiRiceGuide;
}

void AdvanceSushiRiceGuide(void) {
    struct SushiRiceGuideWork *work;
    s32 state;
    s32 phase;
    s32 alpha;

    work = GetCurrentTask();
    state = work->mState;
    if (state != SUSHI_RICE_GUIDE_BLINK) {
        if (state == SUSHI_RICE_GUIDE_HIDE) {
            work->mPicture->mAlpha = 0;
            work->mState = SUSHI_RICE_GUIDE_HIDDEN;
            return;
        }
        if (state == SUSHI_RICE_GUIDE_SHOW) {
            work->mBlinkFrames = 0;
            work->mState = SUSHI_RICE_GUIDE_BLINK;
            return;
        }
        if (state < SUSHI_RICE_GUIDE_FIRST_COLUMN) {
            return;
        }
        work->mPicture->mX = (state - SUSHI_RICE_GUIDE_FIRST_COLUMN << 4) + 0x60;
        work->mBlinkFrames = 0;
        work->mState = SUSHI_RICE_GUIDE_BLINK;
        return;
    }
    work->mBlinkFrames = work->mBlinkFrames + 1;
    if (work->mBlinkFrames >= 0x20) {
        work->mBlinkFrames = 0;
    }
    phase = work->mBlinkFrames << 0xf;
    alpha = FX_SinIdx(phase / 32) * 0x1f;
    work->mPicture->mAlpha = alpha / 0x1000;
}

void AdvanceSushiRiceButtonShow(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    ShowButton(0, &gSushiRiceFiles[0], 0xe0, 0x20, 4);
    *updateCallback = AdvanceSushiRiceButtonWait;
}

void AdvanceSushiRiceButtonWait(void) {
    struct SushiRiceButtonWork *work;

    work = GetCurrentTask();
    if (GetClockState() == CLOCK_STOPPED) {
        return;
    }
    if (GetAndClosePressedButton() != 0) {
        return;
    }
    PlaySoundEffect(0x40);
    ((struct SushiRiceCirclerWork *) AddTask(SushiRiceCirclerInit, 0x11))->mRiceWork = work->mRiceWork;
    work->mRemoveRequested = TRUE;
}

void SushiRiceCirclerInit(void) {
    struct SushiRiceCirclerWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSushiRiceFiles[1], 0, 0, 0);
    work->mPicture->mX = 0xd0;
    work->mPicture->mY = 0x60;
    work->mUpdateCallback = AdvanceSushiRiceCircler;
}

// Moves a picture once round a circle in 120 frames; the pieces watch its angle.
void AdvanceSushiRiceCircler(void) {
    struct SushiRiceCirclerWork *work;
    s32 frames;
    s32 offsetX;
    s32 offsetY;

    work = GetCurrentTask();
    work->mTurnFrames = work->mTurnFrames + 1;
    frames = work->mTurnFrames;
    work->mRiceWork->mCircleAngle = (frames << 0x10) / 0x78;
    offsetX = FX_CosIdx((u16) work->mRiceWork->mCircleAngle) * 0x30;
    work->mPicture->mX = offsetX / 0x1000 + 0xa0;
    offsetY = FX_SinIdx((u16) work->mRiceWork->mCircleAngle) * 0x30;
    work->mPicture->mY = 0x60 - offsetY / 0x1000;
    if (work->mTurnFrames != 0x78) {
        return;
    }
    StopSound(0x40);
    work->mRiceWork->mStrokeCount = 1;
    FreePictureAndClearPointer(&work->mPicture);
    work->mRemoveRequested = TRUE;
}
