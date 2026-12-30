#include "steps/toss_pan.h"
#include "steps/cook_amount.h"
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
#include "steps/pan_fry_roll_egg.h"
#include "steps/tenderize.h"
#include "steps/stew.h"
#include "steps/melt_butter.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "steps/coat.h"
#include "system/touch.h"
#include "registers.h"
#include "wireless/wireless_session.h"
#include "steps/separate_sprouts.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "steps/place_on_stick.h"
#include "widgets/piece_counter.h"
#include "steps/pour_pot.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "cooking/cooking_state_and_save_data.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s32 gTossPanUnused = 0;

// 0: Ksp00
// 1: Sp00
// 2: Sp10
// 3: MainFont
// 4: Font
struct PictureFiles gTossPanFiles[5];

struct TossPanPictures gTossPanPictures;
s16 gTossPanPieceOffsetY[10];

void TossPanInit(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    TossPanLoadScreen();
    TossPanLoad();
    LoadYaji();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    RequestNextScene(NULL);
    AddTask(TossPanStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = TossPanExit;
    SetDisplaysOn(TRUE);
}

void TossPanExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x23; i++) {
        gTossPanPictures.mPictures[i] = NULL;
    }
    TossPanRelease();
}

s32 TossPanLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_b00b.NCGR", 0, "data/com/bg/MG_bg02_b00b.NSCR"}, 0, 1, 5},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    reg_G2_BG2OFS = 0x1bf;
    LoadPaletteRange(0, 1, 5, 8, "data/com/bg/MG_bg02_b00b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                     (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void TossPanLoad(void) {
    s32 variant;
    struct PictureFileNames names[5] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG031_sp00.NCBR", "data/tonaki/obj/MG031_sp00.NCER", "data/tonaki/obj/MG031_sp00.NANR",
          "data/tonaki/obj/MG031_sp00.NCLR", 0, 0, 512}},
        {{0, 0, "data/tonaki/obj/MG031_sp10.NCBR", "data/tonaki/obj/MG031_sp10.NCER", "data/tonaki/obj/MG031_sp10.NANR",
          "data/tonaki/obj/MG031_sp10.NCLR", 0, 0, 512}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    variant = GetCooking()->mStepVariant;
    if (variant >= 2) {
        variant = 1;
    }
    SetPictureFileNumber(&names[2], 0x18, variant + 0xa);
    LoadPictureFiles(&names[0], &gTossPanFiles[0]);
    LoadPictureFiles(&names[1], &gTossPanFiles[1]);
    LoadPictureFiles(&names[2], &gTossPanFiles[2]);
    LoadPictureFiles(&names[3], &gTossPanFiles[3]);
    LoadPictureFiles(&names[4], &gTossPanFiles[4]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void TossPanRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gTossPanFiles[0];
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 5);
}

void TossPanStart(void) {
    struct TossPanWork *work;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mStateFrames = 0;
    work->mShakeCount = 0;
    work->mNoShakeCount = 0;
    work->mPieceCount = 0;
    TossPanPrintTitle();
    TossPanCreatePictures();
    work->mUpdateCallback = TossPanWaitStart;
}

void TossPanWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    PlaySoundEffect(0x2c);
    *updateCallback = TossPanPlay;
}

s32 TossPanPrintTitle(void) {
    return PrintStepTitle(&gTossPanFiles[4]);
}

