#include "steps/stuff_cabbage.h"
#include "fixed_arctangent.h"
#include "steps/peel.h"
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
#include "steps/chop.h"
#include "steps/cut_squid.h"
#include "steps/charcoal_grill.h"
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
// 1: Sp00
// 2: Ksp02
// 3: Font
struct PictureFiles gStuffCabbageFiles[4];

void (*gStuffCabbageStateFuncs[10])() = {AdvanceStuffCabbagePlaceLeaf, AdvanceStuffCabbageAddStuffing,
                                         AdvanceStuffCabbageDragLeft,  AdvanceStuffCabbageDragDown,
                                         AdvanceStuffCabbageRollUp,    AdvanceStuffCabbageRollLeft,
                                         AdvanceStuffCabbageRollRight, AdvanceStuffCabbageRollDown,
                                         AdvanceStuffCabbageSlideOut,  NopStuffCabbageState};
void (*gStuffCabbageNextScene)();

void StuffCabbageInit(void) {
    struct SceneTask *task;
    struct CookingState *cooking;

    task = GetCurrentTask();
    cooking = GetCooking();
    gStuffCabbageNextScene = NULL;
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        cooking->mStage.mStageCount = 8;
    }
    StuffCabbageLoadScreen();
    StuffCabbageLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(StuffCabbageStart, 0x10);
    task->mUpdateCallback = StuffCabbageUpdate;
    task->mExitCallback = StuffCabbageExit;
    SetDisplaysOn(1);
}

void StuffCabbageUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gStuffCabbageNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gStuffCabbageNextScene = NULL;
    }
}

void StuffCabbageExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    StuffCabbageRelease();
}

s32 StuffCabbageLoadScreen(void) {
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

void StuffCabbageLoad(void) {
    struct PictureFileNames names[3] = {
        {{0,
          0,
          "data/yama/sp/MG025_sp10.NCBR",
          "data/yama/sp/MG025_sp10.NCER",
          "data/yama/sp/MG025_sp10.NANR",
          "data/yama/sp/MG025_sp10.NCLR",
          {0},
          97280}},
        {{0, 0, "data/yama/sp/MG025_sp00.NCBR", "data/yama/sp/MG025_sp00.NCER", "data/yama/sp/MG025_sp00.NANR",
          "data/yama/sp/MG025_sp00.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp02.NCBR", "data/com/obj/MG_a_ksp02.NCER", NULL, "data/com/obj/MG_a_ksp02.NCLR"}},
    };

    LoadPictureFiles(&names[0], &gStuffCabbageFiles[0]);
    LoadPictureFiles(&names[1], &gStuffCabbageFiles[1]);
    LoadPictureFiles(&names[2], &gStuffCabbageFiles[2]);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gStuffCabbageFiles[3]);
}

void StuffCabbageRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gStuffCabbageFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void StuffCabbageStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    PrintStepTitle(&gStuffCabbageFiles[3]);
    AddTask(InitClock, 0x15);
    if (GetCooking()->mCookMode == COOK_MODE_SINGLE_STEP) {
        SetClockFrameCount(0xe10);
    } else {
        SetClockFrameCount(0x834);
    }
    ShowPieceCounter(0x19, 5);
    StuffCabbageCreatePictures();
    *updateCallback = StuffCabbageWaitStart;
}

