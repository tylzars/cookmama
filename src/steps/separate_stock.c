#include "steps/separate_stock.h"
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
#include "menu/clamp_press_helpers_and_info_menu.h"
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
#include "steps/deep_fry.h"
#include "steps/roll_sushi.h"
#include "cooking/stage_message.h"
#include "system/touch.h"
#include "registers.h"
#include "fixed_arctangent.h"
#include "system/memory_and_string_wrappers.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "widgets/meter.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"

// 0: ksp00
// 1: sp00
// 2: sp10
// 3: yaji00 (arrows)
// 4: font
struct PictureFiles gSeparateStockFiles[5];
s32 gSeparateStockPictureShown[10];
s32 gSeparateStockRunning;
s32 gSeparateStockRemaining;
void (*gSeparateStockNextScene)();
s32 gSeparateStockScore;

void SeparateStockInit(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    gSeparateStockRunning = TRUE;
    gSeparateStockNextScene = NULL;
    gSeparateStockRemaining = 0x2710;
    gSeparateStockScore = 0;
    SeparateStockInitDisplay();
    SeparateStockLoadBg();
    SeparateStockLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(AdvanceSeparateStock, 0x10);
    task->mUpdateCallback = SeparateStockUpdate;
    task->mExitCallback = SeparateStockExit;
    SetDisplaysOn(TRUE);
}

void SeparateStockUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gSeparateStockNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
    }
}

void SeparateStockExit(void) {
    s32 fileIndex;
    struct PictureFiles *files;

    DeleteAllTexts();
    FreeAllPictures();
    FreeAllShapes();
    files = gSeparateStockFiles;
    fileIndex = 0;
    do {
        ReleasePictureFiles(files);
        fileIndex++;
        files++;
    } while (fileIndex < 5);
}

s32 SeparateStockInitDisplay(void) {
    s32 power;

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void SeparateStockLoadBg(void) {
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg00_c00a.NCGR", "data/com/bg/MG_bg00_c00a.NCLR", "data/com/bg/MG_bg00_c00a.NSCR"},
        0,
        0,
        1};

    LoadBackground(&background, NULL);
    LoadCookUBackgrounds();
}

