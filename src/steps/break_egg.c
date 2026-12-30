#include "steps/break_egg.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "file_path_and_open_close_commands.h"
#include "animation_controller_frame_playback.h"
#include "system/main.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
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
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "widgets/yaji.h"
#include "widgets/button.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "registers.h"

void BreakEggInit(void) {
    struct SceneTask *task;
    struct CookingState *cooking;

    task = GetCurrentTask();
    BreakEggLoadScreen();
    BreakEggLoad();
    cooking = GetCooking();
    gBreakEggCooking = cooking;
    if (cooking->mCookMode != COOK_MODE_SINGLE_STEP) {
        cooking->mStage.mStageCount = 3;
    } else {
        cooking->mStage.mStageCount = 4;
    }
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    CreateFirstYaji(&gBreakEggFiles[1]);
    RequestNextScene(NULL);
    AddTask(BreakEggStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = BreakEggExit;
    SetDisplaysOn(1);
}

void BreakEggExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 8; i++) {
        gBreakEggPictures.mPictures[i] = NULL;
    }
    BreakEggRelease();
}
struct PictureFiles gBreakEggFiles[5] = {0};

s32 BreakEggLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg01_c01a.NCGR", "data/com/bg/MG_bg01_c01a.NCLR", "data/com/bg/MG_bg01_c01a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&background, NULL);
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0x18, 0, 0);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

s16 gBreakEggBowlBounds[4];

// [0] sp00
// [1] sp10
// [2] upper sp10
// [3] main font
// [4] font

struct BreakEggPictures gBreakEggPictures;

void BreakEggLoad(void) {
    struct PictureFileNames pictureNames[5] = {
        {{0, 0, "data/tonaki/obj/MG016_sp00.NCBR", "data/tonaki/obj/MG016_sp00.NCER", "data/tonaki/obj/MG016_sp00.NANR",
          "data/tonaki/obj/MG016_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG016_sp10.NCBR", "data/tonaki/obj/MG016_sp10.NCER", "data/tonaki/obj/MG016_sp10.NANR",
          "data/tonaki/obj/MG016_sp10.NCLR"}},
        {{2, "data/tonaki/obj/MG016_sp10.NCGR", 0, "data/tonaki/obj/MG016_sp10.NCER", 0,
          "data/tonaki/obj/MG016_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 20992, 1024}},
    };

    LoadPictureFiles(&pictureNames[0], &gBreakEggFiles[0]);
    LoadPictureFiles(&pictureNames[1], &gBreakEggFiles[1]);
    LoadPictureFiles(&pictureNames[2], &gBreakEggFiles[2]);
    LoadPictureFiles(&pictureNames[3], &gBreakEggFiles[3]);
    LoadPictureFiles(&pictureNames[4], &gBreakEggFiles[4]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void BreakEggRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gBreakEggFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 5);
}

void BreakEggStart(void) {
    struct BreakEggWork *work;

    work = GetCurrentTask();
    work->mWaitFrames = 0;
    work->mFlags = 0;
    work->mHitCount = 0;
    BreakEggCreateUpperPictures();
    BreakEggCreatePictures();
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(0x320);
    ShowPieceCounter(0x10, 3);
    work->mUpdateCallback = BreakEggWaitStart;
}

void BreakEggWaitStart(void) {
    void (**work)();

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *work = BreakEggPlay;
}

void BreakEggCreateUpperPictures(void) {
    s32 i;

    PrintStepTitle(&gBreakEggFiles[4]);
    for (i = 0; i < 3; i++) {
        gBreakEggPictures.mPictures[i + 1] =
            CreatePicture(PICTURE_KIND_SUB, &gBreakEggFiles[2], 1, -1, PICTURE_SUB_OBJ_MODE);
        gBreakEggPictures.mPictures[i + 1]->mX = i * 0x14 + 0x14;
        gBreakEggPictures.mPictures[i + 1]->mY = 0xa0;
        gBreakEggPictures.mPictures[i + 1]->mAlpha = 0;
    }
}

void BreakEggCreatePictures(void) {
    gBreakEggPictures.mPictures[0] = CreatePicture(PICTURE_KIND_3D_CELL, &gBreakEggFiles[0], 0, -1, 0);
    PlacePicture(gBreakEggPictures.mPictures[0], 0x32, 0x8b, 0xa);
    gBreakEggPictures.mEggPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gBreakEggFiles[1], 1, -1, 0);
    PlacePicture(gBreakEggPictures.mEggPicture, 0xc8, 0x3c, 3);
    gBreakEggPictures.mFrontPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gBreakEggFiles[0], 4, -1, 0);
    PlacePicture(gBreakEggPictures.mFrontPicture, 0xc8, 0x3c, (s16) (gBreakEggPictures.mEggPicture->mPriority - 1));
    gBreakEggPictures.mOffsetPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gBreakEggFiles[0], 2, -1, 0);
    PlacePicture(gBreakEggPictures.mOffsetPicture, 0x120, 0x9c, (s16) (gBreakEggPictures.mPictures[0]->mPriority - 1));
    gBreakEggPictures.mContentsPicture =
        CreatePicture(PICTURE_KIND_3D_CELL, &gBreakEggFiles[1], 0, -1, PICTURE_SUB_OBJ_MODE);
    PlacePicture(gBreakEggPictures.mContentsPicture, 0xc8, 0x3c, 0xb);
    gBreakEggPictures.mContentsPicture->mAlpha = 0;
    gBreakEggBowlBounds[2] = gBreakEggPictures.mPictures[0]->mX - 0x28;
    gBreakEggBowlBounds[0] = gBreakEggPictures.mPictures[0]->mX + 0x28;
    gBreakEggBowlBounds[1] = gBreakEggPictures.mPictures[0]->mY - 0x14;
    gBreakEggBowlBounds[3] = gBreakEggPictures.mPictures[0]->mY + 0x14;
    ShowYaji(0x8a, 0x56, 0, 2);
}

