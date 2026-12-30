#include "steps/wash_rice.h"
#include "formatted_print_and_word_locking.h"
#include "animation_controller_frame_playback.h"
#include "fixed_arctangent.h"
#include "system/main.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "graphics/picture.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "graphics/text.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "system/touch.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "cooking/cooking_state_and_save_data.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "steps/melt_butter.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "registers.h"

// [0] sp11
// [1] ksp01
// [2] up00
// [3] main font
// [4] font
struct PictureFiles gWashRiceFiles[5];

s32 gWashRiceVariant;
struct WashRicePictures gWashRicePictures;
struct WashRiceSwirlTable gWashRiceSwirlPieces;

void WashRiceInit(void) {
    struct WashRiceInitWork *work;
    struct CookingState *cooking;
    s32 variant;

    work = GetCurrentTask();
    cooking = GetCooking();
    work->mMode = 1;
    variant = cooking->mStepVariant;
    if (variant >= 0xd) {
        variant = 0xc;
    }
    gWashRiceVariant = variant;
    if (variant == 2) {
        gWashRiceVariant = 1;
    }
    WashRiceLoadScreen();
    WashRiceLoad();
    LoadYaji();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    RequestNextScene(NULL);
    ((struct WashRiceWork *) AddTask(WashRiceStart, 0x10))->mMode = work->mMode;
    work->mUpdateCallback = UpdateSceneRequest;
    work->mExitCallback = WashRiceExit;
    SetDisplaysOn(1);
}

void WashRiceExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x31; i++) {
        gWashRicePictures.mLayerPictures[i] = NULL;
    }
    WashRiceRelease();
}

