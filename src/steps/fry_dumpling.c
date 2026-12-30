#include "steps/fry_dumpling.h"
#include "file_path_and_open_close_commands.h"
#include "animation_controller_frame_playback.h"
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
#include "steps/melt_butter.h"
#include "widgets/piece_counter.h"
#include "system/touch.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "cooking/cooking_state_and_save_data.h"
#include "menu/error_screen.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "widgets/yaji.h"
#include "widgets/button.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "steps/pan_fry.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "steps/tenderize.h"
#include "registers.h"

// [0] sp00
// [1] sp10
// [2] main font
// [3] font
struct PictureFiles gFryDumplingFiles[4];

void FryDumplingInit(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    FryDumplingLoadScreen();
    FryDumplingLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    RequestNextScene(NULL);
    AddTask(FryDumplingStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = FryDumplingExit;
    SetDisplaysOn(1);
}

void FryDumplingExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x40; i++) {
        gFryDumplingPictures[i] = NULL;
    }
    FryDumplingRelease();
}

s32 FryDumplingLoadScreen(void) {
    s32 powerControl;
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
    powerControl = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = powerControl;
    return powerControl;
}

void FryDumplingLoad(void) {
    struct PictureFileNames fileNames[4] = {
        {{0, 0, "data/tonaki/obj/MG062_sp00.NCBR", "data/tonaki/obj/MG062_sp00.NCER", "data/tonaki/obj/MG062_sp00.NANR",
          "data/tonaki/obj/MG062_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG062_sp10.NCBR", "data/tonaki/obj/MG062_sp10.NCER", "data/tonaki/obj/MG062_sp10.NANR",
          "data/tonaki/obj/MG062_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    LoadPictureFiles(&fileNames[0], &gFryDumplingFiles[0]);
    LoadPictureFiles(&fileNames[1], &gFryDumplingFiles[1]);
    LoadPictureFiles(&fileNames[2], &gFryDumplingFiles[2]);
    LoadPictureFiles(&fileNames[3], &gFryDumplingFiles[3]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void FryDumplingRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gFryDumplingFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void FryDumplingStart(void) {
    struct FryDumplingWork *work;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mStateFrames = 0;
    work->mSoundTimer = 0;
    work->mPourIndex = 0;
    work->mTakenCount = 0;
    work->mTurnedCount = 0;
    FryDumplingPrintTitle();
    FryDumplingCreatePictures();
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(0xa8c);
    ShowPieceCounter(0x3e, 0xe);
    work->mUpdateCallback = FryDumplingWaitStart;
}

void FryDumplingWaitStart(void) {
    void (**updateSlot)();

    updateSlot = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    PlaySoundEffect(0x27);
    AddTask(AdvanceFryDumplingEffects, 0x15);
    *updateSlot = FryDumplingPlayStartPour;
}

s32 FryDumplingPrintTitle(void) {
    return PrintStepTitle(&gFryDumplingFiles[3]);
}

void FryDumplingCreatePictures(void) {
    s32 i;
    struct RandomState *random;
    u16 randomX;
    struct RandomState *randomY;

    GetCurrentTask();
    gFryDumplingPictures[0] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingFiles[0], 0, -1, 0);
    PlacePicture(gFryDumplingPictures[0], 0x80, 0x60, 0x14);
    for (i = 0; i < 6; i++) {
        gFryDumplingPictures[i + 0x3a] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingFiles[0], -1, 1, 0);
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        randomX = (u32) ((random->mValue >> 0x10) * 0xa0) >> 0x10;
        randomY = GetRandomState();
        randomY->mValue = randomY->mMultiplier * randomY->mValue + randomY->mIncrement;
        PlacePicture(gFryDumplingPictures[i + 0x3a], (s16) (randomX + 0x30),
                     (s16) ((u16) ((u32) ((randomY->mValue >> 0x10) * 0x28) >> 0x10) + 0x4c), 0xa);
    }
    for (i = 0; i < 3; i++) {
        gFryDumplingPictures[i + 0x2b] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingFiles[1], 1, -1, 0);
        PlacePicture(gFryDumplingPictures[i + 0x2b], (s16) (0xa3 - i * 0x23), 0x38,
                     (s16) (gFryDumplingPictures[0]->mPriority - 2));
        gFryDumplingPictures[i + 0x1d] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingFiles[1], 2, -1, 0);
        PlacePicture(gFryDumplingPictures[i + 0x1d], (s16) (0xa3 - i * 0x23), 0x38,
                     (s16) (gFryDumplingPictures[i + 0x2b]->mPriority - 2));
    }
    for (i = 3; i < 7; i++) {
        gFryDumplingPictures[i + 0x2b] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingFiles[1], 1, -1, 0);
        PlacePicture(gFryDumplingPictures[i + 0x2b], (s16) (0xb4 - (i - 3) * 0x23), 0x48,
                     (s16) (gFryDumplingPictures[0]->mPriority - 2));
        gFryDumplingPictures[i + 0x1d] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingFiles[1], 2, -1, 0);
        PlacePicture(gFryDumplingPictures[i + 0x1d], (s16) (0xb4 - (i - 3) * 0x23), 0x48,
                     (s16) (gFryDumplingPictures[i + 0x2b]->mPriority - 2));
    }
    for (i = 7; i < 0xb; i++) {
        gFryDumplingPictures[i + 0x2b] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingFiles[1], 1, -1, 0);
        PlacePicture(gFryDumplingPictures[i + 0x2b], (s16) (0xb4 - (i - 7) * 0x23), 0x60,
                     (s16) (gFryDumplingPictures[0]->mPriority - 2));
        gFryDumplingPictures[i + 0x1d] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingFiles[1], 2, -1, 0);
        PlacePicture(gFryDumplingPictures[i + 0x1d], (s16) (0xb4 - (i - 7) * 0x23), 0x60,
                     (s16) (gFryDumplingPictures[i + 0x2b]->mPriority - 2));
    }
    for (i = 0xb; i < 0xe; i++) {
        gFryDumplingPictures[i + 0x2b] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingFiles[1], 1, -1, 0);
        PlacePicture(gFryDumplingPictures[i + 0x2b], (s16) (0xa3 - (i - 0xb) * 0x23), 0x70,
                     (s16) (gFryDumplingPictures[0]->mPriority - 2));
        gFryDumplingPictures[i + 0x1d] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingFiles[1], 2, -1, 0);
        PlacePicture(gFryDumplingPictures[i + 0x1d], (s16) (0xa3 - (i - 0xb) * 0x23), 0x70,
                     (s16) (gFryDumplingPictures[i + 0x2b]->mPriority - 2));
    }
    gFryDumplingPictures[0x39] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingFiles[1], 8, -1, PICTURE_CELL_BOUNDS);
    PlacePicture(gFryDumplingPictures[0x39], 0xbc, 0x51, 2);
    for (i = 0; i < 0xe; i++) {
        gFryDumplingPictures[i + 0x1d] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingFiles[1], 2, -1, 0);
        PlacePicture(gFryDumplingPictures[i + 0x1d], gFryDumplingPictures[i + 0x2b]->mX,
                     gFryDumplingPictures[i + 0x2b]->mY, (s16) (gFryDumplingPictures[i + 0x2b]->mPriority - 2));
        gFryDumplingPictures[i + 0xf] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingFiles[1], 0xe, -1, 0);
        PlacePicture(gFryDumplingPictures[i + 0xf], gFryDumplingPictures[i + 0x1d]->mX, -0x32,
                     (s16) (gFryDumplingPictures[0x1d]->mPriority - 2));
    }
    gFryDumplingPictures[1] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingFiles[0], -1, 0, PICTURE_ROTATED);
    PlacePicture(gFryDumplingPictures[1], gFryDumplingPictures[0x39]->mX, (s16) (gFryDumplingPictures[0x39]->mY - 0x28),
                 1);
    gFryDumplingPictures[1]->mAngle = 0xbfff;
}

