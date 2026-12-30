#include "steps/arrange_plate.h"
#include "file_path_and_open_close_commands.h"
#include "animation_controller_frame_playback.h"
#include "fixed_arctangent.h"
#include "system/main.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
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
#include "widgets/piece_counter.h"
#include "system/touch.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "cooking/cooking_state_and_save_data.h"
#include "menu/error_screen.h"
#include "widgets/yaji.h"
#include "widgets/button.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "steps/tenderize.h"
#include "steps/stew.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "steps/melt_butter.h"
#include "registers.h"

// [0] ksp02
// [1] sp10
// [2] main font
// [3] font
struct PictureFiles gArrangePlateFiles[4];

void ArrangePlateInit(void) {
    struct SceneTask *task;
    struct CookingState *cooking;
    s32 i;
    s32 variant;

    task = GetCurrentTask();
    cooking = GetCooking();
    for (i = 0; i < 0x1d; i++) {
        gArrangePlatePictures.mFoodPictures[i] = NULL;
    }
    variant = cooking->mStepVariant;
    if (variant >= 9) {
        variant = 8;
    }
    gArrangePlateVariant = variant;
    ArrangePlateLoadScreen();
    ArrangePlateLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    RequestNextScene(NULL);
    AddTask(ArrangePlateStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = ArrangePlateExit;
    SetDisplaysOn(1);
}

void ArrangePlateExit(void) {
    s32 fileIndex;
    struct PictureFiles *allFiles;
    s32 j;
    struct CookingState *cooking;
    struct PictureFiles *files;

    cooking = GetCooking();
    DeleteAllTexts();
    if (cooking->mCookMode == COOK_MODE_RECIPE) {
        FreePicturesOfKind(PICTURE_KIND_SUB);
        FreePicturesWithoutFlags(0x2000);
        files = gArrangePlateFiles;
        fileIndex = 0;
        do {
            if (fileIndex != 1) {
                ReleasePictureFiles(files);
            }
            fileIndex++;
            files++;
        } while (fileIndex < 4);
        cooking->mExitCallback = ArrangePlateReleaseFood;
        return;
    }
    FreeAllPictures();
    allFiles = gArrangePlateFiles;
    j = 0;
    do {
        ReleasePictureFiles(allFiles);
        j++;
        allFiles++;
    } while (j < 4);
}
s32 gArrangePlateHasStandingFood[9] = {1, 0, 0, 0, 0, 0, 1, 0, 1};

s32 ArrangePlateLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[1] = {
        {{3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
         0,
         0,
         1},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&backgrounds[0], NULL);
    LoadCookUBackgrounds();
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void ArrangePlateLoad(void) {
    struct PictureFileNames pictureNames[4] = {
        {{0, 0, "data/com/obj/MG_b_ksp02.NCBR", "data/com/obj/MG_b_ksp02.NCER", 0, "data/com/obj/MG_b_ksp02.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG056_sp10*.NCBR", "data/tonaki/obj/MG056_sp10.NCER",
          "data/tonaki/obj/MG056_sp10.NANR", "data/tonaki/obj/MG056_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    SetPictureFileNumber(&pictureNames[1], 0x18, gArrangePlateVariant + 0xa);
    LoadPictureFiles(&pictureNames[0], &gArrangePlateFiles[0]);
    LoadPictureFiles(&pictureNames[1], &gArrangePlateFiles[1]);
    LoadPictureFiles(&pictureNames[2], &gArrangePlateFiles[2]);
    LoadPictureFiles(&pictureNames[3], &gArrangePlateFiles[3]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void ArrangePlateStart(void) {
    struct ArrangePlateWork *work;
    s32 i;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mToggleTimer = 0;
    work->mButtonTimer = 0;
    work->mFoodCount = 0;
    work->mStandingCount = 0;
    ArrangePlatePrintTitle();
    ArrangePlateCreatePictures();
    for (i = 0; i < 0x14; i++) {
        gArrangePlateFoodOrder[i] = -1;
        work->mFoodUsed[i] = FALSE;
    }
    work->mUpdateCallback = ArrangePlateWaitStart;
}

void ArrangePlateWaitStart(void) {
    s32 i;
    void (**work)();

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    for (i = 0; i < 6; i++) {
        ShowKeptButton(i, &gArrangePlateFiles[1], 0xf0 - (i / 6 << 5), 0xb0 - (i % 6 << 5), i + 3);
    }
    ShowKeptButton(7, &gArrangePlateFiles[1], 0xd0, 0x10, 0);
    if (gArrangePlateHasStandingFood[gArrangePlateVariant] == 1) {
        ShowKeptButton(6, &gArrangePlateFiles[1], 0xd0, 0x30, 9);
    }
    ShowKeptButton(8, &gArrangePlateFiles[1], 0x10, 0x10, 0xa);
    *work = ArrangePlatePlay;
}

s32 ArrangePlatePrintTitle(void) {
    return PrintStepTitle(&gArrangePlateFiles[3]);
}

void ArrangePlateCreatePictures(void) {
    struct Picture *backPicture;
    struct Picture *singlePiece;
    s32 i;
    struct Picture *finishPicture;
    void *removeModePicture;

    GetCurrentTask();
    backPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gArrangePlateFiles[0], 0, -1, 0x1000);
    gArrangePlatePictures.mPlatePicture = backPicture;
    PlacePicture(backPicture, 0x80, 0x60, 0x32);
    singlePiece = CreatePicture(PICTURE_KIND_3D_CELL, &gArrangePlateFiles[1], 0xb, -1, 0x2000);
    gArrangePlatePictures.mSinglePiecePicture = singlePiece;
    PlacePicture(singlePiece, -0x64, 0xb0, 0x30);
    for (i = 0; i < 0x14; i++) {
        gArrangePlatePictures.mFoodPictures[i] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gArrangePlateFiles[1], 0xe, -1, 0x2000);
        PlacePicture(gArrangePlatePictures.mFoodPictures[i], -0x64, 0xb0, 0x30);
    }
    if (gArrangePlateHasStandingFood[gArrangePlateVariant] == 1) {
        for (i = 0; i < 5; i++) {
            gArrangePlatePictures.mFoodPictures[i + 0x15] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gArrangePlateFiles[1], 0x14, -1, 0x2000);
            PlacePicture(gArrangePlatePictures.mFoodPictures[i + 0x15], -0x64, 0xb0, 0x30);
        }
    }
    finishPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gArrangePlateFiles[1], 0x15, -1, 0x1000);
    gArrangePlatePictures.mFinishPicture = finishPicture;
    PlacePicture(finishPicture, 0x1e, 0xa0, 0x30);
    removeModePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gArrangePlateFiles[1], 0x17, -1, 0);
    gArrangePlatePictures.mRemoveModePicture = removeModePicture;
    PlacePicture(removeModePicture, 0x80, 0x83, 2);
}

void ArrangePlatePlay(void) {
    struct ArrangePlateWork *work;
    s32 result;
    s32 toggleTimer;
    s32 buttonTimer;
    s32 button;
    s32 flags;
    s32 i;
    s32 j;

    work = GetCurrentTask();
    GetTouch();
    GetPressedTouch();
    if (IsPicturePressed(gArrangePlatePictures.mFinishPicture, FALSE) != FALSE) {
        PlaySoundEffect(1);
        SetPictureCell(gArrangePlatePictures.mFinishPicture, 0x16);
        result = (work->mFlags & ARRANGE_PLATE_FLAG_SINGLE_PLACED) != 0 ? STEP_RESULT_GOOD : STEP_RESULT_POOR;
        RecordStepResultWrapper(result);
        work->mUpdateCallback = ArrangePlateWaitEnd;
        return;
    }
    toggleTimer = work->mToggleTimer;
    if (toggleTimer > 0) {
        work->mToggleTimer = toggleTimer - 1;
    }
    buttonTimer = work->mButtonTimer;
    if (buttonTimer > 0) {
        work->mButtonTimer = buttonTimer - 1;
    }
    if (work->mButtonTimer == 1) {
        if ((work->mFlags & ARRANGE_PLATE_FLAG_REMOVE_MODE) != 0) {
            ShowKeptButton(8, &gArrangePlateFiles[1], 0x10, 0x10, 0x18);
        } else {
            ShowKeptButton(8, &gArrangePlateFiles[1], 0x10, 0x10, 0xa);
        }
    }
    button = GetAndClosePressedButton();
    if (button == 8 && work->mButtonTimer == 0) {
        flags = work->mFlags;
        if ((flags & ARRANGE_PLATE_FLAG_REMOVE_MODE) == 0) {
            if (work->mStandingCount + work->mFoodCount <= 0 && (flags & ARRANGE_PLATE_FLAG_SINGLE_PLACED) == 0) {
                PlaySoundEffect(4);
            } else {
                CloseButton(8);
                work->mButtonTimer = 0x24;
                work->mToggleTimer = 0x23;
                PlaySoundEffect(0x15);
                gArrangePlatePictures.mRemoveModePicture->mY = 0x60;
                work->mFlags = work->mFlags | ARRANGE_PLATE_FLAG_REMOVE_MODE;
                if ((work->mFlags & ARRANGE_PLATE_FLAG_SINGLE_PLACED) == 0) {
                    CloseButton(7);
                }
                if ((work->mFlags & ARRANGE_PLATE_FLAG_FOOD_FULL) == 0) {
                    for (j = 0; j < 6; j++) {
                        CloseButton(j);
                    }
                }
                if (work->mStandingCount < 5 && gArrangePlateHasStandingFood[gArrangePlateVariant] == 1) {
                    CloseButton(6);
                }
            }
        } else if (work->mToggleTimer == 0) {
            CloseButton(8);
            gArrangePlatePictures.mRemoveModePicture->mY = 0x83;
            PlaySoundEffect(0x15);
            work->mButtonTimer = 0x24;
            work->mFlags = work->mFlags & (0xffff & ~ARRANGE_PLATE_FLAG_REMOVE_MODE);
            if ((work->mFlags & ARRANGE_PLATE_FLAG_FOOD_FULL) == 0) {
                for (i = 0; i < 6; i++) {
                    ShowKeptButton(i, &gArrangePlateFiles[1], 0xf0 - (i / 6 << 5), 0xb0 - (i % 6 << 5), i + 3);
                }
            }
            if ((work->mFlags & ARRANGE_PLATE_FLAG_SINGLE_PLACED) == 0) {
                ShowKeptButton(7, &gArrangePlateFiles[1], 0xd0, 0x10, 0);
            }
            if (work->mStandingCount < 5 && gArrangePlateHasStandingFood[gArrangePlateVariant] == 1) {
                ShowKeptButton(6, &gArrangePlateFiles[1], 0xd0, 0x30, 9);
            }
        }
    }
    if ((work->mFlags & ARRANGE_PLATE_FLAG_REMOVE_MODE) == 0) {
        ArrangePlatePlayAdd(button);
        return;
    }
    ArrangePlatePlayRemove();
}

s32 gArrangePlateVariant;
s16 gArrangePlateFoodOrder[0x14];
struct ArrangePlatePictures gArrangePlatePictures;

s16 gArrangePlateStandingOrder[6];

void ArrangePlatePlayAdd(s32 button) {
    struct ArrangePlateWork *work;
    struct TouchPoint *pressed;
    struct RandomState *random;
    s32 j;
    s32 i;
    s32 k;
    struct TouchState *touch;

    work = GetCurrentTask();
    touch = GetTouch();
    pressed = GetPressedTouch();
    if (button == 7 && (work->mFlags & ARRANGE_PLATE_FLAG_SINGLE_PLACED) == 0) {
        PlacePicture(gArrangePlatePictures.mSinglePiecePicture, 0x80, 0x60, 0x31);
        work->mFlags |= ARRANGE_PLATE_FLAG_SINGLE_PLACED;
        CloseButton(7);
        PlaySoundEffect(0xc);
    }
    if (work->mStandingCount < 5 && button == 6) {
        do {
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            gArrangePlatePictures.mFoodPictures[work->mStandingCount + 0x15]->mX =
                (u16) ((random->mValue >> 0x10) * 0xa0 >> 0x10) + 0x30;
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            gArrangePlatePictures.mFoodPictures[work->mStandingCount + 0x15]->mY =
                (u16) ((random->mValue >> 0x10) * 0x78 >> 0x10) + 0x24;
        } while (ArrangePlateIsOnPlate(gArrangePlatePictures.mFoodPictures[work->mStandingCount + 0x15]->mX,
                                       gArrangePlatePictures.mFoodPictures[work->mStandingCount + 0x15]->mY) == 0);
        gArrangePlatePictures.mFoodPictures[work->mStandingCount + 0x15]->mPriority = work->mStandingCount + 0xb;
        gArrangePlateStandingOrder[work->mStandingCount] = work->mStandingCount;
        work->mStandingCount++;
        ArrangePlateSortStandingFood();
        if (work->mStandingCount >= 5) {
            CloseButton(6);
        }
        PlaySoundEffect(0xc);
    }
    if (work->mFoodCount < 0x14) {
        for (i = 0; i < 6; i++) {
            if (button == i) {
                for (j = 0; j < 0x14; j++) {
                    if (work->mFoodUsed[j] == 0) {
                        k = j;
                        work->mFoodUsed[j] = TRUE;
                        break;
                    }
                }
                if (k == -1) {
                    break;
                }
                SetPictureCell(gArrangePlatePictures.mFoodPictures[k], i + 0xe);
                do {
                    random = GetRandomState();
                    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                    gArrangePlatePictures.mFoodPictures[k]->mX = (u16) ((random->mValue >> 0x10) * 0xa0 >> 0x10) + 0x30;
                    random = GetRandomState();
                    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                    gArrangePlatePictures.mFoodPictures[k]->mY = (u16) ((random->mValue >> 0x10) * 0x78 >> 0x10) + 0x24;
                } while (ArrangePlateIsOnPlate(gArrangePlatePictures.mFoodPictures[k]->mX,
                                               gArrangePlatePictures.mFoodPictures[k]->mY) == 0);
                gArrangePlateFoodOrder[work->mFoodCount] = k;
                gArrangePlatePictures.mFoodPictures[k]->mPriority = 0x30 - work->mFoodCount;
                PlaySoundEffect(0xc);
                work->mFoodCount++;
            }
        }
    }
    if (work->mFoodCount == 0x14 && (work->mFlags & ARRANGE_PLATE_FLAG_FOOD_FULL) == 0) {
        for (i = 0; i < 6; i++) {
            CloseButton(i);
        }
        work->mFlags |= ARRANGE_PLATE_FLAG_FOOD_FULL;
    }
    if (gArrangePlateHasStandingFood[gArrangePlateVariant] == 1) {
        for (i = 0; i < work->mStandingCount; i++) {
            if (gArrangePlatePictures.mFoodPictures[(s16) (gArrangePlateStandingOrder[i] + 0x15)]->mX - 0x18 <=
                    touch->mX &&
                touch->mX <=
                    gArrangePlatePictures.mFoodPictures[(s16) (gArrangePlateStandingOrder[i] + 0x15)]->mX + 0x18 &&
                gArrangePlatePictures.mFoodPictures[(s16) (gArrangePlateStandingOrder[i] + 0x15)]->mY - 0x20 <=
                    touch->mY &&
                touch->mY <=
                    gArrangePlatePictures.mFoodPictures[(s16) (gArrangePlateStandingOrder[i] + 0x15)]->mY - 8 &&
                pressed->mPressed == 1) {
                work->mFlags |= ARRANGE_PLATE_FLAG_DRAG_STANDING;
                work->mDragIndex = gArrangePlateStandingOrder[i] + 0x15;
                gArrangePlatePictures.mFoodPictures[gArrangePlateStandingOrder[i] + 0x15]->mPriority = 0;
                PlaySoundEffect(0xb);
                work->mUpdateCallback = ArrangePlateDrag;
                return;
            }
        }
    }
    i = ArrangePlatePickFood();
    if (i != -1) {
        work->mPickedFood = i;
        work->mDragIndex = (u16) i;
        gArrangePlatePictures.mFoodPictures[i]->mPriority = 6;
        work->mFlags |= ARRANGE_PLATE_FLAG_DRAG_FOOD;
        PlaySoundEffect(0xb);
        work->mUpdateCallback = ArrangePlateDrag;
        return;
    }
    if (IsPicturePressed(gArrangePlatePictures.mSinglePiecePicture, FALSE) != FALSE) {
        work->mFlags |= ARRANGE_PLATE_FLAG_DRAG_SINGLE;
        work->mDragIndex = 0x14;
        PlaySoundEffect(0xb);
        work->mUpdateCallback = ArrangePlateDrag;
    }
}

void ArrangePlatePlayRemove(void) {
    struct ArrangePlateWork *work;
    struct TouchPoint *pressed;
    s32 i;
    struct TouchState *touch;
    s32 j;
    s32 k;

    work = GetCurrentTask();
    touch = GetTouch();
    pressed = GetPressedTouch();
    if (gArrangePlateHasStandingFood[gArrangePlateVariant] == 1) {
        for (i = 0; i < work->mStandingCount; i++) {
            j = gArrangePlateStandingOrder[i];
            if (gArrangePlatePictures.mFoodPictures[(s16) (j + 0x15)]->mX - 0x18 <= touch->mX &&
                touch->mX <= gArrangePlatePictures.mFoodPictures[(s16) (j + 0x15)]->mX + 0x18 &&
                gArrangePlatePictures.mFoodPictures[(s16) (j + 0x15)]->mY - 0x20 <= touch->mY &&
                touch->mY <= gArrangePlatePictures.mFoodPictures[(s16) (j + 0x15)]->mY - 8 && pressed->mPressed == 1) {
                for (; j < work->mStandingCount - 1; j++) {
                    gArrangePlatePictures.mFoodPictures[j + 0x15]->mX =
                        gArrangePlatePictures.mFoodPictures[j + 0x16]->mX;
                    gArrangePlatePictures.mFoodPictures[j + 0x15]->mY =
                        gArrangePlatePictures.mFoodPictures[j + 0x16]->mY;
                    gArrangePlatePictures.mFoodPictures[j + 0x15]->mPriority =
                        gArrangePlatePictures.mFoodPictures[j + 0x16]->mPriority;
                }
                gArrangePlatePictures.mFoodPictures[work->mStandingCount + 0x14]->mX = -0x64;
                work->mStandingCount--;
                for (k = 0; k < work->mStandingCount; k++) {
                    gArrangePlateStandingOrder[k] = k;
                }
                PlaySoundEffect(0x16);
                ArrangePlateSortStandingFood();
                return;
            }
        }
    }
    i = ArrangePlatePickFood();
    if (i != -1) {
        gArrangePlatePictures.mFoodPictures[i]->mX = -0x32;
        work->mFoodUsed[i] = FALSE;
        work->mFoodCount--;
        PlaySoundEffect(0x16);
        if (work->mFlags & ARRANGE_PLATE_FLAG_FOOD_FULL) {
            work->mFlags &= (0xffff & ~ARRANGE_PLATE_FLAG_FOOD_FULL);
        }
        return;
    }
    if (IsPicturePressed(gArrangePlatePictures.mSinglePiecePicture, FALSE) != FALSE) {
        gArrangePlatePictures.mSinglePiecePicture->mY = -0x50;
        if (work->mFlags & ARRANGE_PLATE_FLAG_SINGLE_PLACED) {
            work->mFlags &= (0xffff & ~ARRANGE_PLATE_FLAG_SINGLE_PLACED);
        }
        PlaySoundEffect(0x16);
    }
}

void ArrangePlateDrag(void) {
    struct ArrangePlateWork *work;
    struct TouchState *touch;
    u16 touchY;
    s32 x;
    s32 y;

    work = GetCurrentTask();
    touch = GetTouch();
    touchY = touch->mY;
    if (touch->mTouch != 1) {
        if (work->mFlags & ARRANGE_PLATE_FLAG_DRAG_FOOD) {
            gArrangePlateFoodOrder[work->mFoodCount - 1] = work->mPickedFood;
            gArrangePlatePictures.mFoodPictures[work->mPickedFood]->mPriority = 0x30 - (work->mFoodCount - 1);
        }
        if (work->mFlags & ARRANGE_PLATE_FLAG_DRAG_STANDING) {
            ArrangePlateSortStandingFood();
        }
        if (work->mFlags & ARRANGE_PLATE_FLAG_DRAG_SINGLE) {
            work->mFlags &= (0xffff & ~ARRANGE_PLATE_FLAG_DRAG_SINGLE);
        }
        if (work->mFlags & ARRANGE_PLATE_FLAG_DRAG_FOOD) {
            work->mFlags &= (0xffff & ~ARRANGE_PLATE_FLAG_DRAG_FOOD);
        }
        if (work->mFlags & ARRANGE_PLATE_FLAG_DRAG_STANDING) {
            work->mFlags &= (0xffff & ~ARRANGE_PLATE_FLAG_DRAG_STANDING);
        }
        work->mUpdateCallback = ArrangePlatePlay;
        return;
    }
    if (work->mDragIndex >= 0x15 && work->mDragIndex <= 0x1a) {
        touchY += 0x10;
    }
    if (ArrangePlateIsOnPlate(touch->mX, touchY) != 0) {
        gArrangePlatePictures.mFoodPictures[work->mDragIndex]->mX = touch->mX;
        gArrangePlatePictures.mFoodPictures[work->mDragIndex]->mY = touchY;
        return;
    }
    x = touch->mX - 0x80;
    y = touchY - 0x60;
    gArrangePlatePictures.mFoodPictures[work->mDragIndex]->mX = FX_CosIdx(FX_Atan2Idx(y, x)) * 0x50 / 0x1000 + 0x80;
    gArrangePlatePictures.mFoodPictures[work->mDragIndex]->mY = FX_SinIdx(FX_Atan2Idx(y, x)) * 0x3c / 0x1000 + 0x60;
}

void ArrangePlateWaitEnd(void) {
    struct ArrangePlateWork *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

// Takes the topmost pressed food out of the draw order and returns it, or -1.
s32 ArrangePlatePickFood(void) {
    struct ArrangePlateWork *work;
    s32 orderIndex;
    s32 found;
    s32 food;

    work = GetCurrentTask();
    found = -1;
    for (orderIndex = work->mFoodCount - 1; orderIndex >= 0; orderIndex--) {
        if (IsPicturePressed(gArrangePlatePictures.mFoodPictures[gArrangePlateFoodOrder[orderIndex]], FALSE) != FALSE) {
            found = orderIndex;
            food = gArrangePlateFoodOrder[orderIndex];
            break;
        }
    }
    if (found == -1) {
        return -1;
    }
    for (; found < work->mFoodCount - 1; found++) {
        gArrangePlateFoodOrder[found] = gArrangePlateFoodOrder[found + 1];
        gArrangePlatePictures.mFoodPictures[gArrangePlateFoodOrder[found]]->mPriority = 0x30 - found;
    }
    gArrangePlateFoodOrder[work->mFoodCount - 1] = -1;
    return food;
}

void ArrangePlateSortStandingFood(void) {
    struct ArrangePlateWork *work;
    s32 i;
    s32 j;
    s16 first;
    s16 second;

    work = GetCurrentTask();
    for (i = 0; i < work->mStandingCount - 1; i++) {
        for (j = i + 1; j < work->mStandingCount; j++) {
            second = gArrangePlateStandingOrder[j];
            first = gArrangePlateStandingOrder[i];
            if (gArrangePlatePictures.mFoodPictures[first + 0x15]->mY <
                gArrangePlatePictures.mFoodPictures[second + 0x15]->mY) {
                gArrangePlateStandingOrder[i] = second;
                gArrangePlateStandingOrder[j] = first;
            }
        }
    }
    for (i = 0; i < work->mStandingCount; i++) {
        gArrangePlatePictures.mFoodPictures[gArrangePlateStandingOrder[i] + 0x15]->mPriority = i + 0xa;
    }
}

// TRUE when the point is nearer the screen centre than the 0x50 by 0x3c ellipse point at its angle.
BOOL ArrangePlateIsOnPlate(s32 pointX, s32 pointY) {
    s32 offsetX;
    s32 edgeX;
    s32 offsetY;
    s32 edgeY;

    offsetX = pointX - 0x80;
    edgeX = FX_CosIdx(FX_Atan2Idx(pointY - 0x60, offsetX)) * 0x50 / 0x1000;
    offsetY = pointY - 0x60;
    edgeY = FX_SinIdx(FX_Atan2Idx(offsetY, offsetX)) * 0x3c / 0x1000;
    return offsetX * offsetX + offsetY * offsetY < edgeX * edgeX + edgeY * edgeY;
}

void ArrangePlateReleaseFood(void) {
    FreePicturesWithFlags(0x2000);
    ReleasePictureFiles(&gArrangePlateFiles[1]);
}