void BreakEggPlay(void) {
    struct BreakEggWork *work;
    struct TouchState *touch;
    struct TouchPoint *press;
    BOOL isOnEgg;
    s32 touchX;
    struct Picture *egg;
    s32 eggX;
    s32 touchY;
    s32 eggY;
    s32 *flags;
    struct Picture *frontBase;
    struct Picture *offsetBase;

    work = GetCurrentTask();
    touch = GetTouch();
    press = GetPressedTouch();
    isOnEgg = FALSE;
    if (GetClockState() == CLOCK_TIME_UP && (work->mFlags & BREAK_EGG_CRACKED) == 0) {
        BreakEggSetResult();
        return;
    }
    touchX = touch->mX;
    if ((touchX - 0x10 > 0x6a || touch->mY < 0x6b) && touch->mTouch == 1) {
        egg = gBreakEggPictures.mEggPicture;
        eggX = egg->mX;
        if (eggX - 0x20 <= touchX && touchX <= eggX + 0x30) {
            touchY = touch->mY;
            eggY = egg->mY;
            if (eggY - 0x20 <= touchY && touchY <= eggY + 0x20) {
                isOnEgg = TRUE;
            }
        }
    }
    if (isOnEgg == TRUE) {
        work->mFlags = work->mFlags | BREAK_EGG_HELD;
        SetYajiState(YAJI_STATE_HIDE2);
        if (press->mPressed == 1) {
            gBreakEggPictures.mEggPicture->mX = touch->mX - 0x10;
            gBreakEggPictures.mEggPicture->mY = touch->mY;
            work->mPrevEggX = gBreakEggPictures.mEggPicture->mX;
            work->mPrevEggY = gBreakEggPictures.mEggPicture->mY;
        }
    }
    BreakEggDragEgg();
    if ((work->mFlags & BREAK_EGG_TRACKING) != 0) {
        BreakEggTrackWeakHit();
    }
    if ((work->mFlags & BREAK_EGG_CRACKED) != 0 && IsPictureAnimFinished(gBreakEggPictures.mEggPicture) != 0) {
        if ((work->mFlags & BREAK_EGG_OPENING) == 0) {
            SetPictureAnim(gBreakEggPictures.mFrontPicture, 0);
            SetPictureAnim(gBreakEggPictures.mEggPicture, 1);
            work->mFlags = work->mFlags | BREAK_EGG_OPENING;
        } else {
            work->mWaitFrames = 0;
            work->mFlags = work->mFlags & (0xffff & ~BREAK_EGG_CRACKED);
            flags = &work->mFlags;
            work->mFlags = work->mFlags & (0xffff & ~BREAK_EGG_OPENING);
            if ((work->mFlags & BREAK_EGG_HELD) != 0) {
                *flags = *flags & (0xffff & ~BREAK_EGG_HELD);
            }
            gBreakEggPictures.mContentsPicture->mX = gBreakEggPictures.mEggPicture->mX;
            gBreakEggPictures.mContentsPicture->mY = gBreakEggPictures.mEggPicture->mY;
            gBreakEggPictures.mContentsPicture->mAlpha = 0x1f;
            work->mUpdateCallback = BreakEggDropContents;
        }
    }
    frontBase = gBreakEggPictures.mEggPicture;
    PlacePicture(gBreakEggPictures.mFrontPicture, frontBase->mX, frontBase->mY, (s16) (frontBase->mPriority - 1));
    offsetBase = gBreakEggPictures.mEggPicture;
    PlacePicture(gBreakEggPictures.mOffsetPicture, (s16) (offsetBase->mX + 0x58), (s16) (offsetBase->mY + 0x60),
                 (s16) (gBreakEggPictures.mPictures[0]->mPriority - 1));
}

