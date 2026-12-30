#include "steps/weigh_meat.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "formatted_print_and_word_locking.h"
#include "file_path_and_open_close_commands.h"
#include "fixed_arctangent.h"
#include "system/task_and_memory_block.h"
#include "wireless/wireless_session.h"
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
#include "steps/remove_foam.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "system/touch.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "registers.h"
#include "menu/step_select.h"
#include "steps/charcoal_grill.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "system/memory_and_string_wrappers.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/slice.h"

// The picture files of this step:
// 0: Sp00
// 1: Sp10
// 2: Ksp02
// 3: Font
struct PictureFiles gWeighMeatFiles[4];

char gWeighMeatText[64];

void WeighMeatInit(void) {
    struct SceneTask *task;
    struct CookingState *cooking;

    task = GetCurrentTask();
    cooking = GetCooking();
    gWeighMeatNextScene = NULL;
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        cooking->mStage.mStageCount = 3;
    }
    WeighMeatLoadScreen();
    WeighMeatLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(WeighMeatStart, 0x10);
    task->mUpdateCallback = WeighMeatUpdate;
    task->mExitCallback = WeighMeatExit;
    SetDisplaysOn(1);
}

void WeighMeatUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gWeighMeatNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gWeighMeatNextScene = NULL;
    }
}

void WeighMeatExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    WeighMeatRelease();
}

s32 WeighMeatLoadScreen(void) {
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
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0xc, 0, 0);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void WeighMeatLoad(void) {
    struct PictureFileNames names[3] = {
        {{0, 0, "data/yama/sp/MG035_sp00.NCBR", "data/yama/sp/MG035_sp00.NCER", NULL, "data/yama/sp/MG035_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG035_sp10.NCBR", "data/yama/sp/MG035_sp10.NCER", NULL, "data/yama/sp/MG035_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_b_ksp02.NCBR", "data/com/obj/MG_b_ksp02.NCER", NULL, "data/com/obj/MG_b_ksp02.NCLR"}},
    };

    LoadPictureFiles(&names[0], &gWeighMeatFiles[0]);
    LoadPictureFiles(&names[1], &gWeighMeatFiles[1]);
    LoadPictureFiles(&names[2], &gWeighMeatFiles[2]);
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(FONT_SCREEN_SUB, &gWeighMeatFiles[3]);
    InitBubble(&gWeighMeatFiles[3]);
}

void (*gWeighMeatNextScene)() = NULL;

void WeighMeatRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gWeighMeatFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void WeighMeatStart(void) {
    struct WeighMeatWork *work;
    struct CookingState *cooking;
    struct RandomState *state;
    struct RandomState *lowState;
    struct RandomState *highState;
    s32 i;
    struct WeighMeatPieceWork *piece;

    work = GetCurrentTask();
    cooking = GetCooking();
    PrintStepTitle(&gWeighMeatFiles[3]);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0x708);
    work->mTargetWeight = 0x12c;
    state = GetRandomState();
    state->mValue = state->mMultiplier * state->mValue + state->mIncrement;
    if ((u16) (((state->mValue >> 0x10) * 2) >> 0x10) == 0) {
        lowState = GetRandomState();
        lowState->mValue = lowState->mMultiplier * lowState->mValue + lowState->mIncrement;
        work->mTargetWeight -= (u16) (((lowState->mValue >> 0x10) * 5) >> 0x10) * 0xa;
    } else {
        highState = GetRandomState();
        highState->mValue = highState->mMultiplier * highState->mValue + highState->mIncrement;
        work->mTargetWeight = (u16) (((highState->mValue >> 0x10) * 5) >> 0x10) * 0xa + work->mTargetWeight;
    }
    work->mWeight = 0x258;
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        work->mTriesRemaining = 5 - (cooking->mStage.mStageIndex << 1);
    } else {
        work->mTriesRemaining = 5;
    }
    WeighMeatCreatePictures();
    for (i = 0; i < 0x3c; i++) {
        piece = (struct WeighMeatPieceWork *) AddTask(WeighMeatPieceInit, 0x11);
        piece->mWork = work;
        piece->mPieceIndex = i;
    }
    ((struct WeighMeatDigitWork *) AddTask(WeighMeatDigitInit, 0x12))->mWork = work;
    work->mUpdateCallback = WeighMeatWaitStart;
}

