#include "steps/rice_ball.h"
#include "file_path_and_open_close_commands.h"
#include "animation_controller_frame_playback.h"
#include "fixed_arctangent.h"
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
#include "steps/tenderize.h"
#include "steps/melt_butter.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "registers.h"

// [0] sp00
// [1] sp10
// [2] a_ksp01
// [3] up00
// [4] main font
// [5] font
struct PictureFiles gRiceBallFiles[6];

void RiceBallInit(void) {
    struct SceneTask *task;
    struct CookingState *cooking;

    task = GetCurrentTask();
    RiceBallLoadScreen();
    RiceBallLoad();
    cooking = GetCooking();
    gRiceBallCooking = cooking;
    cooking->mStage.mStageCount = 5;
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    RequestNextScene(NULL);
    AddTask(RiceBallStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = RiceBallExit;
    SetDisplaysOn(1);
}

void RiceBallExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x10; i++) {
        ((s32 *) &gRiceBallPictures)[i] = 0;
    }
    RiceBallRelease();
}

s32 RiceBallLoadScreen(void) {
    s32 powerControl;
    struct BackgroundFileNames backgrounds[1] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    powerControl = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = powerControl;
    return powerControl;
}

void RiceBallLoad(void) {
    struct PictureFileNames fileNames[6] = {
        {{0, 0, "data/tonaki/obj/MG061_sp00.NCBR", "data/tonaki/obj/MG061_sp00.NCER", "data/tonaki/obj/MG061_sp00.NANR",
          "data/tonaki/obj/MG061_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG061_sp10.NCBR", "data/tonaki/obj/MG061_sp10.NCER", "data/tonaki/obj/MG061_sp10.NANR",
          "data/tonaki/obj/MG061_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", 0, "data/com/obj/MG_a_ksp01.NCLR"}},
        {{2, "data/tonaki/obj/MG061_up00.NCGR", 0, "data/tonaki/obj/MG061_up00.NCER", 0,
          "data/tonaki/obj/MG061_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    LoadPictureFiles(&fileNames[0], &gRiceBallFiles[0]);
    LoadPictureFiles(&fileNames[1], &gRiceBallFiles[1]);
    LoadPictureFiles(&fileNames[2], &gRiceBallFiles[2]);
    LoadPictureFiles(&fileNames[3], &gRiceBallFiles[3]);
    LoadPictureFiles(&fileNames[4], &gRiceBallFiles[4]);
    LoadPictureFiles(&fileNames[5], &gRiceBallFiles[5]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void RiceBallRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gRiceBallFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 6);
}

void RiceBallStart(void) {
    void (**updateSlot)();

    updateSlot = GetCurrentTask();
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(0x7d0);
    RiceBallPrintTitleAndPictures();
    RiceBallCreatePictures();
    ShowPieceCounter(0x3d, 3);
    *updateSlot = RiceBallWaitStart;
}

void RiceBallWaitStart(void) {
    void (**updateSlot)();

    updateSlot = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateSlot = RiceBallPlayPrepare;
}

void RiceBallPrintTitleAndPictures(void) {
    s32 i;
    s32 slot;

    PrintStepTitle(&gRiceBallFiles[5]);
    for (i = 0; i < 3; i++) {
        slot = i + 0xd;
        ((s32 *) &gRiceBallPictures)[slot] = (s32) CreatePicture(PICTURE_KIND_SUB, &gRiceBallFiles[3], 0, -1, 0);
        PlacePicture((struct Picture *) ((s32 *) &gRiceBallPictures)[slot], -0x32, 0xb0, 1);
    }
}

void RiceBallCreatePictures(void) {
    s32 i;
    struct RandomState *random;
    struct RandomState *randomY;
    u16 randomX;

    gRiceBallPictures.mLowerHandPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRiceBallFiles[0], 0, -1, 0);
    PlacePicture(gRiceBallPictures.mLowerHandPicture, 0x78, 0x78, 0xa);
    gRiceBallPictures.mUpperHandPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRiceBallFiles[0], 2, -1, 0);
    PlacePicture(gRiceBallPictures.mUpperHandPicture, 0xf0, 0x78, 5);
    gRiceBallPictures.mRicePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRiceBallFiles[1], 0, -1, 0);
    PlacePicture(gRiceBallPictures.mRicePicture, -0x32, 0x78, 9);
    for (i = 0; i < 3; i++) {
        ((struct Picture **) &gRiceBallPictures)[i + 3] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gRiceBallFiles[1], 6, -1, 0);
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        randomX = ((random->mValue >> 0x10) * 0x28) >> 0x10;
        randomY = GetRandomState();
        randomY->mValue = randomY->mMultiplier * randomY->mValue + randomY->mIncrement;
        PlacePicture(((struct Picture **) &gRiceBallPictures)[i + 3], randomX + 0x6e,
                     (u16) (((randomY->mValue >> 0x10) * 0x28) >> 0x10) + 0x1e, 0xb);
        ((struct Picture **) &gRiceBallPictures)[i + 6] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gRiceBallFiles[1], 7, -1, 0);
        PlacePicture(((struct Picture **) &gRiceBallPictures)[i + 6],
                     ((struct Picture **) &gRiceBallPictures)[i + 3]->mX,
                     ((struct Picture **) &gRiceBallPictures)[i + 3]->mY, 0xc);
    }
    gRiceBallPictures.mFillingPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRiceBallFiles[1], 9, -1, 0);
    PlacePicture(gRiceBallPictures.mFillingPicture, -0x32, 0x32, 8);
    gRiceBallPictures.mArrowPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRiceBallFiles[1], 9, -1, 0);
    PlacePicture(gRiceBallPictures.mArrowPicture, -0x32, 0x32, 3);
    gRiceBallPictures.mBowlPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRiceBallFiles[2], 0, -1, 0);
    PlacePicture(gRiceBallPictures.mBowlPicture, 0x82, 0x32, 0xd);
}

