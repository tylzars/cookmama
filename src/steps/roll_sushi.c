#include "steps/roll_sushi.h"
#include "fixed_arctangent.h"
#include "widgets/meter.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "file_path_and_open_close_commands.h"
#include "system/task_and_memory_block.h"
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
#include "steps/sushi_rice.h"
#include "widgets/piece_counter.h"
#include "widgets/yaji.h"
#include "widgets/button.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "system/touch.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "registers.h"
#include "steps/chop.h"
#include "steps/cut_squid.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/slice.h"

// The picture files of this step:
// 0: Sp10
// 1: Sp11
// 2: Sp00
// 3: Ksp
// 4: Font
struct PictureFiles gRollSushiFiles[5];

void RollSushiInit(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    gRollSushiNextScene = NULL;
    RollSushiLoadScreen();
    RollSushiLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(RollSushiStart, 0x10);
    task->mUpdateCallback = RollSushiUpdate;
    task->mExitCallback = RollSushiExit;
    SetDisplaysOn(1);
}

void RollSushiUpdate(void) {
    struct SceneTask *work;
    void (*nextScene)();

    work = GetCurrentTask();
    nextScene = gRollSushiNextScene;
    if (nextScene != NULL) {
        work->mNextSceneFunc = nextScene;
        work->mUpdateCallback = FadeOutToNextScene;
        gRollSushiNextScene = NULL;
    }
}

void RollSushiExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    RollSushiRelease();
}
void (*gRollSushiPlayFuncs[7])() = {AdvanceRollSushiPickSeaweed,
                                    AdvanceRollSushiAddRice,
                                    AdvanceRollSushiPickFilling,
                                    AdvanceRollSushiFoldLeft,
                                    AdvanceRollSushiFoldRight,
                                    AdvanceRollSushiSlideOut,
                                    NopRollSushiDone};

s32 RollSushiLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg02_a00a.NCGR", "data/com/bg/MG_bg02_a00a.NCLR", "data/com/bg/MG_bg02_a00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&background, NULL);
    LoadCookUBackgrounds();
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 9, 0, 0);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void RollSushiLoad(void) {
    struct PictureFileNames names[4] = {
        {{0, 0, "data/yama/sp/MG069_sp10.NCBR", "data/yama/sp/MG069_sp10.NCER", 0, "data/yama/sp/MG069_sp10.NCLR"}},
        {{0, 0, "data/yama/sp/MG069_sp11.NCBR", "data/yama/sp/MG069_sp11.NCER", "data/yama/sp/MG069_sp11.NANR",
          "data/yama/sp/MG069_sp11.NCLR"}},
        {{0, 0, "data/yama/sp/MG069_sp00.NCBR", "data/yama/sp/MG069_sp00.NCER", "data/yama/sp/MG069_sp00.NANR",
          "data/yama/sp/MG069_sp00.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp02.NCBR", "data/com/obj/MG_a_ksp02.NCER", 0, "data/com/obj/MG_a_ksp02.NCLR"}}};

    LoadPictureFiles(&names[0], &gRollSushiFiles[0]);
    LoadPictureFiles(&names[1], &gRollSushiFiles[1]);
    LoadPictureFiles(&names[2], &gRollSushiFiles[2]);
    LoadPictureFiles(&names[3], &gRollSushiFiles[3]);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gRollSushiFiles[4]);
}

void RollSushiRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gRollSushiFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 5);
}

void RollSushiStart(void) {
    struct RollSushiWork *work;

    work = GetCurrentTask();
    PrintStepTitle(&gRollSushiFiles[4]);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0x708);
    ShowPieceCounter(0x45, 6);
    RollSushiCreatePictures();
    work->mGuideTask = (struct GuideWork *) AddTask(RollSushiGuideInit, 0x11);
    work->mUpdateCallback = RollSushiWaitStart;
}

