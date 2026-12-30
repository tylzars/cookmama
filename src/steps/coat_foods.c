#include "steps/coat_foods.h"
#include "steps/roll_dough.h"
#include "file_path_and_open_close_commands.h"
#include "system/task_and_memory_block.h"
#include "menu/step_select.h"
#include "steps/separate_sprouts.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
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
#include "steps/tenderize.h"
#include "steps/stew.h"
#include "steps/melt_butter.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "steps/cook_amount.h"
#include "widgets/piece_counter.h"
#include "system/touch.h"
#include "registers.h"
#include "fixed_arctangent.h"
#include "wireless/wireless_session.h"
#include "steps/toss_pan.h"
#include "steps/deep_fry.h"
#include "steps/pour_pot.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "cooking/cooking_state_and_save_data.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "widgets/button.h"

struct Picture *gCoatFoodsPictures[0x1c];
// 0: Sp00
// 1: Sp10
// 2: AKsp01
// 3: AKsp02
// 4: MainFont
// 5: Font
struct PictureFiles gCoatFoodsFiles[6];

s32 gCoatFoodsVariant;

void CoatFoodsInit(void) {
    struct SceneTask *task;
    s32 variant;

    task = GetCurrentTask();
    variant = GetCooking()->mStepVariant;
    if (variant >= 7) {
        variant = 6;
    }
    gCoatFoodsVariant = variant;
    if (variant == 5) {
        gCoatFoodsVariant = 6;
    }
    CoatFoodsLoadScreen();
    CoatFoodsLoad();
    LoadYaji();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    RequestNextScene(NULL);
    AddTask(CoatFoodsStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = CoatFoodsExit;
    SetDisplaysOn(1);
}

void CoatFoodsExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x1c; i++) {
        gCoatFoodsPictures[i] = NULL;
    }
    CoatFoodsRelease();
}

