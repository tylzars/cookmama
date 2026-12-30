#include "steps/chop.h"
#include "steps/cut_squid.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "formatted_print_and_word_locking.h"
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
#include "steps/tear_leaf.h"
#include "steps/rice_timer.h"
#include "steps/roll_sushi.h"
#include "widgets/meter.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "system/touch.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "registers.h"
#include "wireless/wireless_session.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/slice.h"

// The picture files of this step:
// 0: Sp00
// 1: Sp10
// 2: Font
struct PictureFiles gChopFiles[3];

s32 gChopRoundKinds[5] = {7, 0, 4, 0xa, 1};
struct ChopParams gChopRoundParams[5] = {{0xb4, 0x19, {0}, 0, 0, 0x50, 0x50, 8, 1, 8, 0x66},
                                         {0xb4, 0xa, {0}, 0, 0, 0x50, 0x50, 4, 0, 0x10, 0x66},
                                         {0xf0, 0xc, {0}, 0, 0, 0x70, 0x20, 4, 0, 0x18, 0x62},
                                         {0x12c, 0xd, {0}, 0, 0, 0x98, 0x30, 4, 0, 0x20, 0x63},
                                         {0x168, 0x17, {0}, 0, 0, 0xcc, 0x30, 4, 1, 0x28, 0x63}};
struct ChopParams gChopKindParams[19] = {
    {0x12c, 0xa, {0}, 0, 0, 0x50, 0x50, 4, 0, 0x10, 0x66},  {0x258, 0x17, {0}, 0, 0, 0xcc, 0x30, 4, 1, 0x28, 0x63},
    {0x12c, 0x14, {0}, 0, 0, 0xa0, 0x38, 8, 1, 0x12, 0x61}, {0x12c, 0xb, {0}, 0, 0, 0x64, 0x48, 4, 0, 0x14, 0x64},
    {0x168, 0xc, {0}, 0, 0, 0x70, 0x20, 4, 0, 0x18, 0x62},  {0x12c, 0x18, {0}, 0, 0, 0x30, 0x50, 4, 1, 0xa, 0x65},
    {0x258, 0xa, {0}, 0, 0, 0x50, 0x50, 4, 0, 0x10, 0},     {0x12c, 0x19, {0}, 0, 0, 0x50, 0x50, 8, 1, 8, 0x66},
    {0x258, 0xa, {0}, 0, 0, 0x50, 0x50, 4, 0, 0x10, 0},     {0x258, 0xa, {0}, 0, 0, 0x50, 0x50, 4, 0, 0x10, 0},
    {0x1e0, 0xd, {0}, 0, 0, 0x98, 0x30, 4, 0, 0x20, 0x63},  {0x12c, 0xe, {0}, 0, 0, 0x58, 0x50, 8, 0, 0xa, 0x61},
    {0x12c, 0x1b, {0}, 0, 0, 0x88, 0x58, 8, 1, 0x10, 0x62}, {0x12c, 0xf, {0}, 0, 0, 0x28, 0x20, 4, 0, 9, 0x61},
    {0x12c, 0x15, {0}, 0, 0, 0x98, 0x38, 8, 1, 0x11, 0x61}, {0x12c, 0x16, {0}, 0, 0, 0x40, 0x30, 4, 1, 0xe, 0x62},
    {0x258, 0xa, {0}, 0, 0, 0x50, 0x50, 4, 0, 0x10, 0},     {0x12c, 0x1c, {0}, 0, 0, 0xc0, 0x20, 8, 1, 0x12, 0x61},
    {0x12c, 0x1d, {0}, 0, 0, 0x58, 0x50, 4, 1, 0x15, 0x61}};