void StuffCabbageCreatePictures(void) {
    struct StuffCabbageWork *work;
    struct Picture *picture;
    s32 i;
    s32 pictureX;
    s32 noAnim;
    struct Picture *basePicture;
    s32 leafIndex;

    work = GetCurrentTask();
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffCabbageFiles[0], 1, -1, 0);
    i = 0;
    pictureX = 0x40;
    picture->mX = pictureX;
    picture->mY = 0x30;
    picture->mPriority = 0x14;
    noAnim = -1;
    do {
        basePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffCabbageFiles[2], 2, noAnim, 0);
        basePicture->mX = pictureX;
        basePicture->mY = 0x30;
        i++;
        basePicture->mPriority = 0x1e;
        pictureX += 0x80;
    } while (i < 2);
    work->mLeafPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffCabbageFiles[0], 0, -1, 0);
    work->mLeafPicture->mX = 0x88;
    work->mLeafPicture->mY = 0x88;
    work->mLeafPicture->mPriority = 0xc;
    work->mLeafPicture->mAlpha = 0;
    work->mStuffingPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffCabbageFiles[0], 4, -1, 0);
    work->mStuffingPicture->mX = 0x88;
    work->mStuffingPicture->mY = 0x88;
    work->mStuffingPicture->mPriority = 0xa;
    work->mStuffingPicture->mAlpha = 0;
    work->mHintPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffCabbageFiles[1], 0, 0, 0);
    work->mHintPicture->mPriority = 2;
    leafIndex = 0;
    work->mHintPicture->mAlpha = leafIndex;
    do {
        work->mLeafTasks[leafIndex] = (struct StuffCabbageLeafWork *) AddTask(StuffCabbageLeafInit, 0x10);
        work->mLeafTasks[leafIndex]->mIndex = leafIndex;
        leafIndex++;
    } while (leafIndex < 5);
}

void StuffCabbageLeafInit(void) {
    struct StuffCabbageLeafWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffCabbageFiles[0], 0, -1, 0);
    work->mPicture->mX = (work->mIndex << 1) + 0xc0;
    work->mPicture->mY = 0x30;
    work->mPicture->mPriority = work->mIndex + 0x14;
    work->mUpdateCallback = AdvanceStuffCabbageLeaf;
}

void AdvanceStuffCabbageLeaf(void) {
    struct StuffCabbageLeafWork *work;

    work = GetCurrentTask();
    if (work->mHideRequested == TRUE) {
        work->mPicture->mAlpha = 0;
        work->mHideRequested = FALSE;
    }
}

void StuffCabbageWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateCallback = StuffCabbagePlay;
}

void StuffCabbagePlay(void) {
    struct StuffCabbageWork *work;
    BOOL isOver;

    work = GetCurrentTask();
    isOver = FALSE;
    gStuffCabbageStateFuncs[work->mState]();
    if (work->mState == STUFF_CABBAGE_STATE_SLIDE_OUT) {
        return;
    }
    if (work->mDragState == STUFF_CABBAGE_DRAG_DONE) {
        return;
    }
    if (GetClockState() == CLOCK_TIME_UP) {
        isOver = TRUE;
    }
    if (GetCooking()->mCookMode != COOK_MODE_SINGLE_STEP && work->mRollCount == 5) {
        isOver = TRUE;
    }
    if (isOver != TRUE) {
        return;
    }
    work->mStateFrames = 0;
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = StuffCabbageWaitEnd;
}