void RollSushiCreatePictures(void) {
    struct RollSushiWork *work;
    struct Picture *picture;
    struct RollSushiItemWork *item;
    s32 i;

    work = GetCurrentTask();
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gRollSushiFiles[2], 0, -1, 0);
    picture->mX = 0x30;
    picture->mY = 0x60;
    picture->mPriority = 0x32;
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gRollSushiFiles[0], 6, -1, 0);
    picture->mX = 0x38;
    picture->mY = 0x68;
    picture->mPriority = 0x28;
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gRollSushiFiles[3], 0, -1, 0);
    picture->mX = 0xc0;
    picture->mY = 0x30;
    picture->mPriority = 0x32;
    for (i = 0; i < 2; i++) {
        picture = CreatePicture(PICTURE_KIND_3D_CELL, &gRollSushiFiles[3], 3, -1, 0);
        picture->mX = 0xe0 - i * 0x40;
        picture->mY = 0x90;
        picture->mPriority = 0x32;
    }
    for (i = 0; i < 4; i++) {
        work->mRollPictures[i] = CreatePicture(PICTURE_KIND_3D_CELL, &gRollSushiFiles[1], 0, -1, 0);
        work->mRollPictures[i]->mX = 0x80;
        work->mRollPictures[i]->mY = 0x48;
        work->mRollPictures[i]->mPriority = i < 2 ? 0xb - i : 0x1e;
        work->mRollPictures[i]->mAlpha = 0;
    }
    work->mRollPictures[4] = CreatePicture(PICTURE_KIND_3D_CELL, &gRollSushiFiles[1], 0x20, -1, 0);
    work->mRollPictures[4]->mX = 0x80;
    work->mRollPictures[4]->mY = 0x48;
    work->mRollPictures[4]->mPriority = 0x15;
    work->mRollPictures[4]->mAlpha = 0;
    work->mRollPictures[5] = CreatePicture(PICTURE_KIND_3D_CELL, &gRollSushiFiles[0], 1, -1, 0);
    work->mRollPictures[5]->mX = 0x80;
    work->mRollPictures[5]->mY = 0x38;
    work->mRollPictures[5]->mPriority = 0x14;
    work->mRollPictures[5]->mAlpha = 0;
    for (i = 0; i < 2; i++) {
        work->mRollPictures[i + 6] = CreatePicture(PICTURE_KIND_3D_CELL, &gRollSushiFiles[2], 0, 2, 0);
        work->mRollPictures[i + 6]->mPriority = 0xa;
        work->mRollPictures[i + 6]->mAlpha = 0;
    }
    for (i = 0; i < 6; i++) {
        item = (struct RollSushiItemWork *) AddTask(RollSushiItemInit, 0x11);
        item->mRollWork = work;
        item->mIndex = i;
        item->mKind = ROLL_SUSHI_KIND_SEAWEED;
        item = (struct RollSushiItemWork *) AddTask(RollSushiItemInit, 0x11);
        item->mRollWork = work;
        item->mIndex = i;
        item->mKind = ROLL_SUSHI_KIND_FIRST_FILLING;
        item = (struct RollSushiItemWork *) AddTask(RollSushiItemInit, 0x11);
        item->mRollWork = work;
        item->mIndex = i;
        item->mKind = ROLL_SUSHI_KIND_SECOND_FILLING;
    }
}

void RollSushiItemInit(void) {
    struct RollSushiItemWork *item = GetCurrentTask();
    s32 kind;
    s32 ringAngleX;
    s32 ringX;
    s32 ringAngleY;
    s32 ringY;
    s32 columnIndex;
    s32 rowIndex;
    s32 itemCells[3] = {0, 4, 1};

    item->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRollSushiFiles[0], itemCells[item->mKind - 1], -1, 0);
    kind = item->mKind;
    switch (kind) {
        case ROLL_SUSHI_KIND_SEAWEED:
            item->mPicture->mX = (item->mIndex << 1) + 0xc0;
            item->mPicture->mY = 0x30;
            break;
        case ROLL_SUSHI_KIND_FIRST_FILLING:
            ringAngleX = item->mIndex << 0x10;
            ringX = FX_SinIdx(ringAngleX / 6) << 3;
            item->mPicture->mX = ringX / 0x1000 + 0xa0;
            ringAngleY = item->mIndex << 0x10;
            ringY = FX_CosIdx(ringAngleY / 6) << 3;
            item->mPicture->mY = 0x90 - ringY / 0x1000;
            break;
        case ROLL_SUSHI_KIND_SECOND_FILLING:
            columnIndex = item->mIndex;
            item->mPicture->mX = (columnIndex % 3 << 4) + 0xd0;
            rowIndex = item->mIndex;
            item->mPicture->mY = (rowIndex / 3 << 5) + 0x80;
            break;
    }
    item->mPicture->mPriority = item->mIndex + 0x28;
    item->mUpdateCallback = AdvanceRollSushiItem;
}

