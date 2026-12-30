#include "steps/spring_roll.h"
#include "steps/saute_toss.h"
#include "steps/roll_meatball.h"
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
#include "steps/make_shape.h"
#include "steps/draw_sauce.h"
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
#include "steps/stuff_cabbage.h"
#include "steps/peel.h"
#include "steps/peel_shrimp.h"
#include "steps/peel_potato.h"
#include "steps/fold_dumpling.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/slice.h"

void SpringRollInit(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    gSpringRollNextScene = NULL;
    SpringRollLoadScreen();
    SpringRollLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(SpringRollStart, 0x10);
    task->mUpdateCallback = SpringRollUpdate;
    task->mExitCallback = SpringRollExit;
    SetDisplaysOn(1);
}

void SpringRollUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gSpringRollNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gSpringRollNextScene = NULL;
    }
}

void SpringRollExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    SpringRollRelease();
}

void (*gSpringRollNextScene)();

void (*gSpringRollStateFuncs[9])(void) = {
    AdvanceSpringRollPlaceWrap, AdvanceSpringRollAddFilling, AdvanceSpringRollFoldRight,
    AdvanceSpringRollFoldTop,   AdvanceSpringRollFoldBottom, AdvanceSpringRollDrawLine,
    AdvanceSpringRollFoldOver,  AdvanceSpringRollSlideOut,   NopSpringRollState};
// The picture files of this step:
// 0: Sp00
// 1: Ksp02
// 2: Font
struct PictureFiles gSpringRollFiles[3];

s32 SpringRollLoadScreen(void) {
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

void SpringRollLoad(void) {
    struct PictureFileNames names[2] = {
        {{0, 0, "data/yama/sp/MG047_sp00.NCBR", "data/yama/sp/MG047_sp00.NCER", "data/yama/sp/MG047_sp00.NANR",
          "data/yama/sp/MG047_sp00.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp02.NCBR", "data/com/obj/MG_a_ksp02.NCER", 0, "data/com/obj/MG_a_ksp02.NCLR"}},
    };

    LoadPictureFiles(&names[0], &gSpringRollFiles[0]);
    LoadPictureFiles(&names[1], &gSpringRollFiles[1]);
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(FONT_SCREEN_SUB, &gSpringRollFiles[2]);
}

void SpringRollRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gSpringRollFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 3);
}

void SpringRollStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    PrintStepTitle(&gSpringRollFiles[2]);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0x834);
    ShowPieceCounter(0x2f, 5);
    SpringRollCreatePictures();
    *updateCallback = SpringRollWaitStart;
}

void SpringRollCreatePictures(void) {
    struct SpringRollWork *work;
    struct Picture *fillingSource;
    s32 count;
    s32 x;
    s32 anim;
    struct Picture *backPicture;
    s32 i;

    work = GetCurrentTask();
    fillingSource = CreatePicture(PICTURE_KIND_3D_CELL, &gSpringRollFiles[0], 1, -1, 0);
    count = 0;
    x = 0x40;
    fillingSource->mX = x;
    fillingSource->mY = 0x30;
    fillingSource->mPriority = 0x1e;
    anim = -1;
    do {
        backPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSpringRollFiles[1], 2, anim, 0);
        backPicture->mX = x;
        backPicture->mY = 0x30;
        count++;
        backPicture->mPriority = 0x28;
        x += 0x80;
    } while (count < 2);
    work->mWrapPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSpringRollFiles[0], 0, -1, 0);
    work->mWrapPicture->mX = 0x88;
    work->mWrapPicture->mY = 0x88;
    work->mWrapPicture->mPriority = 0x16;
    work->mWrapPicture->mAlpha = 0;
    work->mFillingPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSpringRollFiles[0], 4, -1, 0);
    work->mFillingPicture->mX = 0x88;
    work->mFillingPicture->mY = 0x88;
    i = 0;
    work->mFillingPicture->mPriority = 0x14;
    work->mFillingPicture->mAlpha = i;
    do {
        work->mWrapTasks[i] = (struct SpringRollWrapWork *) AddTask(SpringRollWrapInit, 0x10);
        work->mWrapTasks[i]->mIndex = i;
        i++;
    } while (i < 5);
}

void SpringRollWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateCallback = SpringRollPlay;
}

void SpringRollPlay(void) {
    struct SpringRollWork *work;

    work = GetCurrentTask();
    gSpringRollStateFuncs[work->mState]();
    if (work->mState == SPRING_ROLL_STATE_SLIDE_OUT) {
        return;
    }
    if (work->mStep == SPRING_ROLL_STEP_DONE) {
        return;
    }
    if (GetClockState() != CLOCK_TIME_UP && work->mDoneCount != 5) {
        return;
    }
    work->mStateFrames = 0;
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = SpringRollWaitEnd;
}

void SpringRollWaitEnd(void) {
    struct SpringRollWork *work;
    s32 doneCount;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        doneCount = work->mDoneCount;
        if (doneCount == 5) {
            RecordStepResult(STEP_RESULT_GOOD);
        } else if (doneCount >= 4) {
            RecordStepResult(STEP_RESULT_FAIR);
        } else {
            RecordStepResult(STEP_RESULT_POOR);
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gSpringRollNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void SpringRollWrapInit(void) {
    struct SpringRollWrapWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSpringRollFiles[0], 0, -1, 0);
    work->mPicture->mX = (work->mIndex << 1) + 0xc0;
    work->mPicture->mY = 0x30;
    work->mPicture->mPriority = work->mIndex + 0x1e;
    work->mUpdateCallback = AdvanceSpringRollWrap;
}

void AdvanceSpringRollWrap(void) {
    struct SpringRollWrapWork *work;

    work = GetCurrentTask();
    if (work->mHideRequested == TRUE) {
        work->mPicture->mAlpha = 0;
        work->mHideRequested = FALSE;
    }
}

void AdvanceSpringRollPlaceWrap(void) {
    struct SpringRollWork *work;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        ShowYajiAnim0(0xc0, 0x30);
        work->mStateFrames = 1;
    }
    if (IsPicturePressed(work->mWrapTasks[work->mDoneCount]->mPicture, 0) == 0) {
        return;
    }
    PlaySoundEffect(0xb);
    work->mStateFrames = 0;
    work->mWrapTasks[work->mDoneCount]->mHideRequested = TRUE;
    work->mWrapPicture->mAlpha = 0x1f;
    work->mState = work->mState + 1;
}

void AdvanceSpringRollAddFilling(void) {
    struct SpringRollWork *work;
    struct TouchPoint *touch;
    s32 touchY;
    struct Rect touchRect;
    struct Rect fillingRect;

    work = GetCurrentTask();
    touch = GetPressedTouch();
    if (work->mStateFrames == 0) {
        ShowYajiAnim0(0x40, 0x30);
        work->mStateFrames = 1;
    }
    if (touch->mPressed != 1) {
        return;
    }
    touchRect.mRight = touch->mX;
    touchRect.mLeft = touchRect.mRight;
    touchRect.mBottom = touch->mY;
    touchY = touchRect.mBottom;
    fillingRect.mLeft = 0x18;
    fillingRect.mRight = 0x68;
    touchRect.mTop = touchY;
    fillingRect.mTop = 8;
    fillingRect.mBottom = 0x58;
    if (DoRectsOverlap(&touchRect, &fillingRect) != TRUE) {
        return;
    }
    PlaySoundEffect(0xb);
    work->mStateFrames = 0;
    work->mFillingPicture->mAlpha = 0x1f;
    work->mState = work->mState + 1;
}