void StuffCabbageWaitEnd(void) {
    struct StuffCabbageWork *work;
    struct CookingState *cooking;
    s32 rolls;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mStateFrames == 0) {
        if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
            cooking->mStage.mPoints = work->mRollCount;
            cooking->mStage.mOutcome = STAGE_OUTCOME_CLEARED;
            RecordStepResult(STEP_RESULT_GOOD);
        } else {
            rolls = work->mRollCount;
            if (rolls == 5) {
                RecordStepResult(STEP_RESULT_GOOD);
            } else if (rolls >= 4) {
                RecordStepResult(STEP_RESULT_FAIR);
            } else {
                RecordStepResult(STEP_RESULT_POOR);
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gStuffCabbageNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void AdvanceStuffCabbagePlaceLeaf(void) {
    struct StuffCabbageWork *work;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        work->mHintPicture->mX = 0xc0;
        work->mHintPicture->mY = 0x30;
        work->mHintPicture->mAlpha = 0x1f;
        work->mStateFrames = 1;
    }
    if (IsPicturePressed(work->mLeafTasks[0]->mPicture, 0) == 0) {
        return;
    }
    PlaySoundEffect(0xb);
    work->mStateFrames = 0;
    if (GetCooking()->mCookMode != COOK_MODE_SINGLE_STEP) {
        work->mLeafTasks[work->mRollCount]->mHideRequested = TRUE;
    }
    work->mLeafPicture->mAlpha = 0x1f;
    work->mState = work->mState + 1;
}

void AdvanceStuffCabbageAddStuffing(void) {
    struct StuffCabbageWork *work;
    struct TouchPoint *touch;
    struct Rect touchRect;
    struct Rect stuffingRect;

    work = GetCurrentTask();
    touch = GetPressedTouch();
    if (work->mStateFrames == 0) {
        work->mHintPicture->mX = 0x40;
        work->mHintPicture->mY = 0x30;
        work->mStateFrames = 1;
    }
    if (touch->mPressed != 1) {
        return;
    }
    touchRect.mRight = touch->mX;
    touchRect.mLeft = touchRect.mRight;
    touchRect.mBottom = touch->mY;
    touchRect.mTop = touchRect.mBottom;
    stuffingRect.mLeft = 0x18;
    stuffingRect.mRight = 0x68;
    stuffingRect.mTop = 8;
    stuffingRect.mBottom = 0x58;
    if (DoRectsOverlap(&touchRect, &stuffingRect) != TRUE) {
        return;
    }
    PlaySoundEffect(0xb);
    work->mStateFrames = 0;
    work->mHintPicture->mAlpha = 0;
    work->mStuffingPicture->mAlpha = 0x1f;
    work->mGuideTask = (struct GuideWork *) AddTask(StuffCabbageGuideInit, 0x10);
    work->mState = work->mState + 1;
}

void AdvanceStuffCabbageDragLeft(void) {
    struct StuffCabbageWork *work;
    s32 dragState;
    struct TouchState *touch;
    u32 startX;
    u32 startY;
    u32 touchX;
    u32 touchY;

    work = GetCurrentTask();
    touch = GetTouch();
    dragState = work->mDragState;
    if (dragState == STUFF_CABBAGE_DRAG_IDLE) {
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
        if (startY < 0x70) {
            return;
        }
        if (startY > 0xa0) {
            return;
        }
        work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_HIDE;
        work->mDragState = STUFF_CABBAGE_DRAG_ACTIVE;
        work->mPrevTouchX = touch->mX;
        return;
    }
    if (dragState == STUFF_CABBAGE_DRAG_ACTIVE) {
        if (touch->mTouch != 1) {
            work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
            work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_SHOW;
            return;
        }
        touchX = touch->mX;
        if (touchX > work->mPrevTouchX) {
            work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
            work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_SHOW;
            return;
        }
        touchY = touch->mY;
        if (touchY >= 0x70 && touchY <= 0xa0) {
            if (touchX <= 0x88) {
                SetPictureAnim(work->mLeafPicture, 0);
                SetPictureAnim(work->mStuffingPicture, 1);
                PlaySoundEffect(0x21);
                work->mDragState = STUFF_CABBAGE_DRAG_DONE;
            }
            work->mPrevTouchX = touch->mX;
            return;
        }
        work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
        work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_SHOW;
        return;
    }
    if (IsPictureAnimFinished(work->mLeafPicture) == 0) {
        return;
    }
    work->mStateFrames = 0;
    work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
    work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_DRAG_DOWN;
    work->mState = work->mState + 1;
}

void AdvanceStuffCabbageDragDown(void) {
    struct StuffCabbageWork *work;
    s32 dragState;
    struct TouchState *touch;
    u32 startX;
    u32 startY;
    u32 touchY;
    u32 touchX;

    work = GetCurrentTask();
    touch = GetTouch();
    dragState = work->mDragState;
    if (dragState == STUFF_CABBAGE_DRAG_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX < 0x70) {
            return;
        }
        if (startX > 0xa0) {
            return;
        }
        startY = touch->mY;
        if (startY > 0x60) {
            return;
        }
        if (startY < 0x50) {
            return;
        }
        work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_HIDE;
        work->mDragState = STUFF_CABBAGE_DRAG_ACTIVE;
        work->mPrevTouchY = touch->mY;
        return;
    }
    if (dragState == STUFF_CABBAGE_DRAG_ACTIVE) {
        if (touch->mTouch != 1) {
            work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
            work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_SHOW;
            return;
        }
        touchY = touch->mY;
        if (touchY < work->mPrevTouchY) {
            work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
            work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_SHOW;
            return;
        }
        touchX = touch->mX;
        if (touchX >= 0x70 && touchX <= 0xa0) {
            if (touchY >= 0x88) {
                SetPictureAnim(work->mLeafPicture, 2);
                PlaySoundEffect(0x21);
                work->mDragState = STUFF_CABBAGE_DRAG_DONE;
            }
            work->mPrevTouchY = touch->mY;
            return;
        }
        work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
        work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_SHOW;
        return;
    }
    if (IsPictureAnimFinished(work->mLeafPicture) == 0) {
        return;
    }
    work->mStateFrames = 0;
    work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
    work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_ROLL_UP;
    work->mState = work->mState + 1;
}

