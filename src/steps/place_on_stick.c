#include "steps/place_on_stick.h"
#include "steps/coat.h"
#include "file_path_and_open_close_commands.h"
#include "system/task_and_memory_block.h"
#include "wireless/wireless_session.h"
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
#include "steps/tenderize.h"
#include "steps/stew.h"
#include "steps/melt_butter.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "steps/separate_yolk.h"
#include "widgets/piece_counter.h"
#include "system/touch.h"
#include "registers.h"
#include "steps/toss_pan.h"
#include "steps/separate_sprouts.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "steps/beat_egg.h"
#include "steps/pour_pot.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "widgets/yaji.h"
#include "widgets/button.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "cooking/cooking_state_and_save_data.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"

struct PlaceOnStickPiece gPlaceOnStickPieces[36];
s16 gPlaceOnStickVariant;
struct PictureFiles gPlaceOnStickFiles[4];
// 0: Sp00
// 1: Sp10
// 2: MainFont
// 3: Font
struct PlaceOnStickPictures gPlaceOnStickPictures;

s16 gPlaceOnStickTraySpotTaken[18];

void PlaceOnStickInit(void) {
    struct SceneTask *task;
    struct PlaceOnStickWork *work;
    s16 i;

    task = GetCurrentTask();
    gPlaceOnStickCooking = GetCooking();
    if (gPlaceOnStickCooking->mCookMode != COOK_MODE_SINGLE_STEP) {
        gPlaceOnStickVariant = gPlaceOnStickCooking->mStepVariant >= 2 ? 1 : gPlaceOnStickCooking->mStepVariant;
    } else {
        gPlaceOnStickVariant = 0;
    }
    gPlaceOnStickCooking->mStage.mStageCount = 3;
    PlaceOnStickLoadScreen();
    PlaceOnStickLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    PlaceOnStickPrintTitle();
    for (i = 0; i < 0x12; i++) {
        gPlaceOnStickTraySpotTaken[i] = 0;
    }
    for (i = 0; i < 0x24; i++) {
        gPlaceOnStickPieces[i].mKind = i % 3;
        gPlaceOnStickPieces[i].mStickIndex = -1;
        gPlaceOnStickPieces[i].mStackPos = -1;
        gPlaceOnStickPictures.mPictures[i + 0xc] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gPlaceOnStickFiles[1], gPlaceOnStickPieces[i].mKind << 1, -1, 0);
        if (i < 0xc) {
            gPlaceOnStickTraySpotTaken[i] = 1;
            gPlaceOnStickPieces[i].mTraySpot = i;
            PlacePicture(gPlaceOnStickPictures.mPictures[i + 0xc], (s16) (i / 6 * 0x16 + 0xdc),
                         (s16) (i % 6 * 0x14 + 0x28), 2);
        } else {
            PlacePicture(gPlaceOnStickPictures.mPictures[i + 0xc], (s16) (i / 6 * 0x16 + 0xdc), -0x32, 2);
        }
    }
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_RUNNING);
    ShowPieceCounter(0x1d, 3);
    RequestNextScene(NULL);
    work = (struct PlaceOnStickWork *) AddTask(PlaceOnStickStart, 0x10);
    work->mCorrectCount = 0;
    work->mRoundCount = 0;
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = PlaceOnStickExit;
    SetDisplaysOn(TRUE);
}

void PlaceOnStickExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x44; i++) {
        gPlaceOnStickPictures.mPictures[i] = NULL;
    }
    PlaceOnStickRelease();
}