void AdvanceRollSushiItem(void) {
    struct RollSushiItemWork *work;
    s32 kind;
    struct RollSushiWork *rollWork;

    work = GetCurrentTask();
    kind = work->mKind;
    if ((u32) (kind - ROLL_SUSHI_KIND_FIRST_FILLING) <= 1) {
        rollWork = work->mRollWork;
// Either filling kind may be pressed while the first one is due.
        if (rollWork->mWantedKind != ROLL_SUSHI_KIND_FIRST_FILLING) {
            return;
        }
    } else {
        rollWork = work->mRollWork;
        if (rollWork->mWantedKind != kind) {
            return;
        }
    }
    if (rollWork->mPickedKind != 0) {
        return;
    }
    if (IsPicturePressed(work->mPicture, 0) == 0) {
        return;
    }
    work->mRollWork->mPickedKind = work->mKind;
    FreePictureAndClearPointer((&work->mPicture));
    work->mRemoveRequested = TRUE;
}

#define ROLL_SUSHI_FOLD_IDLE 0
#define ROLL_SUSHI_FOLD_DRAGGING 1
#define ROLL_SUSHI_FOLD_FOLDING 2

#define ROLL_SUSHI_STATE_SEAWEED 0
#define ROLL_SUSHI_STATE_SLIDE_OUT 5

void (*gRollSushiNextScene)();

void RollSushiWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateCallback = RollSushiPlay;
}

void RollSushiPlay(void) {
    struct RollSushiWork *work;

    work = GetCurrentTask();
    gRollSushiPlayFuncs[work->mState]();
    if (work->mState == ROLL_SUSHI_STATE_SLIDE_OUT) {
        return;
    }
    if (work->mFoldState == ROLL_SUSHI_FOLD_FOLDING) {
        return;
    }
    if (GetClockState() != CLOCK_TIME_UP && work->mRollCount != 6) {
        return;
    }
    work->mStateFrames = 0;
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = RollSushiWaitEnd;
}