s32 CoatFoodsLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b01a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&background, NULL);
    LoadPaletteRange(0, 1, 5, 8, "data/com/bg/MG_bg00_a01b.NCLR");
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void CoatFoodsLoad(void) {
    struct PictureFileNames pictureNames[6] = {
        {{0, 0, "data/tonaki/obj/MG046_sp00.NCBR", "data/tonaki/obj/MG046_sp00.NCER", "data/tonaki/obj/MG046_sp00.NANR",
          "data/tonaki/obj/MG046_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG046_sp10.NCBR", "data/tonaki/obj/MG046_sp10.NCER", "data/tonaki/obj/MG046_sp10.NANR",
          "data/tonaki/obj/MG046_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", "data/com/obj/MG_a_ksp01.NANR",
          "data/com/obj/MG_a_ksp01.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp02.NCBR", "data/com/obj/MG_a_ksp02.NCER", "data/com/obj/MG_a_ksp02.NANR",
          "data/com/obj/MG_a_ksp02.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    SetPictureFileNumber(&pictureNames[1], 0x18, gCoatFoodsVariant + 0xa);
    LoadPictureFiles(&pictureNames[0], &gCoatFoodsFiles[0]);
    LoadPictureFiles(&pictureNames[1], &gCoatFoodsFiles[1]);
    LoadPictureFiles(&pictureNames[2], &gCoatFoodsFiles[2]);
    LoadPictureFiles(&pictureNames[3], &gCoatFoodsFiles[3]);
    LoadPictureFiles(&pictureNames[4], &gCoatFoodsFiles[4]);
    LoadPictureFiles(&pictureNames[5], &gCoatFoodsFiles[5]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void CoatFoodsRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gCoatFoodsFiles[0];
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 6);
}

void CoatFoodsStart(void) {
    struct CoatFoodsWork *work;
    s32 i;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mDoneCount = 0;
    work->mSpinFrames = 0;
    work->mState = COAT_FOODS_STATE_PICK;
    for (i = 0; i < 4; i++) {
        work->mPieceDone[i] = FALSE;
    }
    CoatFoodsPrintTitle();
    CoatFoodsCreatePictures();
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(0x708);
    ShowPieceCounter(0x2e, 4);
    work->mUpdateCallback = CoatFoodsWaitStart;
}

void CoatFoodsWaitStart(void) {
    void (**work)();

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *work = CoatFoodsPlay;
}

s32 CoatFoodsPrintTitle(void) {
    return PrintStepTitle(&gCoatFoodsFiles[5]);
}

void CoatFoodsCreatePictures(void) {
    struct Picture *picture1;
    s32 i;
    s32 x;
    s32 slot;
    struct Picture *picture2;
    struct Picture *picture3;
    struct Picture *picture4;
    struct Picture *picture5;
    struct Picture *circlePicture;
    struct Picture *picture6;
    struct Picture *guidePicture;

    picture1 = CreatePicture(PICTURE_KIND_3D_CELL, &gCoatFoodsFiles[0], 0, -1, 0);
    gCoatFoodsPictures[0] = picture1;
    PlacePicture(picture1, 0x46, 0x37, 0x13);
    i = 0;
    x = 0x28;
    do {
        slot = i + 6;
        gCoatFoodsPictures[slot] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gCoatFoodsFiles[1], 1, -1, PICTURE_ROTATED | PICTURE_CELL_BOUNDS);
        PlacePicture(gCoatFoodsPictures[slot], (s16) x, 0x96, (s16) (0xe - i));
        i++;
        x += 0x14;
    } while (i < 4);
    picture2 = CreatePicture(PICTURE_KIND_3D_CELL, &gCoatFoodsFiles[3], 1, -1, 0);
    gCoatFoodsPictures[2] = picture2;
    PlacePicture(picture2, 0x3c, 0x96, 0x14);
    picture3 = CreatePicture(PICTURE_KIND_3D_CELL, &gCoatFoodsFiles[3], 0, -1, 0);
    gCoatFoodsPictures[3] = picture3;
    PlacePicture(picture3, 0x46, 0x37, 0x14);
    picture4 = CreatePicture(PICTURE_KIND_3D_CELL, &gCoatFoodsFiles[3], 1, -1, 0);
    gCoatFoodsPictures[4] = picture4;
    PlacePicture(picture4, 0xbe, 0x2a, 0x14);
    picture5 = CreatePicture(PICTURE_KIND_3D_CELL, &gCoatFoodsFiles[2], 1, -1, 0);
    gCoatFoodsPictures[1] = picture5;
    PlacePicture(picture5, 0xbe, 0x87, 0x14);
    circlePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCoatFoodsFiles[0], 1, -1, PICTURE_ROTATED);
    gCoatFoodsPictures[0xa] = circlePicture;
    PlacePicture(circlePicture, 0xbe, 0x87, 0x13);
    picture6 = CreatePicture(PICTURE_KIND_3D_CELL, &gCoatFoodsFiles[0], 4, -1, 0);
    gCoatFoodsPictures[5] = picture6;
    PlacePicture(picture6, 0x3c, 0x96, 0x13);
    guidePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCoatFoodsFiles[0], 6, -1, 0);
    gCoatFoodsPictures[0x12] = guidePicture;
    PlacePicture(guidePicture, 0x3c, 0x5f, 0xb);
    for (i = 0; i < 3; i++) {
        gCoatFoodsPictures[i + 0xf] = CreatePicture(PICTURE_KIND_3D_CELL, &gCoatFoodsFiles[0], -1, 0, 0);
        PlacePicture(gCoatFoodsPictures[i + 0xf], -0x32, 0x5f, 0xb);
    }
}