// Before pouring, flag 1 means the pressed jug is moving to the first hole
void FryDumplingPlayStartPour(void) {
    struct FryDumplingWork *work;
    struct Picture *slidJug;
    struct Picture *liftedJug;

    work = GetCurrentTask();
    GetTouch();
    if ((work->mFlags & 1) == 0 && GetClockState() == CLOCK_TIME_UP) {
        work->mUpdateCallback = FryDumplingSetResult;
        return;
    }
    if (IsPicturePressed(gFryDumplingPictures[0x39], 0) != 0) {
        gFryDumplingPictures[1]->mX = -0x32;
        work->mFlags = work->mFlags | 1;
    }
    if ((work->mFlags & 1) == 0) {
        return;
    }
    slidJug = gFryDumplingPictures[0x39];
    slidJug->mX = slidJug->mX - 5;
    liftedJug = gFryDumplingPictures[0x39];
    liftedJug->mY = liftedJug->mY - 5;
    if (gFryDumplingPictures[0x39]->mX <= 0xa3) {
        work->mFlags = 0;
        work->mUpdateCallback = FryDumplingPlayPour;
    }
}

void FryDumplingPlayPour(void) {
    struct FryDumplingWork *work;
    struct TouchState *touch;
    struct TouchPoint *pressed;
    s32 soundTimer;
    s32 pourFrames;
    s32 fillFrames;
    s32 flags;
    struct Picture *jug;
    s32 releaseFrames;

    work = GetCurrentTask();
    touch = GetTouch();
    pressed = GetPressedTouch();
    if (GetClockState() == CLOCK_TIME_UP) {
        work->mUpdateCallback = FryDumplingSetResult;
        return;
    }
    soundTimer = work->mSoundTimer;
    if (soundTimer > 0) {
        work->mSoundTimer = soundTimer - 1;
    }
    if (pressed->mPressed == 1 && IsPictureDown(gFryDumplingPictures[0x39], 0) != 0) {
        gFryDumplingPictures[1]->mX = -0x32;
        SetPictureCell(gFryDumplingPictures[0x39], 9);
        work->mFlags = work->mFlags | FRY_DUMPLING_FLAG_HELD;
        if (work->mSoundTimer == 0) {
            PlaySoundEffect(0x29);
            work->mSoundTimer = 0x78;
        }
    }
    if (touch->mTouch == 1 && (work->mFlags & FRY_DUMPLING_FLAG_HELD) != 0) {
        work->mStateFrames = work->mStateFrames + 1;
        pourFrames = work->mStateFrames;
        if (pourFrames % 0xa != 0) {
            return;
        }
        SetPictureCell(gFryDumplingPictures[work->mPourIndex + 0x1d], pourFrames / 0xa + 2);
        fillFrames = work->mStateFrames;
        if (fillFrames / 0xa < 4) {
            return;
        }
        SetPictureCell(gFryDumplingPictures[0x39], 8);
        work->mTakenCount = work->mTakenCount + 1;
        work->mDumplingStates[work->mPourIndex] = FRY_DUMPLING_SPOILED;
        FryDumplingPourNext();
        return;
    }
    flags = work->mFlags;
    if ((flags & FRY_DUMPLING_FLAG_HELD) != 0) {
        work->mFlags = flags & (0xffff & ~FRY_DUMPLING_FLAG_HELD);
    }
    SetPictureCell(gFryDumplingPictures[0x39], 8);
    jug = gFryDumplingPictures[0x39];
    PlacePicture(gFryDumplingPictures[1], jug->mX, jug->mY - 0x28, 1);
    releaseFrames = work->mStateFrames;
    if (releaseFrames / 0xa != 3) {
        return;
    }
    work->mDumplingStates[work->mPourIndex] = FRY_DUMPLING_POURED;
    work->mStateFrames = 0;
    FryDumplingPourNext();
}