s32 WashRiceLoadScreen(void) {
    struct WashRiceInitWork *work = GetCurrentTask();
    s32 bgNumber;
    s32 powerControl;
    struct BackgroundFileNames backgrounds[3] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_a00b.NCGR", 0, "data/com/bg/MG_bg02_a00b.NSCR"}, 0, 1, 5},
        {{3, "data/com/bg/MG_bg02_a00a.NCGR", "data/com/bg/MG_bg02_a00a.NCLR", "data/com/bg/MG_bg02_a00a.NSCR"},
         0,
         0,
         1},
    };

    if (work->mMode == 0) {
        bgNumber = 2;
    } else {
        bgNumber = 0;
    }
    OS_SPrintf((char *) (backgrounds[0].mSource.mCharsName + 0x12), "%d_a00a.NCGR", bgNumber);
    OS_SPrintf((char *) (backgrounds[0].mSource.mPaletteName + 0x12), "%d_a00a.NCLR", bgNumber);
    OS_SPrintf((char *) (backgrounds[0].mSource.mScreenMapName + 0x12), "%d_a00a.NSCR", bgNumber);
    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    if (gWashRiceVariant != 0xb) {
        LoadBackground(&backgrounds[0], NULL);
    } else {
        LoadBackground(&backgrounds[2], NULL);
    }
    if (work->mMode == 0 || gWashRiceVariant == 0xb) {
        LoadBackground(&backgrounds[1], NULL);
    }
    LoadCookUBackgrounds();
    LoadPaletteRange(0, 1, 5, 8, "data/com/bg/MG_bg02_a00b.NCLR");
    if (work->mMode == 0 || gWashRiceVariant == 0xb) {
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                         (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    } else {
        reg_GX_DISPCNT =
            (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    }
    powerControl = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = powerControl;
    return powerControl;
}

void WashRiceLoad(void) {
    void *work = GetCurrentTask();
    struct PictureFileNames pictureNames[5] = {
        {{0, 0, "data/tonaki/obj/MG005_sp11.NCBR", "data/tonaki/obj/MG005_sp11.NCER", "data/tonaki/obj/MG005_sp11.NANR",
          "data/tonaki/obj/MG005_sp11.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", 0, "data/com/obj/MG_a_ksp01.NCLR"}},
        {{2, "data/com/obj/MG012_up00.NCGR", 0, "data/com/obj/MG012_up00.NCER", "data/com/obj/MG012_up00.NANR",
          "data/com/obj/MG012_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 20992, 1024}},
    };

    SetPictureFileNumber(&pictureNames[0], 0x18, gWashRiceVariant + 0xa);
    if (gWashRiceVariant == 0xb) {
        SetPictureFileNumber(&pictureNames[1], 0x15, 0);
    } else {
        SetPictureFileNumber(&pictureNames[1], 0x15, 1);
    }
    LoadPictureFiles(&pictureNames[0], &gWashRiceFiles[0]);
    LoadPictureFiles(&pictureNames[1], &gWashRiceFiles[1]);
    LoadPictureFiles(&pictureNames[3], &gWashRiceFiles[3]);
    LoadPictureFiles(&pictureNames[4], &gWashRiceFiles[4]);
    LoadPictureFiles(&pictureNames[2], &gWashRiceFiles[2]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s32 gWashRiceUnused1 = 0;

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static char gWashRiceUnused2[29] = {0};

struct WashRiceVariant gWashRiceVariants[13] = {
    {0, 73, 36}, {0, 30, 37}, {0, 60, 36}, {0, 60, 37}, {0, 60, 36}, {1, 74, 37}, {0, 60, 36},
    {0, 74, 37}, {1, 30, 37}, {0, 30, 37}, {0, 30, 36}, {0, 30, 37}, {0, 74, 37},
};

void WashRiceRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gWashRiceFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 5);
}

void WashRiceStart(void) {
    struct WashRiceWork *work;
    s32 radius;

    work = GetCurrentTask();
    work->mSpotCount = 2;
    radius = work->mMode == 0 ? 0x48 : 0x28;
    work->mRadiusMax = radius;
    WashRiceCreateUpperPictures();
    WashRiceCreatePictures();
    work->mClockFrameCount = 0x3e8;
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(work->mClockFrameCount);
    work->mStirDirection = WASH_RICE_STIR_NONE;
    work->mPlayFrames = 0;
    work->mFadedLayerCount = 0;
    work->mFlags = 0;
    work->mStirSpeed = 0;
    work->mPrevStirSpeed = 0;
    work->mUnk_40 = 0;
    work->mCrossedZero = FALSE;
    work->mIsStirring = FALSE;
    work->mUpdateCallback = WashRiceWaitStart;
}

void WashRiceWaitStart(void) {
    void (**work)();

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *work = WashRicePlay;
}

void WashRiceCreateUpperPictures(void) {
    struct Picture *firstPicture;
    struct Picture *secondPicture;
    void *indicatorPicture;
    struct Picture *lastPicture;

    PrintStepTitle(&gWashRiceFiles[4]);
    firstPicture = CreatePicture(PICTURE_KIND_SUB, &gWashRiceFiles[2], 0, -1, 0);
    gWashRicePictures.mGaugePicture = firstPicture;
    PlacePicture(firstPicture, 0x80, 0x60, 2);
    secondPicture = CreatePicture(PICTURE_KIND_SUB, &gWashRiceFiles[2], 1, -1, 0);
    gWashRicePictures.mGaugeFramePicture = secondPicture;
    PlacePicture(secondPicture, 0x80, 0x78, 1);
    indicatorPicture = CreatePicture(PICTURE_KIND_SUB, &gWashRiceFiles[2], -1, 0, 0);
    gWashRicePictures.mIndicatorPicture = indicatorPicture;
    PlacePicture(indicatorPicture, 0x10, 0xb4, 0);
    lastPicture = CreatePicture(PICTURE_KIND_SUB, &gWashRiceFiles[2], 0x1c, -1, 0);
    gWashRicePictures.mGaugeZonesPicture = lastPicture;
    PlacePicture(lastPicture, 0x80, 0x60, 1);
}

static inline u16 WashRiceCreateRandom(u16 bound) {
    struct RandomState *random;

    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    if (bound == 0) {
        return random->mValue >> 0x10;
    }
    return ((random->mValue >> 0x10) * bound) >> 0x10;
}

void WashRiceCreatePictures(void) {
    struct WashRiceWork *work;
    struct CookingState *cooking;
    s32 i;
    s16 offsetX;
    s16 offsetY;

    work = GetCurrentTask();
    cooking = GetCooking();
    for (i = 0; i < 3; i++) {
        gWashRicePictures.mLayerPictures[i] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gWashRiceFiles[0], i, -1, PICTURE_ROTATED | PICTURE_SUB_OBJ_MODE);
        PlacePicture(gWashRicePictures.mLayerPictures[i], 0x80, 0x60, i * 2 + 0x14);
        gWashRicePictures.mLayerPictures[i]->mAlpha = 0x1f;
        if (gWashRiceVariants[gWashRiceVariant].mHasSecondLayers == TRUE) {
            gWashRicePictures.mLayerPictures[i + 3] = CreatePicture(PICTURE_KIND_3D_CELL, &gWashRiceFiles[0], i + 3, -1,
                                                                    PICTURE_ROTATED | PICTURE_SUB_OBJ_MODE);
            PlacePicture(gWashRicePictures.mLayerPictures[i + 3], 0x80, 0x60, i * 2 + 0x13);
            gWashRicePictures.mLayerPictures[i + 3]->mAlpha = 0x1f;
        }
    }
    if (work->mMode == 0) {
        for (i = 0; i <= 0xa; i++) {
            gWashRicePictures.mLayerPictures[i + 7] = CreatePicture(PICTURE_KIND_3D_CELL, &gWashRiceFiles[0], -1, 0, 0);
            gWashRicePictures.mLayerPictures[i + 7]->mPriority = 0x17;
            SetPictureAnim(gWashRicePictures.mLayerPictures[i + 7], WashRiceCreateRandom(2));
            if (i < work->mSpotCount) {
                do {
                    gWashRicePictures.mLayerPictures[i + 7]->mX = WashRiceCreateRandom(0x8c) + 0x3a;
                    gWashRicePictures.mLayerPictures[i + 7]->mY = WashRiceCreateRandom(0x8c) + 0x1a;
                    offsetX = gWashRicePictures.mLayerPictures[i + 7]->mX - 0x80;
                    offsetY = gWashRicePictures.mLayerPictures[i + 7]->mY - 0x60;
                } while (offsetX * offsetX + offsetY * offsetY > work->mRadiusMax * work->mRadiusMax);
            } else {
                gWashRicePictures.mLayerPictures[i + 7]->mX = -0x14;
            }
        }
    } else if (work->mMode == 1) {
        if (cooking->mStepVariant == 0) {
            gWashRicePictures.mVariantPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gWashRiceFiles[0], 4, -1, 0);
        } else if (cooking->mStepVariant == 0xb) {
            gWashRicePictures.mVariantPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gWashRiceFiles[1], 2, -1, 0);
        } else {
            gWashRicePictures.mVariantPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gWashRiceFiles[1], 0, -1, 0);
        }
        PlacePicture(gWashRicePictures.mVariantPicture, 0x80, 0x60, gWashRicePictures.mLastLayerPicture->mPriority + 1);
    }
    for (i = 0; i < 0xa; i++) {
        gWashRiceSwirlPieces.mPieces[i].mPicture =
            CreatePicture(PICTURE_KIND_3D_CELL, &gWashRiceFiles[0],
                          work->mMode != 0 ? 0xb : (s16) (WashRiceCreateRandom(2) + 0xb), -1, 0);
        gWashRiceSwirlPieces.mPieces[i].mRadius = WashRiceCreateRandom(work->mRadiusMax);
        gWashRiceSwirlPieces.mPieces[i].mAngle = WashRiceCreateRandom(0xffff);
        gWashRiceSwirlPieces.mPieces[i].mPicture->mX =
            work->mMode != 0 ? -0x32
                             : (s16) (gWashRiceSwirlPieces.mPieces[i].mRadius *
                                          FX_CosIdx(gWashRiceSwirlPieces.mPieces[i].mAngle) / 0x1000 +
                                      0x80);
        gWashRiceSwirlPieces.mPieces[i].mPicture->mY =
            gWashRiceSwirlPieces.mPieces[i].mRadius * FX_SinIdx(gWashRiceSwirlPieces.mPieces[i].mAngle) / 0x1000 + 0x60;
        gWashRiceSwirlPieces.mPieces[i].mPicture->mPriority = i * 2 + 2;
    }
    if (gWashRiceVariant == 0xb) {
        for (i = 0; i < 6; i++) {
            gWashRicePictures.mLayerPictures[i + 0x1e] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gWashRiceFiles[0], -1, WashRiceCreateRandom(3) + 3, 0);
            do {
                gWashRicePictures.mLayerPictures[i + 0x1e]->mX = WashRiceCreateRandom(0x8c) + 0x3a;
                gWashRicePictures.mLayerPictures[i + 0x1e]->mY = WashRiceCreateRandom(0x8c) + 0x1a;
                offsetX = gWashRicePictures.mLayerPictures[i + 0x1e]->mX - 0x80;
                offsetY = gWashRicePictures.mLayerPictures[i + 0x1e]->mY - 0x60;
            } while (offsetX * offsetX + offsetY * offsetY > 0x9c4);
            gWashRicePictures.mLayerPictures[i + 0x1e]->mPriority = 0xf;
        }
    }
    ShowYaji(0x80, 0x60, 5, -1);
}

