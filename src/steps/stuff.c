#include "steps/stuff.h"
#include "steps/pound_rice.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "file_path_and_open_close_commands.h"
#include "fixed_arctangent.h"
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
#include "steps/make_shape.h"
#include "steps/draw_sauce.h"
#include "steps/saute_toss.h"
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
#include "wireless/wireless_session.h"
#include "steps/pan_fry_roll_egg.h"
#include "steps/spring_roll.h"
#include "steps/roll_meatball.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/tenderize.h"
#include "steps/stew.h"
#include "steps/pan_fry.h"
#include "widgets/caption_and_heat_knob.h"
#include "steps/slice.h"

void (*gStuffNextScene)();
// The picture files of this step:
// 0: Sp00
// 1: Sp10
// 2: PieceBack
// 3: Font
struct PictureFiles gStuffFiles[4];

void (*gStuffPlayFuncs[6])() = {AdvanceStuffCircle,   AdvanceStuffShowFilling, AdvanceStuffSlideOut,
                                AdvanceStuffPushDown, AdvanceStuffShapeWrap,   AdvanceStuffAddGarnish};
s32 gStuffVariant;

void StuffInit(void) {
    struct SceneTask *work;
    s32 variant;

    work = GetCurrentTask();
    gStuffNextScene = NULL;
    variant = GetCooking()->mStepVariant;
    gStuffVariant = variant;
    if (variant >= 3) {
        gStuffVariant = STUFF_VARIANT_PLAIN;
    }
    StuffLoadScreen();
    StuffLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(StuffStart, 0x10);
    work->mUpdateCallback = StuffUpdate;
    work->mExitCallback = StuffExit;
    SetDisplaysOn(1);
}

void StuffUpdate(void) {
    struct SceneTask *work;
    void (*nextScene)();

    work = GetCurrentTask();
    nextScene = gStuffNextScene;
    if (nextScene != NULL) {
        work->mNextSceneFunc = nextScene;
        work->mUpdateCallback = FadeOutToNextScene;
        gStuffNextScene = NULL;
    }
}

void StuffExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    StuffRelease();
}

s32 StuffLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&background, NULL);
    LoadCookUBackgrounds();
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0xc, 0, 0);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void StuffLoad(void) {
    s32 cellAnimsName;
    struct PictureFileNames names[4] = {
        {{0, 0, "data/yama/sp/MG048_sp00.NCBR", "data/yama/sp/MG048_sp00.NCER", 0, "data/yama/sp/MG048_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG057_sp10.NCBR", "data/yama/sp/MG057_sp10.NCER", 0, "data/yama/sp/MG057_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", 0, "data/com/obj/MG_a_ksp01.NCLR"}},
        {{0, 0, "data/yama/sp/MG057_sp01.NCBR", "data/yama/sp/MG057_sp01.NCER", 0, "data/yama/sp/MG057_sp01.NCLR"}},
    };

    cellAnimsName = (s32) "data/yama/sp/MG057_sp12.NANR";
    names[1].mSource.mNcbrName[0x16] = gStuffVariant + 0x30;
    names[1].mSource.mCellsName[0x16] = gStuffVariant + 0x30;
    names[1].mSource.mPaletteName[0x16] = gStuffVariant + 0x30;
    if (gStuffVariant == STUFF_VARIANT_GARNISH) {
        names[1].mSource.mCellAnimsName = (char *) cellAnimsName;
    } else {
        names[1].mSource.mCellAnimsName = NULL;
    }
    LoadPictureFiles(&names[0], &gStuffFiles[0]);
    LoadPictureFiles(&names[1], &gStuffFiles[1]);
    if (gStuffVariant != STUFF_VARIANT_PUSH_DOWN) {
        LoadPictureFiles(&names[2], &gStuffFiles[2]);
    } else {
        LoadPictureFiles(&names[3], &gStuffFiles[2]);
    }
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(FONT_SCREEN_SUB, &gStuffFiles[3]);
}

void StuffRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gStuffFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void StuffStart(void) {
    struct StuffWork *work;
    s32 i;
    struct StuffPieceWork *piece;

    work = GetCurrentTask();
    PrintStepTitle(&gStuffFiles[3]);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0xe10);
    ShowPieceCounter(0x39, 5);
    StuffCreatePictures();
    for (i = 0; i < 0x3c; i++) {
        piece = (struct StuffPieceWork *) AddTask(StuffPieceInit, 0x11);
        piece->mWork = work;
        piece->mIndex = i;
    }
    work->mUpdateCallback = StuffWaitStart;
}

void StuffCreatePictures(void) {
    struct StuffWork *work;
    struct Picture *sourceFrontPicture;
    struct Picture *pieceBackPicture;

    work = GetCurrentTask();
    work->mBasePicture =
        CreatePicture(PICTURE_KIND_3D_CELL, &gStuffFiles[0], gStuffVariant == STUFF_VARIANT_GARNISH, -1, 0);
    work->mBasePicture->mX = 0x40;
    work->mBasePicture->mY = 0x68;
    work->mBasePicture->mPriority = 0x32;
    work->mWrapPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffFiles[1], 1, -1, 0);
    work->mWrapPicture->mX = 0x40;
    work->mWrapPicture->mY = 0x68;
    work->mWrapPicture->mPriority = 0x28;
    work->mFillingPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffFiles[1], 0xf, -1, 0);
    work->mFillingPicture->mX = 0x40;
    work->mFillingPicture->mY = 0x68;
    work->mFillingPicture->mPriority = 0x1e;
    work->mFillingPicture->mAlpha = 0;
    if (gStuffVariant == STUFF_VARIANT_GARNISH) {
        work->mGarnishSourcePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffFiles[1], 0x15, -1, 0);
        work->mGarnishSourcePicture->mX = 0x40;
        work->mGarnishSourcePicture->mY = 0x40;
        work->mGarnishSourcePicture->mPriority = 0x3c;
        sourceFrontPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffFiles[1], 0x14, -1, 0);
        sourceFrontPicture->mX = 0x40;
        sourceFrontPicture->mY = 0x40;
        sourceFrontPicture->mPriority = 0x37;
        work->mTapGuidePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffFiles[1], 0, 0, 0);
        work->mTapGuidePicture->mX = 0x40;
        work->mTapGuidePicture->mY = 0x68;
        work->mTapGuidePicture->mPriority = 0x14;
        work->mTapGuidePicture->mAlpha = 0;
        work->mGarnishPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffFiles[1], 0x13, -1, 0);
        work->mGarnishPicture->mX = 0x40;
        work->mGarnishPicture->mY = 0x70;
        work->mGarnishPicture->mPriority = 0x14;
        work->mGarnishPicture->mAlpha = 0;
    }
    pieceBackPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffFiles[2], 0, -1, 0);
    pieceBackPicture->mX = 0xb8;
    pieceBackPicture->mY = 0x60;
    pieceBackPicture->mPriority = 0x3c;
}

void StuffWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateCallback = StuffPlay;
}

void StuffPlay(void) {
    struct StuffWork *work;
    BOOL ended;

    work = GetCurrentTask();
    ended = FALSE;
    gStuffPlayFuncs[work->mState]();
    if (work->mState == STUFF_STATE_CIRCLE &&
        (GetClockState() == CLOCK_TIME_UP || work->mStuffedCount == 5 || work->mTakenCount == 0x3c)) {
        ended = TRUE;
    }
    if ((u32) (work->mState - STUFF_STATE_PUSH_DOWN) <= 2 && GetClockState() == CLOCK_TIME_UP &&
        work->mStep != STUFF_GARNISH_STEP_DROP) {
        ended = TRUE;
    }
    if (ended != TRUE) {
        return;
    }
    work->mStateFrames = 0;
    FreePicturesWithFlags(0x1000);
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = StuffWaitEnd;
}