void FryDumplingPourNext(void) {
    struct FryDumplingWork *work;
    s32 hasGoodHole;
    s32 i;

    work = GetCurrentTask();
    hasGoodHole = FALSE;
    work->mPourIndex = work->mPourIndex + 1;
    work->mStateFrames = 0;
    if ((work->mFlags & FRY_DUMPLING_FLAG_HELD) != 0) {
        work->mFlags = work->mFlags & (0xffff & ~FRY_DUMPLING_FLAG_HELD);
    }
    if (work->mPourIndex >= 0xe) {
        for (i = 0; i < 0xe; i++) {
            if (work->mDumplingStates[i] != FRY_DUMPLING_SPOILED) {
                SetPictureCell(gFryDumplingPictures[i + 0xf], 0xe);
                PlacePicture(gFryDumplingPictures[i + 0xf], gFryDumplingPictures[i + 0x1d]->mX,
                             gFryDumplingPictures[i + 0x1d]->mY - 0x96, gFryDumplingPictures[0x1d]->mPriority - 2);
            } else {
                SetPictureCell(gFryDumplingPictures[i + 0xf], 0x15);
                PlacePicture(gFryDumplingPictures[i + 0xf], gFryDumplingPictures[i + 0x1d]->mX,
                             gFryDumplingPictures[i + 0x1d]->mY, gFryDumplingPictures[0x1d]->mPriority - 2);
            }
            if (work->mDumplingStates[i] != FRY_DUMPLING_SPOILED) {
                hasGoodHole = TRUE;
            }
        }
        FreePictureAndClearPointer(&gFryDumplingPictures[1]);
        if (hasGoodHole != TRUE) {
            work->mUpdateCallback = FryDumplingSetResult;
            return;
        }
        PlaySoundEffect(0x19);
        PlaySoundEffect(0x19);
        PlaySoundEffect(0x19);
        work->mUpdateCallback = FryDumplingPlayDropPieces;
        return;
    }
    PlacePicture(gFryDumplingPictures[0x39], gFryDumplingPictures[work->mPourIndex + 0x2b]->mX,
                 gFryDumplingPictures[work->mPourIndex + 0x2b]->mY, 2);
    PlacePicture(gFryDumplingPictures[1], gFryDumplingPictures[0x39]->mX, gFryDumplingPictures[0x39]->mY - 0x28, 1);
}