static inline u16 WashRicePlayRandom(u16 bound) {
    struct RandomState *random;

    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    if (bound == 0) {
        return random->mValue >> 0x10;
    }
    return ((random->mValue >> 0x10) * bound) >> 0x10;
}

void WashRicePlay(void) {
    struct WashRiceWork *work;
    struct TouchState *touch;
    s32 value;
    s32 result;
    s16 i;
    s32 sector;
    s16 turn;
    s16 swirlTurn;
    s32 advance;
    struct WashRiceFadeWork *fadeWork;
    struct WashRiceScatterWork *scatterWork;
    s16 interval;
    s16 offsetX;
    s16 offsetY;

    work = GetCurrentTask();
    touch = GetTouch();
    if (GetClockState() == CLOCK_TIME_UP) {
        value = gWashRicePictures.mIndicatorPicture->mX;
        if (value >= 0xc8 && value <= 0xe0) {
            result = STEP_RESULT_GOOD;
        } else if (value >= 0x70 && value <= 0xc8) {
            result = STEP_RESULT_FAIR;
        } else {
            result = STEP_RESULT_POOR;
        }
        RecordStepResultWrapper(result);
        if ((work->mFlags & WASH_RICE_TOUCH_SHOWN) != 0) {
            FreePictureAndClearPointer(&gWashRicePictures.mTouchPicture);
        }
        SetClockState(CLOCK_STOPPED);
        work->mUpdateCallback = WashRiceWaitEnd;
        return;
    }
    if (work->mMode == 0) {
        WashRiceRespawnSpots();
    }
    if (IsPicturePressed(gWashRicePictures.mLayerPictures[0], 0) != 0) {
        value = FX_Atan2Idx(touch->mX - 0x80, touch->mY - 0x60);
        for (i = 0; i < 0x20; i++) {
            if (i * 0xffff / 0x20 <= value && value <= (i + 1) * 0xffff / 0x20) {
                work->mPrevSector = i;
                work->mTurnSector = 0x10;
                break;
            }
        }
        work->mPrevTouchX = touch->mX;
        work->mPrevTouchY = touch->mY;
        SetYajiState(YAJI_STATE_HIDE2);
        work->mIsStirring = TRUE;
    }
    if (touch->mTouch == 1 && work->mIsStirring == TRUE) {
        if (work->mMode == 0) {
            if ((work->mFlags & WASH_RICE_TOUCH_SHOWN) == 0 &&
                (work->mPrevTouchX != touch->mX || work->mPrevTouchY != touch->mY)) {
                work->mFlags |= WASH_RICE_TOUCH_SHOWN;
                gWashRicePictures.mTouchPicture =
                    CreatePicture(PICTURE_KIND_3D_CELL, &gWashRiceFiles[0], 1, -1, PICTURE_ROTATED);
                PlacePicture(gWashRicePictures.mTouchPicture, 0x80, 0x60, 1);
            }
            if ((work->mFlags & WASH_RICE_TOUCH_SHOWN) != 0 && work->mPrevTouchX == touch->mX &&
                work->mPrevTouchY == touch->mY) {
                FreePictureAndClearPointer(&gWashRicePictures.mTouchPicture);
                work->mFlags &= (0xffff & ~WASH_RICE_TOUCH_SHOWN);
            }
            if ((work->mFlags & WASH_RICE_TOUCH_SHOWN) != 0) {
                gWashRicePictures.mTouchPicture->mX = touch->mX;
                gWashRicePictures.mTouchPicture->mY = touch->mY;
                gWashRicePictures.mTouchPicture->mAngle =
                    0xffff - FX_Atan2Idx(work->mPrevTouchX - touch->mX, work->mPrevTouchY - touch->mY);
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
            }
        }
        value = FX_Atan2Idx(touch->mX - 0x80, touch->mY - 0x60);
        for (i = 0; i < 0x20; i++) {
            if (i * 0xffff / 0x20 <= value && value <= (i + 1) * 0xffff / 0x20) {
                sector = i;
                break;
            }
        }
        if (work->mStirDirection == WASH_RICE_STIR_NONE) {
            if ((sector < 8 && work->mPrevSector > 0x18) || work->mPrevSector < sector) {
                work->mStirDirection = WASH_RICE_STIR_RISING;
            } else if ((sector > 0x18 && work->mPrevSector < 8) || work->mPrevSector > sector) {
                work->mStirDirection = WASH_RICE_STIR_FALLING;
            }
        } else if (work->mStirDirection == WASH_RICE_STIR_RISING) {
            if ((sector < 8 && work->mPrevSector > 0x18) || work->mPrevSector < sector) {
                if (work->mStirSpeed == 0) {
                    work->mStirSpeed = 1;
                }
                if (sector < 8 && work->mPrevSector > 0x18) {
                    work->mCrossedZero = TRUE;
                }
                if (work->mCrossedZero == TRUE && work->mTurnSector < sector) {
                    if (work->mStirSpeed < 0) {
                        work->mStirSpeed = work->mStirSpeed + 5 < 0 ? (s16) (work->mStirSpeed + 5) : 0;
                    }
                    work->mStirSpeed++;
                    work->mCrossedZero = FALSE;
                    work->mFlags |= WASH_RICE_TURNED;
                    PlaySoundEffect(gWashRiceVariants[gWashRiceVariant].mTurnSound);
                }
            } else if ((sector > 0x18 && work->mPrevSector < 8) || work->mPrevSector > sector) {
                work->mStirDirection = WASH_RICE_STIR_NONE;
                work->mCrossedZero = FALSE;
            }
        } else if ((sector > 0x18 && work->mPrevSector < 8) || work->mPrevSector > sector) {
            if (work->mStirSpeed == 0) {
                work->mStirSpeed = -1;
            }
            if (sector > 0x18 && work->mPrevSector < 8) {
                work->mCrossedZero = TRUE;
            }
            if (work->mCrossedZero == TRUE && work->mTurnSector > sector) {
                if (work->mStirSpeed > 0) {
                    work->mStirSpeed = work->mStirSpeed - 5 > 0 ? (s16) (work->mStirSpeed - 5) : 0;
                }
                work->mStirSpeed--;
                work->mCrossedZero = FALSE;
                work->mFlags |= WASH_RICE_TURNED;
                PlaySoundEffect(gWashRiceVariants[gWashRiceVariant].mTurnSound);
            }
        } else if ((sector < 8 && work->mPrevSector > 0x18) || work->mPrevSector < sector) {
            work->mStirDirection = WASH_RICE_STIR_NONE;
            work->mCrossedZero = FALSE;
        }
        work->mPrevSector = sector;
    } else {
        if (work->mIsStirring == TRUE) {
            SetYajiState(YAJI_STATE_START_BLINK);
        }
        work->mStirDirection = WASH_RICE_STIR_NONE;
        work->mIsStirring = FALSE;
    }
    if (work->mStirSpeed > 0) {
        work->mAngleRises = FALSE;
    } else {
        work->mAngleRises = TRUE;
    }
    if (ABS(work->mStirSpeed) > 0) {
        turn = (ABS(work->mStirSpeed) + 1) * 0x64;
        if (work->mAngleRises == FALSE) {
            for (i = 0; i < 3; i++) {
                gWashRicePictures.mLayerPictures[i]->mAngle =
                    gWashRicePictures.mLayerPictures[i]->mAngle - turn >= 0
                        ? (u16) (gWashRicePictures.mLayerPictures[i]->mAngle - turn)
                        : (u16) (0xffff - gWashRicePictures.mLayerPictures[i]->mAngle);
                if (gWashRiceVariants[gWashRiceVariant].mHasSecondLayers == TRUE) {
                    gWashRicePictures.mLayerPictures[i + 3]->mAngle =
                        gWashRicePictures.mLayerPictures[i + 3]->mAngle - turn >= 0
                            ? (u16) (gWashRicePictures.mLayerPictures[i + 3]->mAngle - turn)
                            : (u16) (0xffff - gWashRicePictures.mLayerPictures[i + 3]->mAngle);
                }
            }
            swirlTurn = (ABS(work->mStirSpeed) + 1) * 0xc8;
            if (work->mMode == 0) {
                for (i = 0; i < 0xa; i++) {
                    gWashRiceSwirlPieces.mPieces[i].mAngle =
                        gWashRiceSwirlPieces.mPieces[i].mAngle - swirlTurn >= 0
                            ? (u16) (gWashRiceSwirlPieces.mPieces[i].mAngle - swirlTurn)
                            : (u16) (0xffff - gWashRiceSwirlPieces.mPieces[i].mAngle);
                    gWashRiceSwirlPieces.mPieces[i].mPicture->mX =
                        gWashRiceSwirlPieces.mPieces[i].mRadius * FX_CosIdx(gWashRiceSwirlPieces.mPieces[i].mAngle) /
                            0x1000 +
                        0x80;
                    gWashRiceSwirlPieces.mPieces[i].mPicture->mY =
                        gWashRiceSwirlPieces.mPieces[i].mRadius * FX_SinIdx(gWashRiceSwirlPieces.mPieces[i].mAngle) /
                            0x1000 +
                        0x60;
                }
            }
        } else {
            for (i = 0; i < 3; i++) {
                gWashRicePictures.mLayerPictures[i]->mAngle =
                    turn + gWashRicePictures.mLayerPictures[i]->mAngle <= 0xffff
                        ? (u16) (turn + gWashRicePictures.mLayerPictures[i]->mAngle)
                        : (u16) (turn + gWashRicePictures.mLayerPictures[i]->mAngle - 0xffff);
                if (gWashRiceVariants[gWashRiceVariant].mHasSecondLayers == TRUE) {
                    gWashRicePictures.mLayerPictures[i + 3]->mAngle =
                        turn + gWashRicePictures.mLayerPictures[i + 3]->mAngle <= 0xffff
                            ? (u16) (turn + gWashRicePictures.mLayerPictures[i + 3]->mAngle)
                            : (u16) (turn + gWashRicePictures.mLayerPictures[i + 3]->mAngle - 0xffff);
                }
            }
            swirlTurn = (ABS(work->mStirSpeed) + 1) * 0xc8;
            if (work->mMode == 0) {
                for (i = 0; i < 0xa; i++) {
                    gWashRiceSwirlPieces.mPieces[i].mAngle =
                        swirlTurn + gWashRiceSwirlPieces.mPieces[i].mAngle <= 0xffff
                            ? (u16) (swirlTurn + gWashRiceSwirlPieces.mPieces[i].mAngle)
                            : (u16) (swirlTurn + gWashRiceSwirlPieces.mPieces[i].mAngle - 0xffff);
                    gWashRiceSwirlPieces.mPieces[i].mPicture->mX =
                        gWashRiceSwirlPieces.mPieces[i].mRadius * FX_CosIdx(gWashRiceSwirlPieces.mPieces[i].mAngle) /
                            0x1000 +
                        0x80;
                    gWashRiceSwirlPieces.mPieces[i].mPicture->mY =
                        gWashRiceSwirlPieces.mPieces[i].mRadius * FX_SinIdx(gWashRiceSwirlPieces.mPieces[i].mAngle) /
                            0x1000 +
                        0x60;
                }
            }
        }
    }
    if ((work->mFadedLayerCount == 0 && gWashRicePictures.mIndicatorPicture->mX >= 0x70) ||
        (work->mFadedLayerCount == 1 && gWashRicePictures.mIndicatorPicture->mX >= 0xc8)) {
        fadeWork = (struct WashRiceFadeWork *) AddTask(WashRiceFadeLayer, 0x15);
        fadeWork->mLayerIndex = work->mFadedLayerCount;
        fadeWork->mFadeFrames = 0;
        work->mFadedLayerCount++;
    }
    interval = 4 - ABS(work->mStirSpeed) / 0xc;
    if (interval == 0) {
        interval = 1;
    }
    if (work->mPlayFrames % interval == 0) {
        advance = 0;
        if (ABS(work->mStirSpeed) > 5) {
            advance = 1;
        } else if (ABS(work->mStirSpeed) > 0) {
            if (work->mPlayFrames % 8 == 0) {
                advance = 1;
            }
        } else {
            gWashRicePictures.mIndicatorPicture->mX = gWashRicePictures.mIndicatorPicture->mX - 1 > 0x10
                                                          ? (s16) (gWashRicePictures.mIndicatorPicture->mX - 1)
                                                          : 0x10;
        }
        gWashRicePictures.mIndicatorPicture->mX += advance;
        if (gWashRicePictures.mIndicatorPicture->mX > WASH_RICE_INDICATOR_MAX) {
            gWashRicePictures.mIndicatorPicture->mX = WASH_RICE_INDICATOR_MAX;
        }
        if (gWashRicePictures.mIndicatorPicture->mX < 0x10) {
            gWashRicePictures.mIndicatorPicture->mX = 0x10;
        }
        if (gWashRicePictures.mIndicatorPicture->mX == WASH_RICE_INDICATOR_MAX) {
            if (gWashRicePictures.mIndicatorPicture->mX == WASH_RICE_INDICATOR_MAX) {
                scatterWork = (struct WashRiceScatterWork *) AddTask(WashRiceScatter, 0x15);
                scatterWork->mScatterFrames = 0;
                scatterWork->mAngleRises = work->mAngleRises;
                scatterWork->mStirSpeed = work->mStirSpeed;
                scatterWork->mMode = work->mMode;
                if (work->mMode == 0) {
                    for (i = 0; i < 0xa; i++) {
                        gWashRicePictures.mLayerPictures[i + 0x12] =
                            CreatePicture(PICTURE_KIND_3D_CELL, &gWashRiceFiles[0], -1, 2, PICTURE_ROTATED);
                        PlacePicture(gWashRicePictures.mLayerPictures[i + 0x12],
                                     gWashRiceSwirlPieces.mPieces[i].mPicture->mX,
                                     gWashRiceSwirlPieces.mPieces[i].mPicture->mY,
                                     gWashRiceSwirlPieces.mPieces[i].mPicture->mPriority + 1);
                    }
                } else {
                    for (i = 0; i < 0xa; i++) {
                        gWashRiceSwirlPieces.mPieces[i].mPicture = CreatePicture(
                            PICTURE_KIND_3D_CELL, &gWashRiceFiles[0], -1, WashRicePlayRandom(2) + 1, PICTURE_ROTATED);
                        gWashRiceSwirlPieces.mPieces[i].mPicture->mX =
                            gWashRiceSwirlPieces.mPieces[i].mRadius *
                                FX_CosIdx(gWashRiceSwirlPieces.mPieces[i].mAngle) / 0x1000 +
                            0x80;
                    }
                }
            }
            PlaySoundEffect(gWashRiceVariants[gWashRiceVariant].mOverflowSound);
            RecordStepResultWrapper(STEP_RESULT_POOR);
            if ((work->mFlags & WASH_RICE_TOUCH_SHOWN) != 0) {
                FreePictureAndClearPointer(&gWashRicePictures.mTouchPicture);
            }
            SetClockState(CLOCK_STOPPED);
            work->mUpdateCallback = WashRiceWaitEnd;
        }
    }
    work->mPlayFrames++;
    if (work->mPlayFrames % (work->mClockFrameCount / 8) == 0 && work->mSpotCount < 0xa && work->mMode == 0) {
        do {
            gWashRicePictures.mLayerPictures[work->mSpotCount + 7]->mX = WashRicePlayRandom(0x8c) + 0x3a;
            gWashRicePictures.mLayerPictures[work->mSpotCount + 7]->mY = WashRicePlayRandom(0x8c) + 0x1a;
            offsetX = gWashRicePictures.mLayerPictures[work->mSpotCount + 7]->mX - 0x80;
            offsetY = gWashRicePictures.mLayerPictures[work->mSpotCount + 7]->mY - 0x60;
        } while (offsetX * offsetX + offsetY * offsetY > 0x1081);
        work->mSpotCount++;
    }
    if (work->mPlayFrames % 0x19 != 0) {
        return;
    }
    if ((work->mFlags & WASH_RICE_TURNED) == 0) {
        if (work->mStirSpeed < 0) {
            work->mStirSpeed = work->mStirSpeed + 5 < 0 ? (s16) (work->mStirSpeed + 5) : 0;
        }
        if (work->mStirSpeed > 0) {
            work->mStirSpeed = work->mStirSpeed - 5 > 0 ? (s16) (work->mStirSpeed - 5) : 0;
        }
    } else {
        work->mFlags &= (0xffff & ~WASH_RICE_TURNED);
    }
    if (work->mPrevStirSpeed == 0 && work->mStirSpeed == 0 && touch->mTouch != 1) {
        work->mIsStirring = FALSE;
    }
    work->mPrevStirSpeed = work->mStirSpeed;
}