void WeighMeatCreatePictures(void) {
    struct WeighMeatWork *work;
    struct Picture *picture;

    work = GetCurrentTask();
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gWeighMeatFiles[0], 2, -1, 0);
    picture->mX = 0x80;
    picture->mY = 0x60;
    picture->mPriority = 0x1e;
    work->mScalePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gWeighMeatFiles[2], 0, -1, 0);
    work->mScalePicture->mX = 0x80;
    work->mScalePicture->mY = 0x48;
    work->mScalePicture->mPriority = 0x1d;
    work->mButtonPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gWeighMeatFiles[0], 0x22, -1, 0);
    work->mButtonPicture->mX = 0x5a;
    work->mButtonPicture->mY = 0x95;
    work->mButtonPicture->mPriority = 0x1d;
}

void WeighMeatWaitStart(void) {
    struct WeighMeatWork *work;

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    if (work->mStateFrames == 0) {
        PlaySoundEffect(0x19);
        work->mStateFrames = 1;
    }
    if (work->mPictureCount < 0x3c) {
        return;
    }
    work->mFlags = WEIGH_MEAT_FLAG_WEIGHING;
    work->mStateFrames = 0;
    work->mPictureCount = work->mStateFrames;
    work->mUpdateCallback = AdvanceWeighMeatShowTarget;
}

void AdvanceWeighMeatShowTarget(void) {
    struct WeighMeatWork *work = GetCurrentTask();
    char *onceTexts[5] = {"Measure$%s grams$", "Measure$%s grams$", "Measure$%s grams$", "Measure$%s grams$",
                          "Measure$%s grams$"};
    char *manyTexts[5] = {"Measure$%s grams$by ", "Measure$%s grams$by ", "Measure$%s grams$by ",
                          "Measure$%s grams$by ", "Measure$%s grams$by "};
    char *timesTexts[5] = {" times.", " times.", " times.", " times.", " times."};

    work->mStateFrames++;
    work->mScalePicture->mY = (FX_SinIdx((work->mStateFrames << 15) / 8) << 2) / 0x1000 + 0x48;
    if (work->mStateFrames != 8) {
        return;
    }
    work->mStateFrames = 0;
    SetClockState(CLOCK_RUNNING);
    if (work->mTriesRemaining == 1) {
        OS_SPrintf(gWeighMeatText, onceTexts[GetLanguage()], FormatPaddedNumber(work->mTargetWeight, NUMBER_PAD_NONE));
    } else {
        OS_SPrintf(gWeighMeatText, manyTexts[GetLanguage()], FormatPaddedNumber(work->mTargetWeight, NUMBER_PAD_NONE));
    }
    StrcatWrapper(gWeighMeatText, FormatPaddedNumber(work->mTriesRemaining, NUMBER_PAD_NONE));
    StrcatWrapper(gWeighMeatText, timesTexts[GetLanguage()]);
    ShowBubble(gWeighMeatText);
    work->mUpdateCallback = WeighMeatPlay;
}

void WeighMeatPlay(void) {
    struct WeighMeatWork *work;
    struct TouchPoint *pressed;
    struct TouchState *touch;
    s32 touchY;
    s32 trailY;
    s32 touchX;
    s32 trailX;
    s32 deltaY;
    s32 deltaX;
    s32 distance;
    s32 distanceSquared;
    s32 touchAngle;
    s32 cosine;
    s32 sine;
    s32 startX;
    s32 startY;
    s32 stepX;
    s32 stepY;
    s32 yajiCount;

    work = GetCurrentTask();
    pressed = GetPressedTouch();
    if (work->mStroking == FALSE) {
        if (IsPicturePressed(work->mButtonPicture, 0) != 0) {
            PlaySoundEffect(0x60);
            work->mFlags = work->mFlags ^ WEIGH_MEAT_FLAG_WEIGHT_HIDDEN;
        } else if (GetPressedTouch()->mPressed == 1) {
            work->mStateFrames = 0;
            if (work->mPictureCount != 0) {
                work->mPictureCount = 0;
                FreePicturesWithFlags(0x1000);
            }
            work->mTrailX = pressed->mX;
            work->mTrailY = pressed->mY;
            WeighMeatAddTrailPicture();
            PlaySoundEffect(0x1c);
            SetYajiState(YAJI_STATE_HIDE6);
            work->mStroking = TRUE;
            work->mYajiFrames = 2;
        } else if (work->mPictureCount != 0) {
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames == 0x1e) {
                FreePicturesWithFlags(0x1000);
                work->mPictureCount = 0;
                work->mStateFrames = 0;
            }
        } else {
            yajiCount = work->mYajiFrames;
            if (yajiCount == 0) {
                ShowYajiAnim8(0x80, 0x48);
                work->mYajiFrames = 1;
            } else if (yajiCount >= 2 && (work->mYajiFrames = yajiCount + 1) == 0xb4) {
                work->mYajiFrames = 0;
            }
        }
    } else if (work->mStroking == TRUE) {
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
                    do {
                        stepX = (s32) (u32) distance * cosine;
                        stepY = (s32) (u32) distance * sine;
                        work->mTrailX = startX + stepX / 0x1000;
                        work->mTrailY = startY + stepY / 0x1000;
                        WeighMeatAddTrailPicture();
                        if (work->mPictureCount > 0x100) {
                            work->mStroking = FALSE;
                            break;
                        }
                        distance += 2;
                    } while (distanceSquared > distance * distance);
                }
                work->mTrailX = touch->mX;
                work->mTrailY = touch->mY;
            }
        } else {
            work->mStroking = FALSE;
        }
        if (work->mStroking == FALSE) {
            StopSound(0x1c);
        }
    }
    if (GetClockState() != CLOCK_TIME_UP && work->mWeight > work->mTargetWeight && work->mTriesRemaining != 0) {
        return;
    }
    FreePicturesWithFlags(0x1000);
    work->mFlags = WEIGH_MEAT_FLAG_WEIGHING;
    work->mStateFrames = 0;
    SetClockState(CLOCK_STOPPED);
    StopSound(0x1c);
    work->mUpdateCallback = WeighMeatWaitEnd;
}