void ChopInit(void) {
    struct SceneTask *task;
    struct CookingState *cooking;
    s32 variant;

    task = GetCurrentTask();
    cooking = GetCooking();
    gChopNextScene = NULL;
    cooking->mHoldIntro = 1;
    if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
        cooking->mStage.mStageCount = 5;
        gChopKind = gChopRoundKinds[cooking->mStage.mStageIndex];
        gChopParams = &gChopRoundParams[cooking->mStage.mStageIndex];
    } else {
        variant = cooking->mStepVariant;
        gChopKind = variant;
        if (variant >= 0x13) {
            gChopKind = 0;
        }
        gChopParams = &gChopKindParams[gChopKind];
    }
    ChopLoadScreen();
    ChopLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    AddTask(ChopStart, 0x10);
    task->mUpdateCallback = ChopUpdate;
    task->mExitCallback = ChopExit;
    SetDisplaysOn(1);
}

void ChopUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gChopNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gChopNextScene = NULL;
    }
}

void ChopExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    ChopRelease();
}

s32 ChopLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_b00b.NCGR", NULL, "data/com/bg/MG_bg01_b00b.NSCR"}, 0, 1, 3},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 5, "data/com/bg/MG_bg01_b00b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                     (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0xc, 0, 0);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void ChopLoad(void) {
    struct PictureFileNames names[2] = {
        {{0, 0, "data/yama/sp/MG019_sp00.NCBR", "data/yama/sp/MG019_sp00.NCER", "data/yama/sp/MG019_sp00.NANR",
          "data/yama/sp/MG019_sp00.NCLR"}},
        {{0,
          0,
          "data/yama/sp/MG019_sp10.NCBR",
          "data/yama/sp/MG019_sp10.NCER",
          "data/yama/sp/MG019_sp10.NANR",
          "data/yama/sp/MG019_sp10.NCLR",
          {0},
          97280}},
    };

    OS_SPrintf(names[1].mSource.mNcbrName + 0x15, "%02d.NCBR", gChopParams->mFileNumber);
    OS_SPrintf(names[1].mSource.mCellsName + 0x15, "%02d.NCER", gChopParams->mFileNumber);
    OS_SPrintf(names[1].mSource.mCellAnimsName + 0x15, "%02d.NANR", gChopParams->mFileNumber);
    OS_SPrintf(names[1].mSource.mPaletteName + 0x15, "%02d.NCLR", gChopParams->mFileNumber);
    LoadPictureFiles(&names[0], &gChopFiles[0]);
    LoadPictureFiles(&names[1], &gChopFiles[1]);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gChopFiles[2]);
}

void ChopRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gChopFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 3);
}

void ChopStart(void) {
    struct ChopWork *work;

    work = GetCurrentTask();
    PrintStepTitle(&gChopFiles[2]);
    ShowMeterEx(&work->mCutCount, gChopParams->mCutCount, TRUE);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(gChopParams->mClockFrameCount);
    ChopCreatePictures();
    work->mUpdateCallback = ChopWaitStart;
}

