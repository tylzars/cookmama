#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "file_path_and_open_close_commands.h"
#include "system/task_and_memory_block.h"
#include "wireless/wireless_session.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/step_select.h"
#include "menu/recipe_select_and_pause.h"
#include "menu/opening.h"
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
#include "cooking/stage_message.h"
#include "system/touch.h"
#include "registers.h"
#include "graphics/text_table.h"
#include "steps/deep_fry.h"
#include "system/memory_and_string_wrappers.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "steps/slice.h"

void (*gResultNextScene)();

void ResultInit(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    gResultNextScene = NULL;
    ResultInitDisplay();
    ResultLoadBg();
    ResultLoad();
    if (GetCooking()->mCookMode == COOK_MODE_MIX) {
        ResultLoadFood();
    }
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(0);
    AddTask(AdvanceResult, 0x10);
    task->mUpdateCallback = ResultUpdate;
    task->mExitCallback = ResultExit;
    SetDisplaysOn(TRUE);
    PlayMusic(7);
}

void ResultUpdate(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    if (gResultNextScene == NULL) {
        return;
    }
    StopMusic();
    task->mNextSceneFunc = gResultNextScene;
    task->mUpdateCallback = FadeOutToNextScene;
}

void ResultExit(void) {
    s32 fileIndex;
    struct PictureFiles *files;
    void (*exitCallback)();
    struct CookingState *cooking;

    cooking = GetCooking();
    exitCallback = cooking->mExitCallback;
    if (exitCallback != NULL) {
        exitCallback();
        cooking->mExitCallback = NULL;
    }
    DeleteAllTexts();
    FreeAllPictures();
    FreeAllShapes();
    files = gResultFiles;
    fileIndex = 0;
    do {
        ReleasePictureFiles(files);
        fileIndex++;
        files++;
    } while (fileIndex < 7);
    ReleasePictureFiles(&gResultFoodFiles);
}

s32 ResultInitDisplay(void) {
    s32 power;

    if (GetCooking()->mExitCallback == NULL) {
        ResetDisplayAndVramPools();
        InitDisplayAndVramPools();
    }
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0, 8, 7, 0xc);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void ResultLoadBg(void) {
    struct BackgroundFileNames backgrounds[3] = {
        {{3, "data/is/food/bg/menu_000a.NCGR", "data/is/food/bg/menu_000a.NCLR", "data/is/food/bg/menu_000a.NSCR"},
         0,
         0,
         1},
        {{3, "data/is/food/bg/menu_000b.NCGR", "data/is/food/bg/menu_000b.NCLR", "data/is/food/bg/menu_000b.NSCR"},
         0,
         0,
         1},
        {{7, "data/is/menu/bg/info_U02_bg00*.NCGR", "data/is/menu/bg/info_U02_bg000.NCLR",
          "data/is/menu/bg/info_U02_bg000.NSCR"},
         0,
         0,
         1},
    };

    if (GetCooking()->mCookMode == COOK_MODE_RECIPE) {
        SetRecipeBgFileNumber(&backgrounds[0]);
        LoadBackground(&backgrounds[0], NULL);
    } else {
        SetBgFileNumberOfRecipe(&backgrounds[1], GetCooking()->mMixRecipeId);
        LoadBackground(&backgrounds[1], NULL);
    }
    *(vu16 *) HW_BG_PLTT = 0x7fdc;
    LoadBackground(&backgrounds[2], NULL);
}

