#include "steps/separate_sprouts.h"
#include "file_path_and_open_close_commands.h"
#include "menu/title_menu_and_step_intro.h"
#include "graphics/picture.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "system/touch.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "fixed_arctangent.h"
#include "menu/result.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "graphics/text.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "registers.h"

// The files of each element:
// 0: MG041_sp00
// 1: MG041_sp10
// 2: the font
struct PictureFiles gSeparateSproutsFiles[3];

s32 gSeparateSproutsCounts[3] = {7, 0xc, 0x12};
void (*gSeparateSproutsNextScene)();
s32 gSeparateSproutsRemaining;
s32 gSeparateSproutsDoneCount;
s32 gSeparateSproutsCount;

void SeparateSproutsInit(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    gSeparateSproutsNextScene = NULL;
    SeparateSproutsInitDisplay();
    SeparateSproutsLoadBg();
    SeparateSproutsLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(AdvanceSeparateSprouts, 0x10);
    task->mUpdateCallback = SeparateSproutsUpdate;
    task->mExitCallback = SeparateSproutsExit;
    SetDisplaysOn(TRUE);
}

void SeparateSproutsUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gSeparateSproutsNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
    }
}

void SeparateSproutsExit(void) {
    s32 fileIndex;
    struct PictureFiles *files;

    DeleteAllTexts();
    FreeAllPictures();
    FreeAllShapes();
    files = gSeparateSproutsFiles;
    fileIndex = 0;
    do {
        ReleasePictureFiles(files);
        fileIndex++;
        files++;
    } while (fileIndex < 3);
}

s32 SeparateSproutsInitDisplay(void) {
    s32 power;

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                     (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 4, 0, 0);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void SeparateSproutsLoadBg(void) {
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/tonaki/bg/MG_bg54_a00b.NCGR", 0, "data/tonaki/bg/MG_bg54_a00b.NSCR"}, 0, 1, 4},
    };

    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 8, "data/tonaki/bg/MG_bg54_a00b.NCLR");
    LoadCookUBackgrounds();
}