void ChopCreatePictures(void) {
    struct ChopWork *work;
    struct ChopParams *params;
    struct ChopParams *kind17Params;
    struct ChopParams *otherParams;
    struct ChopParams *kind17KnifeParams;
    struct ChopParams *knifeParams;

    work = GetCurrentTask();
    work->mFoodPicture = CreatePicture(PICTURE_KIND_3D_IMAGE, &gChopFiles[1], 0, -1, 0);
    work->mFoodPicture->mX = 0x68 - (gChopParams->mWidth / 2);
    work->mFoodPicture->mY = 0x58 - (gChopParams->mHeight / 2);
    work->mFoodPicture->mPriority = 0x3f;
    params = gChopParams;
    SetImagePictureRect(work->mFoodPicture, params->mSrcX, params->mSrcY, params->mWidth, params->mHeight);
    work->mFoodPicture->mQuad->mPaletteNumber = 0;
    work->mSlidingPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gChopFiles[0], 0, -1, 0);
    if (gChopKind == 0x11) {
        kind17Params = gChopParams;
        work->mSlidingPicture->mX = (kind17Params->mWidth / 2) + 0x24 - kind17Params->mSliceWidth;
    } else {
        otherParams = gChopParams;
        work->mSlidingPicture->mX = (otherParams->mWidth / 2) + 0x44 - otherParams->mSliceWidth;
    }
    work->mSlidingPicture->mY = 0x48;
    work->mSlidingPicture->mPriority = 0xa;
    work->mSlidingShadowPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gChopFiles[0], 1, -1, 0);
    work->mSlidingShadowPicture->mX = work->mSlidingPicture->mX + 4;
    work->mSlidingShadowPicture->mY = work->mSlidingPicture->mY + 4;
    work->mSlidingShadowPicture->mAlpha = 8;
    work->mSlidingShadowPicture->mPriority = 0xc;
    if (gChopKind == 0x11) {
        work->mKnifePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gChopFiles[0], 0xd, -1, PICTURE_CELL_BOUNDS);
        kind17KnifeParams = gChopParams;
        work->mKnifePicture->mX = (kind17KnifeParams->mWidth / 2) + 0x54 - kind17KnifeParams->mSliceWidth;
        work->mKnifePicture->mY = 0x67 - (gChopParams->mHeight / 2);
        work->mKnifePicture->mPriority = 0xb;
        work->mSecondPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gChopFiles[0], 0xc, -1, 0);
        work->mSecondPicture->mX = work->mKnifePicture->mX + gChopParams->mSliceWidth;
        work->mSecondPicture->mY = work->mKnifePicture->mY;
        work->mSecondPicture->mPriority = 0x3d;
        work->mSecondPicture->mAlpha = 0;
        return;
    }
    work->mKnifePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gChopFiles[0], 0x10, -1, PICTURE_CELL_BOUNDS);
    knifeParams = gChopParams;
    work->mKnifePicture->mX = (knifeParams->mWidth / 2) + 0x68 - knifeParams->mSliceWidth;
    work->mKnifePicture->mY = 0x78;
    work->mKnifePicture->mPriority = 0xb;
}

void (*gChopNextScene)();

void ChopWaitStart(void) {
    struct ChopWork *work;
    s32 frames;
    struct ChopParams *params;
    struct ChopParams *otherParams;
    struct Picture *picture;
    s32 remaining;
    s32 scaledY;
    s32 scaledAlpha;

    work = GetCurrentTask();
    frames = work->mStateFrames;
    if (frames < 0x1e) {
        work->mStateFrames = frames + 1;
        if (gChopKind == 0x11) {
            params = gChopParams;
            work->mSlidingPicture->mX = (params->mWidth / 2) + 0x24 - params->mSliceWidth;
        } else {
            otherParams = gChopParams;
            work->mSlidingPicture->mX = (otherParams->mWidth / 2) + 0x44 - otherParams->mSliceWidth;
        }
        picture = work->mSlidingPicture;
        remaining = 0x1e - work->mStateFrames;
        picture->mX = picture->mX - (remaining << 7) / 0x1e;
        scaledY = (0x1e - work->mStateFrames) * 0x98;
        work->mSlidingPicture->mY = scaledY / 0x1e + 0x48;
        work->mSlidingShadowPicture->mX = work->mSlidingPicture->mX + 4;
        work->mSlidingShadowPicture->mY = work->mSlidingPicture->mY + 4;
        scaledAlpha = work->mStateFrames * 0x1f;
        work->mKnifePicture->mAlpha = scaledAlpha / 0x1e;
        return;
    }
    GetCooking()->mHoldIntro = 0;
    if (IsIntroPlaying() != 0) {
        return;
    }
    work->mStateFrames = 0;
    SetClockState(CLOCK_RUNNING);
    work->mUpdateCallback = ChopPlay;
}