void BreakEggDragEgg(void) {
    struct BreakEggWork *work;
    struct TouchState *touch;
    s32 flags;
    s32 rimFlags;
    struct Picture *egg;
    struct Picture *movedEgg;
    s32 endFlags;

    work = GetCurrentTask();
    touch = GetTouch();
    GetPressedTouch();
    flags = work->mFlags;
    if ((flags & BREAK_EGG_HELD) == 0) {
        return;
    }
    if (touch->mTouch != 1) {
        work->mFlags = flags & (0xffff & ~BREAK_EGG_HELD);
        return;
    }
    if (touch->mX > 0x80 && (flags & BREAK_EGG_HIT_RIM) != 0) {
        work->mFlags = flags & (0xffff & ~BREAK_EGG_HIT_RIM);
    }
    rimFlags = work->mFlags;
    if ((rimFlags & BREAK_EGG_CRACKED) == 0) {
        egg = gBreakEggPictures.mEggPicture;
        if (egg->mX > 0x56 && egg->mY < 0x75 && touch->mX - 0x20 <= 0x6a && touch->mY + 0x14 >= 0x6b &&
            (rimFlags & BREAK_EGG_HIT_RIM) == 0) {
            work->mFlags = rimFlags | BREAK_EGG_HIT_RIM;
            BreakEggHitRim();
        }
    }
    if (touch->mX - 0x10 > 0x6a || touch->mY < 0x6b) {
        work->mPrevEggX = gBreakEggPictures.mEggPicture->mX;
        work->mPrevEggY = gBreakEggPictures.mEggPicture->mY;
        gBreakEggPictures.mEggPicture->mX = touch->mX - 0x10;
        gBreakEggPictures.mEggPicture->mY = touch->mY;
        movedEgg = gBreakEggPictures.mEggPicture;
        if (movedEgg->mY < 0x3c) {
            movedEgg->mY = 0x3c;
        }
        return;
    }
    endFlags = work->mFlags;
    if ((endFlags & BREAK_EGG_HELD) != 0) {
        work->mFlags = endFlags & (0xffff & ~BREAK_EGG_HELD);
    }
}

