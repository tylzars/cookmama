#include "steps/knead.h"
#include "steps/tear_leaf.h"
#include "steps/draw_sauce.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "file_path_and_open_close_commands.h"
#include "fixed_arctangent.h"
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
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/roll_sushi.h"
#include "widgets/meter.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "system/touch.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "registers.h"
#include "steps/make_shape.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/slice.h"

#define KNEAD_DRAG_IDLE 0
#define KNEAD_DRAG_ACTIVE 1
#define KNEAD_DRAG_DONE 2

s32 (*gKneadStrokes[4])() = {AdvanceKneadStrokeUnder, AdvanceKneadStrokeDownRight, AdvanceKneadStrokeDownLeft,
                             AdvanceKneadLastStrokeWait};
void (*gKneadNextScene)();
// The picture files of this step:
// 0: Ksp01
// 1: Sp00
// 2: Sp10
// 3: Font
struct PictureFiles gKneadFiles[4];

void KneadInit(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    gKneadNextScene = NULL;
    KneadLoadScreen();
    KneadLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(KneadStart, 0x10);
    task->mUpdateCallback = KneadUpdate;
    task->mExitCallback = KneadExit;
    SetDisplaysOn(1);
}

void KneadUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gKneadNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gKneadNextScene = NULL;
    }
}

void KneadExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    KneadRelease();
}

s32 KneadLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&background, NULL);
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void KneadLoad(void) {
    struct PictureFileNames names[3] = {
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", "data/com/obj/MG_a_ksp01.NANR",
          "data/com/obj/MG_a_ksp01.NCLR"}},
        {{0, 0, "data/yama/sp/MG012_sp00.NCBR", "data/yama/sp/MG012_sp00.NCER", "data/yama/sp/MG012_sp00.NANR",
          "data/yama/sp/MG012_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG012_sp10.NCBR", "data/yama/sp/MG012_sp10.NCER", NULL, "data/yama/sp/MG012_sp10.NCLR"}},
    };
    s32 variant;
    s8 digit;

    variant = GetCooking()->mStepVariant;
    if (variant >= 8) {
        variant = 0;
    }
    digit = variant + 0x30;
    (names[2].mSource.mNcbrName)[0x16] = digit;
    ((s8 *) names[2].mSource.mCellsName)[0x16] = digit;
    ((s8 *) names[2].mSource.mPaletteName)[0x16] = digit;
    LoadPictureFiles(&names[0], &gKneadFiles[0]);
    LoadPictureFiles(&names[1], &gKneadFiles[1]);
    LoadPictureFiles(&names[2], &gKneadFiles[2]);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gKneadFiles[3]);
}

void KneadRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gKneadFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void KneadStart(void) {
    struct KneadWork *work;
    struct RandomState *random;

    work = GetCurrentTask();
    PrintStepTitle(&gKneadFiles[3]);
    ShowMeter(&work->mStrokeCount, 0xa);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0x384);
    CreateFirstYaji(&gKneadFiles[1]);
    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    work->mStrokeIndex = (u16) (((random->mValue >> 0x10) * 3) >> 0x10);
    KneadCreatePictures();
    work->mUpdateCallback = KneadWaitStart;
}