void FryDumplingPlayDropPieces(void) {
    struct FryDumplingWork *work;
    s32 i;

    work = GetCurrentTask();
    work->mStateFrames++;
    if (gFryDumplingPictures[0x39]->mX <= 0x12c) {
        gFryDumplingPictures[0x39]->mX += 5;
    }
    for (i = 0; i < 0xe; i++) {
        if (work->mDumplingStates[i] != FRY_DUMPLING_SPOILED) {
            if (work->mStateFrames < 0x32) {
                gFryDumplingPictures[i + 0xf]->mY += 3;
            } else if (work->mStateFrames == 0x32) {
                gFryDumplingPictures[i + 0xf]->mY = gFryDumplingPictures[i + 0x1d]->mY;
                SetPictureAnim(gFryDumplingPictures[i + 0xf], 0);
                SetPictureCell(gFryDumplingPictures[i + 0x1d], 0x17);
            }
        }
    }
    if (work->mStateFrames >= 0x42) {
        work->mStateFrames = 0;
        work->mUpdateCallback = FryDumplingPlayCook;
    }
}

void FryDumplingPlayCook(void) {
    struct FryDumplingWork *work;
    struct RandomState *random;
    s32 i;
    s32 k;
    s32 j;
    s32 doneCount;

    work = GetCurrentTask();
    doneCount = 0;
    if (GetClockState() == CLOCK_TIME_UP) {
        work->mUpdateCallback = FryDumplingSetResult;
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStateFrames % 0x64 == 0 && work->mTakenCount < 0xe) {
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        k = (u16) (((random->mValue >> 0x10) * 2) >> 0x10) + 1;
        if (k + work->mTakenCount > 0xe) {
            k = 0xe - work->mTakenCount;
        }
        for (i = 0; i < k; i++) {
            do {
                random = GetRandomState();
                random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                j = (u16) (((random->mValue >> 0x10) * 0xe) >> 0x10);
            } while (work->mDumplingStates[j] != FRY_DUMPLING_POURED);
            gFryDumplingPictures[j + 1] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingFiles[0], -1, 0, 0);
            PlacePicture(gFryDumplingPictures[j + 1], gFryDumplingPictures[j + 0x2b]->mX,
                         gFryDumplingPictures[j + 0x2b]->mY - 0x14, gFryDumplingPictures[j + 0xf]->mPriority - 1);
            work->mDumplingStates[j] = FRY_DUMPLING_READY;
            work->mReadyFrames[j] = 0;
        }
        work->mTakenCount = work->mTakenCount + k;
    }
    FryDumplingCheckTurn();
    for (i = 0; i < 0xe; i++) {
        if (work->mDumplingStates[i] == FRY_DUMPLING_READY) {
            work->mReadyFrames[i] = work->mReadyFrames[i] + 1;
            if (work->mReadyFrames[i] % 0xc8 == 0) {
                SetPictureCell(gFryDumplingPictures[i + 0x1d], work->mReadyFrames[i] / 0xc8 + 0x11);
            }
            if (work->mReadyFrames[i] >= 0x190) {
                FreePictureAndClearPointer((&gFryDumplingPictures[i + 1]));
                gFryDumplingPictures[i + 1] = CreatePicture(PICTURE_KIND_3D_CELL, &gFryDumplingFiles[1], 0x15, -1, 0);
                PlacePicture(gFryDumplingPictures[i + 1], gFryDumplingPictures[i + 0x1d]->mX,
                             gFryDumplingPictures[i + 0x1d]->mY, gFryDumplingPictures[0x1d]->mPriority - 2);
                work->mDumplingStates[i] = FRY_DUMPLING_SPOILED;
            }
        }
        if (work->mDumplingStates[i] == FRY_DUMPLING_SPOILED || work->mDumplingStates[i] == FRY_DUMPLING_TURNED) {
            doneCount++;
        }
    }
    if (doneCount >= 0xe) {
        work->mUpdateCallback = FryDumplingSetResult;
    }
}