void CoatFoodsPlay(void) {
    struct CoatFoodsWork *work;
    s32 doneCount;
    s32 result;
    s32 state;
    s16 piece;
    s32 unusedSound;
    s32 blocked;
    s32 hiddenX;
    s32 slot;
    s32 moveX;
    s32 moveY;
    s32 toCircleX;
    s32 toCircleY;
    s32 toDoneX;
    s32 toDoneY;
    s32 angle;
    s32 restAngle;

    work = GetCurrentTask();
    GetTouch();
    if (work->mDoneCount == 4 || GetClockState() == CLOCK_TIME_UP) {
        doneCount = work->mDoneCount;
        result = doneCount == 4 ? STEP_RESULT_GOOD : doneCount > 1 ? STEP_RESULT_FAIR : STEP_RESULT_POOR;
        RecordStepResultWrapper(result);
        SetClockState(CLOCK_STOPPED);
        work->mUpdateCallback = CoatFoodsWaitEnd;
        return;
    }
    state = work->mState;
    switch (state) {
        case COAT_FOODS_STATE_PICK:
            piece = 0;
            unusedSound = 0xb;
            blocked = 0;
            hiddenX = -0x32;
            do {
                if (work->mPieceDone[piece] == 0) {
                    slot = piece + 6;
                    if (IsPicturePressed(gCoatFoodsPictures[slot], blocked) != 0) {
                        work->mPieceIndex = piece;
                        work->mRollCount = 0;
                        work->mStateFrames = 0;
                        moveX = 0x3c - gCoatFoodsPictures[slot]->mX;
                        work->mXPerFrame = moveX / 0xf;
                        moveY = 0x37 - gCoatFoodsPictures[slot]->mY;
                        work->mYPerFrame = moveY / 0xf;
                        work->mTargetX = 0x3c;
                        work->mTargetY = 0x37;
                        work->mAnglePerFrame = 0;
                        work->mRollDirection = 0;
                        work->mFlags = 0;
                        work->mRollCount = 0;
                        PlaySoundEffect(0xb);
                        work->mState = COAT_FOODS_STATE_SHOW_SWIPE;
                        gCoatFoodsPictures[0x12]->mX = hiddenX;
                        work->mUpdateCallback = CoatFoodsMovePiece;
                    }
                }
                piece++;
            } while (piece < 4);
            break;
        case COAT_FOODS_STATE_SHOW_SWIPE:
            ShowYaji(0x46, 0x23, 6, -1);
            work->mState = COAT_FOODS_STATE_SWIPE;
        case COAT_FOODS_STATE_SWIPE:
            CoatFoodsPlaySwipe();
            break;
        case COAT_FOODS_STATE_PICK_SWIPED:
            if (IsPicturePressed(gCoatFoodsPictures[work->mPieceIndex + 6], FALSE) != FALSE) {
                work->mStateFrames = 0;
                work->mRollCount = 0;
                toCircleX = 0xbe - gCoatFoodsPictures[work->mPieceIndex + 6]->mX;
                work->mXPerFrame = toCircleX / 0xf;
                toCircleY = 0x87 - gCoatFoodsPictures[work->mPieceIndex + 6]->mY;
                work->mYPerFrame = toCircleY / 0xf;
                work->mTargetX = 0xbe;
                work->mTargetY = 0x87;
                work->mAnglePerFrame = 0;
                work->mUpdateCallback = CoatFoodsMovePiece;
                PlaySoundEffect(0xb);
                work->mState = COAT_FOODS_STATE_SHOW_CIRCLE;
                gCoatFoodsPictures[0x12]->mX = -0x32;
            }
            break;
        case COAT_FOODS_STATE_SHOW_CIRCLE:
            ShowYaji(0xbe, 0x87, 4, -1);
            work->mState = COAT_FOODS_STATE_CIRCLE;
        case COAT_FOODS_STATE_CIRCLE:
            CoatFoodsPlayCircle();
            break;
        case COAT_FOODS_STATE_PICK_CIRCLED:
            if (IsPicturePressed(gCoatFoodsPictures[0xa], FALSE) != FALSE) {
                work->mStateFrames = 0;
                toDoneX = work->mDoneCount * 0x14 + 0xaa - gCoatFoodsPictures[work->mPieceIndex + 6]->mX;
                work->mXPerFrame = toDoneX / 0xf;
                toDoneY = 0x2a - gCoatFoodsPictures[work->mPieceIndex + 6]->mY;
                work->mYPerFrame = toDoneY / 0xf;
                angle = gCoatFoodsPictures[work->mPieceIndex + 6]->mAngle;
                if ((u32) angle < 0x7fff) {
                    work->mAnglePerFrame = -(angle / 0xf);
                } else {
                    restAngle = 0xffff - angle;
                    work->mAnglePerFrame = restAngle / 0xf;
                }
                gCoatFoodsPictures[work->mPieceIndex + 6]->mPriority = 9 - work->mDoneCount;
                work->mTargetX = work->mDoneCount * 0x14 + 0xaa;
                work->mTargetY = 0x2a;
                work->mState = COAT_FOODS_STATE_PICK;
                IncrementPieceCounter();
                work->mDoneCount = work->mDoneCount + 1;
                work->mPieceDone[work->mPieceIndex] = TRUE;
                if (work->mDoneCount < 4) {
                    SetPictureCell(gCoatFoodsPictures[0x12], 6);
                    PlacePicture(gCoatFoodsPictures[0x12], 0x3c, 0x5f, 1);
                }
                PlaySoundEffect(0xb);
                work->mUpdateCallback = CoatFoodsMovePiece;
            }
            break;
    }
    CoatFoodsUpdateSpin();
}

