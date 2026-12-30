#include "steps/cut_squid.h"
#include "fixed_arctangent.h"
#include "steps/stuff_cabbage.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "file_path_and_open_close_commands.h"
#include "system/task_and_memory_block.h"
#include "cooking/cooking_state_and_save_data.h"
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
#include "steps/peel.h"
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
#include "formatted_print_and_word_locking.h"
#include "steps/tear_leaf.h"
#include "steps/rice_timer.h"
#include "steps/roll_sushi.h"
#include "widgets/meter.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/slice.h"

// The picture files of this step:
// 0: Sp10
// 1: Sp00
// 2: Font
struct PictureFiles gCutSquidFiles[3];

void CutSquidInit(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    gCutSquidNextScene = NULL;
    CutSquidLoadScreen();
    CutSquidLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(CutSquidStart, 0x10);
    task->mUpdateCallback = CutSquidUpdate;
    task->mExitCallback = CutSquidExit;
    SetDisplaysOn(1);
}

void CutSquidUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gCutSquidNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gCutSquidNextScene = NULL;
    }
}

void CutSquidExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    CutSquidRelease();
}
void (*gCutSquidStrokes[10])() = {AdvanceCutSquidPullRight,      AdvanceCutSquidStrokeRising,
                                  AdvanceCutSquidStrokeFalling,  AdvanceCutSquidStrokeAcross,
                                  AdvanceCutSquidStrokeVertical, AdvanceCutSquidStrokeVertical,
                                  AdvanceCutSquidStrokeVertical, AdvanceCutSquidStrokeVertical,
                                  AdvanceCutSquidStrokeVertical, AdvanceCutSquidStrokeVertical};

s32 CutSquidLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_a00b.NCGR", NULL, "data/com/bg/MG_bg01_a00b.NSCR"}, 0, 2, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 2, "data/com/bg/MG_bg01_a00b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                     (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0xc, 0, 0);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void CutSquidLoad(void) {
    struct PictureFileNames names[2] = {
        {{0, 0, "data/yama/sp/MG024_sp10.NCBR", "data/yama/sp/MG024_sp10.NCER", "data/yama/sp/MG024_sp10.NANR",
          "data/yama/sp/MG024_sp10.NCLR"}},
        {{0, 0, "data/yama/sp/MG024_sp00.NCBR", "data/yama/sp/MG024_sp00.NCER", "data/yama/sp/MG024_sp00.NANR",
          "data/yama/sp/MG024_sp00.NCLR"}},
    };

    LoadPictureFiles(&names[0], &gCutSquidFiles[0]);
    LoadPictureFiles(&names[1], &gCutSquidFiles[1]);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gCutSquidFiles[2]);
}

void CutSquidRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gCutSquidFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 3);
}

void CutSquidStart(void) {
    void (**update)();

    update = GetCurrentTask();
    PrintStepTitle(&gCutSquidFiles[2]);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0x258);
    CutSquidCreatePictures();
    *update = CutSquidWaitStart;
}

void (*gCutSquidNextScene)();

void CutSquidCreatePictures(void) {
    struct CutSquidWork *work = GetCurrentTask();
    s16 i;
    s32 images[11] = {10, 4, 6, 7, 16, 17, 18, 19, 20, 21, 22};

    for (i = 0; i < 0xb; i++) {
        work->mPictures[i] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gCutSquidFiles[0], images[i], -1, PICTURE_CELL_BOUNDS);
        work->mPictures[i]->mX = 0x68;
        work->mPictures[i]->mY = 0x60;
        work->mPictures[i]->mPriority = i == 1 ? 0x1e : 0x14;
        if (i >= 4) {
            work->mPictures[i]->mAlpha = 0;
        }
    }
}

void CutSquidWaitStart(void) {
    struct CutSquidWork *work;

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    work->mGuideTask = (struct GuideWork *) AddTask(CutSquidGuideInit, 0x15);
    work->mUpdateCallback = CutSquidPlay;
}

