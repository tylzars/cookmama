#include "steps/peel_egg.h"
#include "steps/beat_egg.h"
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
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "steps/slice_up.h"
#include "widgets/piece_counter.h"
#include "system/touch.h"
#include "registers.h"
#include "steps/separate_yolk.h"
#include "steps/separate_sprouts.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "steps/melt_butter.h"
#include "steps/deep_fry.h"
#include "steps/pour_pot.h"
#include "system/memory_and_string_wrappers.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "widgets/yaji.h"
#include "widgets/button.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"

void PeelEggInit(void) {
    struct SceneTask *task;
    struct CookingState *cooking;
    struct PeelEggWork *work;
    s32 i;
    s32 unused;
    struct RandomState *random;
    s32 slot;

    task = GetCurrentTask();
    PeelEggLoadScreen();
    PeelEggLoad();
    cooking = GetCooking();
    gPeelEggCooking = cooking;
    cooking->mStage.mStageCount = 4;
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    RequestNextScene(NULL);
    work = (struct PeelEggWork *) AddTask(PeelEggWaitStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = PeelEggExit;
    PrintStepTitle(&gPeelEggFiles[2]);
    work->mDoneCount = 0;
    work->mRoundCount = 3;
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_RUNNING);
    SetClockFrameCount(0x7d0);
    ShowPieceCounter(0x21, work->mRoundCount);
    i = 0;
    unused = 0;
    do {
        random = GetRandomState();
        slot = i + 0x11;
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        gPeelEggSprites.mSprites[slot] = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelEggFiles[0], -1,
                                                       (u16) ((u32) ((random->mValue >> 0x10) * 2) >> 0x10), 0);
        PlacePicture(gPeelEggSprites.mSprites[slot], -0x32, 0, 7);
        gPeelEggCrumbs[i].mFalling = FALSE;
        i++;
    } while (i < 0x10);
    NopPeelEggRound();
    PeelEggCreatePictures();
    SetDisplaysOn(TRUE);
}

void PeelEggWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() == 0) {
        *updateCallback = PeelEggStartRound;
    }
}

void PeelEggExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x22; i++) {
        gPeelEggSprites.mSprites[i] = NULL;
    }
    PeelEggRelease();
}

struct PeelEggSpotPosition gPeelEggSpotPositions[9] = {{-14, -41},  {0xf, -37}, {-15, -22},   {-30, 0},   {3, -4},
                                                       {-11, 0x19}, {0x13, -7}, {0x1f, 0x15}, {0xb, 0x2d}};
struct PeelEggPosition gPeelEggPiecePositions[8] = {{0, -53},    {-13, 0},    {-27, -19}, {5, -24},
                                                    {0x1d, -11}, {-11, 0x1f}, {8, 0x14},  {0x1d, 0x22}};
struct PeelEggPieceSpots gPeelEggPieceSpots[8] = {{{0, 1, -1, 0, 0}}, {{2, 3, 4, 5, -1}}, {{0, 2, 3, -1, 0}},
                                                  {{0, 1, 2, 4, 6}},  {{1, 6, 7, -1, 0}}, {{3, 5, 8, -1, 0}},
                                                  {{4, 5, 6, 7, 8}},  {{7, 8, -1, 0, 0}}};