void AdvanceStuffCabbageRollUp(void) {
    struct StuffCabbageWork *work;
    s32 dragState;
    struct TouchState *touch;
    u32 startX;
    u32 startY;
    u32 y;
    u32 x;

    work = GetCurrentTask();
    touch = GetTouch();
    dragState = work->mDragState;
    if (dragState == STUFF_CABBAGE_DRAG_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX < 0x70) {
            return;
        }
        if (startX > 0xa0) {
            return;
        }
        startY = touch->mY;
        if (startY < 0xb0) {
            return;
        }
        if (startY > 0xc0) {
            return;
        }
        work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_HIDE;
        work->mDragState = STUFF_CABBAGE_DRAG_ACTIVE;
        work->mPrevTouchY = touch->mY;
        return;
    }
    if (dragState == STUFF_CABBAGE_DRAG_ACTIVE) {
        if (touch->mTouch != 1) {
            work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
            work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_SHOW;
            return;
        }
        y = touch->mY;
        if (y > work->mPrevTouchY) {
            work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
            work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_SHOW;
            return;
        }
        x = touch->mX;
        if (x >= 0x70 && x <= 0xa0) {
            if (y <= 0x88) {
                SetPictureAnim(work->mLeafPicture, 3);
                PlaySoundEffect(0x21);
                work->mDragState = STUFF_CABBAGE_DRAG_DONE;
            }
            work->mPrevTouchY = touch->mY;
            return;
        }
        work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
        work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_SHOW;
        return;
    }
    if (IsPictureAnimFinished(work->mLeafPicture) == 0) {
        return;
    }
    work->mStateFrames = 0;
    work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
    work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_ROLL_LEFT;
    work->mState = work->mState + 1;
}

void AdvanceStuffCabbageRollLeft(void) {
    struct StuffCabbageWork *work;
    s32 dragState;
    struct TouchState *touch;
    u32 startX;
    u32 startY;
    u32 x;
    u32 y;

    work = GetCurrentTask();
    touch = GetTouch();
    dragState = work->mDragState;
    if (dragState == STUFF_CABBAGE_DRAG_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX < 0x90) {
            return;
        }
        if (startX > 0xa0) {
            return;
        }
        startY = touch->mY;
        if (startY < 0x70) {
            return;
        }
        if (startY > 0xa0) {
            return;
        }
        work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_HIDE;
        work->mDragState = STUFF_CABBAGE_DRAG_ACTIVE;
        work->mPrevTouchX = touch->mX;
        return;
    }
    if (dragState == STUFF_CABBAGE_DRAG_ACTIVE) {
        if (touch->mTouch != 1) {
            work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
            work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_SHOW;
            return;
        }
        x = touch->mX;
        if (x > work->mPrevTouchX) {
            work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
            work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_SHOW;
            return;
        }
        y = touch->mY;
        if (y >= 0x70 && y <= 0xa0) {
            if (x <= 0x68) {
                SetPictureAnim(work->mLeafPicture, 4);
                PlaySoundEffect(0x21);
                work->mDragState = STUFF_CABBAGE_DRAG_DONE;
            }
            work->mPrevTouchX = touch->mX;
            return;
        }
        work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
        work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_SHOW;
        return;
    }
    if (IsPictureAnimFinished(work->mLeafPicture) == 0) {
        return;
    }
    work->mStateFrames = 0;
    work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
    work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_ROLL_RIGHT;
    work->mState = work->mState + 1;
}

