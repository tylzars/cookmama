#include "steps/beat_egg.h"
#include "fixed_arctangent.h"
#include "steps/separate_yolk.h"
#include "file_path_and_open_close_commands.h"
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
#include "steps/tenderize.h"
#include "steps/melt_butter.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "steps/peel_egg.h"
#include "steps/place_on_stick.h"
#include "system/touch.h"
#include "registers.h"
#include "steps/separate_sprouts.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "steps/slice_up.h"
#include "widgets/piece_counter.h"
#include "steps/pour_pot.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"

// 0: Sp00
// 1: Ksp01
// 2: MainFont
// 3: Font
struct PictureFiles gBeatEggFiles[4];

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s32 gBeatEggUnused2;

struct BeatEggPiece gBeatEggPieces[4];

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s32 gBeatEggUnused1[8];

struct Picture *gBeatEggSprites[0x2b];

void BeatEggInit(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    BeatEggLoadScreen();
    BeatEggLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    LoadYaji();
    RequestNextScene(NULL);
    AddTask(BeatEggStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = BeatEggExit;
    SetDisplaysOn(TRUE);
}

void BeatEggExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x2b; i++) {
        gBeatEggSprites[i] = NULL;
    }
    BeatEggRelease();
}

s32 BeatEggLoadScreen(void) {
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
    LoadPaletteRange(0, 1, 5, 8, "data/com/bg/MG_bg02_a00b.NCLR");
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void BeatEggLoad(void) {
    void *work = GetCurrentTask();
    struct PictureFileNames pictureNames[4] = {
        {{0, 0, "data/tonaki/obj/MG022_sp00.NCBR", "data/tonaki/obj/MG022_sp00.NCER", "data/tonaki/obj/MG022_sp00.NANR",
          "data/tonaki/obj/MG022_sp00.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", 0, "data/com/obj/MG_a_ksp01.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    LoadPictureFiles(&pictureNames[0], &gBeatEggFiles[0]);
    LoadPictureFiles(&pictureNames[1], &gBeatEggFiles[1]);
    LoadPictureFiles(&pictureNames[2], &gBeatEggFiles[2]);
    LoadPictureFiles(&pictureNames[3], &gBeatEggFiles[3]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void BeatEggRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gBeatEggFiles[0];
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void BeatEggStart(void) {
    struct BeatEggWork *work;

    work = GetCurrentTask();
    work->mSplashCount = 0;
    work->mSplashRadius = 0x28;
    BeatEggPrintTitle();
    BeatEggCreatePictures();
    work->mClockFrameCount = 0x2bc;
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(work->mClockFrameCount);
    work->mDirection = -1;
    work->mPlayFrames = 0;
    work->mTurnCount = 0;
    work->mFlags = 0;
    work->mTurnSpeed = 0;
    work->mWrapped = FALSE;
    work->mUpdateCallback = BeatEggWaitStart;
}

void BeatEggWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateCallback = BeatEggPlay;
}

s32 BeatEggPrintTitle(void) {
    return PrintStepTitle(&gBeatEggFiles[3]);
}

static inline u16 BeatEggRandomBelow(u16 limit) {
    struct RandomState *random;

    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    if (limit == 0) {
        return random->mValue >> 0x10;
    }
    return ((random->mValue >> 0x10) * limit) >> 0x10;
}

void BeatEggCreatePictures(void) {
    s32 i;

    GetCurrentTask();
    gBeatEggSprites[0] =
        CreatePicture(PICTURE_KIND_3D_CELL, &gBeatEggFiles[0], 3, -1, PICTURE_ROTATED | PICTURE_SUB_OBJ_MODE);
    PlacePicture(gBeatEggSprites[0], 0x82, 0x50, 0xc);
    gBeatEggSprites[0]->mAlpha = 0;
    gBeatEggSprites[1] = CreatePicture(PICTURE_KIND_3D_CELL, &gBeatEggFiles[0], 4, -1, PICTURE_ROTATED);
    PlacePicture(gBeatEggSprites[1], 0x82, 0x50, 0x23);
    for (i = 0; i <= 0x28; i++) {
        gBeatEggSprites[i + 2] = CreatePicture(PICTURE_KIND_3D_CELL, &gBeatEggFiles[0], -1, 0, 0);
        gBeatEggSprites[i + 2]->mPriority = 0xb;
        SetPictureAnim(gBeatEggSprites[i + 2], BeatEggRandomBelow(2));
        gBeatEggSprites[i + 2]->mX = -0x14;
    }
    gBeatEggSprites[0x2a] = CreatePicture(PICTURE_KIND_3D_CELL, &gBeatEggFiles[1], 0, -1, 0);
    PlacePicture(gBeatEggSprites[0x2a], 0x82, 0x50, gBeatEggSprites[1]->mPriority + 1);
    for (i = 0; i < 4; i++) {
        gBeatEggPieces[i].mSprite = CreatePicture(PICTURE_KIND_3D_CELL, &gBeatEggFiles[0], 0, -1, 0);
        gBeatEggPieces[i].mRadius = 0x14;
        gBeatEggPieces[i].mAngle = i * 0xffff / 4;
        gBeatEggPieces[i].mSprite->mX = gBeatEggPieces[i].mRadius * FX_CosIdx(gBeatEggPieces[i].mAngle) / 0x1000 + 0x82;
        gBeatEggPieces[i].mSprite->mY = gBeatEggPieces[i].mRadius * FX_SinIdx(gBeatEggPieces[i].mAngle) / 0x1000 + 0x50;
        gBeatEggPieces[i].mSprite->mPriority = i * 5 + 0xf;
    }
    ShowYaji(0x80, 0x51, 4, -1);
}

#define BEAT_EGG_DRAGGING 1
#define BEAT_EGG_ENDED 2
#define BEAT_EGG_PIECES_GONE 0x10

static inline u16 SubtractBeatEggAngle(u16 angle, s16 step) {
    s32 difference;

    difference = angle - step;
    return difference >= 0 ? (u16) difference : (u16) (0xffff - angle);
}

static inline u16 WrapBeatEggAngle(s32 angle) {
    return angle <= 0xffff ? (u16) angle : (u16) (angle - 0xffff);
}

static inline void PlaceBeatEggPiece(s16 index) {
    gBeatEggPieces[index].mSprite->mX =
        gBeatEggPieces[index].mRadius * FX_CosIdx(gBeatEggPieces[index].mAngle) / 0x1000 + 0x82;
    gBeatEggPieces[index].mSprite->mY =
        gBeatEggPieces[index].mRadius * FX_SinIdx(gBeatEggPieces[index].mAngle) / 0x1000 + 0x50;
}

void BeatEggPlay(void) {
    struct BeatEggWork *work;
    struct TouchState *touch;
    s32 sector;
    s32 turned;
    BOOL moving;
    s32 value;
    s32 angle;
    s16 i;
    s16 j;
    s16 step;

    work = GetCurrentTask();
    touch = GetTouch();
    turned = 0;
    moving = FALSE;
    if (GetClockState() == CLOCK_TIME_UP || (work->mTurnCount >= 0x1f && work->mSplashCount == 0) ||
        work->mSplashCount >= 0x28) {
        if (work->mSplashCount >= 0x28) {
            value = STEP_RESULT_POOR;
        } else if (work->mTurnCount >= 0x1f && work->mSplashCount == 0) {
            value = STEP_RESULT_GOOD;
        } else if (work->mTurnCount >= 0x14) {
            value = STEP_RESULT_FAIR;
        } else {
            value = STEP_RESULT_POOR;
        }
        work->mFlags |= BEAT_EGG_ENDED;
        RecordStepResultWrapper(value);
        SetClockState(CLOCK_STOPPED);
        work->mUpdateCallback = BeatEggWaitEnd;
        return;
    }
    if (IsPicturePressed(gBeatEggSprites[0x2a], 0) != 0) {
        angle = FX_Atan2Idx(touch->mX - 0x82, touch->mY - 0x50);
        for (i = 0; i < 0x20; i++) {
            if (i * 0xffff / 0x20 <= angle && angle <= (i + 1) * 0xffff / 0x20) {
                work->mPrevSector = i;
                work->mHalfTurnSector = 0x10;
                break;
            }
        }
        work->mPressX = touch->mX;
        work->mPressY = touch->mY;
        work->mFlags |= BEAT_EGG_DRAGGING;
        SetYajiState(YAJI_STATE_HIDE2);
    }
    if ((work->mFlags & BEAT_EGG_DRAGGING) != 0) {
        if (touch->mTouch != 1) {
            SetYajiState(YAJI_STATE_START_BLINK);
            work->mFlags &= (0xffff & ~BEAT_EGG_DRAGGING);
            work->mDirection = -1;
            return;
        }
        angle = FX_Atan2Idx(touch->mX - 0x82, touch->mY - 0x50);
        for (i = 0; i < 0x20; i++) {
            if (i * 0xffff / 0x20 <= angle && angle <= (i + 1) * 0xffff / 0x20) {
                sector = i;
                break;
            }
        }
        if (work->mDirection == -1) {
            if ((sector < 8 && work->mPrevSector > 0x18) || work->mPrevSector < sector) {
                work->mDirection = 0;
            } else if ((sector > 0x18 && work->mPrevSector < 8) || work->mPrevSector > sector) {
                work->mDirection = 1;
            }
        } else if (work->mDirection == 0) {
            if ((sector < 8 && work->mPrevSector > 0x18) || work->mPrevSector < sector) {
                moving = TRUE;
                if (work->mTurnSpeed == 0) {
                    work->mTurnSpeed = 1;
                }
                if (sector < 8 && work->mPrevSector > 0x18) {
                    work->mWrapped = TRUE;
                }
                if (work->mWrapped == TRUE && work->mHalfTurnSector < sector) {
                    turned = 1;
                    work->mTurnSpeed++;
                    work->mWrapped = FALSE;
                }
            } else if ((sector > 0x18 && work->mPrevSector < 8) || work->mPrevSector > sector) {
                work->mDirection = -1;
                work->mWrapped = FALSE;
            }
        } else if ((sector > 0x18 && work->mPrevSector < 8) || work->mPrevSector > sector) {
            moving = TRUE;
            if (work->mTurnSpeed == 0) {
                work->mTurnSpeed = -1;
            }
            if (sector > 0x18 && work->mPrevSector < 8) {
                work->mWrapped = TRUE;
            }
            if (work->mWrapped == TRUE && work->mHalfTurnSector > sector) {
                turned = 1;
                work->mTurnSpeed--;
                work->mWrapped = FALSE;
            }
        } else if ((sector < 8 && work->mPrevSector > 0x18) || work->mPrevSector < sector) {
            work->mDirection = -1;
            work->mWrapped = FALSE;
        }
        work->mPrevSector = sector;
        if (turned == 1) {
            if (work->mTurnCount < 0x1f) {
                work->mTurnCount++;
            }
            turned = work->mTurnCount * 0x1f / 0x1f;
            PlaySoundEffect(0x3c);
            gBeatEggSprites[0]->mAlpha = turned;
            if (work->mTurnCount < 0x1f && work->mTurnCount % 0xf == 0 && gBeatEggSprites[0]->mAlpha < 0x19) {
                for (j = 0; j < 4; j++) {
                    SetPictureCell(gBeatEggPieces[j].mSprite, work->mTurnCount / 0xf);
                    if (gBeatEggSprites[0]->mAlpha >= 0x19) {
                        gBeatEggPieces[j].mSprite->mX = -0x32;
                    }
                }
                if (gBeatEggSprites[0]->mAlpha >= 0x19) {
                    work->mFlags |= BEAT_EGG_PIECES_GONE;
                }
            }
        }
    }
    if (work->mTurnSpeed > 0) {
        work->mAngleIncreasing = FALSE;
    } else {
        work->mAngleIncreasing = TRUE;
    }
    if (ABS(work->mTurnSpeed) > 0) {
        step = (ABS(work->mTurnSpeed) + 1) * 0x64;
        if (work->mAngleIncreasing == FALSE) {
            gBeatEggSprites[0]->mAngle = SubtractBeatEggAngle(gBeatEggSprites[0]->mAngle, step);
            gBeatEggSprites[1]->mAngle = SubtractBeatEggAngle(gBeatEggSprites[1]->mAngle, step);
            if ((work->mFlags & BEAT_EGG_PIECES_GONE) == 0) {
                step = (ABS(work->mTurnSpeed) + 1) * 0xc8;
                for (j = 0; j < 4; j++) {
                    gBeatEggPieces[j].mAngle = SubtractBeatEggAngle(gBeatEggPieces[j].mAngle, step);
                    PlaceBeatEggPiece(j);
                }
            }
        } else {
            gBeatEggSprites[0]->mAngle = WrapBeatEggAngle(gBeatEggSprites[0]->mAngle + step);
            gBeatEggSprites[1]->mAngle = WrapBeatEggAngle(gBeatEggSprites[1]->mAngle + step);
            if ((work->mFlags & BEAT_EGG_PIECES_GONE) == 0) {
                step = (ABS(work->mTurnSpeed) + 1) * 0xc8;
                for (j = 0; j < 4; j++) {
                    gBeatEggPieces[j].mAngle = WrapBeatEggAngle(step + gBeatEggPieces[j].mAngle);
                    PlaceBeatEggPiece(j);
                }
            }
        }
    }
    work->mPlayFrames++;
    value = 0xa - (ABS(work->mTurnSpeed) - 0xf);
    if (value < 1) {
        value = 1;
    }
    if (ABS(work->mTurnSpeed) >= 0xf && work->mPlayFrames % value == 0 && work->mSplashCount < 0x28) {
        BeatEggAddSplash(work->mSplashCount + 2);
        work->mSplashCount++;
    }
    if (ABS(work->mTurnSpeed) < 0xf && work->mPlayFrames % 0xa == 0 && work->mSplashCount > 0) {
        work->mSplashCount--;
        gBeatEggSprites[work->mSplashCount + 2]->mX = -0x32;
    }
    if (work->mPlayFrames % 0x19 == 0 && moving == 0 && work->mTurnSpeed != 0) {
        work->mTurnSpeed += work->mTurnSpeed > 0 ? -1 : 1;
    }
}

void BeatEggAddSplash(s32 slot) {
    struct BeatEggWork *work;
    struct RandomState *randomX;
    struct RandomState *randomY;
    struct Picture *splash;
    s16 deltaY;
    s16 deltaX;
    struct RandomState *randomAnim;

    work = GetCurrentTask();
    do {
        randomX = GetRandomState();
        randomX->mValue = randomX->mMultiplier * randomX->mValue + randomX->mIncrement;
        gBeatEggSprites[slot]->mX = (u16) ((u32) ((randomX->mValue >> 0x10) * 0x8c) >> 0x10) + 0x3c;
        randomY = GetRandomState();
        randomY->mValue = randomY->mMultiplier * randomY->mValue + randomY->mIncrement;
        gBeatEggSprites[slot]->mY = (u16) ((u32) ((randomY->mValue >> 0x10) * 0x8c) >> 0x10) + 0xa;
        splash = gBeatEggSprites[slot];
        deltaX = splash->mX - 0x82;
        deltaY = splash->mY - 0x50;
    } while (deltaX * deltaX + deltaY * deltaY > work->mSplashRadius * work->mSplashRadius);
    randomAnim = GetRandomState();
    randomAnim->mValue = randomAnim->mMultiplier * randomAnim->mValue + randomAnim->mIncrement;
    SetPictureAnim(gBeatEggSprites[slot], (u16) ((u32) ((randomAnim->mValue >> 0x10) * 2) >> 0x10));
    PlaySoundEffect(0x67);
}

void BeatEggWaitEnd(void) {
    struct BeatEggWork *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}