void TossPanCreatePictures(void) {
    s32 i;
    s32 effect;
    struct Picture *picture0;
    struct Picture *picture1;
    struct Picture *picture2;
    struct Picture *picture3;
    struct Picture *picture4;
    struct Picture *picture5;
    struct Picture *picture6;
    struct Picture *picture7;
    struct Picture *middle;
    struct Picture *middle2;
    struct Picture *pan;
    struct Picture *switchPicture;
    struct Picture *switchBase;
    struct Picture *fading;
    struct Picture *food;
    struct Picture *panView;

    for (i = 0; i < 0xa; i++) {
        effect = i + 0xb;
        gTossPanPictures.mPictures[effect] = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanFiles[0], -1, 6, 0);
        PlacePicture(gTossPanPictures.mPictures[effect], -0x32, 0x4c, 1);
    }
    picture0 = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanFiles[0], -1, 8, PICTURE_FLIP_X);
    gTossPanPictures.mHeatLowerLeft = picture0;
    PlacePicture(picture0, 0xb5, 0x77, 2);
    picture1 = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanFiles[0], -1, 8, 0);
    gTossPanPictures.mHeatLowerRight = picture1;
    PlacePicture(picture1, 0xcf, 0x77, 2);
    picture2 = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanFiles[0], -1, 0xb, PICTURE_FLIP_X);
    gTossPanPictures.mHeatOuterLeft = picture2;
    PlacePicture(picture2, 0xa1, 0x63, 0x16);
    picture3 = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanFiles[0], -1, 0xb, 0);
    gTossPanPictures.mHeatOuterRight = picture3;
    PlacePicture(picture3, 0xe3, 0x63, 0x16);
    picture4 = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanFiles[0], -1, 8, PICTURE_FLIP_X);
    gTossPanPictures.mHeatUpperLeft = picture4;
    PlacePicture(picture4, 0xb5, 0x54, 0x16);
    picture5 = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanFiles[0], -1, 0xb, 0);
    gTossPanPictures.mHeatUpperRight = picture5;
    PlacePicture(picture5, 0xcf, 0x54, 0x16);
    picture6 = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanFiles[0], -1, 0xd, PICTURE_FLIP_X);
    gTossPanPictures.mHeatMiddleLeft = picture6;
    PlacePicture(picture6, 0xb5, 0x6c, 0x16);
    picture7 = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanFiles[0], -1, 0xd, 0);
    gTossPanPictures.mHeatMiddleRight = picture7;
    PlacePicture(picture7, 0xcf, 0x6c, 0x16);
    middle = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanFiles[1], 5, -1, 0);
    gTossPanPictures.mBowlPicture = middle;
    PlacePicture(middle, 0x80, 0x60, 0x19);
    middle2 = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanFiles[1], 4, -1, 0);
    gTossPanPictures.mBowlFrontPicture = middle2;
    PlacePicture(middle2, 0x80, 0x60, 0x16);
    pan = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanFiles[1], 0, -1, PICTURE_ROTATED);
    gTossPanPictures.mPanPicture = pan;
    PlacePicture(pan, 0xc1, 0x4c, 0x14);
    switchPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanFiles[1], 7, -1, 0);
    gTossPanPictures.mSwitchPicture = switchPicture;
    PlacePicture(switchPicture, 0xc1, 0x11, 0x14);
    switchBase = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanFiles[1], 6, -1, 0);
    gTossPanPictures.mSwitchFrontPicture = switchBase;
    PlacePicture(switchBase, 0xc1, 0x11, 0x12);
    fading = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanFiles[1], 3, -1, PICTURE_SCALED | PICTURE_SUB_OBJ_MODE);
    gTossPanPictures.mFryFadePicture = fading;
    PlacePicture(fading, 0xc1, 0x4c, 0x12);
    gTossPanPictures.mFryFadePicture->mScaleX = 0;
    gTossPanPictures.mFryFadePicture->mScaleY = 0;
    food = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanFiles[2], 1, -1, PICTURE_ROTATED);
    panView = gTossPanPictures.mPanPicture;
    gTossPanPictures.mFoodPicture = food;
    PlacePicture(food, panView->mX, panView->mY, panView->mPriority - 1);
    ShowYajiAnim0(0xc1, 0x14);
}

