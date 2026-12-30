#include "steps/peel.h"
#include "fixed_arctangent.h"
#include "steps/charcoal_grill.h"
#include "file_path_and_open_close_commands.h"
#include "system/task_and_memory_block.h"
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
#include "steps/stuff_cabbage.h"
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
#include "steps/remove_foam.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "menu/step_select.h"
#include "steps/chop.h"
#include "steps/cut_squid.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/slice.h"

struct PeelVariantInfo gPeelVariants[2] = {
    {{{-24, -32}, {-16, -32}, {-16, -32}, {0, -32}, {0, -32}},
     {{8, 0, 0x18, 0x40}, {0x20, 0, 0x10, 0x40}, {0x30, 0, 0x20, 0x40}, {0x50, 0, 0x10, 0x40}, {0x60, 0, 0x18, 0x40}}},
    {{{-16, -48}, {-8, -48}, {-8, -48}, {0, -48}, {0, -48}},
     {{0, 0, 0x10, 0x5e}, {0x10, 0, 8, 0}, {0x18, 0, 0x10, 0x5e}, {0x28, 0, 8, 0}, {0x30, 0, 0x10, 0x5e}}}};
struct PeelVariantInfo *gPeelVariant;

void (*gPeelNextScene)();
// The picture files of this step:
// 0: Sp00
// 1: Sp10
// 2: Font
struct PictureFiles gPeelFiles[3];

void PeelInit(void) {
    struct SceneTask *task;
    struct CookingState *cooking;
    s32 variant;

    task = GetCurrentTask();
    cooking = GetCooking();
    variant = 0;
    gPeelNextScene = NULL;
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        cooking->mStage.mStageCount = 3;
        gPeelVariant = &gPeelVariants[0];
    } else {
        if (cooking->mStepVariant != 0) {
            variant = 1;
        }
        gPeelVariant = &gPeelVariants[variant];
    }
    PeelLoadScreen();
    PeelLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(PeelStart, 0x10);
    task->mUpdateCallback = PeelUpdate;
    task->mExitCallback = PeelExit;
    SetDisplaysOn(1);
}

void PeelUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gPeelNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gPeelNextScene = NULL;
    }
}

void PeelExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    PeelRelease();
}

s32 PeelLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_a00b.NCGR", NULL, "data/com/bg/MG_bg01_a00b.NSCR"}, 0, 2, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 2, "data/com/bg/MG_bg01_a00b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                     (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void PeelLoad(void) {
    struct PictureFileNames names[2] = {
        {{0, 0, "data/yama/sp/MG026_sp00.NCBR", "data/yama/sp/MG026_sp00.NCER", "data/yama/sp/MG026_sp00.NANR",
          "data/yama/sp/MG026_sp00.NCLR"}},
        {{0,
          0,
          "data/yama/sp/MG026_sp10.NCBR",
          "data/yama/sp/MG026_sp10.NCER",
          "data/yama/sp/MG026_sp10.NANR",
          "data/yama/sp/MG026_sp10.NCLR",
          {0},
          97280}},
    };
    s8 fileDigit;

    fileDigit = (GetCooking()->mStepVariant == 0 ? 0 : 2) + 0x30;
    (names[1].mSource.mNcbrName)[0x16] = fileDigit;
    ((s8 *) names[1].mSource.mCellsName)[0x16] = fileDigit;
    ((s8 *) names[1].mSource.mCellAnimsName)[0x16] = fileDigit;
    ((s8 *) names[1].mSource.mPaletteName)[0x16] = fileDigit;
    LoadPictureFiles(&names[0], &gPeelFiles[0]);
    LoadPictureFiles(&names[1], &gPeelFiles[1]);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gPeelFiles[2]);
}

void PeelRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gPeelFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 3);
}

void PeelStart(void) {
    struct PeelWork *work;
    s32 foodCount;

    work = GetCurrentTask();
    PrintStepTitle(&gPeelFiles[2]);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0xe10);
    CreateFirstYaji(&gPeelFiles[0]);
    foodCount = GetCooking()->mStepVariant == 0 ? 3 : 5;
    work->mFoodCount = foodCount;
    ShowPieceCounter(0x1a, work->mFoodCount);
    PeelCreatePictures();
    work->mUpdateCallback = PeelWaitStart;
}