void CutSquidPlay(void) {
    struct CutSquidWork *work;

    work = GetCurrentTask();
    gCutSquidStrokes[work->mStrokeIndex]();
    if ((work->mDragState == CUT_SQUID_DRAG_DONE || GetClockState() != CLOCK_TIME_UP) && work->mStrokeIndex != 0xa) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = CutSquidWaitEnd;
}

void CutSquidWaitEnd(void) {
    struct CutSquidWork *work;
    s32 count;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        count = work->mStrokeIndex;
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
        gCutSquidNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void AdvanceCutSquidPullRight(void) {
    struct CutSquidWork *work;
    s32 dragState;
    struct TouchState *touch;
    struct Picture *picture;
    s32 scaled;

    work = GetCurrentTask();
    touch = GetTouch();
    dragState = work->mDragState;
    if (dragState == CUT_SQUID_DRAG_IDLE) {
        if (IsPicturePressed(work->mPictures[1], 0) == 0) {
            return;
        }
        work->mDragState = CUT_SQUID_DRAG_ACTIVE;
        work->mPrevTouchX = touch->mX;
        work->mPictures[1]->mX = 0x6c;
        work->mGuideTask->mState = CUT_SQUID_GUIDE_HIDE;
        return;
    }
    if (dragState == CUT_SQUID_DRAG_ACTIVE) {
        if (touch->mTouch == 1) {
            if (touch->mX - work->mPrevTouchX <= 0x18) {
                return;
            }
            PlaySoundEffect(0x68);
            work->mDragState = CUT_SQUID_DRAG_DONE;
            return;
        }
        work->mPictures[1]->mX = 0x68;
        work->mDragState = CUT_SQUID_DRAG_IDLE;
        work->mGuideTask->mState = CUT_SQUID_GUIDE_SHOW;
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    picture = work->mPictures[1];
    picture->mX = picture->mX + 2;
    scaled = work->mStateFrames * 0x1f;
    work->mPictures[1]->mAlpha = 0x1f - scaled / 0x20;
    if (work->mStateFrames != 0x20) {
        return;
    }
    work->mDragState = CUT_SQUID_DRAG_IDLE;
    work->mStateFrames = 0;
    work->mStrokeIndex = work->mStrokeIndex + 1;
    work->mGuideTask->mState = CUT_SQUID_GUIDE_STROKE_RISING;
}

void AdvanceCutSquidStrokeRising(void) {
    struct CutSquidWork *work;
    s32 dragState;
    struct TouchState *touch;
    struct Picture *guidePicture;
    s32 offsetY;
    s32 offsetX;
    s32 distanceSquared;
    s32 angle;
    s32 dragAngle;
    s32 dragY;
    s32 dragX;
    u32 backAngle;
    s32 backY;
    s32 backX;
    struct Picture *picture;
    s32 scaled;

    work = GetCurrentTask();
    touch = GetTouch();
    dragState = work->mDragState;
    if (dragState == CUT_SQUID_DRAG_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        guidePicture = work->mGuideTask->mPicture;
        offsetX = touch->mX - guidePicture->mX;
        offsetY = touch->mY - guidePicture->mY;
        distanceSquared = offsetX * offsetX + offsetY * offsetY;
        if (distanceSquared < 0x240) {
            return;
        }
        if (distanceSquared > 0x900) {
            return;
        }
        angle = FX_Atan2Idx(offsetY, offsetX);
        if ((u32) angle >= 0x6000 && (u32) angle <= 0x8000) {
            work->mDragState = CUT_SQUID_DRAG_ACTIVE;
        } else if ((u32) angle >= 0xe000 && angle <= 0x10000) {
            work->mDragState = CUT_SQUID_DRAG_REVERSE;
        }
        if (work->mDragState == CUT_SQUID_DRAG_IDLE) {
            return;
        }
        work->mStartTouchX = touch->mX;
        work->mPrevTouchX = work->mStartTouchX;
        work->mStartTouchY = touch->mY;
        work->mPrevTouchY = work->mStartTouchY;
        work->mGuideTask->mState = CUT_SQUID_GUIDE_HIDE;
        return;
    }
    if (dragState == CUT_SQUID_DRAG_ACTIVE) {
        if (touch->mTouch == 1) {
            dragAngle = FX_Atan2Idx(touch->mY - (work->mPrevTouchY + 2), touch->mX - (work->mPrevTouchX - 2));
            if ((u32) dragAngle >= 0xe000 && dragAngle <= 0x10000) {
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
                dragX = touch->mX - work->mStartTouchX;
                dragY = touch->mY - work->mStartTouchY;
                if (dragX * dragX + dragY * dragY < 0x640) {
                    return;
                }
                PlaySoundEffect(0x55);
                work->mDragState = CUT_SQUID_DRAG_DONE;
                CutSquidShowStrokeMark(8);
                return;
            }
            work->mDragState = CUT_SQUID_DRAG_IDLE;
            work->mGuideTask->mState = CUT_SQUID_GUIDE_STROKE_RISING;
            return;
        }
        work->mDragState = CUT_SQUID_DRAG_IDLE;
        work->mGuideTask->mState = CUT_SQUID_GUIDE_STROKE_RISING;
        return;
    }
    if (dragState == CUT_SQUID_DRAG_REVERSE) {
        if (touch->mTouch == 1) {
            backAngle = FX_Atan2Idx(touch->mY - (work->mPrevTouchY - 2), touch->mX - (work->mPrevTouchX + 2));
            if (backAngle >= 0x6000 && backAngle <= 0x8000) {
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
                backX = touch->mX - work->mStartTouchX;
                backY = touch->mY - work->mStartTouchY;
                if (backX * backX + backY * backY < 0x640) {
                    return;
                }
                PlaySoundEffect(0x55);
                work->mDragState = CUT_SQUID_DRAG_DONE;
                CutSquidShowStrokeMark(8);
                return;
            }
            work->mDragState = CUT_SQUID_DRAG_IDLE;
            work->mGuideTask->mState = CUT_SQUID_GUIDE_STROKE_RISING;
            return;
        }
        work->mDragState = CUT_SQUID_DRAG_IDLE;
        work->mGuideTask->mState = CUT_SQUID_GUIDE_STROKE_RISING;
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    picture = work->mPictures[2];
    picture->mY = picture->mY - 2;
    scaled = work->mStateFrames * 0x1f;
    work->mPictures[2]->mAlpha = 0x1f - scaled / 0x20;
    if (work->mStateFrames != 0x20) {
        return;
    }
    work->mDragState = CUT_SQUID_DRAG_IDLE;
    work->mStateFrames = 0;
    work->mStrokeIndex = work->mStrokeIndex + 1;
    work->mGuideTask->mState = CUT_SQUID_GUIDE_STROKE_FALLING;
}

void AdvanceCutSquidStrokeFalling(void) {
    struct CutSquidWork *work;
    s32 dragState;
    struct TouchState *touch;
    struct Picture *guidePicture;
    s32 offsetY;
    s32 offsetX;
    s32 distanceSquared;
    u32 angle;
    s32 dragY;
    s32 dragX;
    u32 backAngle;
    s32 backY;
    s32 backX;
    struct Picture *picture;
    s32 scaled;

    work = GetCurrentTask();
    touch = GetTouch();
    dragState = work->mDragState;
    if (dragState == CUT_SQUID_DRAG_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        guidePicture = work->mGuideTask->mPicture;
        offsetX = touch->mX - guidePicture->mX;
        offsetY = touch->mY - guidePicture->mY;
        distanceSquared = offsetX * offsetX + offsetY * offsetY;
        if (distanceSquared < 0x240) {
            return;
        }
        if (distanceSquared > 0x900) {
            return;
        }
        angle = FX_Atan2Idx(offsetY, offsetX);
        if (angle >= 0x8000 && angle <= 0xa000) {
            work->mDragState = CUT_SQUID_DRAG_ACTIVE;
        } else if (angle <= 0x2000) {
            work->mDragState = CUT_SQUID_DRAG_REVERSE;
        }
        if (work->mDragState == CUT_SQUID_DRAG_IDLE) {
            return;
        }
        work->mStartTouchX = touch->mX;
        work->mPrevTouchX = work->mStartTouchX;
        work->mStartTouchY = touch->mY;
        work->mPrevTouchY = work->mStartTouchY;
        work->mGuideTask->mState = CUT_SQUID_GUIDE_HIDE;
        return;
    }
    if (dragState == CUT_SQUID_DRAG_ACTIVE) {
        if (touch->mTouch == 1) {
            if (FX_Atan2Idx(touch->mY - (work->mPrevTouchY - 2), touch->mX - (work->mPrevTouchX - 2)) <= 0x2000) {
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
                dragX = touch->mX - work->mStartTouchX;
                dragY = touch->mY - work->mStartTouchY;
                if (dragX * dragX + dragY * dragY < 0x640) {
                    return;
                }
                PlaySoundEffect(0x55);
                work->mDragState = CUT_SQUID_DRAG_DONE;
                CutSquidShowStrokeMark(7);
                return;
            }
            work->mDragState = CUT_SQUID_DRAG_IDLE;
            work->mGuideTask->mState = CUT_SQUID_GUIDE_STROKE_FALLING;
            return;
        }
        work->mDragState = CUT_SQUID_DRAG_IDLE;
        work->mGuideTask->mState = CUT_SQUID_GUIDE_STROKE_FALLING;
        return;
    }
    if (dragState == CUT_SQUID_DRAG_REVERSE) {
        if (touch->mTouch == 1) {
            backAngle = FX_Atan2Idx(touch->mY - (work->mPrevTouchY + 2), touch->mX - (work->mPrevTouchX + 2));
            if (backAngle >= 0x8000 && backAngle <= 0xa000) {
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
                backX = touch->mX - work->mStartTouchX;
                backY = touch->mY - work->mStartTouchY;
                if (backX * backX + backY * backY < 0x640) {
                    return;
                }
                PlaySoundEffect(0x55);
                work->mDragState = CUT_SQUID_DRAG_DONE;
                CutSquidShowStrokeMark(7);
                return;
            }
            work->mDragState = CUT_SQUID_DRAG_IDLE;
            work->mGuideTask->mState = CUT_SQUID_GUIDE_STROKE_FALLING;
            return;
        }
        work->mDragState = CUT_SQUID_DRAG_IDLE;
        work->mGuideTask->mState = CUT_SQUID_GUIDE_STROKE_FALLING;
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    picture = work->mPictures[3];
    picture->mY = picture->mY + 2;
    scaled = work->mStateFrames * 0x1f;
    work->mPictures[3]->mAlpha = 0x1f - scaled / 0x20;
    if (work->mStateFrames != 0x20) {
        return;
    }
    work->mDragState = CUT_SQUID_DRAG_IDLE;
    work->mStateFrames = 0;
    work->mStrokeIndex = work->mStrokeIndex + 1;
    work->mGuideTask->mState = CUT_SQUID_GUIDE_STROKE_ACROSS;
}

void AdvanceCutSquidStrokeAcross(void) {
    struct CutSquidWork *work;
    s32 dragState;
    struct TouchState *touch;
    struct Picture *guidePicture;
    s32 offsetY;
    s32 offsetX;
    s32 distanceSquared;
    u16 angle;
    u16 dragAngle;
    s32 dragY;
    s32 dragX;
    u16 backAngle;
    s32 backY;
    s32 backX;
    s32 i;

    work = GetCurrentTask();
    touch = GetTouch();
    dragState = work->mDragState;
    if (dragState == CUT_SQUID_DRAG_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        guidePicture = work->mGuideTask->mPicture;
        offsetX = touch->mX - guidePicture->mX;
        offsetY = touch->mY - guidePicture->mY;
        distanceSquared = offsetX * offsetX + offsetY * offsetY;
        if (distanceSquared < 0x400) {
            return;
        }
        if (distanceSquared > 0x1000) {
            return;
        }
        angle = FX_Atan2Idx(offsetY, offsetX) + 0x4000;
        if (angle >= 0x3000 && angle <= 0x5000) {
            work->mDragState = CUT_SQUID_DRAG_ACTIVE;
        } else if (angle >= 0xb000 && angle <= 0xd000) {
            work->mDragState = CUT_SQUID_DRAG_REVERSE;
        }
        if (work->mDragState == CUT_SQUID_DRAG_IDLE) {
            return;
        }
        work->mStartTouchX = touch->mX;
        work->mPrevTouchX = work->mStartTouchX;
        work->mStartTouchY = touch->mY;
        work->mPrevTouchY = work->mStartTouchY;
        work->mGuideTask->mState = CUT_SQUID_GUIDE_HIDE;
        return;
    }
    if (dragState == CUT_SQUID_DRAG_ACTIVE) {
        if (touch->mTouch == 1) {
            dragAngle = FX_Atan2Idx(touch->mY - work->mPrevTouchY, touch->mX - (work->mPrevTouchX + 2)) + 0x4000;
            if (dragAngle >= 0xb000 && dragAngle <= 0xd000) {
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
                dragX = touch->mX - work->mStartTouchX;
                dragY = touch->mY - work->mStartTouchY;
                if (dragX * dragX + dragY * dragY < 0x1000) {
                    return;
                }
                PlaySoundEffect(0x55);
                work->mDragState = CUT_SQUID_DRAG_DONE;
                SetPictureAnim(work->mPictures[0], 0);
                CutSquidShowStrokeMark(5);
                return;
            }
            work->mDragState = CUT_SQUID_DRAG_IDLE;
            work->mGuideTask->mState = CUT_SQUID_GUIDE_STROKE_ACROSS;
            return;
        }
        work->mDragState = CUT_SQUID_DRAG_IDLE;
        work->mGuideTask->mState = CUT_SQUID_GUIDE_STROKE_ACROSS;
        return;
    }
    if (dragState == CUT_SQUID_DRAG_REVERSE) {
        if (touch->mTouch == 1) {
            backAngle = FX_Atan2Idx(touch->mY - work->mPrevTouchY, touch->mX - (work->mPrevTouchX - 2)) + 0x4000;
            if (backAngle >= 0x3000 && backAngle <= 0x5000) {
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
                backX = touch->mX - work->mStartTouchX;
                backY = touch->mY - work->mStartTouchY;
                if (backX * backX + backY * backY < 0x1000) {
                    return;
                }
                PlaySoundEffect(0x55);
                work->mDragState = CUT_SQUID_DRAG_DONE;
                SetPictureAnim(work->mPictures[0], 0);
                CutSquidShowStrokeMark(5);
                return;
            }
            work->mDragState = CUT_SQUID_DRAG_IDLE;
            work->mGuideTask->mState = CUT_SQUID_GUIDE_STROKE_ACROSS;
            return;
        }
        work->mDragState = CUT_SQUID_DRAG_IDLE;
        work->mGuideTask->mState = CUT_SQUID_GUIDE_STROKE_ACROSS;
        return;
    }
    if (IsPictureAnimFinished(work->mPictures[0]) == 0) {
        return;
    }
    work->mPictures[0]->mAlpha = 0;
    for (i = 4; i <= 0xa; i++) {
        work->mPictures[i]->mAlpha = 0x1f;
    }
    work->mDragState = CUT_SQUID_DRAG_IDLE;
    work->mStrokeIndex = work->mStrokeIndex + 1;
    work->mGuideTask->mState = CUT_SQUID_GUIDE_FIRST_VERTICAL;
}

void AdvanceCutSquidStrokeVertical(void) {
    struct CutSquidWork *work;
    s32 dragState;
    struct TouchState *touch;
    struct Picture *guidePicture;
    s32 offsetY;
    s32 offsetX;
    s32 distanceSquared;
    u32 angle;
    u32 dragAngle;
    s32 dragY;
    s32 dragX;
    struct Picture *cutPicture;
    u32 backAngle;
    s32 backY;
    s32 backX;
    struct Picture *backPicture;
    s32 index;
    s32 scaled;
    s32 next;

    work = GetCurrentTask();
    touch = GetTouch();
    dragState = work->mDragState;
    if (dragState == CUT_SQUID_DRAG_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        guidePicture = work->mGuideTask->mPicture;
        offsetX = touch->mX - guidePicture->mX;
        offsetY = touch->mY - guidePicture->mY;
        distanceSquared = offsetX * offsetX + offsetY * offsetY;
        if (distanceSquared < 0x240) {
            return;
        }
        if (distanceSquared > 0x1000) {
            return;
        }
        angle = FX_Atan2Idx(offsetY, offsetX);
        if (angle >= 0xb000 && angle <= 0xd000) {
            work->mDragState = CUT_SQUID_DRAG_ACTIVE;
        } else if (angle >= 0x3000 && angle <= 0x5000) {
            work->mDragState = CUT_SQUID_DRAG_REVERSE;
        }
        if (work->mDragState == CUT_SQUID_DRAG_IDLE) {
            return;
        }
        work->mStartTouchX = touch->mX;
        work->mPrevTouchX = work->mStartTouchX;
        work->mStartTouchY = touch->mY;
        work->mPrevTouchY = work->mStartTouchY;
        work->mGuideTask->mState = CUT_SQUID_GUIDE_HIDE;
        return;
    }
    if (dragState == CUT_SQUID_DRAG_ACTIVE) {
        if (touch->mTouch == 1) {
            dragAngle = FX_Atan2Idx(touch->mY - (work->mPrevTouchY - 2), touch->mX - work->mPrevTouchX);
            if (dragAngle >= 0x3000 && dragAngle <= 0x5000) {
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
                dragX = touch->mX - work->mStartTouchX;
                dragY = touch->mY - work->mStartTouchY;
                if (dragX * dragX + dragY * dragY < 0x900) {
                    return;
                }
                PlaySoundEffect(0x55);
                work->mDragState = CUT_SQUID_DRAG_DONE;
                cutPicture = work->mPictures[work->mStrokeIndex];
                SetPictureCell(cutPicture, cutPicture->mImageIndex + 7);
                CutSquidShowStrokeMark(6);
                return;
            }
            work->mDragState = CUT_SQUID_DRAG_IDLE;
            work->mGuideTask->mState = work->mStrokeIndex + 3;
            return;
        }
        work->mDragState = CUT_SQUID_DRAG_IDLE;
        work->mGuideTask->mState = work->mStrokeIndex + 3;
        return;
    }
    if (dragState == CUT_SQUID_DRAG_REVERSE) {
        if (touch->mTouch == 1) {
            backAngle = FX_Atan2Idx(touch->mY - (work->mPrevTouchY + 2), touch->mX - work->mPrevTouchX);
            if (backAngle >= 0xb000 && backAngle <= 0xd000) {
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
                backX = touch->mX - work->mStartTouchX;
                backY = touch->mY - work->mStartTouchY;
                if (backX * backX + backY * backY < 0x900) {
                    return;
                }
                PlaySoundEffect(0x55);
                work->mDragState = CUT_SQUID_DRAG_DONE;
                backPicture = work->mPictures[work->mStrokeIndex];
                SetPictureCell(backPicture, backPicture->mImageIndex + 7);
                CutSquidShowStrokeMark(6);
                return;
            }
            work->mDragState = CUT_SQUID_DRAG_IDLE;
            work->mGuideTask->mState = work->mStrokeIndex + 3;
            return;
        }
        work->mDragState = CUT_SQUID_DRAG_IDLE;
        work->mGuideTask->mState = work->mStrokeIndex + 3;
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    index = work->mStrokeIndex;
    scaled = work->mStateFrames * (0x20 - (index - 4 << 1));
    work->mPictures[index]->mX = scaled / 0x10 + 0x68;
    if (work->mStateFrames != 0x10) {
        return;
    }
    work->mDragState = CUT_SQUID_DRAG_IDLE;
    work->mStateFrames = 0;
    work->mStrokeIndex = work->mStrokeIndex + 1;
    next = work->mStrokeIndex;
    if (next < 0xa) {
        work->mGuideTask->mState = next + 3;
    }
}

void CutSquidShowStrokeMark(s32 anim) {
    struct CutSquidWork *work;
    struct Picture *picture;

    work = GetCurrentTask();
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gCutSquidFiles[1], 0, anim, PICTURE_FREE_AT_END);
    picture->mX = work->mGuideTask->mPicture->mX;
    picture->mY = work->mGuideTask->mPicture->mY;
}

void CutSquidGuideInit(void) {
    struct GuideWork *guide;

    guide = GetCurrentTask();
    guide->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCutSquidFiles[1], 0, -1, 0);
    guide->mPicture->mX = 0xd0;
    guide->mPicture->mY = 0x60;
    guide->mPicture->mAlpha = 0;
    guide->mExitCallback = CutSquidGuideExit;
    guide->mUpdateCallback = AdvanceCutSquidGuide;
}

void AdvanceCutSquidGuide(void) {
    struct GuideWork *guide;
    s32 state;
    s32 angle;
    s32 scaled;

    guide = GetCurrentTask();
    state = guide->mState;
    if (state > CUT_SQUID_GUIDE_BLINK) {
        if (state == CUT_SQUID_GUIDE_HIDE) {
            guide->mPicture->mAlpha = 0;
            guide->mState = guide->mState + 1;
            return;
        }
        if (state == CUT_SQUID_GUIDE_SHOW) {
            guide->mBlinkFrames = 0;
            guide->mState = CUT_SQUID_GUIDE_BLINK;
            return;
        }
        if (state < CUT_SQUID_GUIDE_STROKE_RISING) {
            return;
        }
        switch (state) {
            case CUT_SQUID_GUIDE_STROKE_RISING:
                SetPictureAnim(guide->mPicture, 4);
                guide->mPicture->mX = 0x30;
                guide->mPicture->mY = 0x58;
                break;
            case CUT_SQUID_GUIDE_STROKE_FALLING:
                SetPictureAnim(guide->mPicture, 3);
                guide->mPicture->mX = 0x30;
                guide->mPicture->mY = 0x68;
                break;
            case CUT_SQUID_GUIDE_STROKE_ACROSS:
                SetPictureAnim(guide->mPicture, 1);
                guide->mPicture->mX = 0x58;
                guide->mPicture->mY = 0x60;
                break;
            default:
                SetPictureAnim(guide->mPicture, 2);
                guide->mPicture->mX = 0x78 - (guide->mState - CUT_SQUID_GUIDE_FIRST_VERTICAL << 4);
                guide->mPicture->mY = 0x60;
                break;
        }
        guide->mPicture->mAlpha = 0x1f;
        guide->mBlinkFrames = 0;
        guide->mState = CUT_SQUID_GUIDE_STILL;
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

void CutSquidGuideExit(struct GuideWork *guide) {
    FreePictureAndClearPointer(&guide->mPicture);
}