void WashRiceFadeLayer(void) {
    struct WashRiceFadeWork *work;
    s32 frames;
    struct Picture *picture;
    struct Picture *secondPicture;

    work = GetCurrentTask();
    work->mFadeFrames = work->mFadeFrames + 1;
    frames = work->mFadeFrames;
    if (frames % 3 != 0) {
        return;
    }
    picture = gWashRicePictures.mLayerPictures[work->mLayerIndex];
    picture->mAlpha = picture->mAlpha - 1;
    if (gWashRiceVariants[gWashRiceVariant].mHasSecondLayers == TRUE) {
        secondPicture = gWashRicePictures.mLayerPictures[work->mLayerIndex + 3];
        secondPicture->mAlpha = secondPicture->mAlpha - 1;
    }
    if (gWashRicePictures.mLayerPictures[work->mLayerIndex]->mAlpha == 0) {
        work->mRemoveRequested = TRUE;
    }
}

void WashRiceScatter(void) {
    struct WashRiceScatterWork *work;
    s16 turn;
    s32 i;

    work = GetCurrentTask();
    turn = ABS(work->mStirSpeed) * 0x64;
    work->mScatterFrames++;
    if (work->mScatterFrames < 0x14) {
        for (i = 0; i < 0xa; i++) {
            gWashRiceSwirlPieces.mPieces[i].mRadius += 2;
            if (work->mAngleRises == FALSE) {
                gWashRiceSwirlPieces.mPieces[i].mAngle = gWashRiceSwirlPieces.mPieces[i].mAngle - turn >= 0
                                                             ? (u16) (gWashRiceSwirlPieces.mPieces[i].mAngle - turn)
                                                             : (u16) (0xffff - gWashRiceSwirlPieces.mPieces[i].mAngle);
                gWashRiceSwirlPieces.mPieces[i].mPicture->mX = gWashRiceSwirlPieces.mPieces[i].mRadius *
                                                                   FX_CosIdx(gWashRiceSwirlPieces.mPieces[i].mAngle) /
                                                                   0x1000 +
                                                               0x80;
                gWashRiceSwirlPieces.mPieces[i].mPicture->mY = gWashRiceSwirlPieces.mPieces[i].mRadius *
                                                                   FX_SinIdx(gWashRiceSwirlPieces.mPieces[i].mAngle) /
                                                                   0x1000 +
                                                               0x60;
            } else {
                gWashRiceSwirlPieces.mPieces[i].mAngle =
                    turn + gWashRiceSwirlPieces.mPieces[i].mAngle <= 0xffff
                        ? (u16) (turn + gWashRiceSwirlPieces.mPieces[i].mAngle)
                        : (u16) (turn + gWashRiceSwirlPieces.mPieces[i].mAngle - 0xffff);
                gWashRiceSwirlPieces.mPieces[i].mPicture->mX = gWashRiceSwirlPieces.mPieces[i].mRadius *
                                                                   FX_CosIdx(gWashRiceSwirlPieces.mPieces[i].mAngle) /
                                                                   0x1000 +
                                                               0x80;
                gWashRiceSwirlPieces.mPieces[i].mPicture->mY = gWashRiceSwirlPieces.mPieces[i].mRadius *
                                                                   FX_SinIdx(gWashRiceSwirlPieces.mPieces[i].mAngle) /
                                                                   0x1000 +
                                                               0x60;
            }
            if (work->mMode == 0) {
                PlacePicture(gWashRicePictures.mLayerPictures[i + 0x12], gWashRiceSwirlPieces.mPieces[i].mPicture->mX,
                             gWashRiceSwirlPieces.mPieces[i].mPicture->mY,
                             gWashRiceSwirlPieces.mPieces[i].mPicture->mPriority + 1);
                gWashRicePictures.mLayerPictures[i + 0x12]->mAngle = gWashRiceSwirlPieces.mPieces[i].mAngle;
            }
        }
        return;
    }
    work->mRemoveRequested = TRUE;
}