void ResultLoad(void) {
    s32 fileIndex;
    struct PictureFileNames fileNames[7] = {
        {{0, 0, "data/is/menu/obj/info_D00_oj00*.NCBR", "data/is/menu/obj/info_D00_oj000.NCER",
          "data/is/menu/obj/info_D00_oj000.NANR", "data/is/menu/obj/info_D00_oj000.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_D02_oj00*.NCBR", "data/is/menu/obj/info_D02_oj000.NCER",
          "data/is/menu/obj/info_D02_oj000.NANR", "data/is/menu/obj/info_D02_oj000.NCLR"}},
        {{0, 0, "data/is/menu/obj/MG_steam.NCBR", "data/is/menu/obj/MG_steam.NCER", "data/is/menu/obj/MG_steam.NANR",
          "data/is/menu/obj/MG_steam.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/is/menu/obj/info_U02_oj00.NCGR", 0, "data/is/menu/obj/info_U02_oj00.NCER",
          "data/is/menu/obj/info_U02_oj00.NANR", "data/is/menu/obj/info_U02_oj00.NCLR"}},
        {{2, "data/is/menu/obj/info_U01_oj00*.NCGR", 0, "data/is/menu/obj/info_U01_oj000.NCER",
          "data/is/menu/obj/info_U01_oj000.NANR"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    for (fileIndex = 0; fileIndex < 7; fileIndex++) {
        LoadPictureFiles(&fileNames[fileIndex], &gResultFiles[fileIndex]);
    }
    LoadPaletteRange(1, 2, 0, 3, "data/is/menu/obj/info_U01_oj000.NCLR");
    LoadFontPalette(3);
}

void ResultLoadFood(void) {
    struct PictureFileNames fileNames[2] = {
        {{0, 0, "data/is/food/obj/menu_120c.NCBR", "data/is/food/obj/menu_120c.NCER", 0,
          "data/is/food/obj/menu_120c.NCLR"}},
        {{0, 0, "data/is/food/obj/menu_120c.NCBR", "data/is/food/obj/menu_120c.NCER", 0,
          "data/is/food/obj/menu_120c.NCLR"}},
    };

    if (SetPictureFileNumberOfRecipe(&fileNames[0], GetCooking()->mRecipeId) != 0) {
        LoadPictureFiles(&fileNames[0], &gResultFoodFiles);
        return;
    }
    LoadPictureFiles(&fileNames[1], &gResultFoodFiles);
}

struct SteamArea gSteamAreas[6] = {
    {0x36, 0x94, 0x6e, 3}, {0x50, 0x60, 0x64, 2}, {0x40, 0x80, 0x5a, 2},
    {0x30, 0xa0, 0x6e, 4}, {0x4a, 0x6a, 0x46, 2}, {0, 0, 0, 1},
};

#define RESULT_STATE_SETUP 0
#define RESULT_STATE_WAIT_FADE (-1)
#define RESULT_STATE_WAIT_INTRO_ANIM (-2)
#define RESULT_STATE_REVEAL_SCORE 1
#define RESULT_STATE_TENS_DIGIT 2
#define RESULT_STATE_ONES_DIGIT 3
#define RESULT_STATE_RANK 4
#define RESULT_STATE_WAIT_TOUCH 5
#define RESULT_STATE_CLOSE 0x63
#define RESULT_STATE_WAIT_CLOSE 0x64

void AdvanceResult(void) {
    struct TouchPoint *touch;
    struct CookingState *cooking;
    s32 pictureIndex;
    struct ResultWork *work;
    s32 restartIndex;
    s32 score;
    s32 tens;

    touch = GetPressedTouch();
    work = GetCurrentTask();
    cooking = GetCooking();
    switch (work->mState) {
        case RESULT_STATE_SETUP:
            if (cooking->mExitCallback != NULL &&
                (GetStepInfo(cooking->mStepId)->mGameKind == GAME_KIND_ARRANGE_PLATE ||
                 GetStepInfo(cooking->mStepId)->mGameKind == GAME_KIND_SANDWICH)) {
                ShiftPictures(0x2000, 0, 0x10);
            }
            CreateResultPictures(work);
            if (cooking->mRecipe->mSteamAreaIndex != STEAM_AREA_NONE) {
                StartSteam(&gResultFiles[2]);
            }
            PrintResultRecipeName();
            work->mScore = ComputeRecipeScore();
            work->mState = work->mState - 1;
            break;
        case RESULT_STATE_WAIT_FADE:
            if (IsFadingIn() != 0) {
                return;
            }
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= 0x1e) {
                return;
            }
            work->mStateFrames = 0;
            for (pictureIndex = 0; pictureIndex < 6; pictureIndex++) {
                work->mPictures[pictureIndex + 5] =
                    CreatePicture(PICTURE_KIND_3D_CELL, &gResultFiles[1], -1, pictureIndex, 0);
                PlacePicture(work->mPictures[pictureIndex + 5], 0x80, 0x60, 0);
            }
            work->mState = work->mState - 1;
            break;
        case RESULT_STATE_WAIT_INTRO_ANIM:
            if (IsPictureAnimFinished(work->mPictures[9]) != TRUE) {
                return;
            }
            SetPictureAnimSpeed(work->mPictures[1], 0x2000);
            SetPictureAnimSpeed(work->mPictures[2], 0x2000);
            PlaySoundEffect(5);
            work->mState = RESULT_STATE_REVEAL_SCORE;
            break;
        case RESULT_STATE_REVEAL_SCORE:
            if (IsPictureAnimFinished(work->mPictures[1]) != TRUE) {
                return;
            }
            if (work->mStateFrames == 0) {
                PlaySoundEffect(8);
                for (restartIndex = 0; restartIndex < 6; restartIndex++) {
                    RestartPictureAnim(3, work->mPictures[restartIndex + 5]);
                }
            }
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= 0xc) {
                return;
            }
            StartResultEffects(work->mScore);
            if (work->mScore > 0x63) {
                work->mPictures[10] = CreatePicture(PICTURE_KIND_SUB, &gResultFiles[4], -1, 1, 0);
                PlacePicture(work->mPictures[10], 0x80, 0x78, 0x1e);
            }
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            break;
        case RESULT_STATE_TENS_DIGIT:
            if (IsPictureAnimFinished(work->mPictures[10]) != TRUE) {
                return;
            }
            score = work->mScore;
            if (score > 9) {
                tens = 0;
                if (score < 0x64) {
                    tens = score / 0xa;
                }
                work->mPictures[11] = CreatePicture(PICTURE_KIND_SUB, &gResultFiles[4], -1, tens, 0);
                PlacePicture(work->mPictures[11], 0x9c, 0x78, 0x1e);
            }
            work->mState = work->mState + 1;
            break;
        case RESULT_STATE_ONES_DIGIT:
            if (IsPictureAnimFinished(work->mPictures[11]) != TRUE) {
                return;
            }
            work->mOnesDigitPicture = CreatePicture(PICTURE_KIND_SUB, &gResultFiles[4], -1, work->mScore % 0xa, 0);
            PlacePicture(work->mOnesDigitPicture, 0xb8, 0x78, 0x1e);
            work->mState = work->mState + 1;
            break;
        case RESULT_STATE_RANK:
            if (IsPictureAnimFinished(work->mOnesDigitPicture) != TRUE) {
                return;
            }
            AddTask(AdvanceResultRank, 0x10);
            work->mState = work->mState + 1;
            break;
        case RESULT_STATE_WAIT_TOUCH:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames >= 0x474) {
                PlaySoundEffect(2);
                work->mNextSceneFunc = RecipeSelectInit;
                work->mState = RESULT_STATE_CLOSE;
            }
            if (touch->mPressed != 1) {
                return;
            }
            PlaySoundEffect(2);
            work->mNextSceneFunc = RecipeSelectInit;
            work->mState = RESULT_STATE_CLOSE;
            break;
        case RESULT_STATE_CLOSE:
            RestartPictureAnim(3, work->mPictures[1]);
            RestartPictureAnim(3, work->mPictures[2]);
            SetPictureAnimSpeed(work->mPictures[1], 0x2000);
            SetPictureAnimSpeed(work->mPictures[2], 0x2000);
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            break;
        case RESULT_STATE_WAIT_CLOSE:
            if (GetPictureAnimFrame(work->mPictures[1]) == 6 && work->mStateFrames == 0) {
                PlaySoundEffect(6);
                work->mStateFrames = 1;
            }
            if (IsPictureAnimFinished(work->mPictures[1]) != TRUE) {
                return;
            }
            gResultNextScene = work->mNextSceneFunc;
            work->mState = work->mState + 1;
            break;
    }
}