void RollSushiWaitEnd(void) {
    struct RollSushiWork *work;
    s32 rollCount;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        rollCount = work->mRollCount;
        if (rollCount == 6) {
            RecordStepResult(STEP_RESULT_GOOD);
        } else if (rollCount >= 4) {
            RecordStepResult(STEP_RESULT_FAIR);
        } else {
            RecordStepResult(STEP_RESULT_POOR);
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gRollSushiNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void AdvanceRollSushiPickSeaweed(void) {
    struct RollSushiWork *work;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        work->mWantedKind = ROLL_SUSHI_KIND_SEAWEED;
        work->mRollPictures[6]->mX = 0xc0;
        work->mRollPictures[6]->mY = 0x30;
        work->mRollPictures[6]->mAlpha = 0x1f;
        work->mStateFrames = 1;
    }
    if (work->mPickedKind == ROLL_SUSHI_KIND_NONE) {
        return;
    }
    PlaySoundEffect(0xb);
    FreePictureAnim(work->mRollPictures[2]);
    FreePictureAnim(work->mRollPictures[3]);
    SetPictureCell(work->mRollPictures[2], 1);
    SetPictureCell(work->mRollPictures[3], 2);
    work->mRollPictures[2]->mAlpha = 0x1f;
    work->mRollPictures[3]->mAlpha = 0x1f;
    work->mStateFrames = 0;
    work->mPickedKind = ROLL_SUSHI_KIND_NONE;
    work->mWantedKind = work->mPickedKind;
    work->mState = work->mState + 1;
}

void AdvanceRollSushiAddRice(void) {
    struct RollSushiWork *work;
    struct TouchPoint *pressed;
    struct Rect touchRect;
    struct Rect riceRect;

    work = GetCurrentTask();
    pressed = GetPressedTouch();
    if (work->mStateFrames == 0) {
        work->mRollPictures[6]->mX = 0x30;
        work->mRollPictures[6]->mY = 0x60;
        work->mStateFrames = 1;
    }
    if (pressed->mPressed != 1) {
        return;
    }
    touchRect.mLeft = touchRect.mRight = pressed->mX;
    touchRect.mTop = touchRect.mBottom = pressed->mY;
    riceRect.mLeft = -0x10;
    riceRect.mRight = 0x70;
    riceRect.mTop = 0x20;
    riceRect.mBottom = 0xa0;
    if (DoRectsOverlap(&touchRect, &riceRect) != TRUE) {
        return;
    }
    PlaySoundEffect(0xb);
    work->mStateFrames = 0;
    work->mRollPictures[4]->mAlpha = 0x1f;
    work->mState = work->mState + 1;
}

void AdvanceRollSushiPickFilling(void) {
    struct RollSushiWork *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (work->mStateFrames == 0) {
        work->mWantedKind = ROLL_SUSHI_KIND_FIRST_FILLING;
        work->mRollPictures[6]->mX = 0xe0;
        work->mRollPictures[6]->mY = 0x90;
        work->mRollPictures[7]->mX = 0xa0;
        work->mRollPictures[7]->mY = 0x90;
        work->mRollPictures[7]->mAlpha = 0x1f;
        work->mStateFrames = 1;
    }
    if (work->mPickedKind == ROLL_SUSHI_KIND_NONE) {
        return;
    }
    PlaySoundEffect(0xb);
    if (work->mPickedKind == ROLL_SUSHI_KIND_FIRST_FILLING) {
        SetPictureCell(work->mRollPictures[5], 4);
    } else {
        SetPictureCell(work->mRollPictures[5], 1);
    }
    work->mRollPictures[5]->mAlpha = 0x1f;
    work->mRollPictures[7]->mAlpha = 0;
    work->mRollPictures[6]->mAlpha = work->mRollPictures[7]->mAlpha;
    work->mStateFrames = 0;
    work->mPickedKind = ROLL_SUSHI_KIND_NONE;
    work->mWantedKind = work->mPickedKind;
    work->mGuideTask->mState = ROLL_SUSHI_GUIDE_FOLD_LEFT;
    work->mState = work->mState + 1;
}

void AdvanceRollSushiFoldLeft(void) {
    struct RollSushiWork *work;
    s32 foldState;
    struct TouchState *touch;
    u32 startX;
    u32 startY;
    u32 dragX;
    u32 dragY;

    work = GetCurrentTask();
    touch = GetTouch();
    foldState = work->mFoldState;
    if (foldState == ROLL_SUSHI_FOLD_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX > 0x50) {
            return;
        }
        if (startX < 0x40) {
            return;
        }
        startY = touch->mY;
        if (startY < 0x30) {
            return;
        }
        if (startY > 0x60) {
            return;
        }
        work->mGuideTask->mState = ROLL_SUSHI_GUIDE_HIDE;
        work->mFoldState = ROLL_SUSHI_FOLD_DRAGGING;
        work->mLastTouchX = touch->mX;
        return;
    }
    if (foldState == ROLL_SUSHI_FOLD_DRAGGING) {
        if (touch->mTouch != 1) {
            work->mFoldState = ROLL_SUSHI_FOLD_IDLE;
            work->mGuideTask->mState = ROLL_SUSHI_GUIDE_SHOW;
            return;
        }
        dragX = touch->mX;
        if (dragX < work->mLastTouchX) {
            work->mFoldState = ROLL_SUSHI_FOLD_IDLE;
            work->mGuideTask->mState = ROLL_SUSHI_GUIDE_SHOW;
            return;
        }
        dragY = touch->mY;
        if (dragY >= 0x30 && dragY <= 0x60) {
            if (dragX >= 0x78) {
                SetPictureAnim(work->mRollPictures[0], 0);
                SetPictureAnim(work->mRollPictures[2], 1);
                PlaySoundEffect(0x21);
                work->mRollPictures[0]->mAlpha = 0x1f;
                work->mFoldState = ROLL_SUSHI_FOLD_FOLDING;
            }
            work->mLastTouchX = touch->mX;
            return;
        }
        work->mFoldState = ROLL_SUSHI_FOLD_IDLE;
        work->mGuideTask->mState = ROLL_SUSHI_GUIDE_SHOW;
        return;
    }
    if (IsPictureAnimFinished(work->mRollPictures[0]) == 0) {
        return;
    }
    work->mStateFrames = 0;
    work->mFoldState = ROLL_SUSHI_FOLD_IDLE;
    work->mGuideTask->mState = ROLL_SUSHI_GUIDE_FOLD_RIGHT;
    work->mState = work->mState + 1;
}

