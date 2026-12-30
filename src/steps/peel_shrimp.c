#include "steps/peel_shrimp.h"
#include "fixed_arctangent.h"
#include "steps/spring_roll.h"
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
#include "steps/peel_potato.h"
#include "steps/fold_dumpling.h"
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
#include "steps/chop.h"
#include "steps/cut_squid.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/slice.h"

void (*gPeelShrimpStateFuncs[6])(void) = {AdvancePeelShrimpWiggleOff, AdvancePeelShrimpPullPiece,
                                          AdvancePeelShrimpPullPiece, AdvancePeelShrimpPullPiece,
                                          AdvancePeelShrimpPullPiece, AdvancePeelShrimpPullRight};
// The picture files of this step:
// 0: Sp10
// 1: Sp00
// 2: Font
struct PictureFiles gPeelShrimpFiles[3];

void PeelShrimpInit(void) {
    struct SceneTask *task;
    struct CookingState *cooking;

    task = GetCurrentTask();
    cooking = GetCooking();
    gPeelShrimpNextScene = NULL;
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        cooking->mStage.mStageCount = 0xa;
        gPeelShrimpVariant = 0;
    } else {
        gPeelShrimpVariant = cooking->mStepVariant;
    }
    PeelShrimpLoadScreen();
    PeelShrimpLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(PeelShrimpStart, 0x10);
    task->mUpdateCallback = PeelShrimpUpdate;
    task->mExitCallback = PeelShrimpExit;
    SetDisplaysOn(1);
}

void PeelShrimpUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gPeelShrimpNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gPeelShrimpNextScene = NULL;
    }
}

void PeelShrimpExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    PeelShrimpRelease();
}

s32 PeelShrimpLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_a00b.NCGR", 0, "data/com/bg/MG_bg01_a00b.NSCR"}, 0, 2, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 2, "data/com/bg/MG_bg01_a00b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                     (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0xc, 0, 0);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void PeelShrimpLoad(void) {
    struct PictureFileNames names[2] = {
        {{0, 0, "data/yama/sp/MG040_sp10.NCBR", "data/yama/sp/MG040_sp10.NCER", "data/yama/sp/MG040_sp10.NANR",
          "data/yama/sp/MG040_sp10.NCLR"}},
        {{0, 0, "data/yama/sp/MG040_sp00.NCBR", "data/yama/sp/MG040_sp00.NCER", "data/yama/sp/MG040_sp00.NANR",
          "data/yama/sp/MG040_sp00.NCLR"}},
    };

    names[0].mSource.mNcbrName[0x16] = gPeelShrimpVariant + 0x30;
    names[0].mSource.mCellsName[0x16] = gPeelShrimpVariant + 0x30;
    names[0].mSource.mCellAnimsName[0x16] = gPeelShrimpVariant + 0x30;
    names[0].mSource.mPaletteName[0x16] = gPeelShrimpVariant + 0x30;
    LoadPictureFiles(&names[0], &gPeelShrimpFiles[0]);
    LoadPictureFiles(&names[1], &gPeelShrimpFiles[1]);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gPeelShrimpFiles[2]);
}

void PeelShrimpRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gPeelShrimpFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 3);
}

void PeelShrimpStart(void) {
    struct PeelShrimpWork *work;
    s32 roundCount;

    work = GetCurrentTask();
    PrintStepTitle(&gPeelShrimpFiles[2]);
    AddTask(InitClock, 0x15);
    if (GetCooking()->mCookMode == COOK_MODE_SINGLE_STEP) {
        SetClockFrameCount(0xe10);
    } else {
        SetClockFrameCount(0x834);
    }
    roundCount = gPeelShrimpVariant == 0 ? 5 : 0xa;
    work->mRoundCount = roundCount;
    ShowPieceCounter(0x28, work->mRoundCount);
    PeelShrimpCreatePictures();
    work->mUpdateCallback = PeelShrimpWaitStart;
}