s32 PlaceOnStickLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg02_a00a.NCGR", "data/com/bg/MG_bg02_a00a.NCLR", "data/com/bg/MG_bg02_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_a00b.NCGR", 0, "data/com/bg/MG_bg01_a00b.NSCR"}, 0, 1, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadCookUBackgrounds();
    LoadPaletteRange(0, 1, 5, 8, "data/com/bg/MG_bg01_a00b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                     (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void PlaceOnStickLoad(void) {
    struct PictureFileNames names[4] = {
        {{0, 0, "data/tonaki/obj/MG029_sp00*.NCBR", "data/tonaki/obj/MG029_sp00.NCER", 0,
          "data/tonaki/obj/MG029_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG029_sp10.NCBR", "data/tonaki/obj/MG029_sp10.NCER", 0,
          "data/tonaki/obj/MG029_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    if (gPlaceOnStickVariant == 0) {
        SetPictureFileNumber(&names[1], 0x18, 0xb);
    } else {
        SetPictureFileNumber(&names[1], 0x18, 0xa);
    }
    LoadPictureFiles(&names[0], &gPlaceOnStickFiles[0]);
    LoadPictureFiles(&names[1], &gPlaceOnStickFiles[1]);
    LoadPictureFiles(&names[2], &gPlaceOnStickFiles[2]);
    LoadPictureFiles(&names[3], &gPlaceOnStickFiles[3]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void PlaceOnStickRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gPlaceOnStickFiles[0];
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void PlaceOnStickStart(void) {
    struct PlaceOnStickWork *work;
    s32 i;
    s32 stick;
    s32 level;
    struct RandomState *random;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mStateFrames = 0;
    work->mStackedCount = 0;
    work->mHeldPieceIndex = 0;
    work->mSpareUsedCount = 0;
    if (gPlaceOnStickCooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        work->mStickCount = gPlaceOnStickCooking->mStage.mStageIndex + 1;
        if (gPlaceOnStickCooking->mStage.mStageIndex == 0) {
            work->mCorrectLimit = 7;
        } else if (gPlaceOnStickCooking->mStage.mStageIndex == 0) {
            work->mCorrectLimit = 8;
        } else {
            work->mCorrectLimit = 9;
        }
    } else {
        work->mStickCount = 1;
        work->mCorrectLimit = 3;
    }
    if (work->mStickCount > 3) {
        work->mStickCount = 3;
    }
    if (work->mStickCount > 3) {
        work->mStickCount = 3;
    }
    for (i = 0; i < 0x24; i++) {
        gPlaceOnStickPieces[i].mStickIndex = -1;
        gPlaceOnStickPieces[i].mStackPos = -1;
        gPlaceOnStickPieces[i].mSpareAdded = 0;
        gPlaceOnStickPieces[i].mSnapLatch = 0;
        gPlaceOnStickPieces[i].mTakenFromTray = 0;
        gPlaceOnStickPieces[i].mStacked = 0;
    }
    SetClockFrameCount((s16) (work->mStickCount * 0x4b0));
    SetClockState(CLOCK_RUNNING);
    for (stick = 0; stick < work->mStickCount; stick++) {
        for (level = 0; level < 4; level++) {
            work->mPlacedKinds[stick][level] = -1;
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            work->mWantedKinds[stick][level] = ((random->mValue >> 0x10) * 3) >> 0x10;
        }
        work->mStackCounts[stick] = 0;
    }
    PlaceOnStickCreatePictures();
    work->mUpdateCallback = PlaceOnStickWaitStart;
}

void PlaceOnStickWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    gPlaceOnStickPictures.mPromptPicture->mY = 0xb0;
    *updateCallback = PlaceOnStickWaitTouch;
}

void PlaceOnStickPrintTitle(void) {
    PrintStepTitle(&gPlaceOnStickFiles[3]);
}

void PlaceOnStickCreatePictures(void) {
    struct PlaceOnStickWork *work;
    s32 i;
    s32 stick;

    work = GetCurrentTask();
    for (i = 0; i < work->mStickCount; i++) {
        gPlaceOnStickPictures.mPictures[i + 0x3c] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gPlaceOnStickFiles[0], 0, -1, 0);
        PlacePicture(gPlaceOnStickPictures.mPictures[i + 0x3c],
                     (s16) ((i == 0   ? 0
                             : i == 1 ? -0x3c
                                      : 0x3c) +
                            0x78),
                     0x64, 4);
    }
    for (stick = 0; stick < work->mStickCount; stick++) {
        for (i = 0; i < 4; i++) {
            gPlaceOnStickPictures.mPictures[i + 0x30 + stick * 4] = CreatePicture(
                PICTURE_KIND_3D_CELL, &gPlaceOnStickFiles[1], work->mWantedKinds[stick][i] << 1, -1, 0x8008);
            PlacePicture(gPlaceOnStickPictures.mPictures[i + 0x30 + stick * 4],
                         gPlaceOnStickPictures.mPictures[stick + 0x3c]->mX, (s16) (0x78 - i * 0x14), 1);
        }
    }
    gPlaceOnStickPictures.mTrayPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPlaceOnStickFiles[0], 1, -1, 0);
    PlacePicture(gPlaceOnStickPictures.mTrayPicture, 0xf2, 0x60, 0x14);
    gPlaceOnStickPictures.mPromptPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPlaceOnStickFiles[0], 4, -1, 0);
    PlacePicture(gPlaceOnStickPictures.mPromptPicture, 0x80, 0xc8, 0xa);
}