void BreakEggHitRim(void) {
    struct BreakEggWork *work;
    struct TouchState *touch;
    struct Picture *frontBase;
    struct Picture *offsetBase;
    s16 moveY;
    s16 moveX;
    u16 moveSquared;

    work = GetCurrentTask();
    touch = GetTouch();
    if (work->mPrevEggX >= 0x80 && work->mPrevEggY <= 0x60) {
        gBreakEggPictures.mEggPicture->mX = 0x6a;
        gBreakEggPictures.mEggPicture->mY = 0x6b;
        frontBase = gBreakEggPictures.mEggPicture;
        PlacePicture(gBreakEggPictures.mFrontPicture, frontBase->mX, frontBase->mY, (s16) (frontBase->mPriority - 1));
        offsetBase = gBreakEggPictures.mEggPicture;
        PlacePicture(gBreakEggPictures.mOffsetPicture, (s16) (offsetBase->mX + 0x58), (s16) (offsetBase->mY + 0x60),
                     (s16) (gBreakEggPictures.mPictures[0]->mPriority - 1));
    }
    moveY = touch->mY - work->mPrevEggY;
    moveX = touch->mX - 0x10 - work->mPrevEggX;
    moveSquared = moveX * moveX + moveY * moveY;
    if (moveSquared >= BREAK_EGG_CRACK_MOVE_SQUARED) {
        BreakEggCrackEgg(moveSquared);
    } else {
        work->mFlags = work->mFlags | BREAK_EGG_TRACKING;
        work->mMaxMoveSquared = 0;
        work->mWaitFrames = 0;
    }
    work->mFlags = work->mFlags & (0xffff & ~BREAK_EGG_HELD);
}

void BreakEggTrackWeakHit(void) {
    struct BreakEggWork *work;
    struct TouchState *touch;
    s16 moveY;
    s16 moveX;
    u16 moveSquared;

    work = GetCurrentTask();
    touch = GetTouch();
    moveY = touch->mY - work->mPrevEggY;
    moveX = touch->mX - 0x10 - work->mPrevEggX;
    moveSquared = moveX * moveX + moveY * moveY;
    if (work->mMaxMoveSquared < moveSquared) {
        work->mMaxMoveSquared = moveSquared;
    }
    work->mWaitFrames = work->mWaitFrames + 1;
    if (work->mWaitFrames >= 5) {
        work->mFlags = work->mFlags ^ BREAK_EGG_TRACKING;
    }
}

BOOL BreakEggCrackEgg(u32 moveSquared) {
    struct BreakEggWork *work;

    work = GetCurrentTask();
    if (moveSquared >= BREAK_EGG_SMASH_MOVE_SQUARED) {
        work->mWaitFrames = 0;
        work->mHitCount = 0;
        SetPictureCell(gBreakEggPictures.mEggPicture, 3);
        work->mFlags = work->mFlags & (0xffff & ~BREAK_EGG_CRACKED);
        work->mFlags = work->mFlags & (0xffff & ~BREAK_EGG_HELD);
        gBreakEggPictures.mContentsPicture->mX = gBreakEggPictures.mEggPicture->mX;
        gBreakEggPictures.mContentsPicture->mY = gBreakEggPictures.mEggPicture->mY;
        gBreakEggPictures.mContentsPicture->mAlpha = 0x1f;
        PlaySoundEffect(0x5f);
        work->mUpdateCallback = BreakEggDropContents;
        return TRUE;
    }
    if (moveSquared >= BREAK_EGG_CRACK_MOVE_SQUARED) {
        work->mHitCount = work->mHitCount + 1;
        if (work->mHitCount >= BREAK_EGG_CRACK_HIT_COUNT) {
            work->mHitCount = 0;
            SetPictureAnim(gBreakEggPictures.mEggPicture, 0);
            work->mWaitFrames = 0;
            PlaySoundEffect(0x5e);
            work->mFlags = work->mFlags | BREAK_EGG_CRACKED;
        } else {
            PlaySoundEffect(0x5d);
            PlaySoundEffect(0x5d);
            PlaySoundEffect(0x5d);
        }
        return TRUE;
    }
    return FALSE;
}