void RiceBallPlayPrepare(void) {
    struct RiceBallWork *work;
    s32 frames;
    struct Picture *slidPicture;
    s32 i;
    s32 y;
    struct Picture *loweredPicture;
    struct Picture *movedPicture;
    struct Picture *raisedPicture;

    work = GetCurrentTask();
    frames = work->mStateFrames;
    if (frames < 0x14) {
        movedPicture = gRiceBallPictures.mUpperHandPicture;
        movedPicture->mX = movedPicture->mX - 5;
        raisedPicture = gRiceBallPictures.mUpperHandPicture;
        raisedPicture->mY = raisedPicture->mY - 3;
    } else if (frames == 0x14) {
        SetPictureAnim(gRiceBallPictures.mUpperHandPicture, 0);
    } else if (frames >= 0x34) {
        if (frames < 0x44) {
            if (frames == 0x34 && gRiceBallCooking->mCookMode != COOK_MODE_SINGLE_STEP) {
                ((struct Picture **) &gRiceBallPictures)[work->mBallCount + 3]->mX = -0x32;
                ((struct Picture **) &gRiceBallPictures)[work->mBallCount + 6]->mX = -0x32;
            }
            loweredPicture = gRiceBallPictures.mUpperHandPicture;
            loweredPicture->mY = loweredPicture->mY + 4;
        } else if (frames == 0x44) {
            PlacePicture(gRiceBallPictures.mRicePicture, 0x78, 0x78, 9);
            gRiceBallPictures.mUpperHandPicture->mX = 0x78;
            gRiceBallPictures.mUpperHandPicture->mY = 0x78;
        } else if (frames >= 0x44) {
            if (frames < 0x58) {
                slidPicture = gRiceBallPictures.mUpperHandPicture;
                slidPicture->mX = slidPicture->mX + 6;
            } else {
                i = 0;
                y = 0x10;
                do {
                    ShowKeptButton(i, &gRiceBallFiles[1], 0xf0, y, i + 0xd);
                    i++;
                    y += 0x20;
                } while (i < 3);
                work->mStateFrames = 0;
                work->mUpdateCallback = RiceBallPlayChoose;
                return;
            }
        }
    }
    work->mStateFrames++;
}