void SeparateSproutsLoad(void) {
    s32 fileIndex;
    struct PictureFileNames fileNames[3] = {
        {{0, 0, "data/is/game/obj/MG041_sp00.NCBR", "data/is/game/obj/MG041_sp00.NCER",
          "data/is/game/obj/MG041_sp00.NANR", "data/is/game/obj/MG041_sp00.NCLR"}},
        {{0, 0, "data/is/game/obj/MG041_sp10.NCBR", "data/is/game/obj/MG041_sp10.NCER", 0,
          "data/is/game/obj/MG041_sp10.NCLR"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    CreateCookUPictures(0);
    for (fileIndex = 0; fileIndex < 3; fileIndex++) {
        LoadPictureFiles(&fileNames[fileIndex], &gSeparateSproutsFiles[fileIndex]);
    }
    LoadFontPalette(3);
}

void AdvanceSeparateSprouts(void) {
    struct TitleMenuWork *work;
    s32 state;
    s32 done;
    s32 total;
    s32 result;
    s32 percent;

    GetPressedTouch();
    work = GetCurrentTask();
    GetCooking();
    state = work->mState;
    switch (state) {
        case SEPARATE_SPROUTS_STATE_SETUP:
            NopSeparateSprouts(work);
            PrintStepTitle(&gSeparateSproutsFiles[2]);
            AddSeparateSproutsTasks();
            AddTask(InitClock, 0x15);
            SetClockFrameCount(0x438);
            work->mState = work->mState + 1;
            break;
        case SEPARATE_SPROUTS_STATE_INTRO:
            if (IsIntroPlaying() != 0) {
                return;
            }
            SetClockState(CLOCK_RUNNING);
            work->mState = work->mState + 1;
            break;
        case SEPARATE_SPROUTS_STATE_PLAY:
            if (gSeparateSproutsRemaining != 0 && GetClockState() != CLOCK_TIME_UP) {
                return;
            }
            SetClockState(CLOCK_STOPPED);
            work->mState = work->mState + 1;
            break;
        case SEPARATE_SPROUTS_STATE_GRADE:
            SetClockState(CLOCK_STOPPED);
            done = gSeparateSproutsDoneCount;
            total = gSeparateSproutsCount;
            result = STEP_RESULT_GOOD;
            percent = done * 0x64 / total;
            if (percent < 0x32) {
                result = STEP_RESULT_POOR;
            } else if (percent < 0x50) {
                result = STEP_RESULT_FAIR;
            } else if (done != total) {
                result = STEP_RESULT_FAIR;
            }
            RecordStepResult(result);
            work->mState = work->mState + 1;
            break;
        case SEPARATE_SPROUTS_STATE_WAIT_END:
            if (GetStepStatus() == STEP_STATUS_DONE) {
                gSeparateSproutsNextScene = AdvanceCooking;
                work->mState = SEPARATE_SPROUTS_STATE_DONE;
            }
            break;
    }
}

void NopSeparateSprouts(void) {}

void AddSeparateSproutsTasks(void) {
    s32 i;
    struct CookingState *cooking;
    s32 count;
    struct SeparateSproutsItemWork *item;

    cooking = GetCooking();
    gSeparateSproutsDoneCount = 0;
    count = gSeparateSproutsCounts[cooking->mStepVariant];
    gSeparateSproutsRemaining = count;
    gSeparateSproutsCount = count;
    for (i = 0; i < gSeparateSproutsRemaining; i++) {
        item = (struct SeparateSproutsItemWork *) AddTask(AdvanceSeparateSproutsItem, 0x10);
        item->mIndex = i;
        item->mCount = gSeparateSproutsRemaining;
    }
    AddTask(AdvanceSeparateSproutsHint, 0x10);
}

void AdvanceSeparateSproutsHint(void) {
    struct TouchState *touch;
    struct SeparateSproutsHintWork *work;
    s32 state;
    s32 swingUp;
    s32 swingDown;

    touch = GetTouch();
    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case 0:
            work->mSwingPicture =
                CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateSproutsFiles[1], 0xc, -1, PICTURE_ROTATED);
            PlacePicture(work->mSwingPicture, 0x80, 0x68, 9);
            work->mBlinkPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateSproutsFiles[1], 0xd, -1, 0);
            PlacePicture(work->mBlinkPicture, 0x80, 0x68, 9);
            work->mState = work->mState + 1;
            break;
        case 1:
            if (work->mSwingingForward != 0) {
                work->mSwing = work->mSwing + 1;
                swingUp = work->mSwing;
                work->mSwing = swingUp + 1;
                if (swingUp > 0x20) {
                    work->mSwing = 0x20;
                    work->mSwingingForward = FALSE;
                } else {
                    work->mSwingAngle = work->mSwing * 0xb6;
                }
            } else {
                work->mSwing = work->mSwing - 1;
                swingDown = work->mSwing;
                work->mSwing = swingDown - 1;
                if (swingDown < -0x20) {
                    work->mSwing = -0x20;
                    work->mSwingingForward = TRUE;
                } else {
                    work->mSwingAngle = work->mSwing * 0xb6;
                }
            }
            work->mSwingPicture->mAngle = work->mSwingAngle;
            if (work->mBlinkRising != 0) {
                work->mBlinkAlpha = work->mBlinkAlpha + 1;
                if (work->mBlinkAlpha > 0x1f) {
                    work->mBlinkAlpha = 0x1f;
                    work->mBlinkRising = FALSE;
                }
            } else {
                work->mBlinkAlpha = work->mBlinkAlpha - 1;
                if (work->mBlinkAlpha < 0) {
                    work->mBlinkAlpha = 0;
                    work->mBlinkRising = TRUE;
                }
            }
            if (touch->mTouch == 1 && work->mFading == 0) {
                work->mFadeAlpha = 0x1f;
                work->mFading = TRUE;
            }
            if (work->mFading != 0) {
                work->mFadeAlpha = work->mFadeAlpha - 1;
                if (work->mFadeAlpha <= 0) {
                    work->mState = work->mState + 1;
                }
                SetPictureAlpha(work->mSwingPicture, work->mFadeAlpha);
                SetPictureAlpha(work->mBlinkPicture, work->mFadeAlpha);
                return;
            }
            SetPictureAlpha(work->mBlinkPicture, work->mBlinkAlpha);
            break;
    }
}