void PeelCreatePictures(void) {
    struct PeelWork *work;
    s32 i;

    work = GetCurrentTask();
    work->mPictures[0] = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelFiles[1], 0, -1, 0);
    work->mPictures[0]->mX = 0x80;
    work->mPictures[0]->mY = 0x60;
    work->mPictures[0]->mPriority = 0x14;
    for (i = 0; i < 5; i++) {
        work->mPictures[i + 1] = CreatePicture(PICTURE_KIND_3D_IMAGE, &gPeelFiles[1], 0, -1, 0);
        work->mPictures[i + 1]->mX = gPeelVariant->mOffsets[i].mX + 0x80;
        work->mPictures[i + 1]->mY = gPeelVariant->mOffsets[i].mY + 0x60;
        work->mPictures[i + 1]->mPriority = 0xf;
        SetImagePictureRect(work->mPictures[i + 1], gPeelVariant->mRects[i].mLeft, gPeelVariant->mRects[i].mTop,
                            gPeelVariant->mRects[i].mWidth, gPeelVariant->mRects[i].mHeight);
        work->mPictures[i + 1]->mQuad->mPaletteNumber = 1;
        work->mPictures[i + 1]->mAlpha = 0;
        work->mPeelRemaining[i] = gPeelVariant->mRects[i].mHeight;
    }
    work->mPeelerPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelFiles[0], 0, -1, 0);
    work->mPeelerPicture->mX = 0x80;
    work->mPeelerPicture->mY = 0x60;
    work->mPeelerPicture->mPriority = 0xa;
    work->mPeelerPicture->mAlpha = 0;
}

void PeelWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    ShowYaji(0x80, 0x60, 0, 0);
    *updateCallback = PeelPlay;
}

void PeelPlay(void) {
    struct PeelWork *work;
    struct TouchState *touch;
    s32 i;
    BOOL onStrip;
    s32 doneCount;
    s32 left;
    s32 peelY;
    s32 strip;

    work = GetCurrentTask();
    touch = GetTouch();
    onStrip = FALSE;
    doneCount = 0;
    if (work->mAnimPlaying == TRUE && IsPictureAnimFinished(work->mPictures[0]) == TRUE) {
        work->mAnimPlaying = FALSE;
    }
    if (touch->mTouch == 1) {
        if (work->mAnimPlaying == FALSE) {
            for (i = 0; i < 5; i++) {
                if (work->mPeelRemaining[i] == 0) {
                    doneCount++;
                    continue;
                }
                if (i == 1) {
                    if (work->mPeelRemaining[0] != 0 || work->mPeelRemaining[2] != 0) {
                        continue;
                    }
                } else if (i == 3) {
                    if (work->mPeelRemaining[2] != 0 || work->mPeelRemaining[4] != 0) {
                        continue;
                    }
                }
                left = work->mPictures[i + 1]->mX;
                if (touch->mX >= left && touch->mX <= left + gPeelVariant->mRects[i].mWidth) {
                    work->mPeelerPicture->mX = left + gPeelVariant->mRects[i].mWidth / 2;
                    work->mPeelerPicture->mY = touch->mY;
                    work->mPeelerPicture->mAlpha = 0x1f;
                    switch (i) {
                        case 0:
                            SetPictureCell(work->mPeelerPicture, 1);
                            work->mPeelerPicture->mX -= 8;
                            break;
                        case 1:
                            SetPictureCell(work->mPeelerPicture, 1);
                            work->mPeelerPicture->mX -= 4;
                            break;
                        case 2:
                            SetPictureCell(work->mPeelerPicture, 0);
                            break;
                        case 3:
                            SetPictureCell(work->mPeelerPicture, 2);
                            work->mPeelerPicture->mX += 4;
                            break;
                        case 4:
                            SetPictureCell(work->mPeelerPicture, 2);
                            work->mPeelerPicture->mX += 8;
                            break;
                    }
                    onStrip = TRUE;
                    if (work->mDragState == PEEL_DRAG_IDLE) {
                        if (touch->mY <= work->mPictures[i + 1]->mY + gPeelVariant->mRects[i].mHeight -
                                             work->mPeelRemaining[i] + 0x18) {
                            SetYajiState(YAJI_STATE_HIDE2);
                            work->mStripIndex = i;
                            work->mDragState = PEEL_DRAG_HELD;
                        }
                    } else if (work->mStripIndex == i) {
                        peelY = work->mPictures[i + 1]->mY + gPeelVariant->mRects[i].mHeight - work->mPeelRemaining[i];
                        peelY += 0x18;
                        if (touch->mY > peelY) {
                            work->mPeelRemaining[i] -= touch->mY - peelY;
                            work->mPeelRemaining[i] &= ~1;
                            if (work->mPeelRemaining[i] < 0) {
                                work->mPeelRemaining[i] = 0;
                            }
                            SetImagePictureRect(work->mPictures[i + 1], gPeelVariant->mRects[i].mLeft,
                                                gPeelVariant->mRects[i].mTop, gPeelVariant->mRects[i].mWidth,
                                                gPeelVariant->mRects[i].mHeight - work->mPeelRemaining[i]);
                            work->mPictures[i + 1]->mAlpha = 0x1f;
                            if (work->mDragState == PEEL_DRAG_HELD) {
                                PlaySoundEffect(0x69);
                                work->mDragState = PEEL_DRAG_PEELING;
                            }
                        } else {
                            StopSound(0x69);
                            work->mDragState = PEEL_DRAG_HELD;
                        }
                    } else {
                        StopSound(0x69);
                        work->mDragState = PEEL_DRAG_IDLE;
                    }
                    break;
                }
            }
        }
        if (onStrip == FALSE) {
            work->mPeelerPicture->mX = touch->mX;
            work->mPeelerPicture->mY = touch->mY;
            work->mPeelerPicture->mAlpha = 0x1f;
            SetPictureCell(work->mPeelerPicture, 0);
            if (work->mDragState != PEEL_DRAG_IDLE) {
                StopSound(0x69);
                work->mDragState = PEEL_DRAG_IDLE;
            }
        }
    } else {
        if (work->mAnimPlaying == FALSE) {
            SetYajiState(YAJI_STATE_BLINK_LATER);
        }
        work->mPeelerPicture->mAlpha = 0;
        if (work->mDragState != PEEL_DRAG_IDLE) {
            StopSound(0x69);
            work->mDragState = PEEL_DRAG_IDLE;
        }
    }
    if (doneCount == 5) {
        if (work->mPassCount < 3) {
            for (strip = 0; strip < 5; strip++) {
                work->mPeelRemaining[strip] = gPeelVariant->mRects[strip].mHeight;
                work->mPictures[strip + 1]->mAlpha = 0;
            }
            SetPictureAnim(work->mPictures[0], work->mPassCount);
            work->mPassCount++;
        } else {
            for (strip = 0; strip < 5; strip++) {
                work->mPeelRemaining[strip] = gPeelVariant->mRects[strip].mHeight;
                work->mPictures[strip + 1]->mAlpha = 0;
            }
            work->mPassCount = 0;
            work->mDragState = PEEL_DRAG_IDLE;
            work->mPeelerPicture->mAlpha = 0;
            FreePictureAnim(work->mPictures[0]);
            SetPictureCell(work->mPictures[0], 0xa);
            work->mUpdateCallback = AdvancePeelSlideOut;
        }
        work->mAnimPlaying = TRUE;
    }
    if (GetClockState() != CLOCK_TIME_UP) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mPeelerPicture->mAlpha = 0;
    work->mUpdateCallback = PeelWaitEnd;
}