void RiceBallPlayChoose(void) {
    void (**updateSlot)();
    s32 i;
    s32 button;

    updateSlot = GetCurrentTask();
    GetTouch();
    if (GetClockState() == CLOCK_TIME_UP) {
        RiceBallSetResult();
        return;
    }
    button = GetAndClosePressedButton();
    for (i = 0; i < 3; i++) {
        if (button == i) {
            SetPictureCell(gRiceBallPictures.mFillingPicture, i + 9);
            PlacePicture(gRiceBallPictures.mFillingPicture, 0x78, 0, 8);
            for (i = 0; i < 3; i++) {
                CloseButton(i);
            }
            PlaySoundEffect(0x19);
            *updateSlot = RiceBallPlayAddFilling;
        }
    }
}

struct RiceBallPictures gRiceBallPictures;

struct CookingState *gRiceBallCooking;

static inline u16 RiceBallRandom(u16 limit) {
    struct RandomState *random;

    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    if (limit == 0) {
        return random->mValue >> 0x10;
    }
    return ((random->mValue >> 0x10) * limit) >> 0x10;
}

void RiceBallPlayAddFilling(void) {
    struct RiceBallWork *work;

    work = GetCurrentTask();
    GetTouch();
    if (gRiceBallPictures.mFillingPicture->mY < 0x78) {
        gRiceBallPictures.mFillingPicture->mY += 5;
        return;
    }
    gRiceBallPictures.mUpperHandPicture->mX -= 6;
    if (gRiceBallPictures.mUpperHandPicture->mX > 0x78) {
        return;
    }
    SetPictureCell(gRiceBallPictures.mLowerHandPicture, 6);
    gRiceBallPictures.mRicePicture->mX = -0x32;
    gRiceBallPictures.mFillingPicture->mX = -0x32;
    PlacePicture(gRiceBallPictures.mArrowPicture, 0x78, 0x78, 3);
    work->mArrowDirection = RiceBallRandom(4);
    SetPictureAnim(gRiceBallPictures.mArrowPicture, work->mArrowDirection);
    work->mShapeCount = 0;
    work->mUpdateCallback = RiceBallPlayShape;
}