static inline u16 WashRiceRespawnRandom(u16 bound) {
    struct RandomState *random;

    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    if (bound == 0) {
        return random->mValue >> 0x10;
    }
    return ((random->mValue >> 0x10) * bound) >> 0x10;
}

void WashRiceRespawnSpots(void) {
    struct WashRiceWork *work;
    s32 i;
    u16 newX;
    u16 newY;
    s16 offsetX;
    s16 offsetY;

    work = GetCurrentTask();
    for (i = 0; i <= work->mSpotCount; i++) {
        if (IsPictureAnimFinished(gWashRicePictures.mLayerPictures[i + 7]) != 0 && WashRiceRespawnRandom(0xa) == 0) {
            SetPictureAnim(gWashRicePictures.mLayerPictures[i + 7], WashRiceRespawnRandom(2));
            do {
                newX = WashRiceRespawnRandom(0x8c) + 0x3a;
                newY = WashRiceRespawnRandom(0x8c) + 0x1a;
                gWashRicePictures.mLayerPictures[i + 7]->mX = newX;
                gWashRicePictures.mLayerPictures[i + 7]->mY = newY;
                offsetX = gWashRicePictures.mLayerPictures[i + 7]->mX - 0x80;
                offsetY = gWashRicePictures.mLayerPictures[i + 7]->mY - 0x60;
            } while (offsetX * offsetX + offsetY * offsetY > 0x1081);
        }
    }
}

void WashRiceWaitEnd(void) {
    struct WashRiceWork *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (work->mMode == 0) {
        WashRiceRespawnSpots();
    }
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}
