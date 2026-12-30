#include "steps/remove_tendon.h"
#include "animation_controller_frame_playback.h"
#include "system/main.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "graphics/picture.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "graphics/text.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "system/touch.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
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
#include "steps/tenderize.h"
#include "steps/stew.h"
#include "steps/melt_butter.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "registers.h"

struct RemoveTendonOffset gRemoveTendonOffsets[8] = {{-72, -16}, {-48, -32}, {0, -24}, {0x20, 0x10},
                                                     {0x38, 8},  {-56, 0},   {-8, 8},  {0x18, 8}};
struct RemoveTendonRowValue gRemoveTendonExampleFrameCounts[3] = {{300, 400, 5}, {480, 360, 6}, {600, 320, 8}};
// [0] sp00
// [1] main sp00
// [2] sp10
// [3] main font
// [4] font
struct PictureFiles gRemoveTendonFiles[5];

struct RemoveTendonPictures gRemoveTendonPictures;
struct StageProgress *gRemoveTendonStage;

void RemoveTendonInit(void) {
    struct SceneTask *work;
    struct CookingState *cooking;

    work = GetCurrentTask();
    cooking = GetCooking();
    RemoveTendonLoadScreen();
    RemoveTendonLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    cooking->mHoldIntro = 1;
    AddCommonTasks(TRUE);
    RequestNextScene(NULL);
    AddTask(RemoveTendonStart, 0x10);
    work->mUpdateCallback = UpdateSceneRequest;
    work->mExitCallback = RemoveTendonExit;
    SetDisplaysOn(1);
}

void RemoveTendonExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 2; i++) {
        gRemoveTendonPictures.mPictures[i] = NULL;
    }
    RemoveTendonRelease();
}