void WeighMeatWaitEnd(void) {
    struct WeighMeatWork *work;
    struct CookingState *cooking;
    s32 miss;
    s32 difference;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mStateFrames == 0) {
        if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
            cooking->mStage.mPoints = cooking->mStage.mStageIndex;
            miss = work->mTargetWeight - work->mWeight;
            if (miss < 0) {
                miss = -miss;
            }
            if (miss <= 0x14) {
                if (cooking->mStage.mStageIndex == cooking->mStage.mStageCount - 1) {
                    cooking->mStage.mOutcome = STAGE_OUTCOME_CLEARED;
                }
                if (miss == 0) {
                    RecordStepResult(STEP_RESULT_GOOD);
                } else {
                    RecordStepResult(STEP_RESULT_FAIR);
                }
            } else {
                cooking->mStage.mOutcome = STAGE_OUTCOME_OVER;
                RecordStepResult(STEP_RESULT_POOR);
            }
        } else {
            difference = work->mTargetWeight - work->mWeight;
            if (difference < 0) {
                difference = -difference;
            }
            if (difference == 0) {
                RecordStepResult(STEP_RESULT_GOOD);
            } else if (difference <= 0x14) {
                RecordStepResult(STEP_RESULT_FAIR);
            } else {
                RecordStepResult(STEP_RESULT_POOR);
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gWeighMeatNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void WeighMeatPieceInit(void) {
    struct WeighMeatPieceWork *work;
    struct RandomState *state;
    u16 kind;
    s32 firstCell;
    s32 ringIndex;
    s32 ringCount;
    s32 radius;
    s32 scaledX;
    s32 scaledY;

    work = GetCurrentTask();
    state = GetRandomState();
    state->mValue = state->mMultiplier * state->mValue + state->mIncrement;
    kind = ((state->mValue >> 0x10) * 6) >> 0x10;
    firstCell = GetCooking()->mStepVariant == 0 ? 0 : 0xc;
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gWeighMeatFiles[1], firstCell + kind, -1, 0);
    work->mShadowPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gWeighMeatFiles[1], firstCell + 6 + kind, -1, 0);
    ringIndex = work->mPieceIndex;
    if (ringIndex >= 0x28) {
        ringIndex -= 0x28;
        ringCount = 0x14;
        radius = 0x32;
    } else if (ringIndex >= 0x18) {
        ringIndex -= 0x18;
        ringCount = 0x10;
        radius = 0x28;
    } else if (ringIndex >= 0xc) {
        ringIndex -= 0xc;
        ringCount = 0xc;
        radius = 0x1e;
    } else if (ringIndex >= 4) {
        ringCount = 8;
        radius = 0x14;
        ringIndex -= 4;
    } else {
        ringCount = 4;
        radius = 0xa;
    }
    scaledX = radius * FX_SinIdx((u16) ((ringIndex << 0x10) / ringCount));
    work->mPicture->mX = scaledX / 0x1000 + 0x80;
    scaledY = radius / 2 * FX_CosIdx((u16) ((ringIndex << 0x10) / ringCount));
    work->mOffsetY = scaledY / 0x1000;
    work->mPicture->mY = work->mOffsetY - 0x3c;
    work->mPicture->mPriority = 0x17;
    work->mShadowPicture->mX = work->mPicture->mX;
    work->mShadowPicture->mY = work->mPicture->mY;
    work->mShadowPicture->mPriority = 0x18;
    work->mUpdateCallback = AdvanceWeighMeatPieceDrop;
}

