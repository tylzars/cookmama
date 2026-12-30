#include "steps/pour_pot.h"
#include "file_path_and_open_close_commands.h"
#include "fixed_arctangent.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "graphics/picture.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "system/keys.h"
#include "system/touch.h"
#include "steps/separate_stock.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "graphics/text.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/memory_and_string_wrappers.h"
#include "cooking/cooking_state_and_save_data.h"
#include "menu/error_screen.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "registers.h"

s32 gPourPotRunning;
s32 gPourPotRemaining;
s32 gPourPotScore;
s32 gPourMidPieceCount;
void (*gPourPotNextScene)();

// The files of each element:
// 0: the pot and hint pictures (MG_c_ksp00)
// 1: MG034_sp00
// 2: MG034_sp10
// 3: the arrow (MG_yaji00)
// 4: the font
struct PictureFiles gPourPotFiles[5];

void PourPotInit(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    gPourPotRunning = TRUE;
    gPourPotNextScene = NULL;
    gPourPotRemaining = 0x2710;
    gPourPotScore = 0;
    gPourMidPieceCount = 0;
    PourPotInitDisplay();
    PourPotLoadBg();
    PourPotLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(AdvancePourPot, 0x10);
    task->mUpdateCallback = PourPotUpdate;
    task->mExitCallback = PourPotExit;
    SetDisplaysOn(TRUE);
}

void PourPotUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gPourPotNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
    }
}

void PourPotExit(void) {
    s32 fileIndex;
    struct PictureFiles *files;

    DeleteAllTexts();
    FreeAllPictures();
    FreeAllShapes();
    files = gPourPotFiles;
    fileIndex = 0;
    do {
        ReleasePictureFiles(files);
        fileIndex++;
        files++;
    } while (fileIndex < 5);
}

s32 PourPotInitDisplay(void) {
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

void PourPotLoadBg(void) {
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg00_c00a.NCGR", "data/com/bg/MG_bg00_c00a.NCLR", "data/com/bg/MG_bg00_c00a.NSCR"},
        0,
        0,
        1};

    LoadBackground(&background, NULL);
    LoadCookUBackgrounds();
}