#define COAT_FOODS_DRAGGING 2

void CoatFoodsMovePiece(void) {
    struct CoatFoodsWork *work;
    struct TouchState *touch;
    s32 i;
    struct RandomState *random;
    u16 xOffset;
    struct RandomState *random2;
    u16 yOffset;

    work = GetCurrentTask();
    touch = GetTouch();
    gCoatFoodsPictures[work->mPieceIndex + 6]->mX += work->mXPerFrame;
    gCoatFoodsPictures[work->mPieceIndex + 6]->mY += work->mYPerFrame;
    gCoatFoodsPictures[work->mPieceIndex + 6]->mAngle += work->mAnglePerFrame;
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStateFrames >= 0xf) {
        gCoatFoodsPictures[work->mPieceIndex + 6]->mX = work->mTargetX;
        gCoatFoodsPictures[work->mPieceIndex + 6]->mY = work->mTargetY;
        if ((u16) (s16) (work->mState - COAT_FOODS_STATE_SHOW_SWIPE) <=
            COAT_FOODS_STATE_PICK_SWIPED - COAT_FOODS_STATE_SHOW_SWIPE) {
            for (i = 0; i < 3; i++) {
                SetPictureAnim(gCoatFoodsPictures[i + 0xf], 0);
                random = GetRandomState();
                random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                xOffset = ((random->mValue >> 0x10) * 0x14) >> 0x10;
                random2 = GetRandomState();
                random2->mValue = random2->mMultiplier * random2->mValue + random2->mIncrement;
                yOffset = ((random2->mValue >> 0x10) * 0x14) >> 0x10;
                PlacePicture(gCoatFoodsPictures[i + 0xf], gCoatFoodsPictures[work->mPieceIndex + 6]->mX - 0xa + xOffset,
                             gCoatFoodsPictures[work->mPieceIndex + 6]->mY - 0xa + yOffset, 1);
            }
            if (work->mState == COAT_FOODS_STATE_PICK_SWIPED) {
                FreePictureAndClearPointer((&gCoatFoodsPictures[work->mPieceIndex + 6]));
                gCoatFoodsPictures[work->mPieceIndex + 6] = CreatePicture(PICTURE_KIND_3D_CELL, &gCoatFoodsFiles[1], 5,
                                                                          -1, PICTURE_ROTATED | PICTURE_CELL_BOUNDS);
                PlacePicture(gCoatFoodsPictures[work->mPieceIndex + 6], 0x3c, 0x37, 1);
            } else if (touch->mTouch != 1) {
                SetYajiState(YAJI_STATE_START_BLINK);
            }
        }
        if (work->mState == COAT_FOODS_STATE_SHOW_CIRCLE) {
            PlaySoundEffect(0x32);
        }
        if (work->mState == COAT_FOODS_STATE_PICK) {
            gCoatFoodsPictures[work->mPieceIndex + 0xb] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gCoatFoodsFiles[0], 3, -1, PICTURE_SCALED);
            PlacePicture(gCoatFoodsPictures[work->mPieceIndex + 0xb],
                         gCoatFoodsPictures[work->mPieceIndex + 6]->mX - 0xa,
                         gCoatFoodsPictures[work->mPieceIndex + 6]->mY, 0xc);
            gCoatFoodsPictures[work->mPieceIndex + 0xb]->mScaleX = 0x190;
            gCoatFoodsPictures[work->mPieceIndex + 0xb]->mScaleY = 0x190;
            ((struct CoatFoodsGrowWork *) AddTask(CoatFoodsGrowPicture, 0x15))->mPieceIndex = work->mPieceIndex;
        }
        work->mUpdateCallback = CoatFoodsPlay;
    }
    CoatFoodsUpdateSpin();
}