// 0: result pictures
// 1: info D02
// 2: steam
// 3: main font
// 4: info U02
// 5: info U01
// 6: sub font
struct PictureFiles gResultFiles[7];
struct PictureFiles gResultFoodFiles;

void CreateResultPictures(struct ResultWork *work) {
    work->mPictures[1] = CreatePicture(PICTURE_KIND_3D_CELL, gResultFiles, -1, 0, 0);
    PlacePicture(work->mPictures[1], 0x80, 0x60, 2);
    SetPictureAnimSpeed(work->mPictures[1], 0);
    work->mPictures[2] = CreatePicture(PICTURE_KIND_3D_CELL, gResultFiles, -1, 1, 0);
    PlacePicture(work->mPictures[2], 0x80, 0x60, 2);
    SetPictureAnimSpeed(work->mPictures[2], 0);
    work->mPictures[3] = CreatePicture(PICTURE_KIND_3D_CELL, gResultFiles, 4, -1, 0);
    PlacePicture(work->mPictures[3], 0x80, 0x60, 1);
    if (GetCooking()->mCookMode != COOK_MODE_MIX) {
        return;
    }
    work->mPictures[4] = CreatePicture(PICTURE_KIND_3D_CELL, &gResultFoodFiles, 0, -1, 0);
    PlacePicture(work->mPictures[4], 0x80, 0x60, 0x32);
    work->mPictures[5] = CreatePicture(PICTURE_KIND_3D_CELL, &gResultFoodFiles, 1, -1, 0);
    PlacePicture(work->mPictures[5], 0x80, 0x60, 0x33);
    work->mPictures[6] = CreatePicture(PICTURE_KIND_3D_CELL, &gResultFoodFiles, 2, -1, 0);
    PlacePicture(work->mPictures[6], 0x80, 0x60, 0x34);
    SetPictureAlpha(work->mPictures[6], 0xf);
}

