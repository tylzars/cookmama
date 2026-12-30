#include "steps/draw_sauce.h"
#include "steps/knead.h"
#include "file_path_and_open_close_commands.h"
#include "fixed_arctangent.h"
#include "system/task_and_memory_block.h"
#include "wireless/wireless_session.h"
#include "menu/title_menu_and_step_intro.h"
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
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "system/touch.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "registers.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "widgets/piece_counter.h"
#include "widgets/button.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "steps/slice.h"

struct PictureFiles gDrawSauceFontFiles = {0};

void DrawSauceInit(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    gDrawSauceNextScene = NULL;
    DrawSauceLoadScreen();
    DrawSauceLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(DrawSauceStart, 0x10);
    task->mUpdateCallback = DrawSauceUpdate;
    task->mExitCallback = DrawSauceExit;
    SetDisplaysOn(1);
    gDrawSauceDots = AllocMemory(0x2d0, 0, -0x10);
}

void DrawSauceUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gDrawSauceNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gDrawSauceNextScene = NULL;
    }
}

void DrawSauceExit(void) {
    struct CookingState *cooking;

    cooking = GetCooking();
    FreeMemoryAndClearPointer((s32 *) (&gDrawSauceDots));
    DeleteAllTexts();
    if (cooking->mCookMode == COOK_MODE_RECIPE && cooking->mStepVariant != 3) {
        FreePicturesWithoutFlags(DRAW_SAUCE_DOT_FLAG);
    } else {
        FreeAllPictures();
        DrawSauceReleaseDrawing();
        cooking->mExitCallback = NULL;
    }
    DrawSauceRelease();
}

s32 DrawSauceLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[3] = {
        {{3, "data/is/food/bg/menu_040a.NCGR", "data/is/food/bg/menu_040a.NCLR", "data/is/food/bg/menu_040a.NSCR"},
         0,
         0,
         1},
        {{2, "data/is/food/bg/menu_041a.NCGR", "data/is/food/bg/menu_041a.NCLR", "data/is/food/bg/menu_041a.NSCR"},
         0,
         1,
         3},
        {{3, "data/yama/bg/MG_bg11_b00.NCGR", "data/yama/bg/MG_bg11_b00.NCLR", "data/yama/bg/MG_bg11_b00.NSCR"},
         0,
         0,
         1},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    if (GetCooking()->mStepVariant == 3) {
        LoadBackground(&backgrounds[2], NULL);
        reg_GX_DISPCNT =
            (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    } else {
        SetRecipeBgFileNumber(&backgrounds[0]);
        SetRecipeBgFileNumber(&backgrounds[1]);
        LoadBackground(&backgrounds[0], NULL);
        LoadBackground(&backgrounds[1], NULL);
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                         (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    }
    LoadCookUBackgrounds();
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void DrawSauceLoad(void) {
    struct PictureFileNames fileNames = {{0,
                                          0,
                                          "data/yama/sp/MG011_sp00*.NCBR",
                                          "data/yama/sp/MG011_sp00.NCER",
                                          "data/yama/sp/MG011_sp00.NANR",
                                          "data/yama/sp/MG011_sp00.NCLR",
                                          {0},
                                          97280}};

    LoadPictureFiles(&fileNames, &gDrawSauceSp00Files);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gDrawSauceFontFiles);
}

void DrawSauceRelease(void) {
    ReleasePictureFiles(&gDrawSauceFontFiles);
}

void DrawSauceStart(void) {
    void (**update)();

    update = GetCurrentTask();
    PrintStepTitle(&gDrawSauceFontFiles);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0xe10);
    DrawSauceCreatePictures();
    *update = DrawSauceWaitStart;
}

#define DRAW_SAUCE_MAX_DOTS 0xb4

#pragma opt_strength_reduction off

void (*gDrawSauceNextScene)();
struct DrawSaucePoint *gDrawSauceDots;
struct PictureFiles gDrawSauceSp00Files;

void DrawSauceCreatePictures(void) {
    struct DrawSauceWork *work;
    s32 variant;
    s32 anim;

    work = GetCurrentTask();
    variant = GetCooking()->mStepVariant;
    switch (variant) {
        case 0:
            anim = 2;
            break;
        case 1:
        case 2:
            anim = 0x12;
            break;
        default:
            anim = 0x1c;
            break;
    }
    work->mSaucePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gDrawSauceSp00Files, anim, -1, 0);
    work->mSaucePicture->mPriority = 0xa;
    work->mSaucePicture->mAlpha = 0;
    work->mFinishPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gDrawSauceSp00Files, 9, -1, 0);
    work->mFinishPicture->mX = 0x28;
    work->mFinishPicture->mY = 0xa8;
    work->mFinishPicture->mPriority = 0xb;
}