void CoatFoodsPlaySwipe(void) {
    struct CoatFoodsWork *work;
    struct TouchState *touch;

    work = GetCurrentTask();
    touch = GetTouch();
    if (gCoatFoodsPictures[work->mPieceIndex + 6]->mY != 0x37) {
        return;
    }
    if (IsPictureDown(gCoatFoodsPictures[work->mPieceIndex + 6], 0) != 0 && (work->mFlags & COAT_FOODS_DRAGGING) == 0) {
        work->mStateFrames = 0;
        work->mTargetX = touch->mX;
        work->mFlags |= COAT_FOODS_DRAGGING;
        SetYajiState(YAJI_STATE_HIDE2);
    }
    if ((work->mFlags & COAT_FOODS_DRAGGING) == 0) {
        return;
    }
    if (touch->mTouch != 1) {
        work->mFlags &= (0xffff & ~COAT_FOODS_DRAGGING);
        SetYajiState(YAJI_STATE_START_BLINK);
        return;
    }
    if ((touch->mX > work->mTargetX - 5 || work->mRollDirection != 1) &&
        (work->mTargetX + 5 > touch->mX || work->mRollDirection != 0)) {
        return;
    }
    work->mStateFrames = 0;
    work->mFlags &= (0xffff & ~COAT_FOODS_DRAGGING);
    PlaySoundEffect(0x34);
    if (work->mRollDirection == 1) {
        SetPictureAnim(gCoatFoodsPictures[work->mPieceIndex + 6], (work->mFlags << 1) + 1);
    } else {
        SetPictureAnim(gCoatFoodsPictures[work->mPieceIndex + 6], work->mFlags << 1);
    }
    SetYajiState(YAJI_STATE_HIDE2);
    work->mXPerFrame = work->mRollDirection == 1 ? -2 : 2;
    work->mYPerFrame = 0;
    work->mTargetX = gCoatFoodsPictures[work->mPieceIndex + 6]->mX + work->mXPerFrame * 0xf;
    work->mTargetY = gCoatFoodsPictures[work->mPieceIndex + 6]->mY;
    work->mRollDirection = work->mRollDirection == 1 ? 0 : 1;
    work->mRollCount = work->mRollCount + 1;
    if (work->mRollCount >= 4) {
        work->mRollCount = 0;
        work->mState = COAT_FOODS_STATE_PICK_SWIPED;
        SetYajiState(YAJI_STATE_HIDE2);
        SetPictureCell(gCoatFoodsPictures[0x12], 7);
        PlacePicture(gCoatFoodsPictures[0x12], 0x64, 0x5f, 1);
    }
    work->mFlags = 1;
    work->mUpdateCallback = CoatFoodsMovePiece;
}