void TossPanPlay(void) {
    struct TossPanWork *work;
    s32 flags;
    struct TouchState *touch;
    struct Picture *growing;
    struct Picture *growingSecond;
    struct Picture *growingThird;
    struct Picture *switchPicture;
    s32 switchY;
    s32 dragFlags;
    struct Picture *food;
    s32 foodY;
    s32 i;
    s32 frames;
    struct RandomState *random;
    struct RandomState *unused;
    struct RandomState *random2;
    struct RandomState *random3;
    s16 xPos;
    struct RandomState *random4;
    s16 yPos;
    s32 piece;
    struct Picture *fading;
    s32 alpha;
    s32 panX;
    s32 offset;
    s32 slideX;

    work = GetCurrentTask();
    touch = GetTouch();
    flags = work->mFlags;
    if ((flags & TOSS_PAN_SWITCHED_ON) == 0) {
        if (IsPicturePressed(gTossPanPictures.mSwitchPicture, 0) == 0) {
            return;
        }
        work->mStateFrames = 0;
        SetPictureAnim(gTossPanPictures.mSwitchFrontPicture, 0);
        SetPictureAnim(gTossPanPictures.mSwitchPicture, 1);
        work->mFlags = work->mFlags | TOSS_PAN_SWITCHED_ON;
        SetYajiState(YAJI_STATE_HIDE2);
        return;
    }
    if ((flags & TOSS_PAN_GROW_DONE) == 0) {
        work->mStateFrames = work->mStateFrames + 1;
        if (work->mStateFrames == 0x10) {
            PlaySoundEffect(0x29);
        }
        if (work->mStateFrames < 0x10) {
            return;
        }
        growing = gTossPanPictures.mFryFadePicture;
        growing->mScaleX = growing->mScaleX + 0x20;
        growingSecond = gTossPanPictures.mFryFadePicture;
        growingSecond->mScaleY = growingSecond->mScaleY + 0x20;
        growingThird = gTossPanPictures.mFryFadePicture;
        if (growingThird->mScaleX < 0x1000) {
            return;
        }
        growingThird->mScaleX = 0x1000;
        gTossPanPictures.mFryFadePicture->mScaleY = 0x1000;
        work->mStateFrames = 0;
        SetPictureCell(gTossPanPictures.mFoodPicture, 2);
        ShowYaji(0xf3, 0x4c, 7, -1);
        work->mFlags = work->mFlags | TOSS_PAN_GROW_DONE;
        return;
    }
    if ((flags & TOSS_PAN_FRIED) == 0) {
        work->mStateFrames = work->mStateFrames + 1;
        switchPicture = gTossPanPictures.mSwitchPicture;
        switchY = switchPicture->mY;
        if (switchY >= -0x32) {
            switchPicture->mY = switchY - 5;
        }
        if (IsPicturePressed(gTossPanPictures.mPanPicture, 0) != 0) {
            SetYajiState(YAJI_STATE_HIDE2);
            work->mFlags = work->mFlags | TOSS_PAN_DRAGGING;
        }
        dragFlags = work->mFlags;
        if ((dragFlags & TOSS_PAN_DRAGGING) != 0) {
            if (touch->mTouch != 1) {
                work->mFlags = dragFlags & (0xffff & ~TOSS_PAN_DRAGGING);
                SetYajiState(YAJI_STATE_START_BLINK);
            } else {
                gTossPanPictures.mFoodPicture->mY = touch->mY;
                gTossPanPictures.mPanPicture->mY = touch->mY;
                gTossPanPictures.mFryFadePicture->mY = touch->mY;
                food = gTossPanPictures.mFoodPicture;
                foodY = food->mY;
                if (foodY <= 0x47) {
                    food->mY = 0x47;
                    gTossPanPictures.mPanPicture->mY = 0x47;
                    gTossPanPictures.mFryFadePicture->mY = 0x47;
                    work->mFlags = work->mFlags | TOSS_PAN_RAISED;
                } else if (foodY >= 0x4c) {
                    food->mY = 0x4c;
                    gTossPanPictures.mPanPicture->mY = 0x4c;
                    gTossPanPictures.mFryFadePicture->mY = 0x4c;
                    if ((work->mFlags & TOSS_PAN_RAISED) != 0) {
                        PlaySoundEffect(0x2b);
                        work->mShakeCount = work->mShakeCount + 1;
                        work->mFlags = work->mFlags & (0xffff & ~TOSS_PAN_RAISED);
                    }
                }
                for (i = 0; i < work->mPieceCount; i++) {
                    gTossPanPictures.mPictures[i]->mY = gTossPanPictures.mPanPicture->mY + gTossPanPieceOffsetY[i];
                }
            }
        }
        frames = work->mStateFrames;
        if (frames % 0x19 != 0) {
            return;
        }
        if (work->mShakeCount == 0) {
            work->mNoShakeCount = work->mNoShakeCount + 1;
            for (i = 0; i < work->mNoShakeCount; i++) {
                random = GetRandomState();
                random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                PlacePicture(gTossPanPictures.mPictures[i + 0xb],
                             (s16) (gTossPanPictures.mPanPicture->mX - 0x14 +
                                    (u16) ((u32) ((random->mValue >> 0x10) * 0x28) >> 0x10)),
                             0x4c, 1);
                SetPictureAnim(gTossPanPictures.mPictures[i + 0xb], 7);
            }
        } else {
            unused = GetRandomState();
            unused->mValue = unused->mMultiplier * unused->mValue + unused->mIncrement;
            for (i = 0; i < 0xa; i++) {
                random2 = GetRandomState();
                random2->mValue = random2->mMultiplier * random2->mValue + random2->mIncrement;
                PlacePicture(gTossPanPictures.mPictures[i + 0xb],
                             (s16) (gTossPanPictures.mPanPicture->mX - 0x14 +
                                    (u16) ((u32) ((random2->mValue >> 0x10) * 0x28) >> 0x10)),
                             0x4c, 1);
                SetPictureAnim(gTossPanPictures.mPictures[i + 0xb], 6);
            }
        }
        PlaySoundEffect(0x1f);
        if (work->mPieceCount < 0xa) {
            do {
                random3 = GetRandomState();
                random3->mValue = random3->mMultiplier * random3->mValue + random3->mIncrement;
                xPos =
                    gTossPanPictures.mPanPicture->mX - 0x30 + (u16) ((u32) ((random3->mValue >> 0x10) * 0x60) >> 0x10);
                random4 = GetRandomState();
                random4->mValue = random4->mMultiplier * random4->mValue + random4->mIncrement;
                yPos =
                    gTossPanPictures.mPanPicture->mY - 0x18 + (u16) ((u32) ((random4->mValue >> 0x10) * 0x30) >> 0x10);
            } while (TossPanIsInPan(xPos, yPos) == 0);
            gTossPanPictures.mPictures[work->mPieceCount] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanFiles[1], -1, 2, 0);
            PlacePicture(gTossPanPictures.mPictures[work->mPieceCount], xPos, yPos, 2);
            piece = work->mPieceCount;
            gTossPanPieceOffsetY[piece] = gTossPanPictures.mPanPicture->mY - gTossPanPictures.mPictures[piece]->mY;
            work->mPieceCount = work->mPieceCount + 1;
        }
        work->mShakeCount = 0;
        if (work->mNoShakeCount >= 9) {
            RecordStepResultWrapper(STEP_RESULT_POOR);
            SetPictureCell(gTossPanPictures.mFoodPicture, 3);
            work->mFlags = work->mFlags | TOSS_PAN_BURNT;
            work->mUpdateCallback = TossPanWaitEnd;
            return;
        }
        fading = gTossPanPictures.mFryFadePicture;
        alpha = fading->mAlpha;
        if (alpha != 0) {
            fading->mAlpha = alpha - 1;
            return;
        }
        work->mFlags = work->mFlags | TOSS_PAN_FRIED;
        if ((work->mFlags & TOSS_PAN_DRAGGING) != 0) {
            work->mFlags = work->mFlags & (0xffff & ~TOSS_PAN_DRAGGING);
        }
        for (i = 0; i < work->mPieceCount; i++) {
            FreePictureAndClearPointer((&gTossPanPictures.mPictures[i]));
        }
        for (i = 0; i < 8; i++) {
            FreePictureAndClearPointer((&gTossPanPictures.mPictures[i + 0x19]));
        }
        StopSound(0x2c);
        ShowYaji(0xc1, 0x4c, 0, 4);
        return;
    }
    if ((flags & 8) != 0) {
        return;
    }
    if (IsPicturePressed(gTossPanPictures.mPanPicture, 0) != 0) {
        SetYajiState(YAJI_STATE_HIDE2);
        work->mFlags = work->mFlags | TOSS_PAN_DRAGGING;
    }
    if ((work->mFlags & TOSS_PAN_DRAGGING) == 0) {
        return;
    }
    if (touch->mTouch != 1) {
        PlaySoundEffect(0x19);
        work->mFlags = work->mFlags & (0xffff & ~TOSS_PAN_DRAGGING);
        panX = gTossPanPictures.mPanPicture->mX;
        offset = panX - 0x38;
        if (offset >= -8 && offset <= 0x68) {
            if (panX != 0x58) {
                slideX = panX < 0x58 ? 5 : -5;
                work->mSlideXPerFrame = slideX;
            } else {
                work->mSlideXPerFrame = 0;
            }
            work->mFlags = work->mFlags | TOSS_PAN_ON_TARGET;
        } else {
            work->mSlideXPerFrame = 0;
            work->mFlags = work->mFlags | TOSS_PAN_MISSED;
        }
        work->mStateFrames = 0;
        work->mUpdateCallback = TossPanServe;
        return;
    }
    gTossPanPictures.mFoodPicture->mX = touch->mX;
    gTossPanPictures.mPanPicture->mX = touch->mX;
}