void AdvanceSpringRollFoldRight(void) {
    struct SpringRollWork *work;
    struct TouchState *touch;
    s32 step;
    u32 startX;
    u32 startY;
    u32 touchX;
    u32 touchY;

    work = GetCurrentTask();
    touch = GetTouch();
    if (work->mStateFrames == 0) {
        ShowYaji(0xa0, 0x88, 2, -1);
        work->mStateFrames = 1;
    }
    step = work->mStep;
    if (step == SPRING_ROLL_STEP_IDLE) {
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
        SetYajiState(YAJI_STATE_HIDE2);
        work->mStep = SPRING_ROLL_STEP_HELD;
        work->mPrevTouchX = touch->mX;
        return;
    }
    if (step == SPRING_ROLL_STEP_HELD) {
        if (touch->mTouch != 1) {
            work->mStep = SPRING_ROLL_STEP_IDLE;
            SetYajiState(YAJI_STATE_START_BLINK);
            return;
        }
        touchX = touch->mX;
        if (touchX > work->mPrevTouchX) {
            work->mStep = SPRING_ROLL_STEP_IDLE;
            SetYajiState(YAJI_STATE_START_BLINK);
            return;
        }
        touchY = touch->mY;
        if (touchY >= 0x70 && touchY <= 0xa0) {
            if (touchX <= 0x88) {
                SetPictureAnim(work->mWrapPicture, 0);
                SetPictureAnim(work->mFillingPicture, 1);
                PlaySoundEffect(0x21);
                work->mStep = SPRING_ROLL_STEP_DONE;
            }
            work->mPrevTouchX = touch->mX;
            return;
        }
        work->mStep = SPRING_ROLL_STEP_IDLE;
        SetYajiState(YAJI_STATE_START_BLINK);
        return;
    }
    if (IsPictureAnimFinished(work->mWrapPicture) == 0) {
        return;
    }
    work->mStateFrames = 0;
    work->mStep = SPRING_ROLL_STEP_IDLE;
    work->mState = work->mState + 1;
}

void AdvanceSpringRollFoldTop(void) {
    struct SpringRollWork *work;
    struct TouchState *touch;
    s32 step;
    u32 startX;
    u32 startY;
    u32 touchY;
    u32 touchX;

    work = GetCurrentTask();
    touch = GetTouch();
    if (work->mStateFrames == 0) {
        ShowYaji(0x84, 0x70, 1, -1);
        work->mStateFrames = 1;
    }
    step = work->mStep;
    if (step == SPRING_ROLL_STEP_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX < 0x6c) {
            return;
        }
        if (startX > 0x9c) {
            return;
        }
        startY = touch->mY;
        if (startY > 0x60) {
            return;
        }
        if (startY < 0x50) {
            return;
        }
        SetYajiState(YAJI_STATE_HIDE2);
        work->mStep = SPRING_ROLL_STEP_HELD;
        work->mPrevTouchY = touch->mY;
        return;
    }
    if (step == SPRING_ROLL_STEP_HELD) {
        if (touch->mTouch != 1) {
            work->mStep = SPRING_ROLL_STEP_IDLE;
            SetYajiState(YAJI_STATE_START_BLINK);
            return;
        }
        touchY = touch->mY;
        if (touchY < work->mPrevTouchY) {
            work->mStep = SPRING_ROLL_STEP_IDLE;
            SetYajiState(YAJI_STATE_START_BLINK);
            return;
        }
        touchX = touch->mX;
        if (touchX >= 0x6c && touchX <= 0x9c) {
            if (touchY >= 0x88) {
                SetPictureAnim(work->mWrapPicture, 2);
                PlaySoundEffect(0x21);
                work->mStep = SPRING_ROLL_STEP_DONE;
            }
            work->mPrevTouchY = touch->mY;
            return;
        }
        work->mStep = SPRING_ROLL_STEP_IDLE;
        SetYajiState(YAJI_STATE_START_BLINK);
        return;
    }
    if (IsPictureAnimFinished(work->mWrapPicture) == 0) {
        return;
    }
    work->mStateFrames = 0;
    work->mStep = SPRING_ROLL_STEP_IDLE;
    work->mState = work->mState + 1;
}