s32 RemoveTendonLoadScreen(void) {
    s32 powerControl;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_b00b.NCGR", 0, "data/com/bg/MG_bg01_b00b.NSCR"}, 0, 1, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 8, "data/com/bg/MG_bg01_b00b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                     (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    powerControl = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = powerControl;
    return powerControl;
}

void RemoveTendonLoad(void) {
    s32 variant;
    struct PictureFileNames pictureNames[5] = {
        {{0, 0, "data/tonaki/obj/MG042_sp00.NCBR", "data/tonaki/obj/MG042_sp00.NCER", "data/tonaki/obj/MG042_sp00.NANR",
          "data/tonaki/obj/MG042_sp00.NCLR"}},
        {{1, "data/tonaki/obj/MG042_sp00.NCGR", 0, "data/tonaki/obj/MG042_sp00.NCER", "data/tonaki/obj/MG042_sp00.NANR",
          "data/tonaki/obj/MG042_sp00.NCLR"}},
        {{1, "data/tonaki/obj/MG042_sp10.NCGR", 0, "data/tonaki/obj/MG042_sp10.NCER", 0,
          "data/tonaki/obj/MG042_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    variant = GetCooking()->mStepVariant;
    if (variant >= 2) {
        variant = 1;
    }
    SetPictureFileNumber(&pictureNames[2], 0x18, variant + 0xa);
    LoadPictureFiles(&pictureNames[0], &gRemoveTendonFiles[0]);
    LoadPictureFiles(&pictureNames[2], &gRemoveTendonFiles[2]);
    LoadPictureFiles(&pictureNames[1], &gRemoveTendonFiles[1]);
    LoadPictureFiles(&pictureNames[3], &gRemoveTendonFiles[3]);
    LoadPictureFiles(&pictureNames[4], &gRemoveTendonFiles[4]);
    CreateCookUPictures(0);
    LoadPaletteRange(1, 1, 5, 1, pictureNames[2].mSource.mPaletteName);
    InitBubble(&gRemoveTendonFiles[4]);
    LoadFontPalette(3);
}

void RemoveTendonRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gRemoveTendonFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 5);
}

void RemoveTendonStart(void) {
    struct RemoveTendonWork *work = GetCurrentTask();
    struct CookingState *cooking;
    struct RandomState *random;
    s32 i;
    char *texts[5] = {"Remember!", "Remember!", "Remember!", "Remember!", "Remember!"};

    cooking = GetCooking();
    gRemoveTendonStage = &cooking->mStage;
    gRemoveTendonStage->mStageCount = 3;
    if (cooking->mCookMode != COOK_MODE_SINGLE_STEP) {
        work->mExampleFrameCount = 0x12c;
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        work->mTendonCount = (s16) ((u16) (((random->mValue >> 0x10) * 2) >> 0x10) + 2);
    } else {
        work->mExampleFrameCount = gRemoveTendonExampleFrameCounts[gRemoveTendonStage->mStageIndex].mValue;
        work->mTendonCount = gRemoveTendonExampleFrameCounts[gRemoveTendonStage->mStageIndex].mTendonCount;
    }
    work->mCutCount = 0;
    work->mFlags = 0;
    for (i = 0; i < 8; i++) {
        work->mIsOffsetUsed[i] = FALSE;
    }
    RemoveTendonPrintTitle();
    RemoveTendonCreatePictures();
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_RUNNING);
    SetClockFrameCount(work->mExampleFrameCount);
    ShowBubble(texts[GetLanguage()]);
    work->mUpdateCallback = RemoveTendonWaitExample;
}

void RemoveTendonWaitExample(void) {
    struct RemoveTendonWork *work;
    struct TouchPoint *press;
    struct CookingState *cooking;
    s32 i;

    work = GetCurrentTask();
    press = GetPressedTouch();
    cooking = GetCooking();
    work->mExampleFrames = work->mExampleFrames + 1;
    if ((press->mPressed != 1 || work->mExampleFrames < 6) && work->mExampleFrames < work->mExampleFrameCount) {
        return;
    }
    StopSound(0xe);
    StopSound(0xf);
    StopSound(0x10);
    work->mExampleFrames = 0;
    SetClockState(CLOCK_STOPPED);
    SetClockFrames(0);
    for (i = 0; i < work->mTendonCount; i++) {
        gRemoveTendonTendons[i].mPicture->mAlpha = 0;
    }
    if (cooking->mCookMode != COOK_MODE_SINGLE_STEP) {
        SetClockFrameCount((s16) (work->mTendonCount * 0x5a));
    } else {
        SetClockFrameCount(gRemoveTendonExampleFrameCounts[gRemoveTendonStage->mStageIndex].mClockFrameCount);
    }
    GetCooking()->mHoldIntro = 0;
    work->mUpdateCallback = RemoveTendonWaitStart;
}

void RemoveTendonWaitStart(void) {
    void (**work)();

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    HideBubble();
    SetClockState(CLOCK_RUNNING);
    *work = RemoveTendonPlay;
}

s32 RemoveTendonPrintTitle(void) {
    return PrintStepTitle(&gRemoveTendonFiles[4]);
}

static inline u16 RemoveTendonRandom(u16 bound) {
    struct RandomState *random;

    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    return ((random->mValue >> 0x10) * bound) >> 0x10;
}

void RemoveTendonCreatePictures(void) {
    struct RemoveTendonWork *work;
    u32 winOut;
    s32 i;
    u16 offsetIndex;

    work = GetCurrentTask();
    gRemoveTendonPictures.mPictures[0] = CreatePicture(PICTURE_KIND_MAIN, &gRemoveTendonFiles[2], 0, -1, 0);
    PlacePicture(gRemoveTendonPictures.mPictures[0], 0x80, 0x60, 2);
    gRemoveTendonPictures.mPictures[1] = CreatePicture(PICTURE_KIND_MAIN, &gRemoveTendonFiles[2], 1, -1, 0);
    PlacePicture(gRemoveTendonPictures.mPictures[1], 0x80, 0x60, 0);
    SetPictureWindowMode(gRemoveTendonPictures.mPictures[1]);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_WINDOWS_MASK) | DISPLAY_WINDOW_OBJ;
    winOut = (reg_G2_WINOUT & ~0x3f00) | 0x1700;
    reg_G2_WINOUT = winOut | 0x2000;
    winOut = (reg_G2_WINOUT & ~0x3f) | 0xd;
    reg_G2_WINOUT = winOut | 0x20;
    for (i = 0; i < work->mTendonCount; i++) {
        do {
            offsetIndex = RemoveTendonRandom(8);
        } while (work->mIsOffsetUsed[offsetIndex] == TRUE);
        work->mIsOffsetUsed[offsetIndex] = TRUE;
        gRemoveTendonTendons[i].mIsSideways = RemoveTendonRandom(2);
        gRemoveTendonTendons[i].mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRemoveTendonFiles[0], 0,
                                                         gRemoveTendonTendons[i].mIsSideways + 4, PICTURE_SUB_OBJ_MODE);
        gRemoveTendonTendons[i].mPicture->mX =
            gRemoveTendonPictures.mPictures[0]->mX + gRemoveTendonOffsets[offsetIndex].mX;
        gRemoveTendonTendons[i].mPicture->mX += (s16) RemoveTendonRandom(8);
        gRemoveTendonTendons[i].mPicture->mY =
            gRemoveTendonPictures.mPictures[0]->mY + gRemoveTendonOffsets[offsetIndex].mY;
        gRemoveTendonTendons[i].mPicture->mY += (s16) RemoveTendonRandom(8);
        gRemoveTendonTendons[i].mPicture->mPriority = 2;
        if (gRemoveTendonTendons[i].mIsSideways == TRUE) {
            gRemoveTendonTendons[i].mTop = gRemoveTendonTendons[i].mPicture->mY - 0x14;
            gRemoveTendonTendons[i].mBottom = gRemoveTendonTendons[i].mPicture->mY + 0x14;
            gRemoveTendonTendons[i].mLeft = gRemoveTendonTendons[i].mPicture->mX - 0x20;
            gRemoveTendonTendons[i].mRight = gRemoveTendonTendons[i].mPicture->mX + 0x20;
        } else {
            gRemoveTendonTendons[i].mTop = gRemoveTendonTendons[i].mPicture->mY - 0x20;
            gRemoveTendonTendons[i].mBottom = gRemoveTendonTendons[i].mPicture->mY + 0x20;
            gRemoveTendonTendons[i].mLeft = gRemoveTendonTendons[i].mPicture->mX - 0x14;
            gRemoveTendonTendons[i].mRight = gRemoveTendonTendons[i].mPicture->mX + 0x14;
        }
        gRemoveTendonTendons[i].mFlags = 0;
    }
}