void StuffWaitEnd(void) {
    struct StuffWork *work;
    s32 score;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        score = work->mScore;
        if (score == 0xa) {
            RecordStepResult(STEP_RESULT_GOOD);
        } else if (score >= 5) {
            RecordStepResult(STEP_RESULT_FAIR);
        } else {
            RecordStepResult(STEP_RESULT_POOR);
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gStuffNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void AdvanceStuffCircle(void) {
    struct StuffWork *work;
    s32 step;
    struct TouchPoint *pressed;
    struct TouchState *touch;
    s32 touchY;
    s32 lastY;
    s32 touchX;
    s32 lastX;
    s32 deltaY;
    s32 deltaX;
    s32 distance;
    s32 distanceSquared;
    s32 angle;
    s32 cosine;
    s32 sine;
    s32 startX;
    s32 startY;
    s32 offsetX;
    s32 offsetY;

    work = GetCurrentTask();
    if (work->mYajiShown == FALSE) {
        ShowYajiAnim8(0xb8, 0x60);
        work->mYajiShown = TRUE;
    }
    step = work->mStep;
    if (step == 0) {
        if (work->mPortionCount != 0) {
            FreePicturesWithFlags(0x1000);
            work->mYajiShown = FALSE;
            work->mState = STUFF_STATE_SHOW_FILLING;
            return;
        }
        pressed = GetPressedTouch();
        if (GetPressedTouch()->mPressed == 1) {
            work->mStateFrames = 0;
            if (work->mTrailCount != 0) {
                work->mTrailCount = 0;
                FreePicturesWithFlags(0x1000);
            }
            work->mLastTouchX = pressed->mX;
            work->mLastTouchY = pressed->mY;
            StuffCreateTrailPicture();
            PlaySoundEffect(0x1c);
            SetYajiState(YAJI_STATE_HIDE6);
            work->mStep = 1;
            return;
        }
        if (work->mTrailCount == 0) {
            return;
        }
        work->mStateFrames = work->mStateFrames + 1;
        if (work->mStateFrames != 0x1e) {
            return;
        }
        FreePicturesWithFlags(0x1000);
        SetYajiState(YAJI_STATE_RESTART_LATER);
        work->mTrailCount = 0;
        work->mStateFrames = 0;
        return;
    }
    if (step != 1) {
        return;
    }
    touch = GetTouch();
    if (touch->mTouch == 1) {
        touchY = touch->mY;
        lastY = work->mLastTouchY;
        if (lastY < touchY + 2 && lastY > touchY - 2) {
            touchX = touch->mX;
            lastX = work->mLastTouchX;
            if (lastX >= touchX + 2 || lastX <= touchX - 2) {
                goto strokeMoved;
            }
        } else {
        strokeMoved:;
            deltaY = touchY - lastY;
            deltaX = touch->mX - work->mLastTouchX;
            distanceSquared = deltaX * deltaX + deltaY * deltaY;
            angle = FX_Atan2Idx(deltaY, deltaX);
            startX = work->mLastTouchX;
            startY = work->mLastTouchY;
            distance = 0;
            if (distanceSquared > 0) {
                cosine = FX_CosIdx(angle);
                sine = FX_SinIdx(angle);
                do {
                    offsetX = (s32) (u32) distance * cosine;
                    offsetY = (s32) (u32) distance * sine;
                    work->mLastTouchX = startX + offsetX / 0x1000;
                    work->mLastTouchY = startY + offsetY / 0x1000;
                    StuffCreateTrailPicture();
                    if (work->mTrailCount > 0x60) {
                        work->mStep = 0;
                        break;
                    }
                    distance += 4;
                } while (distanceSquared > distance * distance);
            }
            work->mLastTouchX = touch->mX;
            work->mLastTouchY = touch->mY;
        }
    } else {
        work->mStep = 0;
    }
    if (work->mStep != 0) {
        return;
    }
    StopSound(0x1c);
}

void AdvanceStuffShowFilling(void) {
    struct StuffWork *work;
    s32 frames;
    s32 count;
    s32 variant;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    if (frames < 0x10) {
        return;
    }
    if (frames != 0x10) {
        return;
    }
    work->mStateFrames = 0;
    if (gStuffVariant == STUFF_VARIANT_GARNISH) {
        SetPictureCell(work->mWrapPicture, 2);
    }
    count = work->mPortionCount;
    if (count >= 0xf) {
        SetPictureCell(work->mFillingPicture, 0x12);
        if (gStuffVariant == STUFF_VARIANT_PUSH_DOWN) {
            SetPictureCell(work->mWrapPicture, 0x15);
        }
    } else if (count >= 0xa) {
        SetPictureCell(work->mFillingPicture, 0x11);
    } else if (count >= 5) {
        SetPictureCell(work->mFillingPicture, 0x10);
    } else {
        SetPictureCell(work->mFillingPicture, 0xf);
    }
    work->mFillingPicture->mAlpha = 0x1f;
    variant = gStuffVariant;
    if (variant == STUFF_VARIANT_PUSH_DOWN) {
        work->mState = STUFF_STATE_PUSH_DOWN;
        return;
    }
    if (variant != STUFF_VARIANT_GARNISH) {
        work->mState = STUFF_STATE_SLIDE_OUT;
        return;
    }
    work->mState = STUFF_STATE_SHAPE_WRAP;
    work->mTapGuidePicture->mX = 0x40;
    work->mTapGuidePicture->mY = 0x68;
    work->mTapGuidePicture->mAlpha = 0x1f;
}

void AdvanceStuffPushDown(void) {
    struct StuffWork *work;
    struct TouchState *touch;
    s32 step;
    u32 startX;
    u32 startY;
    u32 touchY;
    u32 touchX;

    work = GetCurrentTask();
    touch = GetTouch();
    if (work->mYajiShown == FALSE) {
        ShowYaji(0x40, 0x68, 1, -1);
        work->mYajiShown = TRUE;
    }
    step = work->mStep;
    if (step == 0) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX < 0x28) {
            return;
        }
        if (startX > 0x58) {
            return;
        }
        startY = touch->mY;
        if (startY > 0x58) {
            return;
        }
        if (startY < 0x48) {
            return;
        }
        SetYajiState(YAJI_STATE_HIDE2);
        work->mStep = 1;
        work->mLastTouchY = touch->mY;
        return;
    }
    if (step != 1) {
        return;
    }
    if (touch->mTouch != 1) {
        work->mStep = 0;
        SetYajiState(YAJI_STATE_START_BLINK);
        return;
    }
    touchY = touch->mY;
    if (touchY < work->mLastTouchY) {
        work->mStep = 0;
        SetYajiState(YAJI_STATE_START_BLINK);
        return;
    }
    touchX = touch->mX;
    if (touchX >= 0x28 && touchX <= 0x58) {
        if (touchY >= 0x80) {
            PlaySoundEffect(0x22);
            if (work->mPortionCount >= 0xf) {
                SetPictureCell(work->mFillingPicture, 0x16);
            } else {
                SetPictureCell(work->mWrapPicture, 0x14);
                work->mFillingPicture->mAlpha = 0;
            }
            work->mYajiShown = FALSE;
            work->mStep = 0;
            work->mState = STUFF_STATE_SLIDE_OUT;
        }
        work->mLastTouchY = touch->mY;
        return;
    }
    work->mStep = 0;
    SetYajiState(YAJI_STATE_START_BLINK);
}