void PeelShrimpCreatePictures(void) {
    struct PeelShrimpWork *work = GetCurrentTask();
    s16 i;
    s16 count;
    s16 priorities[7] = {0x1e, 0xa, 0x1a, 0x14, 0x1b, 0x19, 0x1a};

    FreePicturesWithFlags(0x1000);
    count = gPeelShrimpVariant == 0 ? 7 : 2;
    for (i = 0; i < count; i++) {
        work->mPictures[i] = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelShrimpFiles[0], i, -1, 0x1082);
        work->mPictures[i]->mX = 0x80;
        work->mPictures[i]->mY = 0x60;
        work->mPictures[i]->mPriority = priorities[i];
    }
}

void PeelShrimpWaitStart(void) {
    struct PeelShrimpWork *work;

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    work->mGuideTask = (struct GuideWork *) AddTask(PeelShrimpGuideInit, 0x15);
    work->mUpdateCallback = PeelShrimpPlay;
}

void AdvancePeelShrimpSlideIn(void) {
    struct PeelShrimpWork *work;
    s16 i;
    s16 count;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        PeelShrimpCreatePictures();
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStateFrames <= 0x1e) {
        count = gPeelShrimpVariant == 0 ? 7 : 2;
        for (i = 0; i < count; i++) {
            work->mPictures[i]->mX = (FX_CosIdx((work->mStateFrames << 0xe) / 0x1e) << 8) / 0x1000 + 0x80;
            work->mPictures[i]->mY = (-FX_SinIdx((work->mStateFrames << 0xf) / 0x1e) << 6) / 0x1000 + 0x60;
        }
        return;
    }
    work->mGuideTask = (struct GuideWork *) AddTask(PeelShrimpGuideInit, 0x15);
    work->mStateFrames = 0;
    work->mUpdateCallback = PeelShrimpPlay;
}

void PeelShrimpPlay(void) {
    struct PeelShrimpWork *work;

    work = GetCurrentTask();
    gPeelShrimpStateFuncs[work->mState]();
    if (work->mState == PEEL_SHRIMP_STATE_SLIDE_OUT) {
        work->mUpdateCallback = AdvancePeelShrimpSlideOut;
        return;
    }
    if (work->mStep >= PEEL_SHRIMP_STEP_OFF) {
        return;
    }
    if (GetClockState() != CLOCK_TIME_UP) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = PeelShrimpWaitEnd;
}