void ChopPlay(void) {
    struct ChopWork *work;
    s32 finished;
    s32 frames;
    struct ChopParams *params;
    s32 goal;
    s32 done;
    struct Picture *slidingPicture;
    struct Picture *knifePicture;
    struct Picture *secondPicture;

    work = GetCurrentTask();
    finished = 0;
    work->mCutGapFrames = work->mCutGapFrames + 1;
    frames = work->mStateFrames;
    if (frames == 0) {
        if (IsPicturePressed(work->mKnifePicture, finished) != 0) {
            work->mCutCount = work->mCutCount + 1;
            work->mStateFrames = work->mStateFrames + 1;
            ChopCutFood();
            if (gChopKind == 0x11) {
                work->mSecondPicture->mAlpha = 0x1f;
                SetPictureCell(work->mKnifePicture, 0xe);
            } else {
                SetPictureCell(work->mKnifePicture, 0xf);
            }
            PlaySoundEffect(gChopParams->mSoundEffect);
        }
    } else {
        work->mStateFrames = frames + 1;
        if (work->mStateFrames == 8) {
            work->mStateFrames = finished;
            work->mCutGapFrames = finished;
            params = gChopParams;
            goal = params->mCutCount;
            done = work->mCutCount;
            if (done >= goal) {
                finished = 1;
            } else {
                slidingPicture = work->mSlidingPicture;
                slidingPicture->mX = slidingPicture->mX - params->mSliceWidth;
                work->mSlidingShadowPicture->mX = work->mSlidingPicture->mX + 4;
                knifePicture = work->mKnifePicture;
                knifePicture->mX = knifePicture->mX - gChopParams->mSliceWidth;
            }
            if (gChopKind == 0x11) {
                SetPictureCell(work->mKnifePicture, 0xd);
                secondPicture = work->mSecondPicture;
                secondPicture->mX = secondPicture->mX - gChopParams->mSliceWidth;
            } else {
                SetPictureCell(work->mKnifePicture, 0x10);
            }
        }
    }
    if (work->mStateFrames != 0) {
        return;
    }
    if (finished != 1 && GetClockState() != CLOCK_TIME_UP) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = ChopWaitEnd;
}