void PlaceOnStickWaitTouch(void) {
    struct PlaceOnStickWork *work;
    struct TouchPoint *press;
    s32 i;

    work = GetCurrentTask();
    press = GetPressedTouch();
    if (GetClockState() == CLOCK_TIME_UP) {
        work->mUpdateCallback = PlaceOnStickSetResult;
        return;
    }
    if (press->mPressed != 1) {
        return;
    }
    for (i = 0; i < work->mStickCount << 2; i++) {
        FreePictureAndClearPointer(&gPlaceOnStickPictures.mPictures[i + 0x30]);
    }
    gPlaceOnStickPictures.mPromptPicture->mY = 0xc8;
    SetClockState(CLOCK_STOPPED);
    StopSound(0xe);
    StopSound(0xf);
    StopSound(0x10);
    work->mUpdateCallback = PlaceOnStickPlay;
}

void PlaceOnStickPlay(void) {
    struct PlaceOnStickWork *work;
    struct TouchState *touch;
    s32 held;
    s16 prevY;
    s16 i;
    s16 other;
    s32 found;
    s32 height;
    struct RandomState *random;
    s16 spot;
    s32 spare;
    s16 prevX;
    s32 clear;
    s32 nearStick;

    work = GetCurrentTask();
    touch = GetTouch();
    found = 0;
    if (GetClockState() == CLOCK_TIME_UP) {
        work->mUpdateCallback = PlaceOnStickSetResult;
        return;
    }
    if ((work->mFlags & PLACE_ON_STICK_DRAGGING) == 0) {
        for (i = 0; i < 0x24; i++) {
            if (IsPicturePressed(gPlaceOnStickPictures.mPictures[i + 0xc], 0) != 0) {
                if (gPlaceOnStickPieces[i].mStackPos == -1) {
                    found = 1;
                } else if (gPlaceOnStickPieces[i].mStackPos ==
                           work->mStackCounts[gPlaceOnStickPieces[i].mStickIndex] - 1) {
                    work->mStackedCount--;
                    work->mStackCounts[gPlaceOnStickPieces[i].mStickIndex]--;
                    gPlaceOnStickPieces[i].mStackPos = -1;
                    gPlaceOnStickPieces[i].mStacked = 0;
                    found = 1;
                }
                if (found == 1) {
                    work->mHeldPieceIndex = i;
                    if (gPlaceOnStickPieces[i].mTakenFromTray == 0) {
                        gPlaceOnStickTraySpotTaken[gPlaceOnStickPieces[i].mTraySpot] = 0;
                        gPlaceOnStickPieces[i].mTakenFromTray = 1;
                    }
                    work->mFlags |= PLACE_ON_STICK_DRAGGING;
                    gPlaceOnStickPictures.mPictures[i + 0xc]->mPriority = 2;
                    PlaySoundEffect(0xb);
                    return;
                }
            }
        }
        return;
    }
    held = work->mHeldPieceIndex + 0xc;
    if (touch->mTouch != 1) {
        work->mFlags &= (0xffff & ~PLACE_ON_STICK_DRAGGING);
        gPlaceOnStickPictures.mPictures[held]->mPriority = 2;
        return;
    }
    prevY = gPlaceOnStickPictures.mPictures[held]->mY;
    gPlaceOnStickPictures.mPictures[held]->mY = touch->mY;
    if (gPlaceOnStickPictures.mPictures[held]->mY < 0x34) {
        gPlaceOnStickPieces[work->mHeldPieceIndex].mStickIndex = -1;
    }
    for (i = 0; i < work->mStickCount; i++) {
        if (gPlaceOnStickPictures.mPictures[held]->mX - 8 <= gPlaceOnStickPictures.mPictures[i + 0x3c]->mX + 2 &&
            gPlaceOnStickPictures.mPictures[i + 0x3c]->mX - 2 <= gPlaceOnStickPictures.mPictures[held]->mX + 8 &&
            gPlaceOnStickPictures.mPictures[held]->mY - 8 <= gPlaceOnStickPictures.mPictures[i + 0x3c]->mY + 0x30 &&
            gPlaceOnStickPictures.mPictures[i + 0x3c]->mY - 0x30 <= gPlaceOnStickPictures.mPictures[held]->mY + 8) {
            gPlaceOnStickPieces[work->mHeldPieceIndex].mStickIndex = i;
            for (other = 0; other < 0x24; other++) {
                if (other != work->mHeldPieceIndex && i == gPlaceOnStickPieces[other].mStickIndex) {
                    if ((prevY < gPlaceOnStickPictures.mPictures[other + 0xc]->mY &&
                         gPlaceOnStickPieces[other].mStacked == 0 &&
                         gPlaceOnStickPictures.mPictures[other + 0xc]->mY - 0x10 <=
                             gPlaceOnStickPictures.mPictures[held]->mY) ||
                        (prevY >= gPlaceOnStickPictures.mPictures[other + 0xc]->mY &&
                         PlaceOnStickDoPicturesOverlap(gPlaceOnStickPictures.mPictures[held],
                                                       gPlaceOnStickPictures.mPictures[other + 0xc]) != 0)) {
                        found = 1;
                        break;
                    }
                }
            }
            if (prevY > 0x94 || work->mStackCounts[i] >= 4 || found == 1) {
                gPlaceOnStickPictures.mPictures[held]->mY = prevY;
                return;
            }
            height = work->mStackCounts[i] * 0x14;
            if (gPlaceOnStickPictures.mPictures[held]->mY < 0x6e - height &&
                gPlaceOnStickPieces[work->mHeldPieceIndex].mSnapLatch == 1) {
                gPlaceOnStickPieces[work->mHeldPieceIndex].mSnapLatch = 0;
                return;
            }
            if (0x78 - height > gPlaceOnStickPictures.mPictures[held]->mY) {
                return;
            }
            gPlaceOnStickPictures.mPictures[held]->mY = 0x78 - height;
            if (gPlaceOnStickPieces[work->mHeldPieceIndex].mSnapLatch == 1) {
                return;
            }
            PlaySoundEffect(0x42);
            gPlaceOnStickPieces[work->mHeldPieceIndex].mStackPos = work->mStackCounts[i];
            if (gPlaceOnStickPieces[work->mHeldPieceIndex].mSpareAdded == 0 && work->mSpareUsedCount < 0x18) {
                do {
                    random = GetRandomState();
                    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                    spot = (u16) ((u32) ((random->mValue >> 0x10) * 0xc) >> 0x10);
                } while (gPlaceOnStickTraySpotTaken[spot] == 1);
                gPlaceOnStickTraySpotTaken[spot] = 1;
                gPlaceOnStickPieces[work->mSpareUsedCount + 0xc].mTraySpot = spot;
                gPlaceOnStickPieces[work->mSpareUsedCount + 0xc].mKind =
                    gPlaceOnStickPieces[work->mHeldPieceIndex].mKind;
                spare = work->mSpareUsedCount + 0x18;
                PlacePicture(gPlaceOnStickPictures.mPictures[spare], (s16) (spot / 6 * 0x16 + 0xdc),
                             (s16) (spot % 6 * 0x14 + 0x28), 2);
                SetPictureCell(gPlaceOnStickPictures.mPictures[spare],
                               gPlaceOnStickPieces[work->mHeldPieceIndex].mKind * 2);
                work->mSpareUsedCount++;
                gPlaceOnStickPieces[work->mHeldPieceIndex].mSpareAdded = 1;
            }
            work->mPlacedKinds[i][work->mStackCounts[i]] = gPlaceOnStickPieces[work->mHeldPieceIndex].mKind;
            work->mStackedCount++;
            work->mStackCounts[i]++;
            work->mFlags &= (0xffff & ~PLACE_ON_STICK_DRAGGING);
            gPlaceOnStickPieces[work->mHeldPieceIndex].mSnapLatch = 1;
            gPlaceOnStickPieces[work->mHeldPieceIndex].mStacked = TRUE;
            if (work->mStackedCount >= work->mStickCount * 4) {
                PlaceOnStickJudge();
            }
            return;
        }
        gPlaceOnStickPieces[work->mHeldPieceIndex].mStickIndex = -1;
    }
    prevX = gPlaceOnStickPictures.mPictures[held]->mX;
    clear = 1;
    for (i = 0; i < work->mStickCount; i++) {
        if (gPlaceOnStickPictures.mPictures[held]->mX - 0x10 > gPlaceOnStickPictures.mPictures[i + 0x3c]->mX + 2 ||
            gPlaceOnStickPictures.mPictures[i + 0x3c]->mX - 2 > gPlaceOnStickPictures.mPictures[held]->mX + 0x10 ||
            gPlaceOnStickPictures.mPictures[held]->mY - 8 > gPlaceOnStickPictures.mPictures[i + 0x3c]->mY + 0x30 ||
            gPlaceOnStickPictures.mPictures[i + 0x3c]->mY - 0x30 > gPlaceOnStickPictures.mPictures[held]->mY + 8) {
            gPlaceOnStickPictures.mPictures[held]->mX = touch->mX;
            if (gPlaceOnStickPictures.mPictures[held]->mX - 0x10 <= gPlaceOnStickPictures.mPictures[i + 0x3c]->mX + 2 &&
                gPlaceOnStickPictures.mPictures[i + 0x3c]->mX - 2 <= gPlaceOnStickPictures.mPictures[held]->mX + 0x10 &&
                gPlaceOnStickPictures.mPictures[held]->mY - 8 <= gPlaceOnStickPictures.mPictures[i + 0x3c]->mY + 0x30 &&
                gPlaceOnStickPictures.mPictures[i + 0x3c]->mY - 0x30 <= gPlaceOnStickPictures.mPictures[held]->mY + 8) {
                clear = 0;
                nearStick = i;
            }
        } else {
            clear = 0;
            nearStick = i;
        }
        gPlaceOnStickPictures.mPictures[held]->mX = prevX;
    }
    gPlaceOnStickPictures.mPictures[held]->mX = prevX;
    if (clear == 1 || gPlaceOnStickPictures.mPictures[held]->mY < 0x3e) {
        gPlaceOnStickPictures.mPictures[held]->mX = touch->mX;
        return;
    }
    if (gPlaceOnStickPictures.mPictures[held]->mX < gPlaceOnStickPictures.mPictures[nearStick + 0x3c]->mX) {
        gPlaceOnStickPictures.mPictures[held]->mX = gPlaceOnStickPictures.mPictures[nearStick + 0x3c]->mX - 0x18;
    } else {
        gPlaceOnStickPictures.mPictures[held]->mX = gPlaceOnStickPictures.mPictures[nearStick + 0x3c]->mX + 0x18;
    }
    if (gPlaceOnStickPieces[work->mHeldPieceIndex].mStickIndex != -1) {
        return;
    }
    work->mFlags &= (0xffff & ~PLACE_ON_STICK_DRAGGING);
    gPlaceOnStickPictures.mPictures[held]->mPriority = 1;
}