struct Picture *gFryDumplingPictures[0x40];

void FryDumplingCheckTurn(void) {
    struct FryDumplingWork *work;
    struct TouchState *touch;
    struct TouchPoint *pressed;
    s32 flags;
    s32 i;
    struct Picture *hole;
    s32 touchX;
    s32 holeX;
    s32 holeY;
    s32 touchY;
    s32 raiseEdge;
    s32 raiseY;
    s32 lowerEdge;
    s32 lowerY;
    struct RandomState *random;
    s32 *flagsPtr;

    work = GetCurrentTask();
    touch = GetTouch();
    pressed = GetPressedTouch();
    flags = work->mFlags;
    if ((flags & FRY_DUMPLING_FLAG_HELD) == 0) {
        for (i = 0; i < 0xe; i++) {
            hole = gFryDumplingPictures[i + 0x2b];
            holeX = hole->mX;
            touchX = touch->mX;
            if (holeX - 0xe <= touchX && touchX <= holeX + 0xe) {
                holeY = hole->mY;
                touchY = touch->mY;
                if (holeY - 0x10 <= touchY && touchY <= holeY + 0x10 && pressed->mPressed == 1 &&
                    work->mDumplingStates[i] == FRY_DUMPLING_READY) {
                    work->mTurnY = touchY;
                    work->mHeldIndex = i;
                    work->mFlags |= FRY_DUMPLING_FLAG_HELD;
                }
            }
        }
        return;
    }
    if (touch->mTouch != 1 || touch->mX < gFryDumplingPictures[work->mHeldIndex + 0x2b]->mX - 0x14 ||
        gFryDumplingPictures[work->mHeldIndex + 0x2b]->mX + 0x14 < touch->mX) {
        flagsPtr = &work->mFlags;
        work->mFlags = work->mFlags & (0xffff & ~FRY_DUMPLING_FLAG_HELD);
        if ((work->mFlags & FRY_DUMPLING_FLAG_RAISED) != 0) {
            *flagsPtr = *flagsPtr & (0xffff & ~FRY_DUMPLING_FLAG_RAISED);
        }
        return;
    }
    if ((flags & FRY_DUMPLING_FLAG_RAISED) == 0) {
        raiseEdge = work->mTurnY - 1;
        raiseY = touch->mY;
        if (raiseY < raiseEdge) {
            work->mFlags = flags | FRY_DUMPLING_FLAG_RAISED;
            work->mTurnY = touch->mY;
        }
    }
    if ((work->mFlags & FRY_DUMPLING_FLAG_RAISED) == 0) {
        return;
    }
    lowerEdge = work->mTurnY + 1;
    lowerY = touch->mY;
    if (lowerY <= lowerEdge) {
        return;
    }
    PlaySoundEffect(0x1a);
    work->mFlags = work->mFlags & (0xffff & ~FRY_DUMPLING_FLAG_HELD);
    work->mFlags = work->mFlags & (0xffff & ~FRY_DUMPLING_FLAG_RAISED);
    work->mDumplingStates[work->mHeldIndex] = FRY_DUMPLING_TURNED;
    FreePictureAndClearPointer(&(gFryDumplingPictures)[work->mHeldIndex + 0xf]);
    FreePictureAndClearPointer(&(gFryDumplingPictures)[work->mHeldIndex + 1]);
    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    SetPictureAnim(gFryDumplingPictures[work->mHeldIndex + 0x1d], (u16) (((random->mValue >> 0x10) * 2) >> 0x10) + 1);
    IncrementPieceCounter();
    work->mTurnedCount = work->mTurnedCount + 1;
}