void ChopWaitEnd(void) {
    struct ChopWork *work;
    struct CookingState *cooking;
    s32 done;
    s32 goal;
    s32 scaledGoal;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mStateFrames == 0x14) {
        if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
            cooking->mStage.mPoints = cooking->mStage.mStageIndex;
            if (work->mCutCount == gChopParams->mCutCount) {
                if (cooking->mStage.mStageIndex == cooking->mStage.mStageCount - 1) {
                    cooking->mStage.mOutcome = STAGE_OUTCOME_CLEARED;
                }
                RecordStepResult(STEP_RESULT_GOOD);
            } else {
                cooking->mStage.mOutcome = STAGE_OUTCOME_OVER;
                RecordStepResult(STEP_RESULT_POOR);
            }
        } else {
            done = work->mCutCount;
            goal = gChopParams->mCutCount;
            if (done == goal && work->mQuickCutCount >= (goal << 3) / 0xa) {
                RecordStepResult(STEP_RESULT_GOOD);
            } else {
                scaledGoal = goal << 3;
                if (done >= scaledGoal / 0xa) {
                    RecordStepResult(STEP_RESULT_FAIR);
                } else {
                    RecordStepResult(STEP_RESULT_POOR);
                }
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == STEP_STATUS_DONE) {
        gChopNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void ChopCutFood(void) {
    struct ChopWork *work;
    struct ChopPieceWork *piece;
    struct ChopParams *params;
    struct ChopParams *sourceParams;
    struct ChopParams *rectParams;

    work = GetCurrentTask();
    piece = (struct ChopPieceWork *) (gChopParams->mUseSlices == 0 ? AddTask(ChopScrapsInit, 0x10)
                                                                   : AddTask(ChopSliceInit, 0x10));
    params = gChopParams;
    piece->mX = (params->mWidth / 2) + 0x68 - params->mSliceWidth * work->mCutCount;
    piece->mY = 0x58;
    sourceParams = gChopParams;
    piece->mSrcRight = sourceParams->mSrcX + sourceParams->mWidth - sourceParams->mSliceWidth * work->mCutCount;
    piece->mSrcY = gChopParams->mSrcY;
    piece->mHeight = gChopParams->mHeight;
    piece->mCutNumber = work->mCutCount;
    piece->mCutGapFrames = work->mCutGapFrames;
    if (work->mCutGapFrames < 0x10) {
        work->mQuickCutCount = work->mQuickCutCount + 1;
    }
    rectParams = gChopParams;
    SetImagePictureRect(work->mFoodPicture, rectParams->mSrcX, rectParams->mSrcY,
                        (u16) (rectParams->mWidth - rectParams->mSliceWidth * work->mCutCount), rectParams->mHeight);
}

void ChopScrapsInit(void) {
    struct ChopPieceWork *piece;
    s32 i;
    s32 rowY;
    s32 kind;
    struct RandomState *random;
    u16 anim;
    s32 distance;
    s16 midY;
    s16 farY;
    s16 nearY;
    s32 kindNow;
    struct RandomState *jitterRandom;
    s32 jitter;
    struct RandomState *signRandom;
    struct Picture *moved;
    struct Picture *movedSecond;
    s32 gapFrames;
    struct Picture *mid;
    struct Picture *midSecond;
    struct Picture *full;
    struct Picture *fullSecond;
    struct Picture *small;
    struct Picture *smallSecond;
    struct RandomState *shakeRandom;
    s32 shake;
    struct RandomState *shakeSignRandom;
    struct Picture *shaken;
    struct Picture *shakenSecond;
    s32 shakeGapFrames;
    struct Picture *shakeMid;
    struct Picture *shakeMidSecond;
    struct Picture *shakeFull;
    struct Picture *shakeFullSecond;
    struct Picture *shakeSmall;
    struct Picture *shakeSmallSecond;
    s32 plainGapFrames;
    struct Picture *plainMid;
    struct Picture *plainMidSecond;
    struct Picture *plainFull;
    struct Picture *plainFullSecond;
    struct Picture *plainSmall;
    struct Picture *plainSmallSecond;

    piece = GetCurrentTask();
    for (i = 0, rowY = 0x48; i < 3; rowY += 0x10, i++) {
        kind = gChopKind;
        if (kind == 4 || kind == 0xa || kind == 0xd) {
            if (i != 1) {
                continue;
            }
        } else if (piece->mCutGapFrames >= 0x10 && i == 1) {
            continue;
        }
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        anim = (u16) ((u32) ((random->mValue >> 0x10) * 4) >> 0x10);
        piece->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gChopFiles[1], 0, anim, PICTURE_SCALED);
        piece->mSecondPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gChopFiles[1], 0, anim + 4, PICTURE_SCALED);
        piece->mPicture->mX = piece->mX - 4;
        piece->mSecondPicture->mX = piece->mX - 4;
        piece->mPicture->mPriority = 0x3b - piece->mCutNumber;
        piece->mSecondPicture->mPriority = 0x3c;
        distance = gChopParams->mSliceWidth * piece->mCutNumber;
        if (distance <= 8) {
            nearY = rowY;
            piece->mPicture->mY = nearY;
            piece->mSecondPicture->mY = nearY;
        } else if (distance <= 0x10) {
            midY = i * 0x14 + 0x44;
            piece->mPicture->mY = midY;
            piece->mSecondPicture->mY = midY;
        } else {
            farY = i * 0x18 + 0x40;
            piece->mPicture->mY = farY;
            piece->mSecondPicture->mY = farY;
        }
        kindNow = gChopKind;
        if (kindNow == 4) {
            plainGapFrames = piece->mCutGapFrames;
            if (plainGapFrames < 8) {
                piece->mPicture->mScaleY = 0xaaa;
                plainSmall = piece->mPicture;
                plainSmall->mScaleX = plainSmall->mScaleY;
                piece->mSecondPicture->mScaleY = 0xaaa;
                plainSmallSecond = piece->mSecondPicture;
                plainSmallSecond->mScaleX = plainSmallSecond->mScaleY;
            } else if (plainGapFrames < 0x10) {
                piece->mPicture->mScaleY = 0xccc;
                plainMid = piece->mPicture;
                plainMid->mScaleX = plainMid->mScaleY;
                piece->mSecondPicture->mScaleY = 0xccc;
                plainMidSecond = piece->mSecondPicture;
                plainMidSecond->mScaleX = plainMidSecond->mScaleY;
            } else {
                piece->mPicture->mScaleY = 0x1000;
                plainFull = piece->mPicture;
                plainFull->mScaleX = plainFull->mScaleY;
                piece->mSecondPicture->mScaleY = 0x1000;
                plainFullSecond = piece->mSecondPicture;
                plainFullSecond->mScaleX = plainFullSecond->mScaleY;
            }
        } else if (kindNow == 0xa || kindNow == 0xd) {
            shakeRandom = GetRandomState();
            shakeRandom->mValue = shakeRandom->mMultiplier * shakeRandom->mValue + shakeRandom->mIncrement;
            shake = (u16) ((u32) ((shakeRandom->mValue >> 0x10) * 3) >> 0x10) << 1;
            shakeSignRandom = GetRandomState();
            shakeSignRandom->mValue =
                shakeSignRandom->mMultiplier * shakeSignRandom->mValue + shakeSignRandom->mIncrement;
            if ((u16) ((u32) ((shakeSignRandom->mValue >> 0x10) * 2) >> 0x10) != 0) {
                shake *= -1;
            }
            shaken = piece->mPicture;
            shaken->mY = shaken->mY + shake;
            shakenSecond = piece->mSecondPicture;
            shakenSecond->mY = shakenSecond->mY + shake;
            shakeGapFrames = piece->mCutGapFrames;
            if (shakeGapFrames < 8) {
                piece->mPicture->mScaleY = 0xaaa;
                shakeSmall = piece->mPicture;
                shakeSmall->mScaleX = shakeSmall->mScaleY;
                piece->mSecondPicture->mScaleY = 0xaaa;
                shakeSmallSecond = piece->mSecondPicture;
                shakeSmallSecond->mScaleX = shakeSmallSecond->mScaleY;
            } else if (shakeGapFrames < 0x10) {
                piece->mPicture->mScaleY = 0xccc;
                shakeMid = piece->mPicture;
                shakeMid->mScaleX = shakeMid->mScaleY;
                piece->mSecondPicture->mScaleY = 0xccc;
                shakeMidSecond = piece->mSecondPicture;
                shakeMidSecond->mScaleX = shakeMidSecond->mScaleY;
            } else {
                piece->mPicture->mScaleY = 0x1000;
                shakeFull = piece->mPicture;
                shakeFull->mScaleX = shakeFull->mScaleY;
                piece->mSecondPicture->mScaleY = 0x1000;
                shakeFullSecond = piece->mSecondPicture;
                shakeFullSecond->mScaleX = shakeFullSecond->mScaleY;
            }
        } else {
            jitterRandom = GetRandomState();
            jitterRandom->mValue = jitterRandom->mMultiplier * jitterRandom->mValue + jitterRandom->mIncrement;
            jitter = (u16) ((u32) ((jitterRandom->mValue >> 0x10) * 3) >> 0x10) << 2;
            signRandom = GetRandomState();
            signRandom->mValue = signRandom->mMultiplier * signRandom->mValue + signRandom->mIncrement;
            if ((u16) ((u32) ((signRandom->mValue >> 0x10) * 2) >> 0x10) != 0) {
                jitter *= -1;
            }
            moved = piece->mPicture;
            moved->mY = moved->mY + jitter;
            movedSecond = piece->mSecondPicture;
            movedSecond->mY = movedSecond->mY + jitter;
            gapFrames = piece->mCutGapFrames;
            if (gapFrames < 8) {
                piece->mPicture->mScaleY = 0x800;
                small = piece->mPicture;
                small->mScaleX = small->mScaleY;
                piece->mSecondPicture->mScaleY = 0x800;
                smallSecond = piece->mSecondPicture;
                smallSecond->mScaleX = smallSecond->mScaleY;
            } else if (gapFrames < 0x10) {
                piece->mPicture->mScaleY = 0xaaa;
                mid = piece->mPicture;
                mid->mScaleX = mid->mScaleY;
                piece->mSecondPicture->mScaleY = 0xaaa;
                midSecond = piece->mSecondPicture;
                midSecond->mScaleX = midSecond->mScaleY;
            } else {
                piece->mPicture->mScaleY = 0x1000;
                full = piece->mPicture;
                full->mScaleX = full->mScaleY;
                piece->mSecondPicture->mScaleY = 0x1000;
                fullSecond = piece->mSecondPicture;
                fullSecond->mScaleX = fullSecond->mScaleY;
            }
        }
    }
    piece->mUpdateCallback = NopChopPiece;
}