void AdvanceStuffShapeWrap(void) {
    struct StuffWork *work;
    struct Picture *fillingPicture;

    work = GetCurrentTask();
    if (IsPicturePressed(work->mWrapPicture, 0) == 0) {
        return;
    }
    PlaySoundEffect(0x1a);
    SetPictureAnim(work->mWrapPicture, 1);
    fillingPicture = work->mFillingPicture;
    SetPictureAnim(fillingPicture, fillingPicture->mImageIndex - 0xd);
    work->mTapGuidePicture->mAlpha = 0;
    work->mState = STUFF_STATE_ADD_GARNISH;
}

void AdvanceStuffAddGarnish(void) {
    struct StuffWork *work;
    s32 step;
    s32 angle;
    s32 lift;
    s32 fade;

    work = GetCurrentTask();
    step = work->mStep;
    if (step == STUFF_GARNISH_STEP_WAIT_WRAP) {
        if (IsPictureAnimFinished(work->mWrapPicture) == 0) {
            return;
        }
        work->mTapGuidePicture->mX = 0x40;
        work->mTapGuidePicture->mY = 0x40;
        work->mTapGuidePicture->mAlpha = 0x1f;
        work->mStep = STUFF_GARNISH_STEP_WAIT_TAP;
        return;
    }
    if (step == STUFF_GARNISH_STEP_WAIT_TAP) {
        if (IsPicturePressed(work->mGarnishSourcePicture, 0) == 0) {
            return;
        }
        PlaySoundEffect(0x19);
        work->mTapGuidePicture->mAlpha = 0;
        work->mStep = STUFF_GARNISH_STEP_DROP;
        return;
    }
    if (step != STUFF_GARNISH_STEP_DROP) {
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    angle = work->mStateFrames << 0xe;
    lift = FX_CosIdx(angle / 16) << 4;
    work->mGarnishPicture->mY = 0x78 - lift / 0x1000;
    fade = work->mStateFrames * 0x1f;
    work->mGarnishPicture->mAlpha = fade / 0x10;
    if (work->mStateFrames != 0x10) {
        return;
    }
    work->mStep = 0;
    work->mStateFrames = work->mStep;
    work->mState = STUFF_STATE_SLIDE_OUT;
}

void AdvanceStuffSlideOut(void) {
    struct StuffWork *work;
    s32 frames;
    s32 slideFrames;
    s32 variant;
    s32 offset;
    s32 portionCount;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    if (frames < 0x3c) {
        return;
    }
    slideFrames = frames - 0x3c;
    if (slideFrames <= 0x3c) {
        if (slideFrames == 0x1e) {
            IncrementPieceCounter();
            variant = gStuffVariant;
            if (variant == STUFF_VARIANT_PUSH_DOWN) {
                SetPictureCell(work->mWrapPicture, 1);
            } else if (variant == STUFF_VARIANT_GARNISH) {
                FreePictureAnim(work->mWrapPicture);
                FreePictureAnim(work->mFillingPicture);
                SetPictureCell(work->mWrapPicture, 1);
                work->mGarnishPicture->mAlpha = 0;
            }
            work->mFillingPicture->mAlpha = 0;
            if (work->mStuffedCount == 4) {
                work->mWrapPicture->mAlpha = 0;
            }
        }
        offset = (work->mBasePicture->mWidth + 8) * FX_SinIdx((slideFrames << 0xf) / 0x3c);
        work->mFillingPicture->mX = 0x40 - offset / 0x1000;
        work->mWrapPicture->mX = work->mFillingPicture->mX;
        work->mBasePicture->mX = work->mWrapPicture->mX;
        if (gStuffVariant == STUFF_VARIANT_GARNISH) {
            work->mGarnishPicture->mX = work->mBasePicture->mX;
        }
        return;
    }
    work->mStuffedCount = work->mStuffedCount + 1;
    portionCount = work->mPortionCount;
    if (portionCount >= 0xa && portionCount < 0xf) {
        work->mScore = work->mScore + 2;
    } else if (portionCount >= 5) {
        work->mScore = work->mScore + 1;
    }
    work->mPortionCount = 0;
    work->mStateFrames = 0;
    work->mState = STUFF_STATE_CIRCLE;
}

void StuffCreateTrailPicture(void) {
    struct StuffWork *work;
    struct Picture *mark;

    work = GetCurrentTask();
    mark = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffFiles[1], 0, -1, 0x1000);
    mark->mX = work->mLastTouchX;
    mark->mY = work->mLastTouchY;
    mark->mPriority = 0xa;
    work->mTrailCount = work->mTrailCount + 1;
}