void AdvanceRollSushiFoldRight(void) {
    struct RollSushiWork *work;
    s32 foldState;
    struct TouchState *touch;
    u32 startX;
    u32 startY;
    u32 dragX;
    u32 dragY;

    work = GetCurrentTask();
    touch = GetTouch();
    foldState = work->mFoldState;
    if (foldState == ROLL_SUSHI_FOLD_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX < 0xb0) {
            return;
        }
        if (startX > 0xc0) {
            return;
        }
        startY = touch->mY;
        if (startY < 0x30) {
            return;
        }
        if (startY > 0x60) {
            return;
        }
        work->mGuideTask->mState = ROLL_SUSHI_GUIDE_HIDE;
        work->mFoldState = ROLL_SUSHI_FOLD_DRAGGING;
        work->mLastTouchX = touch->mX;
        return;
    }
    if (foldState == ROLL_SUSHI_FOLD_DRAGGING) {
        if (touch->mTouch != 1) {
            work->mFoldState = ROLL_SUSHI_FOLD_IDLE;
            work->mGuideTask->mState = ROLL_SUSHI_GUIDE_SHOW;
            return;
        }
        dragX = touch->mX;
        if (dragX > work->mLastTouchX) {
            work->mFoldState = ROLL_SUSHI_FOLD_IDLE;
            work->mGuideTask->mState = ROLL_SUSHI_GUIDE_SHOW;
            return;
        }
        dragY = touch->mY;
        if (dragY >= 0x30 && dragY <= 0x60) {
            if (dragX <= 0x88) {
                SetPictureAnim(work->mRollPictures[1], 2);
                SetPictureAnim(work->mRollPictures[3], 3);
                PlaySoundEffect(0x21);
                work->mRollPictures[1]->mAlpha = 0x1f;
                work->mFoldState = ROLL_SUSHI_FOLD_FOLDING;
            }
            work->mLastTouchX = touch->mX;
            return;
        }
        work->mFoldState = ROLL_SUSHI_FOLD_IDLE;
        work->mGuideTask->mState = ROLL_SUSHI_GUIDE_SHOW;
        return;
    }
    if (IsPictureAnimFinished(work->mRollPictures[1]) == 0) {
        return;
    }
    work->mStateFrames = 0;
    work->mFoldState = ROLL_SUSHI_FOLD_IDLE;
    work->mState = work->mState + 1;
}

void AdvanceRollSushiSlideOut(void) {
    struct RollSushiWork *work;
    s32 i;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    for (i = 0; i <= 5; i++) {
        work->mRollPictures[i]->mY = 0x48 - work->mStateFrames * 0x88 / 0x10;
    }
    work->mRollPictures[5]->mY -= 0x10;
    if (work->mStateFrames != 0x10) {
        return;
    }
    IncrementPieceCounter();
    work->mStateFrames = 0;
    for (i = 0; i <= 5; i++) {
        work->mRollPictures[i]->mY = 0x48;
        work->mRollPictures[i]->mAlpha = 0;
    }
    work->mRollPictures[5]->mY -= 0x10;
    work->mRollCount = work->mRollCount + 1;
    if (work->mRollCount < 6) {
        work->mState = ROLL_SUSHI_STATE_SEAWEED;
    } else {
        work->mState = work->mState + 1;
    }
}

void NopRollSushiDone(void) {
    GetCurrentTask();
}

void RollSushiGuideInit(void) {
    struct GuideWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRollSushiFiles[2], 1, -1, 0);
    work->mPicture->mX = 0x60;
    work->mPicture->mY = 0x48;
    work->mPicture->mAlpha = 0;
    work->mState = ROLL_SUSHI_GUIDE_HIDDEN;
    work->mExitCallback = RollSushiGuideExit;
    work->mUpdateCallback = AdvanceRollSushiGuide;
}

void AdvanceRollSushiGuide(void) {
    struct GuideWork *work;
    s32 state;
    s32 phase;
    s32 alpha;

    work = GetCurrentTask();
    state = work->mState;
    if (state != ROLL_SUSHI_GUIDE_BLINK) {
        if (state == ROLL_SUSHI_GUIDE_HIDE) {
            work->mPicture->mAlpha = 0;
            work->mState = ROLL_SUSHI_GUIDE_HIDDEN;
            return;
        }
        if (state == ROLL_SUSHI_GUIDE_SHOW) {
            work->mBlinkFrames = 0;
            work->mState = ROLL_SUSHI_GUIDE_BLINK;
            return;
        }
        if (state == ROLL_SUSHI_GUIDE_FOLD_LEFT) {
            SetPictureCell(work->mPicture, 1);
            work->mPicture->mX = 0x60;
            work->mPicture->mY = 0x48;
            work->mBlinkFrames = 0;
            work->mState = ROLL_SUSHI_GUIDE_BLINK;
            return;
        }
        if (state != ROLL_SUSHI_GUIDE_FOLD_RIGHT) {
            return;
        }
        SetPictureCell(work->mPicture, 2);
        work->mPicture->mX = 0xa0;
        work->mPicture->mY = 0x48;
        work->mBlinkFrames = 0;
        work->mState = ROLL_SUSHI_GUIDE_BLINK;
        return;
    }
    work->mBlinkFrames = work->mBlinkFrames + 1;
    if (work->mBlinkFrames >= 0x20) {
        work->mBlinkFrames = 0;
    }
    phase = work->mBlinkFrames << 0xf;
    alpha = FX_SinIdx(phase / 32) * 0x1f;
    work->mPicture->mAlpha = alpha / 0x1000;
}

void RollSushiGuideExit(struct GuideWork *work) {
    FreePictureAndClearPointer(&work->mPicture);
}