void TossPanServe(void) {
    struct TossPanWork *work;
    s32 slideX;

    work = GetCurrentTask();
    if ((work->mFlags & TOSS_PAN_SERVE_SLID) == 0) {
        gTossPanPictures.mFoodPicture->mAngle -= 0x222;
        gTossPanPictures.mPanPicture->mAngle -= 0x222;
        slideX = work->mSlideXPerFrame;
        if ((slideX < 0 && gTossPanPictures.mPanPicture->mX <= 0x58) ||
            (slideX > 0 && gTossPanPictures.mPanPicture->mX >= 0x58)) {
            gTossPanPictures.mPanPicture->mX = 0x58;
            gTossPanPictures.mFoodPicture->mX = gTossPanPictures.mPanPicture->mX;
        } else {
            gTossPanPictures.mFoodPicture->mX += slideX;
            gTossPanPictures.mPanPicture->mX = gTossPanPictures.mFoodPicture->mX;
        }
        work->mStateFrames += 1;
        if (work->mStateFrames < 0xa) {
            return;
        }
        if ((work->mFlags & TOSS_PAN_ON_TARGET) != 0) {
            gTossPanPictures.mPanPicture->mX = 0x58;
            gTossPanPictures.mFoodPicture->mX = gTossPanPictures.mPanPicture->mX;
        }
        work->mStateFrames = 0;
        work->mFlags = work->mFlags | TOSS_PAN_SERVE_SLID;
        return;
    }
    if ((work->mFlags & TOSS_PAN_SERVE_TIPPED) == 0) {
        gTossPanPictures.mFoodPicture->mX -= 2;
        gTossPanPictures.mFoodPicture->mY += 1;
        gTossPanPictures.mPanPicture->mX += 4;
        work->mStateFrames += 1;
        if (work->mStateFrames == 0xa && (work->mFlags & TOSS_PAN_ON_TARGET) != 0) {
            gTossPanPictures.mFoodPicture->mPriority = gTossPanPictures.mBowlPicture->mPriority - 1;
        }
        if (work->mStateFrames >= 0xa && (work->mFlags & TOSS_PAN_MISSED) != 0) {
            gTossPanPictures.mFoodPicture->mAngle -= 0x1ff;
        }
        if (work->mStateFrames < 0x14) {
            return;
        }
        work->mStateFrames = 0;
        work->mFlags = work->mFlags | TOSS_PAN_SERVE_TIPPED;
        return;
    }
    if ((work->mFlags & TOSS_PAN_ON_TARGET) != 0) {
        gTossPanPictures.mPanPicture->mX += 4;
        gTossPanPictures.mFoodPicture->mAngle += 0x222;
        gTossPanPictures.mFoodPicture->mY += 3;
        AddTask(TossPanUpdateEffects, 0x15);
        gTossPanPictures.mFoodPicture->mY = 0x5c;
        gTossPanPictures.mFoodPicture->mAngle = 0;
        RecordStepResultWrapper(STEP_RESULT_GOOD);
        work->mUpdateCallback = TossPanWaitEnd;
        return;
    }
    AddTask(TossPanDropFood, 0x15);
    RecordStepResultWrapper(STEP_RESULT_POOR);
    work->mUpdateCallback = TossPanWaitEnd;
}