void AdvanceSpringRollFoldBottom(void) {
    struct SpringRollWork *work;
    struct TouchState *touch;
    s32 step;
    u32 startX;
    u32 startY;
    u32 touchY;
    u32 touchX;

    work = GetCurrentTask();
    touch = GetTouch();
    if (work->mStateFrames == 0) {
        ShowYaji(0x84, 0xa0, 0, -1);
        work->mStateFrames = 1;
    }
    step = work->mStep;
    if (step == SPRING_ROLL_STEP_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX < 0x6c) {
            return;
        }
        if (startX > 0x9c) {
            return;
        }
        startY = touch->mY;
        if (startY < 0xb0) {
            return;
        }
        if (startY > 0xc0) {
            return;
        }
        SetYajiState(YAJI_STATE_HIDE2);
        work->mStep = SPRING_ROLL_STEP_HELD;
        work->mPrevTouchY = touch->mY;
        return;
    }
    if (step == SPRING_ROLL_STEP_HELD) {
        if (touch->mTouch != 1) {
            work->mStep = SPRING_ROLL_STEP_IDLE;
            SetYajiState(YAJI_STATE_START_BLINK);
            return;
        }
        touchY = touch->mY;
        if (touchY > work->mPrevTouchY) {
            work->mStep = SPRING_ROLL_STEP_IDLE;
            SetYajiState(YAJI_STATE_START_BLINK);
            return;
        }
        touchX = touch->mX;
        if (touchX >= 0x6c && touchX <= 0x9c) {
            if (touchY <= 0x88) {
                SetPictureAnim(work->mWrapPicture, 3);
                PlaySoundEffect(0x21);
                work->mStep = SPRING_ROLL_STEP_DONE;
            }
            work->mPrevTouchY = touch->mY;
            return;
        }
        work->mStep = SPRING_ROLL_STEP_IDLE;
        SetYajiState(YAJI_STATE_START_BLINK);
        return;
    }
    if (IsPictureAnimFinished(work->mWrapPicture) == 0) {
        return;
    }
    work->mStateFrames = 0;
    work->mStep = SPRING_ROLL_STEP_IDLE;
    work->mState = work->mState + 1;
}

void AdvanceSpringRollDrawLine(void) {
    struct SpringRollWork *work;
    struct TouchState *touch;
    s32 step;
    u32 startX;
    u32 startY;
    struct SpringRollTrailWork *startMark;
    u32 touchY;
    u32 touchX;
    s32 offset;
    struct SpringRollTrailWork *mark;

    work = GetCurrentTask();
    touch = GetTouch();
    if (work->mStateFrames == 0) {
        ShowYaji(0x70, 0x88, 1, -1);
        work->mStateFrames = 1;
    }
    step = work->mStep;
    if (step == SPRING_ROLL_STEP_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX < 0x58) {
            return;
        }
        if (startX > 0x88) {
            return;
        }
        startY = touch->mY;
        if (startY < 0x68) {
            return;
        }
        if (startY > 0x78) {
            return;
        }
        PlaySoundEffect(0x1c);
        startMark = (struct SpringRollTrailWork *) AddTask(SpringRollTrailInit, 0x10);
        startMark->mX = 0x70;
        startMark->mY = touch->mY + 8;
        SetYajiState(YAJI_STATE_HIDE2);
        work->mStep = SPRING_ROLL_STEP_HELD;
        work->mPrevTouchY = touch->mY;
        return;
    }
    if (step == SPRING_ROLL_STEP_HELD) {
        if (touch->mTouch != 1) {
            work->mStep = SPRING_ROLL_STEP_IDLE;
            SetYajiState(YAJI_STATE_START_BLINK);
        } else {
            touchY = touch->mY;
            if (touchY < work->mPrevTouchY) {
                work->mStep = SPRING_ROLL_STEP_IDLE;
                SetYajiState(YAJI_STATE_START_BLINK);
            } else {
                touchX = touch->mX;
                if (touchX >= 0x58 && touchX <= 0x88) {
                    if (touchY >= 0xa0) {
                        work->mStep = SPRING_ROLL_STEP_DONE;
                    }
                    if (touch->mY - work->mPrevTouchY >= 1) {
                        for (offset = 0;; offset += 2) {
                            if (touch->mY - offset <= work->mPrevTouchY) {
                                break;
                            }
                            mark = (struct SpringRollTrailWork *) AddTask(SpringRollTrailInit, 0x10);
                            mark->mX = 0x70;
                            mark->mY = touch->mY - offset + 8;
                            if (mark->mY > 0xa0) {
                                mark->mY = 0xa0;
                            }
                        }
                    }
                    work->mPrevTouchY = touch->mY;
                } else {
                    work->mStep = SPRING_ROLL_STEP_IDLE;
                    SetYajiState(YAJI_STATE_START_BLINK);
                }
            }
        }
        if (work->mStep == SPRING_ROLL_STEP_HELD) {
            return;
        }
        StopSound(0x1c);
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStateFrames <= 0x20) {
        return;
    }
    work->mStateFrames = 0;
    work->mStep = SPRING_ROLL_STEP_IDLE;
    work->mState = work->mState + 1;
}