void CoatFoodsPlayCircle(void) {
    struct CoatFoodsWork *work;
    struct TouchState *touch;
    s32 angle;
    s16 k;
    s32 flags;
    s32 dragging;
    s32 yDiff;
    s16 yShort;
    s32 xDiff;
    s16 xShort;
    s32 dragAngle;
    s16 sector;
    s32 index;
    s32 direction;
    s32 temp;
    s32 raised;
    s16 raisedSpeed;
    s32 count;
    s32 lowered;
    s16 loweredSpeed;
    s32 turns;

    work = GetCurrentTask();
    touch = GetTouch();
    if (IsPicturePressed(gCoatFoodsPictures[0xa], 0) != 0) {
        angle = FX_Atan2Idx(touch->mX - 0xbe, touch->mY - 0xbe);
        for (k = 0; k < 0x20; k++) {
            if (k * 0xffff / 0x20 <= angle && angle <= (k + 1) * 0xffff / 0x20) {
                work->mPrevSector = k;
                work->mHalfTurnSector = 0x10;
                break;
            }
        }
        work->mTargetX = touch->mX;
        work->mTargetY = touch->mY;
        work->mFlags = work->mFlags | COAT_FOODS_DRAGGING;
        SetYajiState(YAJI_STATE_HIDE2);
        return;
    }
    flags = work->mFlags;
    dragging = flags & COAT_FOODS_DRAGGING;
    if (dragging == 0) {
        return;
    }
    if (touch->mTouch != 1) {
        work->mFlags = flags & (0xffff & ~COAT_FOODS_DRAGGING);
        SetYajiState(YAJI_STATE_START_BLINK);
        return;
    }
    yDiff = touch->mY - 0x87;
    yShort = yDiff;
    xDiff = touch->mX - 0xbe;
    xShort = xDiff;
    if (xShort * xShort + yShort * yShort >= 0x510) {
        return;
    }
    dragAngle = FX_Atan2Idx(xDiff, yDiff);
    for (sector = 0; sector < 0x20; sector++) {
        if (sector * 0xffff / 0x20 <= dragAngle && dragAngle <= (sector + 1) * 0xffff / 0x20) {
            index = sector;
            break;
        }
    }
    direction = work->mRollDirection;
    if (direction == -1) {
        if ((index < 8 && work->mPrevSector > 0x18) || (temp = work->mPrevSector) < index) {
            temp = 0;
            work->mRollDirection = temp;
        } else if ((index > 0x18 && temp < 8) || temp > index) {
            temp = 1;
            work->mRollDirection = temp;
        }
    } else if (direction == 0) {
        if ((index < 8 && work->mPrevSector > 0x18) || (temp = work->mPrevSector) < index) {
            if (work->mSpinSpeed == 0) {
                work->mSpinSpeed = 1;
            }
            if (index < 8 && work->mPrevSector > 0x18) {
                work->mWrapped = 1;
            }
            temp = work->mWrapped;
            if (temp == 1 && (temp = work->mHalfTurnSector) < index) {
                PlaySoundEffect(0x3c);
                work->mSpinSpeed = work->mSpinSpeed + 1;
                work->mRollCount = work->mRollCount + 1;
                turns = work->mRollCount;
                if (turns % 2 == 0) {
                    SetPictureCell(gCoatFoodsPictures[work->mPieceIndex + 6], turns / 2 + 1);
                }
                if (work->mRollCount >= 6) {
                    work->mRollCount = 0;
                    work->mState = COAT_FOODS_STATE_PICK_CIRCLED;
                    SetYajiState(YAJI_STATE_HIDE2);
                    SetPictureCell(gCoatFoodsPictures[0x12], 8);
                    PlacePicture(gCoatFoodsPictures[0x12], 0xbe, 0x50, 1);
                }
                temp = 0;
                work->mWrapped = temp;
            }
        } else if ((index > 0x18 && temp < 8) || temp > index) {
            lowered = work->mSpinSpeed - 2;
            if (lowered >= 0) {
                loweredSpeed = lowered;
            } else {
                loweredSpeed = 0;
            }
            work->mSpinSpeed = loweredSpeed;
            work->mRollDirection = -1;
            temp = 0;
            work->mWrapped = temp;
        }
    } else if ((index > 0x18 && work->mPrevSector < 8) || (temp = work->mPrevSector) > index) {
        if (work->mSpinSpeed == 0) {
            work->mSpinSpeed = -1;
        }
        if (index > 0x18 && work->mPrevSector < 8) {
            work->mWrapped = 1;
        }
        temp = work->mWrapped;
        if (temp == 1 && (temp = work->mHalfTurnSector) > index) {
            PlaySoundEffect(0x3c);
            work->mSpinSpeed = work->mSpinSpeed - 1;
            work->mRollCount = work->mRollCount + 1;
            count = work->mRollCount;
            if (count % 2 == 0) {
                SetPictureCell(gCoatFoodsPictures[work->mPieceIndex + 6], count / 2 + 1);
            }
            if (work->mRollCount >= 6) {
                work->mRollCount = 0;
                work->mState = COAT_FOODS_STATE_PICK_CIRCLED;
                SetYajiState(YAJI_STATE_HIDE2);
                SetPictureCell(gCoatFoodsPictures[0x12], 8);
                PlacePicture(gCoatFoodsPictures[0x12], 0xbe, 0x50, 1);
            }
            temp = 0;
            work->mWrapped = temp;
        }
    } else if ((index < 8 && temp > 0x18) || temp < index) {
        raised = work->mSpinSpeed + 2;
        if (raised <= 0) {
            raisedSpeed = raised;
        } else {
            raisedSpeed = 0;
        }
        work->mSpinSpeed = raisedSpeed;
        work->mRollDirection = -1;
        temp = 0;
        work->mWrapped = temp;
    }
    work->mPrevSector = index;
}

