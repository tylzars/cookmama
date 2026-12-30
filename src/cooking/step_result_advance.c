#include "cooking/step_result_advance.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/step_select.h"
#include "menu/title_menu_and_step_intro.h"
#include "graphics/text_table.h"
#include "cooking/step_result.h"
#include "graphics/picture.h"
#include "graphics/text.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "system/touch.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "registers.h"

#define RESULT_SCREEN_START 0
#define RESULT_SCREEN_FADE (-1)
#define RESULT_SCREEN_CREATE 1
#define RESULT_SCREEN_WAIT_LEAD_IN 2
#define RESULT_SCREEN_POP_IN 3
#define RESULT_SCREEN_HOLD 4
#define RESULT_SCREEN_SHOWN 0x63
#define RESULT_SCREEN_LEAVE 0xc7

void AdvanceStepResult(void) {
    struct TouchPoint *touch;
    struct CookingState *cooking;
    struct StepResultWork *work;
    s32 state;
    s32 frame;
    s32 layers;
    s32 cell;
    s32 popFrame;
    struct Picture *settlingPicture;
    struct Picture *fullPicture;
    struct Picture *cellPicture;
    struct Picture *growingPicture;
    struct Picture *raisedPicture;
    struct Picture *shrinkingPicture;
    struct Picture *smallPicture;
    struct Picture *loweredPicture;
    struct Picture *enlargingPicture;
    struct Picture *bigPicture;
    s32 cookMode;

    touch = GetPressedTouch();
    cooking = GetCooking();
    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case RESULT_SCREEN_START:
            frame = work->mStateFrames;
            if (frame == 0) {
                SetClockState(CLOCK_STOPPED);
                work->mExitCallback = StepResultExit;
                StopMusic();
            } else if (frame == 0x1b) {
                StopSound(-1);
            } else if (frame == 0x1c) {
                PlaySoundEffect(0x11);
            }
            work->mStateFrames++;
            if (work->mStateFrames <= 0x1e) {
                return;
            }
            PlayMusic(8);
            SetMusicVolume(work->mMusicVolume);
            PauseMusic(TRUE);
            work->mStateFrames = 0;
            work->mState = RESULT_SCREEN_FADE;
            SetPictureAnimsPaused(PICTURE_KIND_SUB, TRUE);
            break;
        case RESULT_SCREEN_FADE:
            work->mFirstWeight = 0xf - work->mStateFrames;
            work->mSecondWeight = work->mStateFrames;
            ClampS32(&work->mFirstWeight, 0, 0xf);
            ClampS32(&work->mSecondWeight, 0, 0xf);
            G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0, 0xe, work->mFirstWeight, work->mSecondWeight);
            work->mStateFrames += 2;
            if (work->mFirstWeight != 0) {
                return;
            }
            if (work->mSecondWeight != 0xf) {
                return;
            }
            SetSubPicturesHidden(TRUE);
            FreeCookUPictures();
            work->mStateFrames = 0;
            work->mState = RESULT_SCREEN_CREATE;
            break;
        case RESULT_SCREEN_CREATE:
            StepResultLoad();
            CreateStepResultPictures(work);
            work->mState++;
            if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
                if (cooking->mStage.mOutcome != STAGE_OUTCOME_NEXT) {
                    if (cooking->mGoalWithoutRecord != 0) {
                        SetupTextParams(0x16);
                        CreateTextFromTable(0x16, GetFontFiles(PICTURE_TARGET_SUB));
                    } else {
                        SetupTextParams(cooking->mSteps[cooking->mStepIndex].mResult + 0x13);
                        CreateTextFromTable(cooking->mSteps[cooking->mStepIndex].mResult + 0x13,
                                            GetFontFiles(PICTURE_TARGET_SUB));
                    }
                } else {
                    SetupTextParams(0x12);
                    CreateTextFromTable(0x12, GetFontFiles(PICTURE_TARGET_SUB));
                }
            } else {
                SetupTextParams(cooking->mSteps[cooking->mStepIndex].mResult + 0xf);
                CreateTextFromTable(cooking->mSteps[cooking->mStepIndex].mResult + 0xf,
                                    GetFontFiles(PICTURE_TARGET_SUB));
            }
            PlaySoundEffect(0x14 - cooking->mSteps[cooking->mStepIndex].mResult);
            break;
        case RESULT_SCREEN_WAIT_LEAD_IN:
            if (GetPictureAnimFrame(work->mLeadInPicture) < 0xa) {
                if (cooking->mCookMode != COOK_MODE_SINGLE_STEP) {
                    return;
                }
                if (cooking->mStage.mOutcome != STAGE_OUTCOME_NEXT) {
                    return;
                }
            }
            work->mSparklePicture = CreatePicture(PICTURE_KIND_SUB, gStepResultFiles, -1, 2, 0);
            PlacePicture(work->mSparklePicture, 0x80, 0x60, 1);
            if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
                if (cooking->mStage.mOutcome == STAGE_OUTCOME_NEXT) {
                    work->mResultPicture = CreatePicture(
                        PICTURE_KIND_SUB, gStepResultFiles,
                        cooking->mSteps[cooking->mStepIndex].mResult != STEP_RESULT_GOOD, -1, PICTURE_SCALED);
                } else {
                    switch (cooking->mSteps[cooking->mStepIndex].mResult) {
                        case STEP_RESULT_GOOD:
                            cell = GetSingleStep(GetSingleStepIndex(cooking->mSteps[cooking->mStepIndex].mStepId))
                                               ->mRecordKind == RECORD_KIND_STAGES
                                       ? 3
                                       : 4;
                            break;
                        case STEP_RESULT_FAIR:
                            cell = cooking->mGoalWithoutRecord != 0 ? 1 : 5;
                            break;
                        case STEP_RESULT_POOR:
                            cell = 6;
                            break;
                    }
                    work->mResultPicture = CreatePicture(PICTURE_KIND_SUB, gStepResultFiles, cell, -1, PICTURE_SCALED);
                }
            } else {
                work->mResultPicture = CreatePicture(PICTURE_KIND_SUB, gStepResultFiles,
                                                     cooking->mSteps[cooking->mStepIndex].mResult, -1, PICTURE_SCALED);
            }
            PlacePicture(work->mResultPicture, 0x80, 0x60, 1);
            work->mResultPicture->mScaleY = 0;
            work->mState = RESULT_SCREEN_POP_IN;
            layers = (reg_GXS_DB_DISPCNT & 0x1f00) >> 8;
            reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~DISPLAY_PLANES_MASK) | ((layers & ~4) << 8);
            reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 2;
            work->mOj01Picture = CreatePicture(PICTURE_KIND_SUB, &gStepResultFiles[1], -1, 0, 0);
            PlacePicture(work->mOj01Picture, 0x80, 0x60, 0);
            break;
        case RESULT_SCREEN_POP_IN:
            work->mStateFrames++;
            popFrame = work->mStateFrames;
            if (popFrame <= 9) {
                growingPicture = work->mResultPicture;
                growingPicture->mScaleY += 0x200;
            } else if (popFrame <= 0xb) {
                settlingPicture = work->mResultPicture;
                settlingPicture->mScaleY -= 0x100;
            } else {
                work->mResultPicture->mScaleY = 0x1000;
                fullPicture = work->mResultPicture;
                fullPicture->mScaleX = fullPicture->mScaleY;
                work->mStateFrames = 0;
                work->mState = RESULT_SCREEN_SHOWN;
                cellPicture = work->mResultAnimPicture;
                SetPictureAnim(cellPicture, cellPicture->mImageIndex + 3);
                PauseMusic(FALSE);
            }
            if (IsPictureAnimFinished(work->mOj01Picture) == 0) {
                return;
            }
            SetPictureAnim(work->mOj01Picture, 1);
            break;
        case RESULT_SCREEN_HOLD:
            work->mStateFrames++;
            if (work->mStateFrames >= 9) {
                work->mStateFrames = 0;
                work->mState = RESULT_SCREEN_SHOWN;
            }
            if (IsPictureAnimFinished(work->mOj01Picture) == 0) {
                return;
            }
            SetPictureAnim(work->mOj01Picture, 1);
            break;
        case RESULT_SCREEN_SHOWN:
            work->mMusicVolume += 4;
            ClampS32(&work->mMusicVolume, 0, 0x7f);
            SetMusicVolume(work->mMusicVolume);
            if (work->mStateFrames == 8) {
                switch (cooking->mSteps[cooking->mStepIndex].mResult) {
                    case STEP_RESULT_GOOD:
                        SetMusicTempoRatio(0x100);
                        break;
                    case STEP_RESULT_FAIR:
                        SetMusicTempoRatio(0xc0);
                        break;
                    case STEP_RESULT_POOR:
                        SetMusicTempoRatio(0x80);
                        break;
                }
            }
            if (work->mShrinking != 0) {
                raisedPicture = work->mResultPicture;
                raisedPicture->mY = raisedPicture->mY - 1;
                shrinkingPicture = work->mResultPicture;
                shrinkingPicture->mScaleY -= 0x40;
                smallPicture = work->mResultPicture;
                if (smallPicture->mScaleX < 0xf40 || smallPicture->mScaleY < 0xf40) {
                    work->mShrinking = work->mShrinking == 0;
                    work->mScaleTurnCount++;
                }
            } else {
                loweredPicture = work->mResultPicture;
                loweredPicture->mY = loweredPicture->mY + 1;
                enlargingPicture = work->mResultPicture;
                enlargingPicture->mScaleY += 0x40;
                bigPicture = work->mResultPicture;
                if (bigPicture->mScaleX > 0x10c0 || bigPicture->mScaleY > 0x10c0) {
                    work->mShrinking = work->mShrinking == 0;
                    work->mScaleTurnCount++;
                }
            }
            if (IsPictureAnimFinished(work->mOj01Picture) != 0) {
                SetPictureAnim(work->mOj01Picture, 1);
            }
            work->mStateFrames++;
            if (work->mStateFrames >= 0x12c) {
                cooking->mStepStatus = STEP_STATUS_DONE;
            }
            if (touch->mPressed == 1 && work->mStateFrames >= 0x3c) {
                cooking->mStepStatus = STEP_STATUS_DONE;
            }
            if (cooking->mStepStatus != STEP_STATUS_DONE) {
                return;
            }
            SetMusicVolume(0x7f);
            cookMode = cooking->mCookMode;
            if (cookMode == COOK_MODE_RECIPE || cookMode == COOK_MODE_MIX) {
                if (cooking->mStepIndex != cooking->mStepCount - 1) {
                    StopMusic();
                }
            } else {
                StopMusic();
            }
            PlaySoundEffect(2);
            work->mState = RESULT_SCREEN_LEAVE;
            break;
    }
}