s32 PrintResultRecipeName(void) {
    struct CookingState *cooking;
    struct TextParams *params;

    cooking = GetCooking();
    DeleteTextsOfKind(PICTURE_KIND_SUB);
    if (cooking->mCookMode == COOK_MODE_MIX) {
        params = SetupTextParams(0x18);
        StrcpyWrapper(params->mString, GetMixName(cooking->mMixRecipeId, cooking->mBaseRecipeId));
        return CreateTextFromTable(0x18, &gResultFiles[6]);
    }
    SetupTextParams(0x17)->mString = cooking->mRecipe->mName + 1;
    return CreateTextFromTable(0x17, &gResultFiles[6]);
}

void StartResultEffects(s32 score) {
    struct ResultEffectWork *effectWork;
    s32 effectIndex;
    s32 effectCount;

    effectCount = score / 8;
    effectIndex = 0;
    if (effectCount <= 0) {
        return;
    }
    do {
        effectWork = (struct ResultEffectWork *) AddTask(AdvanceResultEffect, 0x10);
        effectWork->mIndex = effectIndex;
        effectIndex++;
        effectWork->mCount = effectCount;
    } while (effectIndex < effectCount);
}

#define RESULT_EFFECT_SETUP 0
#define RESULT_EFFECT_DELAY 1
#define RESULT_EFFECT_PLAYING 2
#define RESULT_EFFECT_PAUSE 3