void RemoveTendonPlay(void) {
    struct RemoveTendonWork *work;
    struct TouchState *touch;
    s32 i;

    work = GetCurrentTask();
    touch = GetTouch();
    if ((work->mFlags & REMOVE_TENDON_WAIT_RELEASE) == 0) {
        for (i = 0; i < work->mTendonCount; i++) {
            if ((gRemoveTendonTendons[i].mFlags & REMOVE_TENDON_CUT) == 0) {
                if (gRemoveTendonTendons[i].mIsSideways == FALSE) {
                    if (touch->mTouch == 1 && gRemoveTendonTendons[i].mLeft <= touch->mX &&
                        touch->mX <= gRemoveTendonTendons[i].mRight) {
                        if (touch->mY < gRemoveTendonTendons[i].mTop + 0xa) {
                            gRemoveTendonTendons[i].mFlags |= REMOVE_TENDON_TOP_OR_LEFT_END;
                        }
                        if (touch->mY > gRemoveTendonTendons[i].mBottom - 0xa) {
                            gRemoveTendonTendons[i].mFlags |= REMOVE_TENDON_BOTTOM_OR_RIGHT_END;
                        }
                    } else {
                        if ((gRemoveTendonTendons[i].mFlags & REMOVE_TENDON_TOP_OR_LEFT_END) != 0) {
                            gRemoveTendonTendons[i].mFlags &= (0xffff & ~REMOVE_TENDON_TOP_OR_LEFT_END);
                        }
                        if ((gRemoveTendonTendons[i].mFlags & REMOVE_TENDON_BOTTOM_OR_RIGHT_END) != 0) {
                            gRemoveTendonTendons[i].mFlags &= (0xffff & ~REMOVE_TENDON_BOTTOM_OR_RIGHT_END);
                        }
                    }
                } else {
                    if (touch->mTouch == 1 && gRemoveTendonTendons[i].mTop <= touch->mY &&
                        touch->mY <= gRemoveTendonTendons[i].mBottom) {
                        if (touch->mX < gRemoveTendonTendons[i].mLeft + 0xa) {
                            gRemoveTendonTendons[i].mFlags |= REMOVE_TENDON_TOP_OR_LEFT_END;
                        }
                        if (touch->mX > gRemoveTendonTendons[i].mRight - 0xa) {
                            gRemoveTendonTendons[i].mFlags |= REMOVE_TENDON_BOTTOM_OR_RIGHT_END;
                        }
                    } else {
                        if ((gRemoveTendonTendons[i].mFlags & REMOVE_TENDON_TOP_OR_LEFT_END) != 0) {
                            gRemoveTendonTendons[i].mFlags &= (0xffff & ~REMOVE_TENDON_TOP_OR_LEFT_END);
                        }
                        if ((gRemoveTendonTendons[i].mFlags & REMOVE_TENDON_BOTTOM_OR_RIGHT_END) != 0) {
                            gRemoveTendonTendons[i].mFlags &= (0xffff & ~REMOVE_TENDON_BOTTOM_OR_RIGHT_END);
                        }
                    }
                }
                if ((gRemoveTendonTendons[i].mFlags & REMOVE_TENDON_TOP_OR_LEFT_END) != 0 &&
                    (gRemoveTendonTendons[i].mFlags & REMOVE_TENDON_BOTTOM_OR_RIGHT_END) != 0) {
                    PlaySoundEffect(0x75);
                    if (gRemoveTendonTendons[i].mIsSideways == FALSE) {
                        SetPictureAnim(gRemoveTendonTendons[i].mPicture, 6);
                    } else {
                        SetPictureAnim(gRemoveTendonTendons[i].mPicture, 7);
                    }
                    gRemoveTendonTendons[i].mPicture->mAlpha = 0x1f;
                    gRemoveTendonTendons[i].mFlags |= REMOVE_TENDON_CUT;
                    work->mFlags |= REMOVE_TENDON_WAIT_RELEASE;
                    work->mCutCount++;
                    ((struct RemoveTendonCutWork *) AddTask(RemoveTendonCreateCutPicture, 0x15))->mTendonIndex = i;
                    break;
                }
            }
        }
    } else if (touch->mTouch != 1) {
        work->mFlags &= (0xffff & ~REMOVE_TENDON_WAIT_RELEASE);
    }
    if (work->mCutCount != work->mTendonCount && GetClockState() != CLOCK_TIME_UP) {
        return;
    }
    RemoveTendonSetResult();
}