void TossPanDropFood(void) {
    struct Picture *food;
    s32 yPos;
    struct Picture *picture;

    food = gTossPanPictures.mFoodPicture;
    yPos = food->mY;
    if (yPos < 0xf2) {
        food->mY = yPos + 6;
        if (gTossPanPictures.mFoodPicture->mY >= 0xf2) {
            PlaySoundEffect(0x24);
        }
    }
    picture = gTossPanPictures.mFoodPicture;
    if (picture->mAngle > 0xbfff) {
        picture->mAngle -= 0x1ff;
    }
}

void TossPanWaitEnd(void) {
    struct TossPanWork *work;
    struct Picture *pan;
    s32 panX;
    struct Picture *fading;
    s32 i;
    struct RandomState *random;
    struct RandomState *randomX;

    work = GetCurrentTask();
    GetPressedTouch();
    if ((work->mFlags & TOSS_PAN_FRIED) != 0) {
        pan = gTossPanPictures.mPanPicture;
        panX = pan->mX;
        if (panX < 0x13c) {
            pan->mX = panX + 2;
        }
    }
    if ((work->mFlags & TOSS_PAN_BURNT) != 0) {
        fading = gTossPanPictures.mFryFadePicture;
        if (fading->mAlpha >= 2) {
            fading->mAlpha -= 1;
        } else {
            fading->mAlpha = 0;
        }
        for (i = 0; i < 0xa; i++) {
            if (IsPictureAnimFinished(gTossPanPictures.mPictures[i + 0xb]) != 0) {
                random = GetRandomState();
                random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                if ((u16) ((u32) ((random->mValue >> 0x10) * 0x1e) >> 0x10) == 0) {
                    randomX = GetRandomState();
                    randomX->mValue = randomX->mMultiplier * randomX->mValue + randomX->mIncrement;
                    PlacePicture(gTossPanPictures.mPictures[i + 0xb],
                                 (s16) (gTossPanPictures.mPanPicture->mX - 0x14 +
                                        (u16) ((u32) ((randomX->mValue >> 0x10) * 0x28) >> 0x10)),
                                 0x4c, 1);
                    SetPictureAnim(gTossPanPictures.mPictures[i + 0xb], 7);
                }
            }
        }
    }
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

#define COAT_DRAGGING 4

void TossPanUpdateEffects(void) {
    s32 i;
    s32 effect;
    struct RandomState *random;
    struct RandomState *randomX;

    GetCurrentTask();
    for (i = 0; i < 0xa; i++) {
        effect = i + 0xb;
        if (IsPictureAnimFinished(gTossPanPictures.mPictures[effect]) != 0) {
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            if ((u16) (((random->mValue >> 0x10) * 0x1e) >> 0x10) == 0) {
                SetPictureAnim(gTossPanPictures.mPictures[effect], 6);
                randomX = GetRandomState();
                randomX->mValue = randomX->mMultiplier * randomX->mValue + randomX->mIncrement;
                gTossPanPictures.mPictures[effect]->mX = (u16) (((randomX->mValue >> 0x10) * 0x50) >> 0x10) + 0x26;
            }
        }
    }
}

BOOL TossPanIsInPan(s32 xPos, s32 yPos) {
    s32 offsetX;
    s32 x;
    s32 y;
    s32 offsetY;

    offsetX = xPos - gTossPanPictures.mPanPicture->mX;
    x = FX_CosIdx(FX_Atan2Idx((yPos - gTossPanPictures.mPanPicture->mY) << 1, offsetX)) * 0x30 / 0x1000;
    offsetY = yPos - gTossPanPictures.mPanPicture->mY;
    y = FX_SinIdx(FX_Atan2Idx(offsetY, offsetX)) * 0x18 / 0x1000;
    return offsetX * offsetX + offsetY * offsetY < x * x + y * y;
}