void AdvanceResultEffect(void) {
    struct ResultEffectWork *work;
    s32 state;
    u16 waitRange;
    struct RandomState *waitRandom;
    u16 wait;
    struct RandomState *delayRandom;
    struct RandomState *replayRandom;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case RESULT_EFFECT_SETUP:
            waitRange = work->mCount * 0x1e;
            waitRandom = GetRandomState();
            waitRandom->mValue = waitRandom->mMultiplier * waitRandom->mValue + waitRandom->mIncrement;
            if (waitRange == 0) {
                wait = waitRandom->mValue >> 0x10;
            } else {
                wait = (u32) ((waitRandom->mValue >> 0x10) * waitRange) >> 0x10;
            }
            work->mTimer = wait;
            delayRandom = GetRandomState();
            delayRandom->mValue = delayRandom->mMultiplier * delayRandom->mValue + delayRandom->mIncrement;
            work->mTimer = (u16) ((u32) ((delayRandom->mValue >> 0x10) * 0x78) >> 0x10);
            work->mState = work->mState + 1;
            break;
        case RESULT_EFFECT_DELAY:
            work->mTimer = work->mTimer - 1;
            if (work->mTimer >= 0) {
                return;
            }
            work->mPictures[work->mIndex] = CreatePicture(PICTURE_KIND_SUB, &gResultFiles[4], -1, 0xb, 0);
            PlacePicture(work->mPictures[work->mIndex], (s16) ComputeResultEffectX(work), 0x60, 0xa);
            RandomizePictureAnimTime(work->mPictures[work->mIndex]);
            work->mState = work->mState + 1;
            break;
        case RESULT_EFFECT_PLAYING:
            if (IsPictureAnimFinished(work->mPictures[work->mIndex]) != TRUE) {
                return;
            }
            replayRandom = GetRandomState();
            replayRandom->mValue = replayRandom->mMultiplier * replayRandom->mValue + replayRandom->mIncrement;
            work->mTimer = (u16) ((u32) ((replayRandom->mValue >> 0x10) * 0x78) >> 0x10);
            work->mState = work->mState + 1;
            break;
        case RESULT_EFFECT_PAUSE:
            work->mTimer = work->mTimer - 1;
            if (work->mTimer >= 0) {
                return;
            }
            SetPictureAnim(work->mPictures[work->mIndex], 0xb);
            work->mState = work->mState - 1;
            break;
    }
}

s32 ComputeResultEffectX(struct ResultEffectWork *work) {
    s32 count;
    s32 spacing;
    s32 left;

    count = work->mCount;
    spacing = 0x100 / count;
    left = 0x80 - count / 2 * spacing;
    if (count % 2 == 0) {
        left += spacing / 2;
    }
    return left + work->mIndex * spacing;
}

#define RESULT_RANK_SETUP 0
#define RESULT_RANK_POP_IN 1
#define RESULT_RANK_POP_OUT 2
#define RESULT_RANK_SHOWN 3
#define RESULT_RANK_DONE 4
#define RESULT_RANK_REMOVE 0x63