void PlaceOnStickJudge(void) {
    struct PlaceOnStickWork *work;
    s32 j;
    s32 i;
    s32 matched;

    work = GetCurrentTask();
    for (i = 0; i < work->mStickCount; i++) {
        matched = 1;
        for (j = 0; j < 4; j++) {
            gPlaceOnStickPictures.mPictures[i * 4 + j] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gPlaceOnStickFiles[1], work->mWantedKinds[i][j] * 2, -1, 0);
            PlacePicture(gPlaceOnStickPictures.mPictures[i * 4 + j], gPlaceOnStickPictures.mPictures[i + 0x3c]->mX,
                         0x78 - j * 0x14, 1);
            gPlaceOnStickPictures.mPictures[i * 4 + j]->mAlpha = 0;
            if (work->mPlacedKinds[i][j] != work->mWantedKinds[i][j]) {
                matched = 0;
            }
        }
        if (matched == 1) {
            work->mCorrectCount++;
            gPlaceOnStickPictures.mPictures[i + 0x3f] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gPlaceOnStickFiles[0], 2, -1, 0);
            IncrementPieceCounter();
        } else {
            gPlaceOnStickPictures.mPictures[i + 0x3f] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gPlaceOnStickFiles[0], 3, -1, 0);
            work->mFlags |= PLACE_ON_STICK_FAILED;
        }
        PlacePicture(gPlaceOnStickPictures.mPictures[i + 0x3f], gPlaceOnStickPictures.mPictures[i + 0x3c]->mX, 0x19, 1);
    }
    work->mRoundCount++;
    work->mUpdateCallback = PlaceOnStickShowAnswer;
    work->mStateFrames = 0;
}