void FryDumplingSetResult(void) {
    struct FryDumplingWork *work;
    s32 i;
    s32 turnedCount;
    s32 result;

    work = GetCurrentTask();
    turnedCount = 0;
    for (i = 0; i < 0xe; i++) {
        if (work->mDumplingStates[i] == FRY_DUMPLING_TURNED) {
            turnedCount++;
        }
    }
    result = turnedCount >= 0xe ? STEP_RESULT_GOOD : turnedCount >= 7 ? STEP_RESULT_FAIR : STEP_RESULT_POOR;
    RecordStepResultWrapper(result);
    work->mUpdateCallback = FryDumplingWaitEnd;
}

void FryDumplingWaitEnd(void) {
    struct FryDumplingWork *task;

    task = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    task->mRemoveRequested = TRUE;
}

void AdvanceFryDumplingEffects(void) {
    s32 i;
    s32 slot;
    struct RandomState *random;
    struct RandomState *randomX;
    u16 offsetX;
    struct RandomState *randomY;

    GetCurrentTask();
    for (i = 0; i < 6; i++) {
        slot = i + 0x3a;
        if (IsPictureAnimFinished(gFryDumplingPictures[slot]) != 0) {
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            if ((u16) (((random->mValue >> 0x10) * 0x1e) >> 0x10) == 0) {
                SetPictureAnim(gFryDumplingPictures[slot], 1);
                randomX = GetRandomState();
                randomX->mValue = randomX->mMultiplier * randomX->mValue + randomX->mIncrement;
                offsetX = ((randomX->mValue >> 0x10) * 0xa0) >> 0x10;
                randomY = GetRandomState();
                randomY->mValue = randomY->mMultiplier * randomY->mValue + randomY->mIncrement;
                PlacePicture(gFryDumplingPictures[slot], offsetX + 0x30,
                             (u16) (((randomY->mValue >> 0x10) * 0x28) >> 0x10) + 0x4c, 0xa);
            }
        }
    }
}