void BreakEggDropContents(void) {
    struct BreakEggWork *work;

    work = GetCurrentTask();
    if (gBreakEggPictures.mContentsPicture->mY < 0xb4) {
        gBreakEggPictures.mContentsPicture->mY += 5;
        if (gBreakEggPictures.mContentsPicture->mX <= 0x56 && gBreakEggPictures.mContentsPicture->mX > 0xf &&
            gBreakEggPictures.mContentsPicture->mY >= 0x7f) {
            PlaySoundEffect(0x32);
            gBreakEggPictures.mContentsPicture->mAlpha = 0;
            IncrementPieceCounter();
            work->mEggCount++;
            if (work->mEggCount < 3 || gBreakEggCooking->mCookMode == COOK_MODE_SINGLE_STEP) {
                work->mWaitFrames = 0;
                work->mUpdateCallback = BreakEggWaitNextEgg;
                return;
            }
            BreakEggSetResult();
        }
        return;
    }
    if (work->mWaitFrames == 0x14) {
        PlaySoundEffect(0x25);
        gBreakEggPictures.mContentsPicture->mAlpha = 0;
        SetYajiState(YAJI_STATE_START_BLINK);
        work->mFlags |= BREAK_EGG_WASTED;
        FreePictureAndClearPointer(&gBreakEggPictures.mEggPicture);
        gBreakEggPictures.mEggPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gBreakEggFiles[1], 1, -1, 0);
        PlacePicture(gBreakEggPictures.mEggPicture, 0xc8, 0x3c, 3);
        FreePictureAndClearPointer(&gBreakEggPictures.mFrontPicture);
        gBreakEggPictures.mFrontPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gBreakEggFiles[0], 4, -1, 0);
        PlacePicture(gBreakEggPictures.mFrontPicture, gBreakEggPictures.mEggPicture->mX,
                     gBreakEggPictures.mEggPicture->mY, (s16) (gBreakEggPictures.mEggPicture->mPriority - 1));
        PlacePicture(gBreakEggPictures.mOffsetPicture, (s16) (gBreakEggPictures.mEggPicture->mX + 0x58),
                     (s16) (gBreakEggPictures.mEggPicture->mY + 0x60),
                     (s16) (gBreakEggPictures.mPictures[0]->mPriority - 1));
        work->mWaitFrames = 0;
        work->mUpdateCallback = BreakEggPlay;
        return;
    }
    work->mWaitFrames++;
}

s32 data_02110b6c;

struct CookingState *gBreakEggCooking;

void BreakEggWaitNextEgg(void) {
    struct BreakEggWork *work;
    struct Picture *egg;
    struct Picture *front;
    struct Picture *eggPicture;
    struct Picture *offsetBase;

    work = GetCurrentTask();
    work->mWaitFrames++;
    if (work->mWaitFrames < 0x14) {
        return;
    }
    SetYajiState(YAJI_STATE_START_BLINK);
    FreePictureAndClearPointer(&gBreakEggPictures.mEggPicture);
    egg = CreatePicture(PICTURE_KIND_3D_CELL, &gBreakEggFiles[1], 1, -1, 0);
    gBreakEggPictures.mEggPicture = egg;
    PlacePicture(egg, 0xc8, 0x3c, 3);
    FreePictureAndClearPointer(&gBreakEggPictures.mFrontPicture);
    front = CreatePicture(PICTURE_KIND_3D_CELL, &gBreakEggFiles[0], 4, -1, 0);
    gBreakEggPictures.mFrontPicture = front;
    eggPicture = gBreakEggPictures.mEggPicture;
    PlacePicture(front, eggPicture->mX, eggPicture->mY, (s16) (eggPicture->mPriority - 1));
    offsetBase = gBreakEggPictures.mEggPicture;
    PlacePicture(gBreakEggPictures.mOffsetPicture, (s16) (offsetBase->mX + 0x58), (s16) (offsetBase->mY + 0x60),
                 (s16) (gBreakEggPictures.mPictures[0]->mPriority - 1));
    work->mWaitFrames = 0;
    work->mUpdateCallback = BreakEggPlay;
}

void BreakEggSetResult(void) {
    struct BreakEggWork *work;
    s32 eggCount;
    s32 result;
    struct CookingState *cooking;

    work = GetCurrentTask();
    eggCount = work->mEggCount;
    result = (eggCount >= 3 && (work->mFlags & BREAK_EGG_WASTED) == 0) ? STEP_RESULT_GOOD
             : eggCount >= 1                                           ? STEP_RESULT_FAIR
                                                                       : STEP_RESULT_POOR;
    cooking = gBreakEggCooking;
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        cooking->mStage.mPoints = eggCount;
        gBreakEggCooking->mStage.mOutcome = STAGE_OUTCOME_OVER;
    }
    RecordStepResultWrapper(result);
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = BreakEggWaitEnd;
}

void BreakEggWaitEnd(void) {
    struct BreakEggWork *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    data_02110b6c = 0;
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}