void AdvanceResultRank(void) {
    struct ResultWork *work;
    s32 state;
    s32 rank;
    struct Picture *flat;
    s32 frames;
    struct Picture *growX;
    struct Picture *growY;
    struct Picture *settleX;
    struct Picture *settleY;
    struct Picture *full;
    s32 hideFrames;
    struct Picture *swellX;
    struct Picture *swellY;
    struct Picture *shrinkX;
    struct Picture *shrinkY;
    struct Picture *gone;
    struct Picture *imagePicture;
    struct Picture *animPicture;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case RESULT_RANK_SETUP:
            rank = GetScoreRank(1, GetCooking()->mRecipeId);
            if (rank > 2) {
                PlaySoundEffect(0x12);
                work->mState = RESULT_RANK_REMOVE;
                return;
            }
            work->mPictures[9] = CreatePicture(PICTURE_KIND_SUB, &gResultFiles[5], -1, rank + 3, PICTURE_SCALED);
            PlacePicture(work->mPictures[9], 0x118, 0, 2);
            work->mPictures[9]->mScaleY = 0;
            flat = work->mPictures[9];
            flat->mScaleX = flat->mScaleY;
            work->mPictures[10] = CreatePicture(PICTURE_KIND_SUB, &gResultFiles[5], 0x46, -1, PICTURE_SUB_OBJ_MODE);
            PlacePicture(work->mPictures[10], 0x11b, 3, 3);
            work->mPictures[10]->mAlpha = 0;
            SetPictureObjMode(work->mPictures[10], 1);
            if (rank == 0) {
                work->mPictures[11] = CreatePicture(PICTURE_KIND_SUB, &gResultFiles[4], -1, 0xa, PICTURE_SCALED);
                PlacePicture(work->mPictures[11], 0xe0, 0x48, 1);
            }
            work->mState++;
            break;
        case RESULT_RANK_POP_IN:
            work->mStateFrames++;
            frames = work->mStateFrames;
            if (frames <= 9) {
                growX = work->mPictures[9];
                growX->mScaleX += 0x200;
                growY = work->mPictures[9];
                growY->mScaleY = growY->mScaleX;
                if (work->mStateFrames != 6) {
                    return;
                }
                PlaySoundEffect(0x14 - GetScoreRank(1, GetCooking()->mRecipeId));
                return;
            }
            if (frames <= 0xb) {
                settleX = work->mPictures[9];
                settleX->mScaleX -= 0x100;
                settleY = work->mPictures[9];
                settleY->mScaleY = settleY->mScaleX;
                return;
            }
            work->mPictures[9]->mScaleY = 0x1000;
            full = work->mPictures[9];
            full->mScaleX = full->mScaleY;
            work->mStateFrames = 0;
            work->mState = RESULT_RANK_SHOWN;
            break;
        case RESULT_RANK_POP_OUT:
            work->mStateFrames++;
            hideFrames = work->mStateFrames;
            if (hideFrames <= 2) {
                swellX = work->mPictures[9];
                swellX->mScaleX += 0x100;
                swellY = work->mPictures[9];
                swellY->mScaleY = swellY->mScaleX;
                return;
            }
            if (hideFrames <= 9) {
                shrinkX = work->mPictures[9];
                shrinkX->mScaleX -= 0x200;
                shrinkY = work->mPictures[9];
                shrinkY->mScaleY = shrinkY->mScaleX;
                return;
            }
            work->mPictures[9]->mScaleY = 0;
            gone = work->mPictures[9];
            gone->mScaleX = gone->mScaleY;
            work->mStateFrames = 0;
            work->mState = RESULT_RANK_REMOVE;
            break;
        case RESULT_RANK_SHOWN:
            if (IsPictureAnimFinished(work->mPictures[9]) != TRUE) {
                return;
            }
            FreePictureAnim(work->mPictures[9]);
            imagePicture = work->mPictures[9];
            imagePicture->mImageIndex += 3;
            animPicture = work->mPictures[9];
            SetPictureAnim(animPicture, animPicture->mImageIndex);
            work->mPictures[10]->mAlpha = 0xb;
            work->mState++;
            break;
        case RESULT_RANK_DONE:
            break;
        case RESULT_RANK_REMOVE:
            FreePictureAndClearPointer((&work->mPictures[9]));
            FreePictureAndClearPointer((&work->mPictures[10]));
            FreePictureAndClearPointer((&work->mPictures[11]));
            work->mRemoveRequested = TRUE;
            break;
    }
}

s32 gSteamGrowPuffsEnabled;

void *StartSteam(struct PictureFiles *files) {
    s32 kind;
    s32 puffIndex;
    struct SteamPuffWork *puffWork;
    s32 puffCount;
    struct CookingState *cooking;
    struct Recipe *recipe;

    cooking = GetCooking();
    if (GetCooking()->mCookMode == COOK_MODE_RECIPE) {
        recipe = cooking->mRecipe;
        kind = recipe->mSteamAreaIndex;
        if (kind == STEAM_AREA_NONE) {
            return recipe;
        }
        puffCount = gSteamAreas[kind].mPuffPairCount << 1;
    } else {
        puffCount = 4;
    }
    gSteamGrowPuffsEnabled = TRUE;
    puffIndex = 0;
    if (puffCount > 0) {
        do {
            if (GetCooking()->mCookMode == COOK_MODE_MIX) {
                puffWork = (struct SteamPuffWork *) AddTask(AdvanceSteamGrowPuff, 0x10);
            } else {
                puffWork = (struct SteamPuffWork *) AddTask(AdvanceSteamPuff, 0x10);
                puffWork->mAreaIndex = cooking->mRecipe->mSteamAreaIndex;
            }
            puffIndex++;
            puffWork->mFiles = files;
        } while (puffIndex < puffCount);
        return puffWork;
    }
    return &gSteamGrowPuffsEnabled;
}