void AdvanceWeighMeatPieceDrop(void) {
    struct WeighMeatPieceWork *work;
    s32 phase;
    s32 wave;
    struct WeighMeatWork *stepWork;

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    phase = work->mStateFrames << 0xe;
    wave = FX_SinIdx(phase / 0x18 + 0x4000) * 0x84;
    work->mPicture->mY = work->mOffsetY + 0x48 - wave / 0x1000;
    work->mShadowPicture->mY = work->mPicture->mY;
    if (work->mStateFrames != 0x18) {
        return;
    }
    work->mStateFrames = 0;
    stepWork = work->mWork;
    stepWork->mPictureCount = stepWork->mPictureCount + 1;
    work->mUpdateCallback = AdvanceWeighMeatPieceBounce;
}

void AdvanceWeighMeatPieceBounce(void) {
    struct WeighMeatPieceWork *work;
    s32 phase;
    s32 wave;

    work = GetCurrentTask();
    if (work->mWork->mFlags == 0) {
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    phase = work->mStateFrames << 0xf;
    wave = FX_SinIdx(phase / 8) << 2;
    work->mPicture->mY = work->mOffsetY + 0x48 + wave / 0x1000;
    work->mShadowPicture->mY = work->mPicture->mY;
    if (work->mStateFrames == 8) {
        work->mStateFrames = 0;
        work->mUpdateCallback = AdvanceWeighMeatPieceCircle;
    }
}

void AdvanceWeighMeatPieceCircle(void) {
    struct WeighMeatPieceWork *work;
    struct TouchState *touch;
    struct Picture *picture;
    s32 deltaX;
    s32 deltaY;
    s32 touchAngle;
    s32 turn;
    s32 turned;

    work = GetCurrentTask();
    touch = GetTouch();
    if (work->mWork->mStroking == FALSE) {
        work->mHasPrevAngle = FALSE;
        work->mAngleSum = 0;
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
                work->mAngleSum = work->mAngleSum + (turn - 0x10000);
            } else if (turn < -0x8000) {
                work->mAngleSum = work->mAngleSum + (turn + 0x10000);
            } else {
                work->mAngleSum = work->mAngleSum + turn;
            }
        }
        turned = work->mAngleSum;
        if (turned < 0) {
            turned = -turned;
        }
        if (turned > 0xe000) {
            work->mWork->mRemoveState = WEIGH_MEAT_REMOVE_CIRCLED;
            work->mUpdateCallback = AdvanceWeighMeatPieceSubtract;
        }
        work->mPrevAngle = touchAngle;
        return;
    }
    work->mHasPrevAngle = FALSE;
    work->mAngleSum = 0;
}

void AdvanceWeighMeatPieceSubtract(void) {
    struct WeighMeatPieceWork *work;
    struct WeighMeatWork *stepWork;
    struct WeighMeatWork *weightWork;

    work = GetCurrentTask();
    if (GetClockState() == CLOCK_STOPPED) {
        return;
    }
    stepWork = work->mWork;
    if (stepWork->mStroking != 0) {
        return;
    }
    if (stepWork->mRemoveState == WEIGH_MEAT_REMOVE_CIRCLED) {
        PlaySoundEffect(0x1b);
        work->mWork->mRemoveState = WEIGH_MEAT_REMOVE_STARTED;
    }
    work->mPicture->mPriority = 0x14;
    work->mShadowPicture->mPriority = 0x15;
    weightWork = work->mWork;
    weightWork->mWeight = weightWork->mWeight - 0xa;
    work->mUpdateCallback = AdvanceWeighMeatPieceRemove;
}

void AdvanceWeighMeatPieceRemove(void) {
    struct WeighMeatPieceWork *work;
    struct Picture *picture;
    s32 faded;
    struct WeighMeatWork *stepWork;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    picture = work->mPicture;
    picture->mY = picture->mY - 4;
    work->mShadowPicture->mY = work->mPicture->mY;
    faded = work->mStateFrames * 0x1f;
    work->mPicture->mAlpha = 0x1f - faded / 0x10;
    work->mShadowPicture->mAlpha = 0;
    if (work->mStateFrames != 0x10) {
        return;
    }
    stepWork = work->mWork;
    if (stepWork->mRemoveState == WEIGH_MEAT_REMOVE_STARTED) {
        stepWork->mTriesRemaining = stepWork->mTriesRemaining - 1;
        work->mWork->mRemoveState = WEIGH_MEAT_REMOVE_NONE;
    }
    work->mUpdateCallback = NopWeighMeatPiece;
}