static inline s32 CoatFoodsAbs(s32 value) {
    return value < 0 ? -value : value;
}

static inline u16 CoatFoodsSubAngle(u16 angle, s16 amount) {
    return angle - amount >= 0 ? (u16) (angle - amount) : (u16) (0xffff - angle);
}

static inline u16 CoatFoodsAddAngle(s32 angle, s32 amount) {
    return angle + amount <= 0xffff ? (u16) (angle + amount) : (u16) (angle + amount - 0xffff);
}

void CoatFoodsUpdateSpin(void) {
    struct CoatFoodsWork *work;
    s16 index;
    s16 amount;
    struct Picture *picture;
    struct Picture *piece;

    work = GetCurrentTask();
    index = work->mPieceIndex + 6;
    if (work->mSpinSpeed > 0) {
        work->mAngleIncreasing = 0;
    } else {
        work->mAngleIncreasing = 1;
    }
    if (CoatFoodsAbs(work->mSpinSpeed) > 0) {
        amount = (CoatFoodsAbs(work->mSpinSpeed) + 1) * 0x64;
        if (work->mAngleIncreasing == 0) {
            picture = gCoatFoodsPictures[10];
            picture->mAngle = CoatFoodsSubAngle(picture->mAngle, amount);
            amount = (CoatFoodsAbs(work->mSpinSpeed) + 1) * 0xc8;
            piece = gCoatFoodsPictures[index];
            if (piece->mX == 0xbe && piece->mY == 0x87) {
                piece->mAngle = CoatFoodsSubAngle(piece->mAngle, amount);
            }
        } else {
            picture = gCoatFoodsPictures[10];
            picture->mAngle = CoatFoodsAddAngle(picture->mAngle, amount);
            amount = (CoatFoodsAbs(work->mSpinSpeed) + 1) * 0xc8;
            piece = gCoatFoodsPictures[index];
            if (piece->mX == 0xbe && piece->mY == 0x87) {
                piece->mAngle = CoatFoodsAddAngle(amount, piece->mAngle);
            }
        }
    }
    work->mSpinFrames++;
    if (work->mSpinFrames < 0x32) {
        return;
    }
    if (work->mSpinSpeed != 0) {
        work->mSpinSpeed += work->mSpinSpeed > 0 ? -1 : 1;
    }
    work->mSpinFrames = 0;
}

void CoatFoodsGrowPicture(void) {
    struct CoatFoodsGrowWork *work;
    struct Picture *picture;
    struct Picture *second;
    struct Picture *third;

    work = GetCurrentTask();
    picture = gCoatFoodsPictures[work->mPieceIndex + 0xb];
    picture->mScaleX = picture->mScaleX + 0xc8;
    second = gCoatFoodsPictures[work->mPieceIndex + 0xb];
    second->mScaleY = second->mScaleY + 0xc8;
    third = gCoatFoodsPictures[work->mPieceIndex + 0xb];
    if (third->mScaleX < 0x1000) {
        return;
    }
    third->mScaleX = 0x1000;
    gCoatFoodsPictures[work->mPieceIndex + 0xb]->mScaleY = 0x1000;
    work->mRemoveRequested = TRUE;
}

void CoatFoodsWaitEnd(void) {
    struct CoatFoodsWork *task;

    task = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    task->mRemoveRequested = TRUE;
}