#define STEAM_PUFF_SETUP 0
#define STEAM_PUFF_FIRST_WAIT (-2)
#define STEAM_PUFF_START (-1)
#define STEAM_PUFF_PLAYING 1
#define STEAM_PUFF_PAUSE 9
#define STEAM_PUFF_REMOVE 0x63

void AdvanceSteamPuff(void) {
    struct SteamPuffWork *work;
    s32 state;
    struct RandomState *waitRandom;
    u16 xRange;
    struct RandomState *xRandom;
    u16 xOffset;
    struct RandomState *yRandom;
    struct RandomState *endRandom;
    s32 minX;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case STEAM_PUFF_SETUP:
            work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, work->mFiles, -1, 0, PICTURE_SCALED);
            work->mPicture->mPriority = 0xa;
            work->mPicture->mAlpha = 0x14;
            waitRandom = GetRandomState();
            waitRandom->mValue = waitRandom->mMultiplier * waitRandom->mValue + waitRandom->mIncrement;
            work->mWaitFrameCount = (u16) ((u32) ((waitRandom->mValue >> 0x10) * 0x10e) >> 0x10);
            work->mState = STEAM_PUFF_FIRST_WAIT;
            break;
        case STEAM_PUFF_FIRST_WAIT:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > work->mWaitFrameCount) {
                work->mStateFrames = 0;
                work->mState = STEAM_PUFF_START;
            }
            break;
        case STEAM_PUFF_START:
            SetPictureAnimSpeed(work->mPicture, 0x800);
            xRange = gSteamAreas[work->mAreaIndex].mWidth;
            xRandom = GetRandomState();
            xRandom->mValue = xRandom->mMultiplier * xRandom->mValue + xRandom->mIncrement;
            if (xRange == 0) {
                xOffset = xRandom->mValue >> 0x10;
            } else {
                xOffset = (u32) ((xRandom->mValue >> 0x10) * xRange) >> 0x10;
            }
            minX = gSteamAreas[work->mAreaIndex].mX;
            work->mPicture->mX = minX + xOffset;
            yRandom = GetRandomState();
            yRandom->mValue = yRandom->mMultiplier * yRandom->mValue + yRandom->mIncrement;
            work->mPicture->mY =
                gSteamAreas[work->mAreaIndex].mY - (u16) ((u32) ((yRandom->mValue >> 0x10) * 0x14) >> 0x10);
            work->mState = STEAM_PUFF_PLAYING;
            work->mStateFrames = 0;
            break;
        case STEAM_PUFF_PLAYING:
            work->mPicture->mAlpha = GetPictureAnimFrame(work->mPicture);
            if (IsPictureAnimFinished(work->mPicture) != TRUE) {
                return;
            }
            endRandom = GetRandomState();
            endRandom->mValue = endRandom->mMultiplier * endRandom->mValue + endRandom->mIncrement;
            work->mWaitFrameCount = (u16) ((u32) ((endRandom->mValue >> 0x10) * 0x10e) >> 0x10);
            work->mStateFrames = 0;
            work->mState = STEAM_PUFF_PAUSE;
            break;
        case STEAM_PUFF_PAUSE:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= work->mWaitFrameCount) {
                return;
            }
            RestartPictureAnim(1, work->mPicture);
            work->mState = STEAM_PUFF_START;
            break;
        case STEAM_PUFF_REMOVE:
            FreePictureAndClearPointer((&work->mPicture));
            work->mRemoveRequested = TRUE;
            break;
    }
}

#define GROW_PUFF_SETUP 0
#define GROW_PUFF_FIRST_WAIT (-2)
#define GROW_PUFF_START (-1)
#define GROW_PUFF_GROWING 1
#define GROW_PUFF_PAUSE 9
#define GROW_PUFF_REMOVE 0x63