void AdvanceStuffCabbageRollRight(void) {
    struct StuffCabbageWork *work;
    s32 dragState;
    struct TouchState *touch;
    u32 startX;
    u32 startY;
    u32 x;
    u32 y;

    work = GetCurrentTask();
    touch = GetTouch();
    dragState = work->mDragState;
    if (dragState == STUFF_CABBAGE_DRAG_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX > 0x60) {
            return;
        }
        if (startX < 0x50) {
            return;
        }
        startY = touch->mY;
        if (startY < 0x70) {
            return;
        }
        if (startY > 0xa0) {
            return;
        }
        work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_HIDE;
        work->mDragState = STUFF_CABBAGE_DRAG_ACTIVE;
        work->mPrevTouchX = touch->mX;
        return;
    }
    if (dragState == STUFF_CABBAGE_DRAG_ACTIVE) {
        if (touch->mTouch != 1) {
            work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
            work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_SHOW;
            return;
        }
        x = touch->mX;
        if (x < work->mPrevTouchX) {
            work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
            work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_SHOW;
            return;
        }
        y = touch->mY;
        if (y >= 0x70 && y <= 0xa0) {
            if (x >= 0x88) {
                SetPictureAnim(work->mLeafPicture, 5);
                PlaySoundEffect(0x21);
                work->mDragState = STUFF_CABBAGE_DRAG_DONE;
            }
            work->mPrevTouchX = touch->mX;
            return;
        }
        work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
        work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_SHOW;
        return;
    }
    if (IsPictureAnimFinished(work->mLeafPicture) == 0) {
        return;
    }
    work->mStateFrames = 0;
    work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
    work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_ROLL_DOWN;
    work->mState = work->mState + 1;
}

void AdvanceStuffCabbageRollDown(void) {
    struct StuffCabbageWork *work;
    s32 dragState;
    struct TouchState *touch;
    u32 startX;
    u32 startY;
    u32 y;
    u32 x;

    work = GetCurrentTask();
    touch = GetTouch();
    dragState = work->mDragState;
    if (dragState == STUFF_CABBAGE_DRAG_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX < 0x66) {
            return;
        }
        if (startX > 0x96) {
            return;
        }
        startY = touch->mY;
        if (startY > 0x78) {
            return;
        }
        if (startY < 0x68) {
            return;
        }
        work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_HIDE;
        work->mDragState = STUFF_CABBAGE_DRAG_ACTIVE;
        work->mPrevTouchY = touch->mY;
        return;
    }
    if (dragState == STUFF_CABBAGE_DRAG_ACTIVE) {
        if (touch->mTouch != 1) {
            work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
            work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_SHOW;
            return;
        }
        y = touch->mY;
        if (y < work->mPrevTouchY) {
            work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
            work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_SHOW;
            return;
        }
        x = touch->mX;
        if (x >= 0x66 && x <= 0x96) {
            if (y >= 0xa0) {
                SetPictureAnim(work->mLeafPicture, 7);
                work->mDragState = STUFF_CABBAGE_DRAG_DONE;
            }
            work->mPrevTouchY = touch->mY;
            return;
        }
        work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
        work->mGuideTask->mState = STUFF_CABBAGE_GUIDE_SHOW;
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStateFrames == 0x18) {
        PlaySoundEffect(0x42);
    }
    if (IsPictureAnimFinished(work->mLeafPicture) == 0) {
        return;
    }
    work->mStateFrames = 0;
    work->mDragState = STUFF_CABBAGE_DRAG_IDLE;
    work->mGuideTask->mRemoveRequested = TRUE;
    work->mState = work->mState + 1;
}

void AdvanceStuffCabbageSlideOut(void) {
    struct StuffCabbageWork *work;
    s32 scaled;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mDragState == 0) {
        if (work->mStateFrames == 0x1e) {
            work->mStateFrames = 0;
            work->mDragState = 1;
        }
        return;
    }
    scaled = work->mStateFrames * 0xa8;
    work->mLeafPicture->mX = 0x88 - scaled / 0x1e;
    if (work->mStateFrames != 0x1e) {
        return;
    }
    IncrementPieceCounter();
    work->mStateFrames = 0;
    work->mDragState = 0;
    FreePictureAnim(work->mLeafPicture);
    SetPictureCell(work->mLeafPicture, 0);
    work->mLeafPicture->mAlpha = 0;
    work->mLeafPicture->mX = 0x88;
    FreePictureAnim(work->mStuffingPicture);
    SetPictureCell(work->mStuffingPicture, 4);
    work->mStuffingPicture->mAlpha = 0;
    work->mRollCount = work->mRollCount + 1;
    if (work->mRollCount < 5 || GetCooking()->mCookMode == COOK_MODE_SINGLE_STEP) {
        work->mState = STUFF_CABBAGE_STATE_PLACE_LEAF;
        return;
    }
    work->mState = work->mState + 1;
}