struct ChopParams *gChopParams;
s32 gChopKind;

void ChopSliceInit(void) {
    struct ChopPieceWork *piece;
    s32 anim;
    s32 gapFrames;
    s32 kind;

    piece = GetCurrentTask();
    if (piece->mCutNumber == 1 && gChopKind == 0x11) {
        anim = 4;
    } else {
        gapFrames = piece->mCutGapFrames;
        anim = gapFrames < 8 ? 1 : gapFrames < 0x10 ? 2 : 3;
    }
    piece->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gChopFiles[1], anim, -1, PICTURE_SCALED);
    piece->mPicture->mX = piece->mX;
    piece->mPicture->mY = piece->mY;
    piece->mPicture->mPriority = 0x3c - piece->mCutNumber;
    kind = gChopKind;
    switch (kind) {
        case 2:
            ChopSliceScaleKind2();
            break;
        case 0xf:
            ChopSliceScaleKind15();
            break;
        case 5:
            ChopSliceScaleKind5();
            break;
        case 7:
            ChopSliceScaleKind7();
            break;
        case 0x12:
            ChopSliceScaleKind18();
            break;
    }
    piece->mUpdateCallback = AdvanceChopSlice;
}

void AdvanceChopSlice(void) {
    struct ChopPieceWork *piece;
    s32 kind;
    struct Picture *picture;

    piece = GetCurrentTask();
    piece->mStateFrames = piece->mStateFrames + 1;
    if (piece->mStateFrames > 4) {
        ChopSliceSetRestAnim();
        piece->mUpdateCallback = NopChopPiece;
        piece->mStateFrames = 0;
        return;
    }
    kind = gChopKind;
    if (kind == 1) {
        return;
    }
    if (kind == 0xc) {
        return;
    }
    if (kind != 0x11) {
        picture = piece->mPicture;
        picture->mX = picture->mX + 4;
    }
}