void SeparateStockLoad(void) {
    s32 fileIndex;
    struct PictureFileNames fileNames[5] = {
        {{0, 0, "data/com/obj/MG_c_ksp00.NCBR", "data/com/obj/MG_c_ksp00.NCER", "data/com/obj/MG_c_ksp00.NANR",
          "data/com/obj/MG_c_ksp00.NCLR"}},
        {{0, 0, "data/is/game/obj/MG028_sp00.NCBR", "data/is/game/obj/MG028_sp00.NCER",
          "data/is/game/obj/MG028_sp00.NANR", "data/is/game/obj/MG028_sp00.NCLR"}},
        {{0, 0, "data/is/game/obj/MG028_sp10.NCBR", "data/is/game/obj/MG028_sp10.NCER",
          "data/is/game/obj/MG028_sp10.NANR", "data/is/game/obj/MG028_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_yaji00.NCBR", "data/com/obj/MG_yaji00.NCER", "data/com/obj/MG_yaji00.NANR",
          "data/com/obj/MG_yaji00.NCLR"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    CreateCookUPictures(0);
    ShowMeter(&gSeparateStockScore, 0x2710);
    for (fileIndex = 0; fileIndex < 5; fileIndex++) {
        LoadPictureFiles(&fileNames[fileIndex], &gSeparateStockFiles[fileIndex]);
    }
    LoadFontPalette(3);
}

void AdvanceSeparateStock(void) {
    struct PourWork *work;
    s32 state;
    s32 grade;
    s32 score;

    GetPressedTouch();
    work = GetCurrentTask();
    GetCooking();
    state = work->mState;
    switch (state) {
        case SEPARATE_STOCK_STATE_SETUP:
            MemsetWrapper(gSeparateStockPictureShown, 0, 0x28);
            CreateSeparateStockPictures(work);
            PrintStepTitle(&gSeparateStockFiles[4]);
            StartSeparateStockControl();
            AddTask(InitClock, 0x15);
            SetClockFrameCount(0x474);
            work->mState = work->mState + 1;
            break;
        case SEPARATE_STOCK_STATE_INTRO:
            if (IsIntroPlaying() != FALSE) {
                return;
            }
            SetClockState(CLOCK_RUNNING);
            work->mState = work->mState + 1;
            break;
        case SEPARATE_STOCK_STATE_PLAY:
            if (gSeparateStockRunning == FALSE) {
                work->mState = state + 1;
            }
            break;
        case SEPARATE_STOCK_STATE_GRADE:
            SetClockState(CLOCK_STOPPED);
            grade = STEP_RESULT_GOOD;
            score = gSeparateStockScore;
            if (score < 7500.0) {
                grade = STEP_RESULT_POOR;
            } else if (score < 9500.0) {
                grade = STEP_RESULT_FAIR;
            }
            RecordStepResult(grade);
            work->mState = work->mState + 1;
            break;
        case SEPARATE_STOCK_STATE_WAIT_END:
            if (GetStepStatus() == STEP_STATUS_DONE) {
                gSeparateStockNextScene = AdvanceCooking;
                work->mState = SEPARATE_STOCK_STATE_DONE;
            }
            break;
    }
}

void CreateSeparateStockPictures(struct PourWork *work) {
    work->mKsp00Picture = CreatePicture(PICTURE_KIND_3D_CELL, gSeparateStockFiles, 2, -1, 0);
    PlacePicture(work->mKsp00Picture, 0x80, 0x60, 0x1e);
    work->mSp00Picture = CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateStockFiles[1], 0, -1, 0);
    PlacePicture(work->mSp00Picture, 0x80, 0x60, 0x14);
    work->mYaji00Picture = CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateStockFiles[3], -1, 2, 0);
    PlacePicture(work->mYaji00Picture, 0xe0, 0x54, 0xa);
}

void StartSeparateStockControl(void) {
    GetCooking();
    AddTask(AdvanceSeparateStockControl, 0x10);
}

static inline s32 ComputeSeparateStockTarget(u16 angle) {
    s32 tilt;
    s32 result;
    s16 sine;
    s16 cosine;

    tilt = 0xffff - angle;
    result = 0;
    if (tilt < 0x3fff) {
        if (angle != 0 && tilt > 0x666) {
            if (tilt > 0x1fff) {
                tilt = 0x3fff - tilt;
                sine = FX_SinIdx(tilt) * 1000 / 0x1000;
                cosine = FX_CosIdx(tilt) * 1000 / 0x1000;
                result = 10000 - sine * 100 / cosine * 1000 / 2 / 10;
            } else {
                sine = FX_SinIdx(tilt) * 1000 / 0x1000;
                cosine = FX_CosIdx(tilt) * 1000 / 0x1000;
                result = sine * 100 / cosine * 1000 / 2 / 10;
                if (gSeparateStockRemaining > 0x26d0) {
                    result = 0xf9;
                } else if (gSeparateStockRemaining > 0x2690) {
                    result = 0x1c1;
                }
            }
        }
    } else if (angle != 0) {
        result = 10000;
    }
    return result;
}

void AdvanceSeparateStockControl(void) {
    long stage;
    s32 level;
    struct CookingState *cooking;
    struct SeparateStockControlWork *work;
    s32 value;
    struct TouchState *touch;

    touch = GetTouch();
    cooking = GetCooking();
    work = GetCurrentTask();
    switch (work->mState) {
        case SEPARATE_STOCK_CONTROL_SETUP:
            work->mPictures[0] = CreatePicture(PICTURE_KIND_3D_CELL, gSeparateStockFiles, 3, -1, 0x82);
            PlacePicture(work->mPictures[0], 0x88, 0x38, 0x14);
            work->mPictures[1] = CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateStockFiles[2], -1, 0, 0);
            PlacePicture(work->mPictures[1], 0x80, 0x60, 0x1e);
            work->mPictures[2] = CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateStockFiles[2], -1,
                                               work->mPictures[1]->mImageIndex + 6, 0);
            PlacePicture(work->mPictures[2], 0x80, 0x60, 0x16);
            work->mState++;
            break;
        case SEPARATE_STOCK_CONTROL_INTRO:
            if (IsIntroPlaying() == FALSE) {
                work->mState = SEPARATE_STOCK_CONTROL_WAIT_GRAB;
            }
            break;
        case SEPARATE_STOCK_CONTROL_WAIT_GRAB:
            if (IsPicturePressed(work->mPictures[0], 0) != 0) {
                work->mTouchStartX = touch->mX;
                work->mTouchStartY = touch->mY;
                work->mLevelFrames = 0;
                work->mState++;
                return;
            }
            if (GetClockState() == CLOCK_TIME_UP) {
                work->mState = SEPARATE_STOCK_CONTROL_END;
            }
            break;
        case SEPARATE_STOCK_CONTROL_POUR:
            if (touch->mTouch == 1 && touch->mY < 0x93) {
                value = (touch->mY - work->mTouchStartY) * 0xb6;
                if (value < -0x42d4) {
                    value = -0x42d4;
                }
                if (value > 0 && value <= 0x4000) {
                    work->mPictures[0]->mAngle = 0;
                } else {
                    work->mPictures[0]->mAngle = value;
                }
                value = 10000 - ComputeSeparateStockTarget(work->mPictures[0]->mAngle);
                level = 0;
                if (gSeparateStockRemaining > value) {
                    value = gSeparateStockRemaining - value;
                    if (value < 250) {
                        level = 1;
                    } else if (value < 500) {
                        level = 2;
                    } else if (value < 1000) {
                        level = 3;
                    } else if (value < 2000) {
                        level = 4;
                    } else {
                        level = 5;
                    }
                }
                if (work->mPictures[1]->mImageIndex != level || gSeparateStockRemaining <= 0) {
                    if (work->mLevelFrames > 6 || level == 0) {
                        if (level != 0) {
                            if (level >= 4) {
                                if (work->mPictures[1]->mImageIndex < 4) {
                                    StopSound(0x3a);
                                    PlaySoundEffect(0x39);
                                }
                            } else if (work->mPictures[1]->mImageIndex == 0) {
                                PlaySoundEffect(0x3a);
                            } else if (work->mPictures[1]->mImageIndex >= 4) {
                                StopSound(0x39);
                                PlaySoundEffect(0x3a);
                            }
                        } else {
                            StopSound(0x3a);
                            StopSound(0x39);
                        }
                        work->mLevelFrames = 0;
                        SetPictureAnim(work->mPictures[1], level);
                        SetPictureAnim(work->mPictures[2], work->mPictures[1]->mImageIndex + 6);
                    } else {
                        level = work->mPictures[1]->mImageIndex;
                    }
                }
                work->mLevelFrames++;
                gSeparateStockRemaining -= level * level * 2;
                if (gSeparateStockRemaining <= 0) {
                    SetPictureAnim(work->mPictures[1], 0);
                    SetPictureAnim(work->mPictures[2], work->mPictures[1]->mImageIndex + 6);
                }
                switch (level) {
                    case 0:
                        break;
                    case 1:
                        gSeparateStockScore += level * level * 2;
                        break;
                    case 2:
                        gSeparateStockScore += level * level * 2;
                        break;
                    case 3:
                        gSeparateStockScore += level * level * 2;
                        break;
                    case 4:
                        gSeparateStockScore += level * level;
                        break;
                }
                if (0xffff - work->mPictures[0]->mAngle > 0x1555) {
                    stage = (10000 - gSeparateStockRemaining) / 1500;
                    if (stage != 0 && stage < 6 && gSeparateStockPictureShown[stage] == FALSE) {
                        if (cooking->mStepVariant == 0) {
                            work->mPictures[(s32) (stage + 3)] =
                                CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateStockFiles[2], -1, stage + 0xb, 0);
                        } else {
                            work->mPictures[(s32) (stage + 3)] =
                                CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateStockFiles[2], -1, stage + 0x10, 0);
                        }
                        PlacePicture(work->mPictures[(s32) (stage + 3)], 0x80, 0x60, 0x19);
                        gSeparateStockPictureShown[stage] = TRUE;
                        PlaySoundEffect(0x3b);
                    }
                }
            } else {
                StopSound(0x3a);
                StopSound(0x39);
                work->mState = SEPARATE_STOCK_CONTROL_WAIT_GRAB;
                work->mPictures[0]->mAngle = 0;
                SetPictureAnim(work->mPictures[1], 0);
                SetPictureAnim(work->mPictures[2], work->mPictures[1]->mImageIndex + 6);
            }
            if (gSeparateStockRemaining <= 0 || GetClockState() == CLOCK_TIME_UP) {
                work->mState = SEPARATE_STOCK_CONTROL_END;
            }
            break;
        case SEPARATE_STOCK_CONTROL_END:
            gSeparateStockRunning = FALSE;
            work->mRemoveRequested = TRUE;
            break;
    }
}