struct RemoveTendonTendon gRemoveTendonTendons[8];

void RemoveTendonCreateCutPicture(void) {
    struct RemoveTendonCutWork *work;
    struct Picture *picture;
    s16 oldX;
    s16 oldY;
    s32 anim;

    work = GetCurrentTask();
    if (IsPictureAnimFinished(gRemoveTendonTendons[work->mTendonIndex].mPicture) == 0) {
        return;
    }
    picture = gRemoveTendonTendons[work->mTendonIndex].mPicture;
    oldX = picture->mX;
    oldY = picture->mY;
    FreePictureAndClearPointer(&gRemoveTendonTendons[work->mTendonIndex].mPicture);
    anim = gRemoveTendonTendons[work->mTendonIndex].mIsSideways == FALSE ? 5 : 1;
    gRemoveTendonTendons[work->mTendonIndex].mPicture =
        CreatePicture(PICTURE_KIND_MAIN, &gRemoveTendonFiles[1], anim, -1, 0);
    PlacePicture(gRemoveTendonTendons[work->mTendonIndex].mPicture, oldX, oldY, 1);
    work->mRemoveRequested = TRUE;
}

void RemoveTendonSetResult(void) {
    struct RemoveTendonWork *work;
    s32 tendonCount;
    s32 cutCount;
    s32 result;
    struct StageProgress *stage;
    s32 i;
    struct RemoveTendonTendon *tendon;

    work = GetCurrentTask();
    tendonCount = work->mTendonCount;
    cutCount = work->mCutCount;
    if (cutCount == tendonCount) {
        stage = gRemoveTendonStage;
        if (stage->mStageCount - 1 <= stage->mStageIndex) {
            stage->mOutcome = STAGE_OUTCOME_CLEARED;
        }
        result = STEP_RESULT_GOOD;
    } else if (cutCount >= tendonCount / 2) {
        result = STEP_RESULT_FAIR;
        gRemoveTendonStage->mOutcome = result;
    } else {
        result = STEP_RESULT_POOR;
        gRemoveTendonStage->mOutcome = STAGE_OUTCOME_OVER;
    }
    RecordStepResultWrapper(result);
    i = 0;
    if (work->mTendonCount > 0) {
        tendon = gRemoveTendonTendons;
        do {
            i++;
            if ((tendon->mFlags & REMOVE_TENDON_CUT) == 0) {
                tendon->mPicture->mAlpha = 0x1f;
            }
            tendon++;
        } while (i < work->mTendonCount);
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = RemoveTendonWaitEnd;
}

void RemoveTendonWaitEnd(void) {
    struct RemoveTendonWork *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}