void StuffPieceInit(void) {
    struct StuffPieceWork *work;
    struct RandomState *random;
    u16 kind;
    s32 index;
    s32 spotCount;
    s32 radius;
    s32 offsetX;
    s32 offsetY;

    work = GetCurrentTask();
    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    kind = ((random->mValue >> 0x10) * 6) >> 0x10;
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffFiles[1], kind + 3, -1, 0);
    work->mSecondPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffFiles[1], kind + 9, -1, 0);
    index = work->mIndex;
    if (index >= 0x28) {
        index -= 0x28;
        spotCount = 0x14;
        radius = 0x28;
    } else if (index >= 0x18) {
        index -= 0x18;
        spotCount = 0x10;
        radius = 0x20;
    } else if (index >= 0xc) {
        index -= 0xc;
        spotCount = 0xc;
        radius = 0x18;
    } else if (index >= 4) {
        spotCount = 8;
        radius = 0x10;
        index -= 4;
    } else {
        spotCount = 4;
        radius = 8;
    }
    offsetX = radius * FX_SinIdx((u16) ((index << 0x10) / spotCount));
    work->mPicture->mX = offsetX / 0x1000 + 0xb8;
    offsetY = radius * FX_CosIdx((u16) ((index << 0x10) / spotCount));
    work->mPicture->mY = offsetY / 0x1000 + 0x60;
    work->mPicture->mPriority = 0x14;
    work->mSecondPicture->mX = work->mPicture->mX;
    work->mSecondPicture->mY = work->mPicture->mY;
    work->mSecondPicture->mPriority = 0x1e;
    work->mUpdateCallback = AdvanceStuffPieceWaitCircle;
}