void KneadCreatePictures(void) {
    struct KneadWork *work;
    s32 i;
    s32 scaledX;
    s32 scaledY;
    struct RandomState *randomX;
    s32 spreadX;
    struct RandomState *randomY;
    s32 spreadY;
    s32 image;
    s32 pairPriority;

    work = GetCurrentTask();
    work->mPictures[0] = CreatePicture(PICTURE_KIND_3D_CELL, &gKneadFiles[0], 0, -1, 0);
    work->mPictures[0]->mX = 0x80;
    work->mPictures[0]->mY = 0x60;
    work->mPictures[0]->mPriority = 0x19;
    work->mPictures[1] = CreatePicture(PICTURE_KIND_3D_CELL, &gKneadFiles[1], 1, -1, 0);
    work->mPictures[1]->mX = 0x80;
    work->mPictures[1]->mY = 0x50;
    work->mPictures[1]->mPriority = 0xc;
    work->mPictures[2] = CreatePicture(PICTURE_KIND_3D_CELL, &gKneadFiles[1], 0, -1, 0);
    i = 0;
    work->mPictures[2]->mX = 0x80;
    work->mPictures[2]->mY = 0x60;
    work->mPictures[2]->mPriority = 0xc;
    image = 0;
    pairPriority = 0x14;
    do {
        work->mPictures[i + 3] = CreatePicture(PICTURE_KIND_3D_CELL, &gKneadFiles[2], image, -1, PICTURE_SCALED);
        scaledX = FX_CosIdx(i * 0x10000 / 8) * 0x18;
        work->mPictures[i + 3]->mX = scaledX / 0x1000 + 0x80;
        scaledY = -FX_SinIdx(i * 0x10000 / 8) * 0x18;
        work->mPictures[i + 3]->mY = scaledY / 0x1000 + 0x60;
        work->mPictures[i + 3]->mPriority = 0xd;
        randomX = GetRandomState();
        randomX->mValue = randomX->mMultiplier * randomX->mValue + randomX->mIncrement;
        spreadX = (u16) (((randomX->mValue >> 0x10) * 3) >> 0x10) * 0x418;
        work->mPictures[i + 3]->mScaleX = 0x1000 - spreadX / 2;
        randomY = GetRandomState();
        randomY->mValue = randomY->mMultiplier * randomY->mValue + randomY->mIncrement;
        spreadY = (u16) (((randomY->mValue >> 0x10) * 3) >> 0x10) * 0x418;
        work->mPictures[i + 3]->mScaleY = 0x1000 - spreadY / 2;
        work->mPictures[i + 0xb] = CreatePicture(PICTURE_KIND_3D_CELL, &gKneadFiles[2], 1, -1, PICTURE_SCALED);
        work->mPictures[i + 0xb]->mX = work->mPictures[i + 3]->mX;
        work->mPictures[i + 0xb]->mY = work->mPictures[i + 3]->mY;
        work->mPictures[i + 0xb]->mPriority = pairPriority;
        work->mPictures[i + 0xb]->mScaleX = work->mPictures[i + 3]->mScaleX;
        work->mPictures[i + 0xb]->mScaleY = work->mPictures[i + 3]->mScaleY;
        i++;
    } while (i < 8);
}

void KneadWaitStart(void) {
    struct KneadWork *work;

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    ShowYaji(0x80, 0x60, work->mStrokeIndex + 4, -1);
    work->mUpdateCallback = KneadPlay;
}

void KneadPlay(void) {
    struct KneadWork *work;
    struct RandomState *random;

    work = GetCurrentTask();
    if (gKneadStrokes[work->mStrokeIndex]() == TRUE) {
        work->mStrokeCount = work->mStrokeCount + 1;
        if (work->mStrokeCount >= 0xa) {
            work->mDragState = KNEAD_DRAG_DONE;
            work->mStrokeIndex = 3;
        } else {
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            work->mStrokeIndex = (u16) (((random->mValue >> 0x10) * 3) >> 0x10);
            ShowYaji(0x80, 0x60, work->mStrokeIndex + 4, -1);
        }
    }
    if (work->mDragState == KNEAD_DRAG_DONE) {
        return;
    }
    if (GetClockState() != CLOCK_TIME_UP && work->mStrokeCount != 0xa) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = KneadWaitEnd;
}