void DrawSauceWaitStart(void) {
    void (**update)();

    update = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *update = DrawSaucePlay;
}

static inline void RefreshSaucePictureCell(struct DrawSauceWork *work) {
    s32 base;

    if (work->mDotCount % 30 == 0) {
        switch (GetCooking()->mStepVariant) {
            case 0:
                base = 2;
                break;
            case 1:
            case 2:
                base = 0x12;
                break;
            default:
                base = 0x1c;
                break;
        }
        SetPictureCell(work->mSaucePicture, base + work->mDotCount / 30);
    }
}

void DrawSaucePlay(void) {
    struct DrawSauceWork *work;
    struct TouchState *touch;
    BOOL finished;

    work = GetCurrentTask();
    touch = GetTouch();
    finished = FALSE;
    if (IsPicturePressed(work->mFinishPicture, finished) != 0) {
        PlaySoundEffect(1);
        SetPictureCell(work->mFinishPicture, 0xa);
        finished = TRUE;
    } else if (touch->mTouch == 1) {
        work->mSaucePicture->mX = touch->mX;
        work->mSaucePicture->mY = touch->mY;
        if (work->mDrawing == FALSE) {
            work->mSaucePicture->mAlpha = 0x1f;
            work->mPrevTouchX = touch->mX;
            work->mPrevTouchY = touch->mY;
            if (DrawSauceIsSpotBlocked(work->mPrevTouchX, work->mPrevTouchY) == 0) {
                work->mDrawing = TRUE;
                DrawSauceAddDot(work->mPrevTouchX, work->mPrevTouchY);
                gDrawSauceDots[work->mDotCount].mX = work->mPrevTouchX;
                gDrawSauceDots[work->mDotCount].mY = work->mPrevTouchY;
                work->mDotCount++;
                RefreshSaucePictureCell(work);
                if (work->mDotCount >= DRAW_SAUCE_MAX_DOTS) {
                    finished = TRUE;
                }
                PlaySoundEffect(0x50);
                work->mSoundFrames = 1;
            }
        } else {
            if (!(work->mPrevTouchY < touch->mY + 4 && work->mPrevTouchY > touch->mY - 4 &&
                  work->mPrevTouchX < touch->mX + 4 && work->mPrevTouchX > touch->mX - 4)) {
                s32 distance;
                s32 stepY = touch->mY - work->mPrevTouchY;
                s32 stepX = touch->mX - work->mPrevTouchX;
                s32 lengthSquared = stepX * stepX + stepY * stepY;
                s32 angle = FX_Atan2Idx(stepY, stepX);
                u16 x;
                u16 y;

                distance = 0;
                if (lengthSquared > 0) {
                    s16 cosine = FX_CosIdx(angle);
                    s16 sine = FX_SinIdx(angle);

                    do {
                        x = work->mPrevTouchX + distance * cosine / 0x1000;
                        y = work->mPrevTouchY + distance * sine / 0x1000;
                        if (DrawSauceIsSpotBlocked(x, y) == 1) {
                            StopSound(0x50);
                            work->mSoundFrames = 0;
                        } else {
                            if (work->mSoundFrames == 0) {
                                PlaySoundEffect(0x50);
                                work->mSoundFrames = 1;
                            }
                            DrawSauceAddDot(x, y);
                            gDrawSauceDots[work->mDotCount].mX = x;
                            gDrawSauceDots[work->mDotCount].mY = y;
                            work->mDotCount++;
                            RefreshSaucePictureCell(work);
                            if (work->mDotCount >= DRAW_SAUCE_MAX_DOTS) {
                                finished = TRUE;
                                break;
                            }
                        }
                        distance += 4;
                    } while (lengthSquared > distance * distance);
                }
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
            } else {
                work->mSoundFrames++;
                if (work->mSoundFrames > 0x10) {
                    StopSound(0x50);
                    work->mSoundFrames = 0;
                }
            }
        }
    } else {
        StopSound(0x50);
        work->mSaucePicture->mAlpha = 0;
        work->mDrawing = FALSE;
    }
    if (GetClockState() != CLOCK_TIME_UP && finished != TRUE) {
        return;
    }
    if (work->mDotCount >= DRAW_SAUCE_MAX_DOTS) {
        work->mSaucePicture->mFlags |= PICTURE_FREE_AT_END;
        SetPictureAnim(work->mSaucePicture, 0);
    }
    SetClockState(CLOCK_STOPPED);
    StopSound(0x50);
    work->mUpdateCallback = DrawSauceWaitEnd;
}