void ChopSliceSetRestAnim(void) {
    struct ChopPieceWork *piece;
    s32 anim;
    s32 gapFrames;

    piece = GetCurrentTask();
    anim = 0;
    if (piece->mCutNumber == 1) {
        if (gChopKind == 0x11) {
            return;
        }
        anim = 3;
    }
    gapFrames = piece->mCutGapFrames;
    if (gapFrames >= 8) {
        anim = gapFrames < 0x10 ? anim + 1 : anim + 2;
    }
    SetPictureAnim(piece->mPicture, anim);
}

void NopChopPiece(void) {
    GetCurrentTask();
}

void ChopSliceScaleKind2(void) {
    struct ChopPieceWork *piece;
    s32 distance;
    s32 scaled;
    struct Picture *picture;
    struct Picture *fullPicture;

    piece = GetCurrentTask();
    distance = gChopParams->mSliceWidth * piece->mCutNumber;
    if (distance <= 0x70) {
        scaled = distance * 0x924;
        piece->mPicture->mScaleY = scaled / 0x70 + 0x6db;
        picture = piece->mPicture;
        picture->mScaleX = picture->mScaleY;
        return;
    }
    piece->mPicture->mScaleY = 0x1000;
    fullPicture = piece->mPicture;
    fullPicture->mScaleX = fullPicture->mScaleY;
}