s32 PeelEggLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg00_c00a.NCGR", "data/com/bg/MG_bg00_c00a.NCLR", "data/com/bg/MG_bg00_c00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&background, NULL);
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void PeelEggLoad(void) {
    struct PictureFileNames pictureNames[3] = {
        {{0, 0, "data/tonaki/obj/MG033_sp00.NCBR", "data/tonaki/obj/MG033_sp00.NCER", "data/tonaki/obj/MG033_sp00.NANR",
          "data/tonaki/obj/MG033_sp00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    LoadPictureFiles(&pictureNames[0], &gPeelEggFiles[0]);
    LoadPictureFiles(&pictureNames[1], &gPeelEggFiles[1]);
    LoadPictureFiles(&pictureNames[2], &gPeelEggFiles[2]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

struct CookingState *gPeelEggCooking;
struct PeelEggSpriteList gPeelEggSprites;
struct PeelEggCrumb gPeelEggCrumbs[0x10];
// 0: Sp00
// 1: MainFont
// 2: Font
struct PictureFiles gPeelEggFiles[3];

void PeelEggRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gPeelEggFiles[0];
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 3);
}

void PeelEggStartRound(void) {
    struct PeelEggWork *work;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mUnk_28 = 0;
    MemsetWrapper(work->mTapCounts, 0, 0x12);
    MemsetWrapper(work->mPeeled, 0, 0x10);
    work->mUpdateCallback = PeelEggPlay;
}

void NopPeelEggRound(void) {}

void PeelEggCreatePictures(void) {
    s32 i;

    GetCurrentTask();
    gPeelEggSprites.mBaseSprite = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelEggFiles[0], 0, -1, 0);
    PlacePicture(gPeelEggSprites.mBaseSprite, 0x80, 0x60, 0xa);
    for (i = 0; i < 8; i++) {
        gPeelEggSprites.mSprites[i] = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelEggFiles[0], i + 1, -1, 0);
        PlacePicture(gPeelEggSprites.mSprites[i], gPeelEggPiecePositions[i].mX + 0x80,
                     gPeelEggPiecePositions[i].mY + 0x60, 9);
    }
    for (i = 0; i < 9; i++) {
        gPeelEggSprites.mSprites[i + 8] = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelEggFiles[0], i * 3 + 0xa, -1, 0);
        PlacePicture(gPeelEggSprites.mSprites[i + 8], gPeelEggSpotPositions[i].mX + 0x80,
                     gPeelEggSpotPositions[i].mY + 0x60, 8);
    }
}

static inline u16 SliceUpRandomBelow(u16 limit) {
    struct RandomState *random;

    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    if (limit == 0) {
        return random->mValue >> 0x10;
    }
    return ((random->mValue >> 0x10) * limit) >> 0x10;
}

void PeelEggPlay(void) {
    struct PeelEggWork *work;
    s32 i;
    s32 j;
    BOOL allDone;
    struct PeelEggDropWork *task;

    work = GetCurrentTask();
    GetTouch();
    if (GetClockState() == CLOCK_TIME_UP ||
        (gPeelEggCooking->mCookMode != COOK_MODE_SINGLE_STEP && work->mDoneCount >= work->mRoundCount)) {
        PeelEggSetResult();
        return;
    }
    for (i = 0; i < 9; i++) {
        if (IsPicturePressed(gPeelEggSprites.mSprites[i + 8], 0) != 0 && work->mTapCounts[i] < 3) {
            work->mTapCounts[i]++;
            if (work->mTapCounts[i] < 3) {
                SetPictureCell(gPeelEggSprites.mSprites[i + 8], i * 3 + 0xa + work->mTapCounts[i]);
            } else {
                gPeelEggSprites.mSprites[i + 8]->mX = -0x32;
            }
            PlaySoundEffect(0x6e);
            return;
        }
    }
    if ((work->mFlags & 1) == 0) {
        for (i = 0; i < 8; i++) {
            if (IsPicturePressed(gPeelEggSprites.mSprites[i], 0) != 0 && work->mPeeled[i] == FALSE) {
                allDone = TRUE;
                for (j = 0; j < 5; j++) {
                    if (gPeelEggPieceSpots[i].mSpots[j] == -1) {
                        break;
                    }
                    if (work->mTapCounts[gPeelEggPieceSpots[i].mSpots[j]] < 3) {
                        allDone = FALSE;
                        break;
                    }
                }
                if (allDone == TRUE) {
                    gPeelEggSprites.mSprites[i]->mPriority = 6;
                    work->mPieceIndex = i;
                    work->mPeeled[work->mPieceIndex] = TRUE;
                    task = (struct PeelEggDropWork *) AddTask(PeelEggDropPiece, 0x15);
                    task->mSpeed = 6;
                    task->mPieceIndex = work->mPieceIndex;
                    PlaySoundEffect(0x6f);
                    for (j = 0; j < 2; j++) {
                        PlacePicture(gPeelEggSprites.mSprites[j + 0x11 + i * 2],
                                     gPeelEggPiecePositions[i].mX + 0x76 + SliceUpRandomBelow(0x14),
                                     gPeelEggPiecePositions[i].mY + 0x56 + SliceUpRandomBelow(0x14), 3);
                        gPeelEggCrumbs[i * 2 + j].mFalling = TRUE;
                        gPeelEggCrumbs[i * 2 + j].mSpeed = SliceUpRandomBelow(2) + 2;
                    }
                    break;
                }
            }
        }
    }
    PeelEggUpdateCrumbs();
    allDone = TRUE;
    for (j = 0; j < 8; j++) {
        if (work->mPeeled[j] == FALSE) {
            allDone = FALSE;
        }
    }
    if (allDone == TRUE) {
        work->mUpdateCallback = PeelEggNextRound;
    }
}