void RiceBallPlayShape(void) {
    struct RiceBallWork *work;
    struct TouchState *touch;
    struct TouchPoint *pressed;
    s32 swiped;
    s32 prevX;
    s32 touchX;
    s32 quadrant;
    s32 angle;
    s32 quadrantStart;
    s32 quadrantEnd;
    s32 flagsAbove;
    s32 flagsBelow;
    s32 aboveEdge;
    s32 aboveY;
    s32 belowEdge;
    s32 belowY;
    s32 flags;

    work = GetCurrentTask();
    touch = GetTouch();
    pressed = GetPressedTouch();
    swiped = FALSE;
    if (GetClockState() == CLOCK_TIME_UP) {
        RiceBallSetResult();
        return;
    }
    if (touch->mTouch != 1) {
        return;
    }
    if (pressed->mPressed == 1) {
        work->mPrevTouchX = pressed->mX;
        work->mPrevTouchY = pressed->mY;
    }
    if (IsNearPictureDown(gRiceBallPictures.mLowerHandPicture, 0x28, 0x28) != FALSE) {
        prevX = work->mPrevTouchX;
        touchX = touch->mX;
        if (touchX == prevX && touch->mY == work->mPrevTouchY) {
            swiped = TRUE;
        } else {
            quadrant = (u16) work->mArrowDirection;
            angle = FX_Atan2Idx((s16) (touchX - prevX), (s16) (touch->mY - work->mPrevTouchY));
            quadrantStart = quadrant * 0xffff;
            if (quadrantStart / 4 <= angle) {
                quadrantEnd = (quadrant + 1) * 0xffff;
                if (angle <= quadrantEnd / 4) {
                    swiped = TRUE;
                }
            }
        }
        work->mPrevTouchX = touch->mX;
        work->mPrevTouchY = touch->mY;
    }
    if (swiped == FALSE) {
        flagsAbove = work->mFlags;
        if ((flagsAbove & RICE_BALL_FLAG_ABOVE) != 0) {
            work->mFlags = flagsAbove & (0xffff & ~RICE_BALL_FLAG_ABOVE);
        }
        flagsBelow = work->mFlags;
        if ((flagsBelow & RICE_BALL_FLAG_BELOW) != 0) {
            work->mFlags = flagsBelow & (0xffff & ~RICE_BALL_FLAG_BELOW);
        }
    } else {
        aboveEdge = gRiceBallPictures.mLowerHandPicture->mY - 4;
        aboveY = touch->mY;
        if (aboveY < aboveEdge) {
            work->mFlags = work->mFlags | RICE_BALL_FLAG_ABOVE;
        }
        belowEdge = gRiceBallPictures.mLowerHandPicture->mY + 4;
        belowY = touch->mY;
        if (belowY > belowEdge) {
            work->mFlags = work->mFlags | RICE_BALL_FLAG_BELOW;
        }
    }
    flags = work->mFlags;
    if ((flags & RICE_BALL_FLAG_ABOVE) == 0) {
        return;
    }
    if ((flags & RICE_BALL_FLAG_BELOW) == 0) {
        return;
    }
    SetPictureAnim(gRiceBallPictures.mLowerHandPicture, (work->mArrowDirection << 1) + 6);
    SetPictureAnim(gRiceBallPictures.mUpperHandPicture, (work->mArrowDirection << 1) + 7);
    PlaySoundEffect(0x7c);
    work->mFlags = work->mFlags & (0xffff & ~RICE_BALL_FLAG_ABOVE);
    work->mFlags = work->mFlags & (0xffff & ~RICE_BALL_FLAG_BELOW);
    gRiceBallPictures.mArrowPicture->mX = -0x32;
    work->mShapeCount = work->mShapeCount + 1;
    if (work->mShapeCount >= 3) {
        PlacePicture(gRiceBallPictures.mRicePicture, 0x78, 0x78, 6);
        SetPictureCell(gRiceBallPictures.mRicePicture, 3);
    }
    work->mStateFrames = 0;
    work->mUpdateCallback = RiceBallPlayWaitShape;
}

void RiceBallPlayWaitShape(void) {
    struct RiceBallWork *work;

    work = GetCurrentTask();
    if (IsPictureAnimFinished(gRiceBallPictures.mLowerHandPicture) == 0) {
        return;
    }
    if (work->mShapeCount < 3) {
        PlacePicture(gRiceBallPictures.mArrowPicture, 0x78, 0x78, 3);
        work->mArrowDirection = RiceBallRandom(4);
        SetPictureAnim(gRiceBallPictures.mArrowPicture, work->mArrowDirection);
        work->mUpdateCallback = RiceBallPlayShape;
        return;
    }
    gRiceBallPictures.mUpperHandPicture->mX += 5;
    if (gRiceBallPictures.mUpperHandPicture->mX < 0xf0) {
        return;
    }
    PlacePicture(gRiceBallPictures.mArrowPicture, 0x78, 0x78, 3);
    SetPictureAnim(gRiceBallPictures.mArrowPicture, 4);
    work->mUpdateCallback = RiceBallPlayWrap;
}