void ChopSliceScaleKind15(void) {
    struct ChopPieceWork *piece;
    s32 distance;
    s32 scaled;
    struct Picture *picture;
    s32 shrink;
    struct Picture *shrinkPicture;
    struct Picture *fullPicture;

    piece = GetCurrentTask();
    distance = gChopParams->mSliceWidth * piece->mCutNumber;
    if (distance <= 0x18) {
        scaled = distance << 0xb;
        piece->mPicture->mScaleY = scaled / 0x18 + 0x800;
        picture = piece->mPicture;
        picture->mScaleX = picture->mScaleY;
        return;
    }
    if (distance >= 0x28) {
        shrink = distance - 0x28 << 0xb;
        piece->mPicture->mScaleY = 0x1000 - shrink / 0x18;
        shrinkPicture = piece->mPicture;
        shrinkPicture->mScaleX = shrinkPicture->mScaleY;
        return;
    }
    piece->mPicture->mScaleY = 0x1000;
    fullPicture = piece->mPicture;
    fullPicture->mScaleX = fullPicture->mScaleY;
}

void ChopSliceScaleKind5(void) {
    struct ChopPieceWork *piece;
    s32 distance;
    s32 scaled;
    struct Picture *picture;
    s32 shrink;
    struct Picture *shrinkPicture;
    struct RandomState *random;
    s32 jitter;
    struct Picture *jitterPicture;

    piece = GetCurrentTask();
    distance = gChopParams->mSliceWidth * piece->mCutNumber;
    if (distance <= 8) {
        scaled = distance * 0x333;
        piece->mPicture->mScaleY = scaled / 8 + 0xccc;
        picture = piece->mPicture;
        picture->mScaleX = picture->mScaleY;
        return;
    }
    if (distance >= 0x28) {
        shrink = (distance - 0x28) * 0x333;
        piece->mPicture->mScaleY = 0x1000 - shrink / 8;
        shrinkPicture = piece->mPicture;
        shrinkPicture->mScaleX = shrinkPicture->mScaleY;
        return;
    }
    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    jitter = (u16) ((u32) ((random->mValue >> 0x10) * 2) >> 0x10) << 0xc;
    piece->mPicture->mScaleY = 0x1000 - jitter / 0x14;
    jitterPicture = piece->mPicture;
    jitterPicture->mScaleX = jitterPicture->mScaleY;
}

void ChopSliceScaleKind7(void) {
    struct ChopPieceWork *piece;
    s32 distance;
    s32 scaled;
    struct Picture *picture;
    s32 shrink;
    struct Picture *shrinkPicture;
    struct Picture *fullPicture;

    piece = GetCurrentTask();
    distance = gChopParams->mSliceWidth * piece->mCutNumber;
    if (distance <= 0x20) {
        scaled = distance * 0x4cc;
        piece->mPicture->mScaleY = scaled / 0x20 + 0xb33;
        picture = piece->mPicture;
        picture->mScaleX = picture->mScaleY;
        return;
    }
    if (distance >= 0x30) {
        shrink = (distance - 0x30) * 0x333;
        piece->mPicture->mScaleY = 0x1000 - shrink / 0x10;
        shrinkPicture = piece->mPicture;
        shrinkPicture->mScaleX = shrinkPicture->mScaleY;
        return;
    }
    piece->mPicture->mScaleY = 0x1000;
    fullPicture = piece->mPicture;
    fullPicture->mScaleX = fullPicture->mScaleY;
}

void ChopSliceScaleKind18(void) {
    struct ChopPieceWork *piece;
    s32 distance;
    s32 scaled;
    s32 shrink;

    piece = GetCurrentTask();
    distance = gChopParams->mSliceWidth * piece->mCutNumber;
    if (distance <= 0x20) {
        scaled = distance * 0x555;
        piece->mPicture->mScaleX = scaled / 0x18 + 0xaaa;
        return;
    }
    if (distance < 0x38) {
        piece->mPicture->mScaleX = 0x1000;
        return;
    }
    shrink = (distance - 0x40) * 0xaaa;
    piece->mPicture->mScaleX = 0x1000 - shrink / 0x18;
}