void KneadWaitEnd(void) {
    struct KneadWork *work;
    s32 count;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        count = work->mStrokeCount;
        if (count == 0xa) {
            RecordStepResult(STEP_RESULT_GOOD);
        } else if (count >= 8) {
            RecordStepResult(STEP_RESULT_FAIR);
        } else {
            RecordStepResult(STEP_RESULT_POOR);
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gKneadNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

BOOL AdvanceKneadStrokeUnder(void) {
    struct KneadWork *work;
    struct TouchState *touch;
    s32 dragState;
    s32 shifted;
    u16 turn;
    s32 scaledX;
    s32 scaledY;
    u16 pieceAngle;
    s32 slot;
    s32 pieceX;
    s32 piece;
    s32 pieceY;
    s32 ringX;
    s32 ringY;
    struct Picture *xPicture;
    s32 wobbleX;
    struct Picture *yPicture;
    s32 pairSlot;
    s32 wobbleY;
    struct RandomState *randomX;
    s32 spreadX;
    struct RandomState *randomY;
    s32 spreadY;
    u16 angle;
    u32 startAngle;

    work = GetCurrentTask();
    touch = GetTouch();
    dragState = work->mDragState;
    if (dragState == KNEAD_DRAG_IDLE) {
        if (touch->mTouch == 1 &&
            (startAngle = (u16) (0x10000 - (FX_Atan2Idx(touch->mY - 0x60, touch->mX - 0x80) + 0x4000))) >= 0x1000 &&
            startAngle <= 0x3000) {
            work->mDragState = KNEAD_DRAG_ACTIVE;
            work->mPrevAngle = startAngle;
            SetYajiState(YAJI_STATE_HIDE2);
        }
    } else if (dragState == KNEAD_DRAG_ACTIVE) {
        if (touch->mTouch != 1) {
            SetYajiState(YAJI_STATE_START_BLINK);
            work->mDragState = KNEAD_DRAG_IDLE;
        } else {
            angle = 0x10000 - (FX_Atan2Idx(touch->mY - 0x60, touch->mX - 0x80) + 0x4000);
            if (angle < work->mPrevAngle - 0x400) {
                SetYajiState(YAJI_STATE_START_BLINK);
                work->mDragState = KNEAD_DRAG_IDLE;
            } else {
                if (angle >= 0xd000 && angle <= 0xf000) {
                    work->mDragState = KNEAD_DRAG_DONE;
                }
                work->mPrevAngle = angle;
            }
        }
    } else if (dragState == KNEAD_DRAG_DONE) {
        if (work->mStateFrames == 0) {
            PlaySoundEffect(0x1d);
            SetPictureAnim(work->mPictures[1], 0);
            SetPictureAnimSpeed(work->mPictures[1], 0x2000);
        }
        piece = 0;
        work->mStateFrames = work->mStateFrames + 1;
        shifted = work->mStateFrames << 0x10;
        turn = shifted / 0x16;
        scaledX = -FX_SinIdx(turn) << 4;
        work->mPictures[1]->mX = scaledX / 0x1000 + 0x80;
        scaledY = -FX_CosIdx(turn) << 4;
        work->mPictures[1]->mY = scaledY / 0x1000 + 0x60;
        do {
            pieceAngle = piece * 0x10000 / 8;
            if (GetCooking()->mStepVariant == 2) {
                slot = piece + 3;
                pieceX = FX_CosIdx(pieceAngle) << 4;
                work->mPictures[slot]->mX = pieceX / 0x1000 + 0x80;
                pieceY = -FX_SinIdx(pieceAngle) << 4;
                work->mPictures[slot]->mY = pieceY / 0x1000 + 0x60;
            } else {
                slot = piece + 3;
                ringX = (0x10 - work->mStrokeCount) * FX_CosIdx(pieceAngle);
                work->mPictures[slot]->mX = ringX / 0x1000 + 0x80;
                ringY = (0x10 - work->mStrokeCount) * -FX_SinIdx(pieceAngle);
                work->mPictures[slot]->mY = ringY / 0x1000 + 0x60;
            }
            xPicture = work->mPictures[slot];
            wobbleX = FX_CosIdx((u16) (turn + pieceAngle)) << 3;
            xPicture->mX += (s16) (wobbleX / 0x1000);
            yPicture = work->mPictures[slot];
            pairSlot = piece + 0xb;
            wobbleY = -FX_SinIdx((u16) (turn + pieceAngle)) << 3;
            yPicture->mY += (s16) (wobbleY / 0x1000);
            work->mPictures[pairSlot]->mX = work->mPictures[slot]->mX;
            work->mPictures[pairSlot]->mY = work->mPictures[slot]->mY;
            if (work->mStateFrames == 0xb) {
                randomX = GetRandomState();
                randomX->mValue = randomX->mMultiplier * randomX->mValue + randomX->mIncrement;
                spreadX = (u16) (((randomX->mValue >> 0x10) * 3) >> 0x10) * 0x418;
                work->mPictures[slot]->mScaleX = 0x1000 - spreadX / 2;
                randomY = GetRandomState();
                randomY->mValue = randomY->mMultiplier * randomY->mValue + randomY->mIncrement;
                spreadY = (u16) (((randomY->mValue >> 0x10) * 3) >> 0x10) * 0x418;
                work->mPictures[slot]->mScaleY = 0x1000 - spreadY / 2;
                work->mPictures[pairSlot]->mScaleX = work->mPictures[slot]->mScaleX;
                work->mPictures[pairSlot]->mScaleY = work->mPictures[slot]->mScaleY;
            }
            piece++;
        } while (piece < 8);
        if (work->mStateFrames == 0x16) {
            work->mDragState = KNEAD_DRAG_IDLE;
            work->mStateFrames = work->mDragState;
            return TRUE;
        }
    }
    return FALSE;
}

// Knead stroke from the upper left down to the right.
BOOL AdvanceKneadStrokeDownRight(void) {
    struct KneadWork *work;
    s32 state;
    struct TouchState *touch;
    s32 turn;
    u16 turnAngle;
    s32 wave;
    s32 swayX;
    s32 swayY;
    u16 ringAngle;
    s32 i;
    s32 ringX;
    s32 ringY;
    s32 pulledX;
    s32 pulledY;
    s32 wobbleX;
    s32 wobbleY;
    struct RandomState *random;
    s32 shrinkX;
    struct RandomState *otherRandom;
    s32 shrinkY;
    u16 moveAngle;
    s32 moveY;
    s32 moveX;
    u32 startAngle;

    work = GetCurrentTask();
    touch = GetTouch();
    state = work->mDragState;
    if (state == KNEAD_DRAG_IDLE) {
        if (touch->mTouch == 1 &&
            (startAngle = (u16) (0x10000 - (FX_Atan2Idx(touch->mY - 0x60, touch->mX - 0x80) + 0x4000))) >= 0x1000 &&
            startAngle <= 0x3000) {
            work->mDragState = KNEAD_DRAG_ACTIVE;
            work->mPrevTouchX = touch->mX;
            work->mTouchStartX = work->mPrevTouchX;
            work->mPrevTouchY = touch->mY;
            work->mTouchStartY = work->mPrevTouchY;
            SetYajiState(YAJI_STATE_HIDE2);
        }
    } else if (state == KNEAD_DRAG_ACTIVE) {
        if (touch->mTouch != 1) {
            SetYajiState(YAJI_STATE_START_BLINK);
            work->mDragState = KNEAD_DRAG_IDLE;
        } else {
            moveAngle = FX_Atan2Idx(touch->mY - (work->mPrevTouchY - 2), touch->mX - (work->mPrevTouchX - 2)) + 0x4000;
            if (moveAngle >= 0x5000 && moveAngle <= 0x7000) {
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
                moveY = touch->mY - work->mTouchStartY;
                moveX = touch->mX - work->mTouchStartX;
                if (moveX * moveX + moveY * moveY >= 0x1e40) {
                    work->mDragState = KNEAD_DRAG_DONE;
                }
            } else {
                SetYajiState(YAJI_STATE_START_BLINK);
                work->mDragState = KNEAD_DRAG_IDLE;
            }
        }
    } else if (state == KNEAD_DRAG_DONE) {
        if (work->mStateFrames == 0) {
            PlaySoundEffect(0x1d);
            SetPictureAnim(work->mPictures[1], 0);
            SetPictureAnimSpeed(work->mPictures[1], 0x2000);
        }
        work->mStateFrames = work->mStateFrames + 1;
        turn = work->mStateFrames << 0x10;
        turnAngle = turn / 0x16;
        wave = -FX_CosIdx(turnAngle);
        swayX = wave << 3;
        swayY = wave << 4;
        work->mPictures[1]->mX = swayX / 0x1000 + 0x88;
        work->mPictures[1]->mY = swayY / 0x1000 + 0x60;
        for (i = 0; i < 8; i++) {
            ringAngle = i * 0x10000 / 8;
            if (GetCooking()->mStepVariant == 2) {
                ringX = FX_CosIdx(ringAngle) << 4;
                work->mPictures[i + 3]->mX = ringX / 0x1000 + 0x80;
                ringY = -FX_SinIdx(ringAngle) << 4;
                work->mPictures[i + 3]->mY = ringY / 0x1000 + 0x60;
            } else {
                pulledX = (0x10 - work->mStrokeCount) * FX_CosIdx(ringAngle);
                work->mPictures[i + 3]->mX = pulledX / 0x1000 + 0x80;
                pulledY = (0x10 - work->mStrokeCount) * -FX_SinIdx(ringAngle);
                work->mPictures[i + 3]->mY = pulledY / 0x1000 + 0x60;
            }
            wobbleX = FX_CosIdx((u16) (turnAngle + ringAngle)) << 3;
            work->mPictures[i + 3]->mX += (s16) (wobbleX / 0x1000);
            wobbleY = -FX_SinIdx((u16) (turnAngle + ringAngle)) << 3;
            work->mPictures[i + 3]->mY += (s16) (wobbleY / 0x1000);
            work->mPictures[i + 0xb]->mX = work->mPictures[i + 3]->mX;
            work->mPictures[i + 0xb]->mY = work->mPictures[i + 3]->mY;
            if (work->mStateFrames == 0xb) {
                random = GetRandomState();
                random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                shrinkX = (u16) (((random->mValue >> 0x10) * 3) >> 0x10) * 0x418;
                work->mPictures[i + 3]->mScaleX = 0x1000 - shrinkX / 2;
                otherRandom = GetRandomState();
                otherRandom->mValue = otherRandom->mMultiplier * otherRandom->mValue + otherRandom->mIncrement;
                shrinkY = (u16) (((otherRandom->mValue >> 0x10) * 3) >> 0x10) * 0x418;
                work->mPictures[i + 3]->mScaleY = 0x1000 - shrinkY / 2;
                work->mPictures[i + 0xb]->mScaleX = work->mPictures[i + 3]->mScaleX;
                work->mPictures[i + 0xb]->mScaleY = work->mPictures[i + 3]->mScaleY;
            }
        }
        if (work->mStateFrames == 0x16) {
            work->mDragState = KNEAD_DRAG_IDLE;
            work->mStateFrames = work->mDragState;
            return TRUE;
        }
    }
    return FALSE;
}

// Knead stroke from the upper right down to the left.
BOOL AdvanceKneadStrokeDownLeft(void) {
    struct KneadWork *work;
    s32 state;
    struct TouchState *touch;
    s32 turn;
    u16 turnAngle;
    s32 wave;
    s32 swayX;
    s32 swayY;
    u16 ringAngle;
    s32 i;
    s32 ringX;
    s32 ringY;
    s32 pulledX;
    s32 pulledY;
    s32 wobbleX;
    s32 wobbleY;
    struct RandomState *random;
    s32 shrinkX;
    struct RandomState *otherRandom;
    s32 shrinkY;
    u16 moveAngle;
    s32 moveY;
    s32 moveX;
    u32 startAngle;

    work = GetCurrentTask();
    touch = GetTouch();
    state = work->mDragState;
    if (state == KNEAD_DRAG_IDLE) {
        if (touch->mTouch == 1 &&
            (startAngle = (u16) (FX_Atan2Idx(touch->mY - 0x60, touch->mX - 0x80) + 0x4000)) >= 0x1000 &&
            startAngle <= 0x3000) {
            work->mDragState = KNEAD_DRAG_ACTIVE;
            work->mPrevTouchX = touch->mX;
            work->mTouchStartX = work->mPrevTouchX;
            work->mPrevTouchY = touch->mY;
            work->mTouchStartY = work->mPrevTouchY;
            SetYajiState(YAJI_STATE_HIDE2);
        }
    } else if (state == KNEAD_DRAG_ACTIVE) {
        if (touch->mTouch != 1) {
            SetYajiState(YAJI_STATE_START_BLINK);
            work->mDragState = KNEAD_DRAG_IDLE;
        } else {
            moveAngle = FX_Atan2Idx(touch->mY - (work->mPrevTouchY - 2), touch->mX - (work->mPrevTouchX + 2)) + 0x4000;
            if (moveAngle >= 0x9000 && moveAngle <= 0xb000) {
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
                moveY = touch->mY - work->mTouchStartY;
                moveX = touch->mX - work->mTouchStartX;
                if (moveX * moveX + moveY * moveY >= 0x1e40) {
                    work->mDragState = KNEAD_DRAG_DONE;
                }
            } else {
                SetYajiState(YAJI_STATE_START_BLINK);
                work->mDragState = KNEAD_DRAG_IDLE;
            }
        }
    } else if (state == KNEAD_DRAG_DONE) {
        if (work->mStateFrames == 0) {
            PlaySoundEffect(0x1d);
            SetPictureAnim(work->mPictures[1], 0);
            SetPictureAnimSpeed(work->mPictures[1], 0x2000);
        }
        work->mStateFrames = work->mStateFrames + 1;
        turn = work->mStateFrames << 0x10;
        turnAngle = turn / 0x16;
        wave = FX_CosIdx(turnAngle);
        swayX = wave << 3;
        swayY = -wave << 4;
        work->mPictures[1]->mX = swayX / 0x1000 + 0x78;
        work->mPictures[1]->mY = swayY / 0x1000 + 0x60;
        for (i = 0; i < 8; i++) {
            ringAngle = i * 0x10000 / 8;
            if (GetCooking()->mStepVariant == 2) {
                ringX = FX_CosIdx(ringAngle) << 4;
                work->mPictures[i + 3]->mX = ringX / 0x1000 + 0x80;
                ringY = -FX_SinIdx(ringAngle) << 4;
                work->mPictures[i + 3]->mY = ringY / 0x1000 + 0x60;
            } else {
                pulledX = (0x10 - work->mStrokeCount) * FX_CosIdx(ringAngle);
                work->mPictures[i + 3]->mX = pulledX / 0x1000 + 0x80;
                pulledY = (0x10 - work->mStrokeCount) * -FX_SinIdx(ringAngle);
                work->mPictures[i + 3]->mY = pulledY / 0x1000 + 0x60;
            }
            wobbleX = FX_CosIdx((u16) (turnAngle + ringAngle)) << 3;
            work->mPictures[i + 3]->mX += (s16) (wobbleX / 0x1000);
            wobbleY = -FX_SinIdx((u16) (turnAngle + ringAngle)) << 3;
            work->mPictures[i + 3]->mY += (s16) (wobbleY / 0x1000);
            work->mPictures[i + 0xb]->mX = work->mPictures[i + 3]->mX;
            work->mPictures[i + 0xb]->mY = work->mPictures[i + 3]->mY;
            if (work->mStateFrames == 0xb) {
                random = GetRandomState();
                random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                shrinkX = (u16) (((random->mValue >> 0x10) * 3) >> 0x10) * 0x418;
                work->mPictures[i + 3]->mScaleX = 0x1000 - shrinkX / 2;
                otherRandom = GetRandomState();
                otherRandom->mValue = otherRandom->mMultiplier * otherRandom->mValue + otherRandom->mIncrement;
                shrinkY = (u16) (((otherRandom->mValue >> 0x10) * 3) >> 0x10) * 0x418;
                work->mPictures[i + 3]->mScaleY = 0x1000 - shrinkY / 2;
                work->mPictures[i + 0xb]->mScaleX = work->mPictures[i + 3]->mScaleX;
                work->mPictures[i + 0xb]->mScaleY = work->mPictures[i + 3]->mScaleY;
            }
        }
        if (work->mStateFrames == 0x16) {
            work->mDragState = KNEAD_DRAG_IDLE;
            work->mStateFrames = work->mDragState;
            return TRUE;
        }
    }
    return FALSE;
}

BOOL AdvanceKneadLastStrokeWait(void) {
    struct KneadWork *work;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStateFrames == 0x1e) {
        work->mStateFrames = 0;
        work->mDragState = KNEAD_DRAG_IDLE;
    }
    return FALSE;
}