void AdvanceStuffPieceWaitCircle(void) {
    struct StuffPieceWork *work;
    struct TouchState *touch;
    struct StuffWork *stepWork;
    struct Picture *piece;
    s32 penDy;
    s32 penDx;
    s32 angle;
    s32 turn;
    s32 turned;

    work = GetCurrentTask();
    touch = GetTouch();
    stepWork = work->mWork;
    if (stepWork->mState != STUFF_STATE_CIRCLE) {
        return;
    }
    if (stepWork->mStep == 0) {
        work->mHasPrevAngle = FALSE;
        work->mAngleSum = 0;
        return;
    }
    piece = work->mPicture;
    penDx = piece->mX - touch->mX;
    penDy = piece->mY - touch->mY;
    if (penDx * penDx + penDy * penDy > 0x10) {
        angle = FX_Atan2Idx(penDy, penDx);
        if (work->mHasPrevAngle == FALSE) {
            work->mHasPrevAngle = TRUE;
        } else {
            turn = angle - work->mPrevAngle;
            if (turn > 0x8000) {
                work->mAngleSum = work->mAngleSum + (turn - 0x10000);
            } else if (turn < -0x8000) {
                work->mAngleSum = work->mAngleSum + (turn + 0x10000);
            } else {
                work->mAngleSum = work->mAngleSum + turn;
            }
        }
        turned = work->mAngleSum;
        if (turned < 0) {
            turned = -turned;
        }
        if (turned > 0xe000) {
            work->mWork->mSoundPending = TRUE;
            work->mUpdateCallback = AdvanceStuffPieceWaitLift;
        }
        work->mPrevAngle = angle;
        return;
    }
    work->mHasPrevAngle = FALSE;
    work->mAngleSum = 0;
}

void AdvanceStuffPieceWaitLift(void) {
    struct StuffPieceWork *work;
    struct StuffWork *stepWork;
    struct StuffWork *countWork;
    struct StuffWork *takenWork;

    work = GetCurrentTask();
    if (GetClockState() == CLOCK_STOPPED) {
        return;
    }
    stepWork = work->mWork;
    if (stepWork->mStep != 0) {
        return;
    }
    if (stepWork->mSoundPending == TRUE) {
        PlaySoundEffect(0x1b);
        work->mWork->mSoundPending = FALSE;
    }
    countWork = work->mWork;
    countWork->mPortionCount = countWork->mPortionCount + 1;
    takenWork = work->mWork;
    takenWork->mTakenCount = takenWork->mTakenCount + 1;
    work->mPicture->mPriority = 0xf;
    work->mSecondPicture->mPriority = 0x10;
    work->mUpdateCallback = AdvanceStuffPieceLift;
}

void AdvanceStuffPieceLift(void) {
    struct StuffPieceWork *work;
    struct Picture *piece;
    s32 fade;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    piece = work->mPicture;
    piece->mY = piece->mY - 4;
    work->mSecondPicture->mY = work->mPicture->mY;
    fade = work->mStateFrames * 0x1f;
    work->mPicture->mAlpha = 0x1f - fade / 0x10;
    work->mSecondPicture->mAlpha = 0;
    if (work->mStateFrames == 0x10) {
        work->mUpdateCallback = NopStuffPiece;
    }
}

void NopStuffPiece(void) {
    GetCurrentTask();
}