void AdvancePeelShrimpSlideOut(void) {
    struct PeelShrimpWork *work;
    s32 frames;
    s32 offsetX;
    s32 waveFrames;
    s32 offsetY;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    if (frames <= 0x1e) {
        offsetX = FX_CosIdx((frames << 0xe) / 0x1e) << 8;
        work->mPictures[0]->mX = offsetX / 0x1000 - 0x80;
        waveFrames = work->mStateFrames;
        offsetY = -FX_SinIdx((waveFrames << 0xf) / 0x1e) << 6;
        work->mPictures[0]->mY = offsetY / 0x1000 + 0x60;
        if (gPeelShrimpVariant != 0) {
            return;
        }
        work->mPictures[6]->mX = work->mPictures[0]->mX;
        work->mPictures[6]->mY = work->mPictures[0]->mY;
        return;
    }
    work->mStateFrames = 0;
    work->mGuideTask->mRemoveRequested = TRUE;
    IncrementPieceCounter();
    work->mDoneCount = work->mDoneCount + 1;
    if (work->mDoneCount < work->mRoundCount || GetCooking()->mCookMode == COOK_MODE_SINGLE_STEP) {
        work->mState = PEEL_SHRIMP_STATE_WIGGLE_OFF;
        work->mUpdateCallback = AdvancePeelShrimpSlideIn;
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = PeelShrimpWaitEnd;
}

void (*gPeelShrimpNextScene)();
s32 gPeelShrimpVariant;

void PeelShrimpWaitEnd(void) {
    struct PeelShrimpWork *work;
    struct CookingState *cooking;
    s32 roundCount;
    s32 doneCount;
    s32 eightfold;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mStateFrames == 0) {
        if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
            cooking->mStage.mPoints = work->mDoneCount;
            cooking->mStage.mOutcome = STAGE_OUTCOME_CLEARED;
            RecordStepResult(STEP_RESULT_GOOD);
        } else {
            roundCount = work->mRoundCount;
            doneCount = work->mDoneCount;
            if (doneCount == roundCount) {
                RecordStepResult(STEP_RESULT_GOOD);
            } else {
                eightfold = roundCount << 3;
                if (doneCount >= eightfold / 0xa) {
                    RecordStepResult(STEP_RESULT_FAIR);
                } else {
                    RecordStepResult(STEP_RESULT_POOR);
                }
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gPeelShrimpNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void AdvancePeelShrimpWiggleOff(void) {
    struct PeelShrimpWork *work;
    s32 step;
    struct TouchState *touch;
    s32 angle;
    s32 angleSum;
    s32 turned;
    struct Picture *centerPicture;
    struct Picture *offsetPicture;
    struct Picture *heldPicture;
    s32 fade;

    work = GetCurrentTask();
    touch = GetTouch();
    step = work->mStep;
    if (step == PEEL_SHRIMP_STEP_IDLE) {
        if (IsPictureDown(work->mPictures[1], 0) == 0) {
            return;
        }
        work->mStep = PEEL_SHRIMP_STEP_HELD;
        work->mPrevAngle = PeelShrimpComputeAngle(touch->mX - 0x80, touch->mY - 0x60);
        work->mPictures[1]->mX = 0x7c;
        work->mGuideTask->mState = PEEL_SHRIMP_GUIDE_HIDE;
        return;
    }
    if (step == PEEL_SHRIMP_STEP_HELD) {
        if (touch->mTouch == 1) {
            angle = PeelShrimpComputeAngle(touch->mX - 0x80, touch->mY - 0x60);
            work->mPictures[1]->mAngle = angle;
            angleSum = work->mAngleSum;
            turned = work->mPrevAngle - angle;
            if (turned < 0) {
                turned = -turned;
            }
            work->mAngleSum = angleSum + turned;
            if (turned > 0x1999) {
                PlaySoundEffect(0x71);
            }
            if (work->mAngleSum >= 0xa0000) {
                work->mAngleSum = 0;
                work->mPictures[1]->mAngle = 0;
                work->mStep = PEEL_SHRIMP_STEP_OFF;
                PlaySoundEffect(0x72);
                if (gPeelShrimpVariant == 1) {
                    SetPictureCell(work->mPictures[1], 3);
                    SetPictureCell(work->mPictures[0], 2);
                    centerPicture =
                        CreatePicture(PICTURE_KIND_3D_CELL, &gPeelShrimpFiles[0], 0, 0, PICTURE_FREE_AT_END);
                    centerPicture->mX = 0x80;
                    centerPicture->mY = 0x60;
                } else {
                    offsetPicture =
                        CreatePicture(PICTURE_KIND_3D_CELL, &gPeelShrimpFiles[0], 0, 0, PICTURE_FREE_AT_END);
                    offsetPicture->mX = 0x78;
                    offsetPicture->mY = 0x60;
                }
            }
            work->mPrevAngle = angle;
            return;
        }
        work->mPictures[1]->mX = 0x80;
        work->mPictures[1]->mAngle = 0;
        work->mStep = PEEL_SHRIMP_STEP_IDLE;
        work->mGuideTask->mState = PEEL_SHRIMP_GUIDE_SHOW;
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    heldPicture = work->mPictures[1];
    heldPicture->mX = heldPicture->mX - 2;
    fade = work->mStateFrames * 0x1f;
    work->mPictures[1]->mAlpha = 0x1f - fade / 0x20;
    if (work->mStateFrames != 0x20) {
        return;
    }
    work->mStep = PEEL_SHRIMP_STEP_IDLE;
    work->mStateFrames = 0;
    if (gPeelShrimpVariant != 0) {
        work->mState = PEEL_SHRIMP_STATE_SLIDE_OUT;
        return;
    }
    work->mState = work->mState + 1;
    work->mGuideTask->mState = PEEL_SHRIMP_GUIDE_FIRST_PIECE;
}

s32 PeelShrimpComputeAngle(s32 x, s32 y) {
    u32 angle;
    u16 clamped;

    angle = FX_Atan2Idx(y, x);
    if (angle < 0x7800) {
        return 0xf800;
    }
    if (angle > 0x8800) {
        clamped = 0x800;
    } else {
        clamped = angle + 0x8000;
    }
    return clamped;
}

void AdvancePeelShrimpPullPiece(void) {
    struct PeelShrimpWork *work;
    s32 state;
    s32 step;
    struct TouchState *touch;
    s32 piece;
    s32 fade;
    s32 nextState;

    work = GetCurrentTask();
    touch = GetTouch();
    state = work->mState;
    step = work->mStep;
    piece = state + 1;
    if (step == PEEL_SHRIMP_STEP_IDLE) {
        if (IsPicturePressed(work->mPictures[piece], 0) == 0) {
            return;
        }
        work->mStep = PEEL_SHRIMP_STEP_HELD;
        work->mGrabY = touch->mY;
        if ((work->mState & 1) == 1) {
            work->mPictures[piece]->mY = 0x62;
        } else {
            work->mPictures[piece]->mY = 0x5c;
        }
        work->mGuideTask->mState = PEEL_SHRIMP_GUIDE_HIDE;
        return;
    }
    if (step == PEEL_SHRIMP_STEP_HELD) {
        if (touch->mTouch == 1) {
            if ((state & 1) == 1) {
                if (touch->mY - work->mGrabY <= 0x18) {
                    return;
                }
                PlaySoundEffect(0x72);
                work->mStep = PEEL_SHRIMP_STEP_OFF;
                return;
            }
            if (work->mGrabY - touch->mY <= 0x18) {
                return;
            }
            PlaySoundEffect(0x72);
            work->mStep = PEEL_SHRIMP_STEP_OFF;
            return;
        }
        work->mPictures[piece]->mY = 0x60;
        work->mStep = PEEL_SHRIMP_STEP_IDLE;
        work->mGuideTask->mState = PEEL_SHRIMP_GUIDE_SHOW;
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    if ((work->mState & 1) == 1) {
        work->mPictures[piece]->mY += 2;
    } else {
        work->mPictures[piece]->mY -= 2;
    }
    fade = work->mStateFrames * 0x1f;
    work->mPictures[piece]->mAlpha = 0x1f - fade / 0x20;
    if (work->mStateFrames != 0x20) {
        return;
    }
    work->mStep = PEEL_SHRIMP_STEP_IDLE;
    work->mStateFrames = 0;
    work->mState = work->mState + 1;
    nextState = work->mState;
    if (nextState != PEEL_SHRIMP_STATE_SLIDE_OUT) {
        work->mGuideTask->mState = nextState + 3;
    }
}

// Entry 5 of the state table: not reached, play leaves the table once the state is 5.
void AdvancePeelShrimpPullRight(void) {
    struct PeelShrimpWork *work;
    struct TouchState *touch;
    s32 step;
    u16 angle;
    s32 fade;

    work = GetCurrentTask();
    touch = GetTouch();
    step = work->mStep;
    if (step == PEEL_SHRIMP_STEP_IDLE) {
        if (IsPicturePressed(work->mPictures[6], 0) == 0) {
            return;
        }
        work->mStep = PEEL_SHRIMP_STEP_HELD;
        work->mGrabX = touch->mX;
        work->mPictures[6]->mX = 0x84;
        return;
    }
    if (step == PEEL_SHRIMP_STEP_HELD) {
        if (touch->mTouch == 1) {
            angle = FX_Atan2Idx(touch->mY - 0x60, touch->mX - 0x80) + 0x4000;
            if (angle < 0x3800) {
                work->mPictures[6]->mAngle = 0xf800;
            } else if (angle > 0x4800) {
                work->mPictures[6]->mAngle = 0x800;
            } else {
                work->mPictures[6]->mAngle = angle - 0x4000;
            }
            if (touch->mX <= work->mGrabX) {
                return;
            }
            if (touch->mX - work->mGrabX <= 0x18) {
                return;
            }
            if (angle >= 0x3800 && angle <= 0x4800) {
                work->mPictures[6]->mAngle = 0;
                work->mStep = PEEL_SHRIMP_STEP_OFF;
                return;
            }
            work->mPrevAngle = angle;
            work->mStep = PEEL_SHRIMP_STEP_OFF_ANGLED;
            return;
        }
        work->mPictures[6]->mX = 0x80;
        work->mPictures[6]->mY = 0x60;
        work->mPictures[6]->mAngle = 0;
        work->mStep = PEEL_SHRIMP_STEP_IDLE;
        return;
    }
    if (step == PEEL_SHRIMP_STEP_OFF) {
        work->mStateFrames++;
        work->mPictures[6]->mX += 2;
        fade = work->mStateFrames * 0x1f;
        work->mPictures[6]->mAlpha = 0x1f - fade / 0x20;
    } else if (step == PEEL_SHRIMP_STEP_OFF_ANGLED) {
        work->mStateFrames++;
        work->mPictures[6]->mX = work->mStateFrames * FX_SinIdx(work->mPrevAngle) * 2 / 0x1000 + 0x80;
        work->mPictures[6]->mY = work->mStateFrames * -FX_CosIdx(work->mPrevAngle) * 2 / 0x1000 + 0x60;
        fade = work->mStateFrames * 0x1f;
        work->mPictures[6]->mAlpha = 0x1f - fade / 0x20;
    }
    if (work->mStateFrames == 0x20) {
        work->mStep = PEEL_SHRIMP_STEP_IDLE;
        work->mStateFrames = 0;
    }
}

void PeelShrimpGuideInit(void) {
    struct GuideWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelShrimpFiles[1], 0, 0, 0);
    work->mPicture->mX = 0x60;
    work->mPicture->mY = 0x60;
    work->mPicture->mAlpha = 0;
    work->mExitCallback = PeelShrimpGuideExit;
    work->mUpdateCallback = AdvancePeelShrimpGuide;
}

void AdvancePeelShrimpGuide(void) {
    struct GuideWork *work;
    s32 state;
    s32 angle;
    s32 alpha;

    work = GetCurrentTask();
    state = work->mState;
    if (state > PEEL_SHRIMP_GUIDE_BLINK) {
        if (state == PEEL_SHRIMP_GUIDE_HIDE) {
            work->mPicture->mAlpha = 0;
            work->mState = work->mState + 1;
            return;
        }
        if (state == PEEL_SHRIMP_GUIDE_SHOW) {
            work->mBlinkFrames = 0;
            work->mState = PEEL_SHRIMP_GUIDE_BLINK;
            return;
        }
        if (state < PEEL_SHRIMP_GUIDE_FIRST_PIECE) {
            return;
        }
        if ((state & 1) == 0) {
            FreePictureAnim(work->mPicture);
            SetPictureCell(work->mPicture, 1);
            work->mPicture->mY = 0x80;
        } else {
            FreePictureAnim(work->mPicture);
            SetPictureCell(work->mPicture, 0);
            work->mPicture->mY = 0x48;
        }
        if (work->mState < PEEL_SHRIMP_GUIDE_THIRD_PIECE) {
            work->mPicture->mX = 0x80;
        } else {
            work->mPicture->mX = 0x98;
        }
        work->mBlinkFrames = 0;
        work->mState = PEEL_SHRIMP_GUIDE_BLINK;
        return;
    }
    work->mBlinkFrames = work->mBlinkFrames + 1;
    if (work->mBlinkFrames >= 0x20) {
        work->mBlinkFrames = 0;
    }
    angle = work->mBlinkFrames << 0xf;
    alpha = FX_SinIdx(angle / 32) * 0x1f;
    work->mPicture->mAlpha = alpha / 0x1000;
}

void PeelShrimpGuideExit(struct GuideWork *work) {
    FreePictureAndClearPointer(&work->mPicture);
}