void AdvancePeelSlideOut(void) {
    struct PeelWork *work;
    s32 frames;
    s32 scaledX;
    s32 yFrames;
    s32 scaledY;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    if (frames <= 0x1e) {
        scaledX = FX_CosIdx((frames << 0xe) / 0x1e) << 8;
        work->mPictures[0]->mX = scaledX / 0x1000 - 0x80;
        yFrames = work->mStateFrames;
        scaledY = -FX_SinIdx((yFrames << 0xf) / 0x1e) << 6;
        work->mPictures[0]->mY = scaledY / 0x1000 + 0x60;
        return;
    }
    work->mStateFrames = 0;
    IncrementPieceCounter();
    work->mPeeledCount = work->mPeeledCount + 1;
    if (work->mPeeledCount < work->mFoodCount || GetCooking()->mCookMode == COOK_MODE_SINGLE_STEP) {
        work->mUpdateCallback = AdvancePeelSlideIn;
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = PeelWaitEnd;
}

void AdvancePeelSlideIn(void) {
    struct PeelWork *work;
    s32 frames;
    s32 scaledX;
    s32 yFrames;
    s32 scaledY;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        SetPictureCell(work->mPictures[0], 0);
    }
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    if (frames > 0x1e) {
        work->mStateFrames = 0;
        work->mUpdateCallback = PeelPlay;
        return;
    }
    scaledX = FX_CosIdx((frames << 0xe) / 0x1e) << 8;
    work->mPictures[0]->mX = scaledX / 0x1000 + 0x80;
    yFrames = work->mStateFrames;
    scaledY = -FX_SinIdx((yFrames << 0xf) / 0x1e) << 6;
    work->mPictures[0]->mY = scaledY / 0x1000 + 0x60;
}

void PeelWaitEnd(void) {
    struct PeelWork *work;
    struct CookingState *cooking;
    s32 target;
    s32 peeled;
    s32 scaled;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mStateFrames == 0) {
        if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
            cooking->mStage.mPoints = work->mPeeledCount;
            cooking->mStage.mOutcome = STAGE_OUTCOME_CLEARED;
            RecordStepResult(STEP_RESULT_GOOD);
        } else {
            target = work->mFoodCount;
            peeled = work->mPeeledCount;
            if (peeled == target) {
                RecordStepResult(STEP_RESULT_GOOD);
            } else {
                scaled = target << 3;
                if (peeled >= scaled / 0xa) {
                    RecordStepResult(STEP_RESULT_FAIR);
                } else {
                    RecordStepResult(STEP_RESULT_POOR);
                }
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gPeelNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}