void NopStuffCabbageState(void) {
    GetCurrentTask();
}

void StuffCabbageGuideInit(void) {
    struct GuideWork *guide;

    guide = GetCurrentTask();
    guide->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffCabbageFiles[1], 2, -1, 0);
    guide->mPicture->mX = 0xa0;
    guide->mPicture->mY = 0x88;
    guide->mPicture->mAlpha = 0;
    guide->mState = STUFF_CABBAGE_GUIDE_BLINK;
    guide->mExitCallback = StuffCabbageGuideExit;
    guide->mUpdateCallback = AdvanceStuffCabbageGuide;
}

void AdvanceStuffCabbageGuide(void) {
    struct GuideWork *guide;
    s32 state;
    s32 angle;
    s32 scaled;

    guide = GetCurrentTask();
    state = guide->mState;
    if (state != STUFF_CABBAGE_GUIDE_BLINK) {
        if (state == STUFF_CABBAGE_GUIDE_HIDE) {
            guide->mPicture->mAlpha = 0;
            guide->mState = STUFF_CABBAGE_GUIDE_HIDDEN;
            return;
        }
        if (state == STUFF_CABBAGE_GUIDE_SHOW) {
            guide->mBlinkFrames = 0;
            guide->mState = STUFF_CABBAGE_GUIDE_BLINK;
            return;
        }
        if (state == STUFF_CABBAGE_GUIDE_DRAG_DOWN) {
            SetPictureCell(guide->mPicture, 0);
            guide->mPicture->mX = 0x88;
            guide->mPicture->mY = 0x70;
            guide->mBlinkFrames = 0;
            guide->mState = STUFF_CABBAGE_GUIDE_BLINK;
            return;
        }
        if (state == STUFF_CABBAGE_GUIDE_ROLL_UP) {
            SetPictureCell(guide->mPicture, 1);
            guide->mPicture->mX = 0x88;
            guide->mPicture->mY = 0xa0;
            guide->mBlinkFrames = 0;
            guide->mState = STUFF_CABBAGE_GUIDE_BLINK;
            return;
        }
        if (state == STUFF_CABBAGE_GUIDE_ROLL_LEFT) {
            SetPictureCell(guide->mPicture, 2);
            guide->mPicture->mX = 0x80;
            guide->mPicture->mY = 0x88;
            guide->mBlinkFrames = 0;
            guide->mState = STUFF_CABBAGE_GUIDE_BLINK;
            return;
        }
        if (state == STUFF_CABBAGE_GUIDE_ROLL_RIGHT) {
            SetPictureCell(guide->mPicture, 3);
            guide->mPicture->mX = 0x70;
            guide->mPicture->mY = 0x88;
            guide->mBlinkFrames = 0;
            guide->mState = STUFF_CABBAGE_GUIDE_BLINK;
            return;
        }
        if (state != STUFF_CABBAGE_GUIDE_ROLL_DOWN) {
            return;
        }
        SetPictureCell(guide->mPicture, 0);
        guide->mPicture->mX = 0x7e;
        guide->mPicture->mY = 0x88;
        guide->mBlinkFrames = 0;
        guide->mState = STUFF_CABBAGE_GUIDE_BLINK;
        return;
    }
    guide->mBlinkFrames = guide->mBlinkFrames + 1;
    if (guide->mBlinkFrames >= 0x20) {
        guide->mBlinkFrames = 0;
    }
    angle = guide->mBlinkFrames << 0xf;
    scaled = FX_SinIdx(angle / 32) * 0x1f;
    guide->mPicture->mAlpha = scaled / 0x1000;
}

void StuffCabbageGuideExit(struct GuideWork *guide) {
    FreePictureAndClearPointer(&guide->mPicture);
}