// TRUE when a dot is already near or the spot is outside the drawing ellipse.
BOOL DrawSauceIsSpotBlocked(s32 spotX, s32 spotY) {
    struct DrawSauceWork *work;
    s32 x;
    s32 radiusX;
    s32 radiusY;
    s32 y;
    s32 offsetX;
    s32 offsetY;
    s32 variant;

    work = GetCurrentTask();
    {
        s32 i;
        for (i = 0; i < work->mDotCount; i++) {
            s32 matches = 0;

            if (spotX >= gDrawSauceDots[i].mX - 2 && spotX <= gDrawSauceDots[i].mX + 2) {
                matches++;
            }
            if (spotY >= gDrawSauceDots[i].mY - 2 && spotY <= gDrawSauceDots[i].mY + 2) {
                matches++;
            }
            if (matches == 2) {
                return TRUE;
            }
        }
    }
    variant = GetCooking()->mStepVariant;
    if (variant == 3) {
        radiusX = 0x4c;
        radiusY = 0x24;
    } else {
        radiusX = 0x5c;
        radiusY = 0x2c;
    }
    offsetX = spotX - 0x80;
    offsetY = spotY - 0x75;
    x = radiusX * FX_CosIdx(FX_Atan2Idx(offsetY * (radiusX / radiusY), offsetX)) / 0x1000;
    offsetX = spotX - 0x80;
    offsetY = spotY - 0x75;
    y = radiusY * FX_SinIdx(FX_Atan2Idx(offsetY, offsetX)) / 0x1000;
    return offsetX * offsetX + offsetY * offsetY >= x * x + y * y;
}

void DrawSauceWaitEnd(void) {
    struct DrawSauceWork *work;

    work = GetCurrentTask();
    if (work->mResultRecorded == 0) {
        if (work->mDotCount != 0) {
            RecordStepResult(STEP_RESULT_GOOD);
        } else {
            RecordStepResult(STEP_RESULT_POOR);
        }
        work->mResultRecorded = work->mResultRecorded + 1;
    }
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    gDrawSauceNextScene = AdvanceCooking;
    GetCooking()->mExitCallback = DrawSauceReleaseDrawing;
    work->mRemoveRequested = TRUE;
}

void DrawSauceAddDot(s32 x, s32 y) {
    s32 variant;
    s32 paletteNumber;
    struct Picture *firstPicture;
    struct Picture *secondPicture;

    variant = GetCooking()->mStepVariant;
    switch (variant) {
        case 0:
            paletteNumber = 2;
            break;
        case 1:
        case 2:
            paletteNumber = 4;
            break;
        default:
            paletteNumber = 6;
            break;
    }
    firstPicture = CreatePicture(PICTURE_KIND_3D_IMAGE, &gDrawSauceSp00Files, 0, -1, DRAW_SAUCE_DOT_FLAG);
    firstPicture->mX = x - 8;
    firstPicture->mY = y - 8;
    firstPicture->mPriority = 0x19;
    SetImagePictureRect(firstPicture, 0x20, 0x40, 0x10, 0x10);
    firstPicture->mQuad->mPaletteNumber = paletteNumber;
    secondPicture = CreatePicture(PICTURE_KIND_3D_IMAGE, &gDrawSauceSp00Files, 0, -1, DRAW_SAUCE_DOT_FLAG);
    secondPicture->mX = x - 8;
    secondPicture->mY = y - 8;
    secondPicture->mPriority = 0x14;
    SetImagePictureRect(secondPicture, 0x30, 0x40, 0x10, 0x10);
    secondPicture->mQuad->mPaletteNumber = paletteNumber;
}

void DrawSauceReleaseDrawing(void) {
    FreePicturesWithFlags(DRAW_SAUCE_DOT_FLAG);
    ReleasePictureFiles(&gDrawSauceSp00Files);
}