struct CookingState *gPlaceOnStickCooking;

void PlaceOnStickShowAnswer(void) {
    struct PlaceOnStickWork *work;
    struct TouchPoint *press;
    s32 i;

    work = GetCurrentTask();
    press = GetPressedTouch();
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStateFrames <= 0x1e) {
        for (i = 0; i < work->mStickCount * 4; i++) {
            gPlaceOnStickPictures.mPictures[i]->mX -= 1;
            gPlaceOnStickPictures.mPictures[i]->mAlpha = work->mStateFrames * 0x1f / 0x1e;
        }
    }
    if (press->mPressed != 1 && work->mStateFrames < 0x190) {
        return;
    }
    work->mStateFrames = 0;
    if (work->mCorrectCount >= work->mCorrectLimit) {
        work->mUpdateCallback = PlaceOnStickSetResult;
        return;
    }
    if ((work->mFlags & PLACE_ON_STICK_FAILED) != 0) {
        work->mUpdateCallback = PlaceOnStickSetResult;
        return;
    }
    for (i = 0; i < 0x44; i++) {
        if (i < 0xc || i >= 0x30) {
            FreePictureAndClearPointer(&gPlaceOnStickPictures.mPictures[i]);
        }
    }
    for (i = 0; i < 0xc; i++) {
        PlacePicture(gPlaceOnStickPictures.mPictures[i + 0xc], (s16) (i / 6 * 0x16 + 0xdc), (s16) (i % 6 * 0x14 + 0x28),
                     2);
        gPlaceOnStickPieces[i].mTraySpot = i;
        gPlaceOnStickTraySpotTaken[i] = 1;
    }
    for (i = 0xc; i < 0x24; i++) {
        PlacePicture(gPlaceOnStickPictures.mPictures[i + 0xc], (s16) (i / 6 * 0x16 + 0xdc), -0x14, 2);
    }
    SetClockFrames(0);
    work->mUpdateCallback = PlaceOnStickStart;
}