void AdvanceSeparateSproutsItem(void) {
    struct RandomState *random;
    u16 roll;
    s32 cell;
    s32 touchX;
    s32 moveX;
    s32 touchY;
    s32 moveY;
    s32 oldAngle;
    s32 aimAngle;
    struct Picture *picture;
    u16 angle;
    s32 turn;
    s32 rest;
    s32 sum;
    struct TouchState *touch;
    struct SeparateSproutsItemWork *work;

    touch = GetTouch();
    GetCooking();
    work = GetCurrentTask();
    switch (work->mState) {
        case SEPARATE_SPROUTS_ITEM_SETUP:
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            roll = (u32) ((random->mValue >> 0x10) * 0x64) >> 0x10;
            cell = roll % 2 != 0 ? 3 : 8;
            work->mSproutPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateSproutsFiles[1], (u16) cell, -1, 0);
            PlacePicture(work->mSproutPicture, (s16) GetSeparateSproutsItemX(work), 0x60, 0xa);
            work->mRootPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateSproutsFiles[1],
                                               work->mSproutPicture->mImageIndex + 1, -1, 0x82);
            PlacePicture(work->mRootPicture, (s16) GetSeparateSproutsItemX(work), 0x60, 0xa);
            work->mState = work->mState + 1;
            break;
        case SEPARATE_SPROUTS_ITEM_INTRO:
            if (IsIntroPlaying() == 0) {
                work->mState = SEPARATE_SPROUTS_ITEM_WAIT_GRAB;
            }
            break;
        case SEPARATE_SPROUTS_ITEM_PULLED_OFF:
            work->mStateFrames = work->mStateFrames + 1;
            work->mRootPicture->mY += work->mStateFrames;
            if (work->mRootPicture->mY < 0x6a) {
                return;
            }
            work->mState = SEPARATE_SPROUTS_ITEM_DONE;
            work->mStateFrames = 0;
            gSeparateSproutsRemaining = gSeparateSproutsRemaining - 1;
            break;
        case SEPARATE_SPROUTS_ITEM_WAIT_GRAB:
            if (IsPicturePressed(work->mRootPicture, 0) != 0) {
                work->mPivotX = work->mRootPicture->mX;
                work->mPivotY = work->mRootPicture->mY;
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
                work->mProgressFrames = 0;
                work->mState = work->mState + 1;
                return;
            }
            if (GetClockState() == CLOCK_TIME_UP) {
                work->mState = SEPARATE_SPROUTS_ITEM_DONE;
            }
            break;
        case SEPARATE_SPROUTS_ITEM_PULL:
            if (GetClockState() != CLOCK_RUNNING) {
                work->mState = SEPARATE_SPROUTS_ITEM_DONE;
                return;
            }
            if (touch->mTouch == 1) {
                touchX = touch->mX;
                moveX = touchX - work->mPrevTouchX;
                if (moveX < 0) {
                    moveX = -moveX;
                }
                if (moveX >= 0x14) {
                    return;
                }
                touchY = touch->mY;
                moveY = touchY - work->mPrevTouchY;
                if (moveY < 0) {
                    moveY = -moveY;
                }
                if (moveY >= 0x14) {
                    return;
                }
                oldAngle = work->mRootPicture->mAngle;
                aimAngle = (u16) (FX_Atan2Idx(touchY - work->mPivotY, touchX - work->mPivotX) - 0x4000);
                if (touch->mY - work->mPrevTouchY > 0xe) {
                    work->mHardPullCount = work->mHardPullCount + 1;
                }
                if (aimAngle <= 0x4000 || aimAngle >= 0xc000) {
                    picture = work->mRootPicture;
                    angle = picture->mAngle;
                    turn = angle - aimAngle;
                    if ((turn < 0 ? -turn : turn) > 0x800) {
                        if ((turn < 0 ? -turn : turn) > 0x8000) {
                            if (angle < aimAngle) {
                                rest = 0x10000 - aimAngle;
                                sum = rest + angle;
                                if (sum > 0x1000) {
                                    picture->mAngle = 0x10000 - (sum - 0x1000);
                                } else {
                                    picture->mAngle = 0x10000 - rest;
                                }
                            } else {
                                picture->mAngle = aimAngle;
                            }
                        } else if (angle > aimAngle) {
                            work->mRootPicture->mAngle -= 0x800;
                        } else {
                            work->mRootPicture->mAngle += 0x800;
                        }
                    } else {
                        if ((turn < 0 ? -turn : turn) > 0x400) {
                            picture->mAngle = aimAngle;
                        }
                    }
                }
                if (work->mRootPicture->mAngle != oldAngle || work->mHardPullCount != 0) {
                    work->mStateFrames = work->mStateFrames + 1;
                    if (work->mStateFrames > 0xa) {
                        PlaySoundEffect(0x73);
                        work->mStateFrames = 0;
                    }
                    work->mProgressFrames = work->mProgressFrames + 1;
                    if (work->mProgressFrames > 0x3c || (work->mHardPullCount == 1 && work->mProgressFrames > 0x28)) {
                        work->mState = SEPARATE_SPROUTS_ITEM_PULLED_OFF;
                        work->mOutcomePicture =
                            CreatePicture(PICTURE_KIND_3D_CELL, gSeparateSproutsFiles, -1, 0, PICTURE_FREE_AT_END);
                        PlacePicture(work->mOutcomePicture, work->mRootPicture->mX, 0x60, 0xa);
                        PlaySoundEffect(0x74);
                        gSeparateSproutsDoneCount = gSeparateSproutsDoneCount + 1;
                    } else if (work->mHardPullCount > 2) {
                        work->mState = SEPARATE_SPROUTS_ITEM_PULLED_OFF;
                        work->mSproutPicture->mImageIndex += 2;
                        work->mRootPicture->mImageIndex += 2;
                        work->mOutcomePicture =
                            CreatePicture(PICTURE_KIND_3D_CELL, gSeparateSproutsFiles, -1, 1, PICTURE_FREE_AT_END);
                        PlacePicture(work->mOutcomePicture, work->mRootPicture->mX, 0x60, 0xa);
                        PlaySoundEffect(0x24);
                    }
                }
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
                return;
            }
            work->mStateFrames = 0;
            work->mState = SEPARATE_SPROUTS_ITEM_WAIT_GRAB;
            work->mRootPicture->mAngle = 0;
            break;
    }
}

s32 GetSeparateSproutsItemX(struct SeparateSproutsItemWork *work) {
    s32 count;
    s32 spacing;
    s32 left;

    count = work->mCount;
    spacing = 0xdc / count;
    left = 0x80 - count / 2 * spacing;
    if (count % 2 == 0) {
        left += spacing / 2;
    }
    return left + work->mIndex * spacing;
}