void NopWeighMeatPiece(void) {
    GetCurrentTask();
}

void WeighMeatDigitInit(void) {
    struct WeighMeatDigitWork *work;
    s32 i;
    s32 pictureX;

    work = GetCurrentTask();
    for (i = 0, pictureX = 0x70; i < 3; i++) {
        work->mDigitPictures[i] = CreatePicture(PICTURE_KIND_3D_CELL, &gWeighMeatFiles[0], i != 2 ? 3 : 4, -1, 0);
        work->mDigitPictures[i]->mX = pictureX;
        work->mDigitPictures[i]->mY = 0xa0;
        work->mDigitPictures[i]->mPriority = 0x19;
        pictureX += 0x10;
    }
    work->mUpdateCallback = AdvanceWeighMeatDigits;
}

void AdvanceWeighMeatDigits(void) {
    struct WeighMeatDigitWork *work;
    s32 changed;
    s32 flags;
    s32 shown;
    s32 weight;
    struct WeighMeatWork *stepWork;
    s32 value;
    s32 target;
    s32 firstCell;
    s32 hundreds;
    s32 tensValue;
    s32 belowHundred;
    s32 tens;
    s32 onesValue;

    work = GetCurrentTask();
    changed = 0;
    flags = work->mWork->mFlags;
    if (flags == 0) {
        return;
    }
    if ((flags & WEIGH_MEAT_FLAG_WEIGHT_HIDDEN) != 0) {
        if (work->mHidden == FALSE) {
            work->mDigitPictures[2]->mAlpha = changed;
            work->mDigitPictures[1]->mAlpha = work->mDigitPictures[2]->mAlpha;
            work->mDigitPictures[0]->mAlpha = work->mDigitPictures[1]->mAlpha;
            work->mHidden = TRUE;
            SetPictureCell(work->mWork->mButtonPicture, 0x23);
        }
    } else if (work->mHidden == TRUE) {
        work->mDigitPictures[2]->mAlpha = 0x1f;
        work->mDigitPictures[1]->mAlpha = work->mDigitPictures[2]->mAlpha;
        work->mDigitPictures[0]->mAlpha = work->mDigitPictures[1]->mAlpha;
        work->mHidden = changed;
        SetPictureCell(work->mWork->mButtonPicture, 0x22);
    }
    shown = work->mShownWeight;
    weight = work->mWork->mWeight;
    if (weight > shown) {
        if (weight - shown >= 0x14) {
            work->mShownWeight = shown + 0xa;
        }
        changed = 1;
        work->mShownWeight = work->mShownWeight + 1;
    } else if (weight < shown) {
        if (weight - shown <= -0x14) {
            work->mShownWeight = shown - 0xa;
        }
        changed = 1;
        work->mShownWeight = work->mShownWeight - 1;
    }
    if (changed != 1) {
        return;
    }
    stepWork = work->mWork;
    value = work->mShownWeight;
    target = stepWork->mTargetWeight;
    firstCell = (value < target && stepWork->mWeight < target) ? 0xe : 4;
    hundreds = value / 0x64;
    if (hundreds == 0) {
        SetPictureCell(work->mDigitPictures[0], 3);
    } else {
        SetPictureCell(work->mDigitPictures[0], firstCell + hundreds);
    }
    tensValue = work->mShownWeight;
    belowHundred = tensValue % 0x64;
    tens = belowHundred / 0xa;
    if (tens == 0 && tensValue < 0xa) {
        SetPictureCell(work->mDigitPictures[1], 3);
    } else {
        SetPictureCell(work->mDigitPictures[1], firstCell + tens);
    }
    onesValue = work->mShownWeight;
    SetPictureCell(work->mDigitPictures[2], firstCell + onesValue % 0xa);
    PlaySoundEffect(0x70);
}

void WeighMeatAddTrailPicture(void) {
    struct WeighMeatWork *work;
    struct Picture *picture;

    work = GetCurrentTask();
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gWeighMeatFiles[0], 0, -1, 0x1000);
    picture->mX = work->mTrailX;
    picture->mY = work->mTrailY;
    picture->mPriority = 0x16;
    work->mPictureCount = work->mPictureCount + 1;
}