void AdvanceSteamGrowPuff(void) {
    struct SteamPuffWork *work;
    s32 state;
    struct RandomState *waitRandom;
    struct RandomState *xRandom;
    struct RandomState *yRandom;
    s32 frames;
    s32 scaled;
    struct Picture *growingPicture;
    s32 fadeFrames;
    struct Picture *hiddenPicture;
    struct RandomState *endRandom;

    work = GetCurrentTask();
    if (gSteamGrowPuffsEnabled == FALSE) {
        work->mState = GROW_PUFF_REMOVE;
    }
    state = work->mState;
    switch (state) {
        case GROW_PUFF_SETUP:
            work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, work->mFiles, 0, -1, PICTURE_SCALED);
            work->mPicture->mPriority = 0x28;
            waitRandom = GetRandomState();
            waitRandom->mValue = waitRandom->mMultiplier * waitRandom->mValue + waitRandom->mIncrement;
            work->mWaitFrameCount = (u16) ((u32) ((waitRandom->mValue >> 0x10) * 0x168) >> 0x10);
            work->mPicture->mAlpha = 0;
            work->mState = GROW_PUFF_FIRST_WAIT;
            break;
        case GROW_PUFF_FIRST_WAIT:
            work->mStateFrames++;
            if (work->mStateFrames > work->mWaitFrameCount) {
                work->mStateFrames = 0;
                work->mState = GROW_PUFF_START;
            }
            break;
        case GROW_PUFF_START:
            work->mPicture->mScaleX = 0;
            work->mPicture->mScaleY = 0;
            xRandom = GetRandomState();
            xRandom->mValue = xRandom->mMultiplier * xRandom->mValue + xRandom->mIncrement;
            work->mPicture->mX = (u16) ((u32) ((xRandom->mValue >> 0x10) * 0x60) >> 0x10) + 0x50;
            yRandom = GetRandomState();
            yRandom->mValue = yRandom->mMultiplier * yRandom->mValue + yRandom->mIncrement;
            work->mPicture->mY = (u16) ((u32) ((yRandom->mValue >> 0x10) * 0x60) >> 0x10) + 0x30;
            work->mPicture->mAlpha = 0x1f;
            work->mPicture->mAlpha = 0x10;
            work->mState = GROW_PUFF_GROWING;
            work->mStateFrames = 0;
            break;
        case GROW_PUFF_GROWING:
            work->mStateFrames++;
            frames = work->mStateFrames;
            if (frames < 0x5a) {
                scaled = frames * 0x1800;
                work->mPicture->mScaleY = scaled / 0x5a;
                growingPicture = work->mPicture;
                growingPicture->mScaleX = growingPicture->mScaleY;
                fadeFrames = work->mStateFrames;
                work->mPicture->mAlpha = 0x10 - (fadeFrames << 4) / 0x5a;
                return;
            }
            work->mPicture->mScaleY = 0;
            hiddenPicture = work->mPicture;
            hiddenPicture->mScaleX = hiddenPicture->mScaleY;
            endRandom = GetRandomState();
            endRandom->mValue = endRandom->mMultiplier * endRandom->mValue + endRandom->mIncrement;
            work->mWaitFrameCount = (u16) ((u32) ((endRandom->mValue >> 0x10) * 0x10e) >> 0x10);
            work->mStateFrames = 0;
            work->mState = GROW_PUFF_PAUSE;
            break;
        case GROW_PUFF_PAUSE:
            work->mStateFrames++;
            if (work->mStateFrames > work->mWaitFrameCount) {
                work->mState = GROW_PUFF_START;
            }
            break;
        case GROW_PUFF_REMOVE:
            FreePictureAndClearPointer((&work->mPicture));
            work->mRemoveRequested = TRUE;
            break;
    }
}

struct SteamPuffWork *StopSteamGrowPuffs(void) {
    gSteamGrowPuffsEnabled = FALSE;
    return (struct SteamPuffWork *) &gSteamGrowPuffsEnabled;
}