void PourPotLoad(void) {
    s32 variant;
    char *fileName;
    s32 digitPos;
    s32 fileIndex;
    struct PictureFileNames fileNames[5] = {
        {{0, 0, "data/com/obj/MG_c_ksp00.NCBR", "data/com/obj/MG_c_ksp00.NCER", "data/com/obj/MG_c_ksp00.NANR",
          "data/com/obj/MG_c_ksp00.NCLR"}},
        {{0, 0, "data/is/game/obj/MG034_sp00.NCBR", "data/is/game/obj/MG034_sp00.NCER",
          "data/is/game/obj/MG034_sp00.NANR", "data/is/game/obj/MG034_sp00.NCLR"}},
        {{0, 0, "data/is/game/obj/MG034_sp10.NCBR", "data/is/game/obj/MG034_sp10.NCER",
          "data/is/game/obj/MG034_sp10.NANR", "data/is/game/obj/MG034_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_yaji00.NCBR", "data/com/obj/MG_yaji00.NCER", "data/com/obj/MG_yaji00.NANR",
          "data/com/obj/MG_yaji00.NCLR"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    CreateCookUPictures(0);
    variant = GetCooking()->mStepVariant;
    if (variant < 0 || variant > 3) {
        variant = 0;
    }
    fileName = (char *) fileNames[2].mSource.mNcbrName;
    digitPos = StrlenWrapper(fileName) - 6;
    fileName[digitPos] = variant + 0x30;
    fileName = (char *) fileNames[2].mSource.mCellsName;
    digitPos = StrlenWrapper(fileName) - 6;
    fileName[digitPos] = variant + 0x30;
    fileName = (char *) fileNames[2].mSource.mCellAnimsName;
    digitPos = StrlenWrapper(fileName) - 6;
    fileName[digitPos] = variant + 0x30;
    fileName = (char *) fileNames[2].mSource.mPaletteName;
    digitPos = StrlenWrapper(fileName) - 6;
    fileName[digitPos] = variant + 0x30;
    for (fileIndex = 0; fileIndex < 5; fileIndex++) {
        LoadPictureFiles(&fileNames[fileIndex], &gPourPotFiles[fileIndex]);
    }
    LoadFontPalette(3);
}

void AdvancePourPot(void) {
    struct PourWork *work;
    s32 state;
    s32 grade;
    s32 count;

    GetPressedTouch();
    work = GetCurrentTask();
    GetCooking();
    state = work->mState;
    switch (state) {
        case POUR_POT_STATE_SETUP:
            CreatePourPotPictures(work);
            PrintStepTitle(&gPourPotFiles[4]);
            StartPourPotControl();
            AddTask(InitClock, 0x15);
            SetClockFrameCount(0x384);
            work->mState = work->mState + 1;
            break;
        case POUR_POT_STATE_INTRO:
            if (IsIntroPlaying() != FALSE) {
                return;
            }
            SetClockState(CLOCK_RUNNING);
            work->mState = work->mState + 1;
            break;
        case POUR_POT_STATE_PLAY:
            if (gPourPotRunning == FALSE) {
                work->mState = state + 1;
            }
            break;
        case POUR_POT_STATE_GRADE:
            SetClockState(CLOCK_STOPPED);
            grade = STEP_RESULT_GOOD;
            count = gPourMidPieceCount;
            if (count < 2) {
                grade = STEP_RESULT_POOR;
            } else if (count < 5) {
                grade = STEP_RESULT_FAIR;
            }
            RecordStepResult(grade);
            work->mState = work->mState + 1;
            break;
        case POUR_POT_STATE_WAIT_END:
            if (GetStepStatus() == STEP_STATUS_DONE) {
                gPourPotNextScene = AdvanceCooking;
                work->mState = POUR_POT_STATE_DONE;
            }
            break;
    }
}

void CreatePourPotPictures(struct PourWork *work) {
    work->mKsp00Picture = CreatePicture(PICTURE_KIND_3D_CELL, gPourPotFiles, 2, -1, 0);
    PlacePicture(work->mKsp00Picture, 0x80, 0x60, 0x1e);
    work->mSp00Picture = CreatePicture(PICTURE_KIND_3D_CELL, &gPourPotFiles[1], 0, -1, 0);
    PlacePicture(work->mSp00Picture, 0x80, 0x60, 0x14);
    work->mYaji00Picture = CreatePicture(PICTURE_KIND_3D_CELL, &gPourPotFiles[3], -1, 2, 0);
    PlacePicture(work->mYaji00Picture, 0xe0, 0x54, 0xa);
}

void StartPourPotControl(void) {
    GetCooking();
    AddTask(AdvancePourPotControl, 0x10);
}

static inline s32 ComputePourPotTangent(s32 angle) {
    s16 sine;
    s16 cosine;

    sine = FX_SinIdx(angle) * 1000 / 0x1000;
    cosine = FX_CosIdx(angle) * 1000 / 0x1000;
    return sine * 100 / cosine * 1000 / 2 / 10;
}

void AdvancePourPotControl(void) {
    struct TouchState *touch;
    s32 pieceIndex;
    s32 dragAngle;
    s32 angle;
    s32 tilt;
    s32 value;
    s32 level;
    s32 square;
    struct PourPotControlWork *work;

    touch = GetTouch();
    GetCooking();
    work = GetCurrentTask();
    switch (work->mState) {
        case POUR_POT_CONTROL_SETUP:
            work->mPictures[0] = CreatePicture(PICTURE_KIND_3D_CELL, gPourPotFiles, 3, -1, 0x82);
            PlacePicture(work->mPictures[0], 0x88, 0x38, 0x14);
            work->mPictures[1] = CreatePicture(PICTURE_KIND_3D_CELL, &gPourPotFiles[2], -1, 0, 0);
            PlacePicture(work->mPictures[1], 0x80, 0x60, 0x1e);
            work->mPictures[2] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gPourPotFiles[2], -1, work->mPictures[1]->mImageIndex + 6, 0);
            PlacePicture(work->mPictures[2], 0x80, 0x60, 0x16);
            for (pieceIndex = 0; pieceIndex < 7; pieceIndex++) {
                work->mPictures[pieceIndex + 3] =
                    CreatePicture(PICTURE_KIND_3D_CELL, &gPourPotFiles[2], -1, pieceIndex + 12, 0);
                PlacePicture(work->mPictures[pieceIndex + 3], 0x80, 0x60, 0x16);
                work->mPictures[pieceIndex + 3]->mAlpha = 0;
            }
            work->mState++;
            break;
        case POUR_POT_CONTROL_INTRO:
            if (IsIntroPlaying() == FALSE) {
                work->mState = POUR_POT_CONTROL_WAIT_GRAB;
            }
            break;
        case POUR_POT_CONTROL_WAIT_GRAB:
            if (IsPicturePressed(work->mPictures[0], 0) != 0) {
                work->mTouchStartX = touch->mX;
                work->mTouchStartY = touch->mY;
                work->mFlowFrames = 0;
                work->mState++;
            } else if (GetClockState() == CLOCK_TIME_UP) {
                work->mState = POUR_POT_CONTROL_END;
            }
            break;
        case POUR_POT_CONTROL_POUR:
            if (touch->mTouch == 1 && touch->mY < 0x93) {
                dragAngle = (touch->mY - work->mTouchStartY) * 0xb6;
                if (dragAngle < -0x42d4) {
                    dragAngle = -0x42d4;
                }
                if (dragAngle > 0 && dragAngle <= 0x4000) {
                    work->mPictures[0]->mAngle = 0;
                } else {
                    work->mPictures[0]->mAngle = dragAngle;
                }
                angle = work->mPictures[0]->mAngle;
                tilt = 0xffff - angle;
                value = 0;
                if (tilt < 0x3fff) {
                    if (angle != 0 && tilt > 0x666) {
                        if (tilt > 0x1fff) {
                            value = 10000 - ComputePourPotTangent(0x3fff - tilt);
                        } else {
                            value = ComputePourPotTangent(tilt);
                            if (gPourPotRemaining > 0x26d0) {
                                value = 0xf9;
                            } else if (gPourPotRemaining > 0x2690) {
                                value = 0x1c1;
                            }
                        }
                    }
                } else if (angle != 0) {
                    value = 10000;
                }
                value = 10000 - value;
                level = 0;
                if (gPourPotRemaining > value) {
                    value = gPourPotRemaining - value;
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
                if (work->mPictures[1]->mImageIndex != level) {
                    if (work->mLevelFrames > 6 || level == 0) {
                        work->mLevelFrames = 0;
                        if ((u32) (level - 1) > 1 ||
                            (work->mPictures[1]->mImageIndex != 2 && work->mPictures[1]->mImageIndex != 3)) {
                            work->mFlowFrames = 0;
                        }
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
                        SetPictureAnim(work->mPictures[1], level);
                        SetPictureAnim(work->mPictures[2], work->mPictures[1]->mImageIndex + 6);
                    } else {
                        level = work->mPictures[1]->mImageIndex;
                    }
                }
                if (level != 0) {
                    work->mFlowFrames++;
                }
                work->mLevelFrames++;
                square = level * level;
                gPourPotRemaining -= square * 2;
                if (gPourPotRemaining <= 0) {
                    SetPictureAnim(work->mPictures[1], 0);
                    SetPictureAnim(work->mPictures[2], work->mPictures[1]->mImageIndex + 6);
                }
                switch (level) {
                    case 0:
                        break;
                    case 1:
                        gPourPotScore += square * 2;
                        break;
                    case 2:
                        gPourPotScore += square * 2;
                        break;
                    case 3:
                        gPourPotScore += square * 2;
                        break;
                    case 4:
                        gPourPotScore += square;
                        break;
                }
                if (0xffff - work->mPictures[0]->mAngle > 0x1555) {
                    switch (work->mPictures[1]->mImageIndex) {
                        case 0:
                        case 1:
                            break;
                        case 2:
                        case 3:
                            if (work->mFlowFrames > 36 && work->mPieceCount < 5) {
                                work->mFlowFrames = 0;
                                work->mPieceCount++;
                                gPourMidPieceCount++;
                                SetPictureAnim(work->mPictures[work->mMidPieceCount + 3], work->mMidPieceCount + 12);
                                work->mPictures[work->mMidPieceCount + 3]->mAlpha = 0x1f;
                                work->mMidPieceCount++;
                                PlaySoundEffect(0x24);
                            }
                            break;
                        case 4:
                            if (work->mFlowFrames > 20 && work->mPieceCount < 5) {
                                work->mFlowFrames = 0;
                                work->mPieceCount++;
                                SetPictureAnim(work->mPictures[8], 0x11);
                                work->mPictures[8]->mAlpha = 0x1f;
                                PlaySoundEffect(0x25);
                            }
                            break;
                        case 5:
                            if (work->mFlowFrames > 20 && work->mPieceCount < 5) {
                                work->mFlowFrames = 0;
                                work->mPieceCount++;
                                SetPictureAnim(work->mPictures[9], 0x12);
                                work->mPictures[9]->mAlpha = 0x1f;
                                PlaySoundEffect(0x25);
                            }
                            break;
                    }
                }
            } else {
                StopSound(0x3a);
                StopSound(0x39);
                work->mState = POUR_POT_CONTROL_WAIT_GRAB;
                work->mPictures[0]->mAngle = 0;
                SetPictureAnim(work->mPictures[1], 0);
                SetPictureAnim(work->mPictures[2], work->mPictures[1]->mImageIndex + 6);
            }
            if (gPourPotRemaining == 0 || GetClockState() == CLOCK_TIME_UP) {
                work->mState = POUR_POT_CONTROL_END;
            }
            break;
        case POUR_POT_CONTROL_END:
            gPourPotRunning = FALSE;
            work->mRemoveRequested = TRUE;
            break;
    }
}