void PeelEggUpdateCrumbs(void) {
    s32 i;
    s32 slot;
    struct Picture *sprite;
    struct Picture *moved;

    GetCurrentTask();
    for (i = 0; i < 0x10; i++) {
        if (gPeelEggCrumbs[i].mFalling == TRUE) {
            slot = i + 0x11;
            sprite = gPeelEggSprites.mSprites[slot];
            sprite->mY = sprite->mY + gPeelEggCrumbs[i].mSpeed;
            moved = gPeelEggSprites.mSprites[slot];
            if (moved->mY >= 0xc0) {
                moved->mY = 0xfa;
                gPeelEggCrumbs[i].mFalling = FALSE;
            }
        }
    }
}

void PeelEggDropPiece(void) {
    struct PeelEggDropWork *work;
    struct Picture *sprite;
    struct Picture *moved;

    work = GetCurrentTask();
    sprite = gPeelEggSprites.mSprites[work->mPieceIndex];
    sprite->mY = sprite->mY + work->mSpeed;
    moved = gPeelEggSprites.mSprites[work->mPieceIndex];
    if (moved->mY >= 0xc0) {
        moved->mY = 0xfa;
        work->mRemoveRequested = TRUE;
    }
}

void PeelEggNextRound(void) {
    struct PeelEggWork *work;
    s32 i;

    work = GetCurrentTask();
    PeelEggUpdateCrumbs();
    gPeelEggSprites.mBaseSprite->mY -= 4;
    if (gPeelEggSprites.mBaseSprite->mY >= -0x3c) {
        return;
    }
    if (gPeelEggSprites.mBaseSprite != NULL) {
        FreePictureAndClearPointer(&gPeelEggSprites.mBaseSprite);
    }
    for (i = 0; i < 8; i++) {
        if (gPeelEggSprites.mSprites[i] != NULL) {
            FreePictureAndClearPointer(&gPeelEggSprites.mSprites[i]);
        }
    }
    for (i = 0; i < 9; i++) {
        if (gPeelEggSprites.mSprites[i + 8] != NULL) {
            FreePictureAndClearPointer(&gPeelEggSprites.mSprites[i + 8]);
        }
    }
    work->mDoneCount++;
    IncrementPieceCounter();
    NopPeelEggRound();
    if (gPeelEggCooking->mCookMode == COOK_MODE_SINGLE_STEP || work->mDoneCount < work->mRoundCount) {
        PeelEggCreatePictures();
    }
    work->mUpdateCallback = PeelEggStartRound;
}

void PeelEggSetResult(void) {
    struct PeelEggWork *work;
    s32 doneCount;
    s32 result;
    struct CookingState *cooking;

    work = GetCurrentTask();
    doneCount = work->mDoneCount;
    result = doneCount >= work->mRoundCount ? STEP_RESULT_GOOD : doneCount > 1 ? STEP_RESULT_FAIR : STEP_RESULT_POOR;
    cooking = gPeelEggCooking;
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        cooking->mStage.mPoints = doneCount;
        gPeelEggCooking->mStage.mOutcome = STAGE_OUTCOME_OVER;
    }
    RecordStepResultWrapper(result);
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = PeelEggWaitEnd;
}

void PeelEggWaitEnd(void) {
    struct PeelEggWork *work;

    work = GetCurrentTask();
    GetPressedTouch();
    PeelEggUpdateCrumbs();
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}