void RiceBallPlayWrap(void) {
    struct RiceBallWork *work;
    struct TouchState *touch;
    struct TouchPoint *pressed;

    work = GetCurrentTask();
    touch = GetTouch();
    pressed = GetPressedTouch();
    if (pressed->mPressed == 1) {
        work->mPrevTouchX = pressed->mX;
        work->mPrevTouchY = pressed->mY;
    }
    if (touch->mTouch == 1 && gRiceBallPictures.mLowerHandPicture->mX - 0x14 <= touch->mX &&
        touch->mX <= gRiceBallPictures.mLowerHandPicture->mX + 0x14) {
        if (touch->mY < gRiceBallPictures.mLowerHandPicture->mY - 0x10) {
            work->mFlags |= RICE_BALL_FLAG_ABOVE;
        }
        if (touch->mY > gRiceBallPictures.mLowerHandPicture->mY + 0x10 && (work->mFlags & RICE_BALL_FLAG_ABOVE) != 0) {
            work->mFlags |= RICE_BALL_FLAG_BELOW;
        }
    } else {
        if ((work->mFlags & RICE_BALL_FLAG_ABOVE) != 0) {
            work->mFlags &= (0xffff & ~RICE_BALL_FLAG_ABOVE);
        }
        if ((work->mFlags & RICE_BALL_FLAG_BELOW) != 0) {
            work->mFlags &= (0xffff & ~RICE_BALL_FLAG_BELOW);
        }
    }
    if ((work->mFlags & RICE_BALL_FLAG_ABOVE) == 0) {
        return;
    }
    if ((work->mFlags & RICE_BALL_FLAG_BELOW) == 0) {
        return;
    }
    gRiceBallPictures.mWrapPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRiceBallFiles[1], 0x17, -1, 0);
    PlacePicture(gRiceBallPictures.mWrapPicture, 0x78, 0, 3);
    PlacePicture(gRiceBallPictures.mArrowPicture, -0x32, 0x78, 3);
    work->mUpdateCallback = RiceBallPlayFinishBall;
}

void RiceBallPlayFinishBall(void) {
    struct RiceBallWork *work;
    struct Picture *wrap;
    s32 wrapY;
    struct Picture *loweredWrap;
    s32 waited;
    struct Picture *hand;
    struct Picture *rice;
    struct Picture *wrapPicture;
    struct Picture *returning;
    s32 handX;

    work = GetCurrentTask();
    wrap = gRiceBallPictures.mWrapPicture;
    wrapY = wrap->mY;
    if (wrapY < 0x78) {
        wrap->mY = wrapY + 5;
        loweredWrap = gRiceBallPictures.mWrapPicture;
        if (loweredWrap->mY < 0x78) {
            return;
        }
        loweredWrap->mY = 0x78;
        SetPictureAnim(gRiceBallPictures.mWrapPicture, 5);
        PlaySoundEffect(0x21);
        return;
    }
    if (IsPictureAnimFinished(wrap) == 0) {
        return;
    }
    waited = work->mStateFrames;
    if (waited < 0x19) {
        work->mStateFrames = waited + 1;
        return;
    }
    if (gRiceBallPictures.mRicePicture->mX > -0x32) {
        hand = gRiceBallPictures.mLowerHandPicture;
        hand->mX = hand->mX - 5;
        rice = gRiceBallPictures.mRicePicture;
        rice->mX = rice->mX - 5;
        wrapPicture = gRiceBallPictures.mWrapPicture;
        wrapPicture->mX = wrapPicture->mX - 5;
        return;
    }
    returning = gRiceBallPictures.mLowerHandPicture;
    handX = returning->mX;
    if (handX < 0x78) {
        returning->mX = handX + 5;
        return;
    }
    returning->mX = 0x78;
    work->mStateFrames = 0;
    SetPictureCell(gRiceBallPictures.mRicePicture, 0);
    FreePictureAndClearPointer(&gRiceBallPictures.mWrapPicture);
    IncrementPieceCounter();
    work->mBallCount = work->mBallCount + 1;
    if (work->mBallCount >= 3 && gRiceBallCooking->mCookMode != COOK_MODE_SINGLE_STEP) {
        work->mUpdateCallback = RiceBallSetResult;
        return;
    }
    work->mUpdateCallback = RiceBallPlayPrepare;
}

void RiceBallSetResult(void) {
    struct RiceBallWork *work;
    s32 ballCount;
    s32 result;
    struct CookingState *cooking;

    work = GetCurrentTask();
    ballCount = work->mBallCount;
    result = ballCount >= 3 ? STEP_RESULT_GOOD : ballCount >= 1 ? STEP_RESULT_FAIR : STEP_RESULT_POOR;
    cooking = gRiceBallCooking;
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        cooking->mStage.mPoints = ballCount;
        gRiceBallCooking->mStage.mOutcome = STAGE_OUTCOME_OVER;
    }
    RecordStepResultWrapper(result);
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = RiceBallWaitEnd;
}

void RiceBallWaitEnd(void) {
    struct RiceBallWork *task;

    task = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    task->mRemoveRequested = TRUE;
}