void PlaceOnStickSetResult(void) {
    struct PlaceOnStickWork *work;
    s32 correct;
    s32 result;
    struct CookingState *cooking;
    s32 stage;
    s32 lastStage;

    work = GetCurrentTask();
    correct = work->mCorrectCount;
    if (correct >= work->mCorrectLimit) {
        cooking = gPlaceOnStickCooking;
        stage = cooking->mStage.mStageIndex;
        lastStage = cooking->mStage.mStageCount - 1;
        if (lastStage <= stage) {
            cooking->mStage.mOutcome = STAGE_OUTCOME_CLEARED;
        }
        result = STEP_RESULT_GOOD;
    } else if (correct >= 2) {
        result = STEP_RESULT_FAIR;
        gPlaceOnStickCooking->mStage.mOutcome = result;
    } else {
        result = STEP_RESULT_POOR;
        gPlaceOnStickCooking->mStage.mOutcome = STAGE_OUTCOME_OVER;
    }
    RecordStepResultWrapper(result);
    work->mUpdateCallback = PlaceOnStickWaitEnd;
}

void PlaceOnStickWaitEnd(void) {
    struct PlaceOnStickWork *task;

    task = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    task->mRemoveRequested = TRUE;
}

BOOL PlaceOnStickDoPicturesOverlap(struct Picture *first, struct Picture *second) {
    u8 firstRect[8];
    u8 secondRect[8];

    GetPictureRect(first, (struct Rect *) firstRect);
    GetPictureRect(second, (struct Rect *) secondRect);
    return DoRectsOverlap((struct Rect *) firstRect, (struct Rect *) secondRect);
}