void AdvanceSpringRollFoldOver(void) {
    struct SpringRollWork *work;
    struct TouchState *touch;
    s32 step;
    u32 startX;
    u32 startY;
    u32 touchX;
    u32 touchY;

    work = GetCurrentTask();
    touch = GetTouch();
    if (work->mStateFrames == 0) {
        ShowYaji(0x70, 0x88, 2, -1);
        work->mStateFrames = 1;
    }
    step = work->mStep;
    if (step == SPRING_ROLL_STEP_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX < 0x80) {
            return;
        }
        if (startX > 0x90) {
            return;
        }
        startY = touch->mY;
        if (startY < 0x70) {
            return;
        }
        if (startY > 0xa0) {
            return;
        }
        SetYajiState(YAJI_STATE_HIDE2);
        work->mStep = SPRING_ROLL_STEP_HELD;
        work->mPrevTouchX = touch->mX;
        return;
    }
    if (step == SPRING_ROLL_STEP_HELD) {
        if (touch->mTouch != 1) {
            work->mStep = SPRING_ROLL_STEP_IDLE;
            SetYajiState(YAJI_STATE_START_BLINK);
            return;
        }
        touchX = touch->mX;
        if (touchX > work->mPrevTouchX) {
            work->mStep = SPRING_ROLL_STEP_IDLE;
            SetYajiState(YAJI_STATE_START_BLINK);
            return;
        }
        touchY = touch->mY;
        if (touchY >= 0x70 && touchY <= 0xa0) {
            if (touchX <= 0x58) {
                SetPictureAnim(work->mWrapPicture, 6);
                PlaySoundEffect(0x21);
                work->mStep = SPRING_ROLL_STEP_DONE;
            }
            work->mPrevTouchX = touch->mX;
            return;
        }
        work->mStep = SPRING_ROLL_STEP_IDLE;
        SetYajiState(YAJI_STATE_START_BLINK);
        return;
    }
    if (IsPictureAnimFinished(work->mWrapPicture) == 0) {
        return;
    }
    work->mStateFrames = 0;
    work->mStep = SPRING_ROLL_STEP_IDLE;
    work->mState = work->mState + 1;
}

void AdvanceSpringRollSlideOut(void) {
    struct SpringRollWork *work;
    s32 slide;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStep == 0) {
        if (work->mStateFrames == 0x1e) {
            work->mStateFrames = 0;
            work->mStep = 1;
        }
        return;
    }
    slide = work->mStateFrames * 0x98;
    work->mWrapPicture->mX = 0x88 - slide / 0x1e;
    if (work->mStateFrames != 0x1e) {
        return;
    }
    IncrementPieceCounter();
    work->mStateFrames = 0;
    work->mStep = 0;
    FreePictureAnim(work->mWrapPicture);
    SetPictureCell(work->mWrapPicture, 0);
    work->mWrapPicture->mAlpha = 0;
    work->mWrapPicture->mX = 0x88;
    FreePictureAnim(work->mFillingPicture);
    SetPictureCell(work->mFillingPicture, 4);
    work->mFillingPicture->mAlpha = 0;
    work->mDoneCount = work->mDoneCount + 1;
    if (work->mDoneCount < 5) {
        work->mState = SPRING_ROLL_STATE_PLACE_WRAP;
    } else {
        work->mState = work->mState + 1;
    }
}

void NopSpringRollState(void) {
    GetCurrentTask();
}

void SpringRollTrailInit(void) {
    struct SpringRollTrailWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSpringRollFiles[0], 5, -1, 0);
    work->mPicture->mX = work->mX;
    work->mPicture->mY = work->mY;
    work->mPicture->mPriority = 0xf;
    work->mUpdateCallback = AdvanceSpringRollTrail;
}

void AdvanceSpringRollTrail(void) {
    struct SpringRollTrailWork *work;
    s32 fade;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    fade = work->mStateFrames << 4;
    work->mPicture->mAlpha = 0x10 - fade / 0x20;
    if (work->mStateFrames != 0x20) {
        return;
    }
    FreePictureAndClearPointer(&work->mPicture);
    work->mRemoveRequested = TRUE;
}
