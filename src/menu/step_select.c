#include "menu/step_select.h"
#include "menu/result.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "file_path_and_open_close_commands.h"
#include "system/task_and_memory_block.h"
#include "wireless/wireless_session.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/title_menu_and_step_intro.h"
#include "graphics/text_table.h"
#include "menu/recipe_select_and_pause.h"
#include "menu/opening.h"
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
#include "cooking/stage_message.h"
#include "system/touch.h"
#include "registers.h"
#include "steps/deep_fry.h"
#include "system/memory_and_string_wrappers.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"

void StepSelectInit(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    gStepSelectNextScene = NULL;
    gStepSelectState = STEP_SELECT_LOADING;
    StepSelectInitDisplay();
    StepSelectLoadBg();
    StepSelectLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(0);
    AddTask(AdvanceStepSelect, 0x10);
    AddTask(ScrollStepSelectBg, 0x10);
    task->mUpdateCallback = StepSelectUpdate;
    task->mExitCallback = StepSelectExit;
    SetDisplaysOn(TRUE);
    PlayMusic(1);
}

void StepSelectUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gStepSelectNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
    }
}

void StepSelectExit(void) {
    s32 fileIndex;
    struct PictureFiles *files;

    DeleteAllTexts();
    FreeAllPictures();
    FreeAllShapes();
    files = gStepSelectFiles;
    fileIndex = 0;
    do {
        ReleasePictureFiles(files);
        fileIndex++;
        files++;
    } while (fileIndex < 7);
}

s32 StepSelectInitDisplay(void) {
    s32 power;

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    reg_GXS_DB_DISPCNT =
        (reg_GXS_DB_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void StepSelectLoadBg(void) {
    struct BackgroundFileNames backgrounds[3] = {
        {{3, "data/com/bg/cook_U_BG00.NCGR", "data/com/bg/cook_U_BG00.NCLR", "data/com/bg/cook_U_BG00.NSCR"}, 0, 0, 1},
        {{7, "data/com/bg/cook_U_BG00.NCGR", "data/com/bg/cook_U_BG00.NCLR", "data/com/bg/cook_U_BG00.NSCR"}, 0, 0, 1},
        {{4, "data/com/bg/cook_U_BG00.NCGR", 0, "data/com/bg/cook_U_BG02.NSCR"}, 0, 2, 3},
    };

    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadBackground(&backgrounds[2], NULL);
}

void ScrollStepSelectBg(void) {
    struct StepSelectScrollWork *work;
    s32 subScroll;
    s32 mainScroll;

    work = GetCurrentTask();
    work->mScrollFrames = work->mScrollFrames + 1;
    subScroll = -work->mScrollFrames;
    reg_G2S_DB_BG3OFS = 0x1ff & (subScroll / 4);
    mainScroll = work->mScrollFrames;
    reg_G2_BG3OFS = 0x1ff & (mainScroll / 4);
}

void StepSelectLoad(void) {
    s32 fileIndex;
    struct PictureFileNames fileNames[7] = {
        {{0, 0, "data/is/menu/obj/info_D00_oj00*.NCBR", "data/is/menu/obj/info_D00_oj000.NCER",
          "data/is/menu/obj/info_D00_oj000.NANR", "data/is/menu/obj/info_D00_oj000.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_D00_oj01.NCBR", "data/is/menu/obj/info_D00_oj01.NCER", 0,
          "data/is/menu/obj/info_D00_oj01.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/is/menu/obj/info_U00_oj00.NCGR", 0, "data/is/menu/obj/info_U00_oj00.NCER",
          "data/is/menu/obj/info_U00_oj00.NANR", "data/is/menu/obj/info_U00_oj00.NCLR"}},
        {{2, "data/com/obj/cook_U_oj00.NCGR", 0, "data/com/obj/cook_U_oj00.NCER", "data/com/obj/cook_U_oj00.NANR"}},
        {{2, "data/is/menu/obj/info_U03_oj00*.NCGR", 0, "data/is/menu/obj/info_U03_oj000.NCER",
          "data/is/menu/obj/info_U03_oj000.NANR"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    for (fileIndex = 0; fileIndex < 7; fileIndex++) {
        LoadPictureFiles(&fileNames[fileIndex], &gStepSelectFiles[fileIndex]);
    }
    LoadPaletteRange(1, 2, 5, 3, "data/com/obj/cook_U_oj00.NCLR");
    LoadPaletteRange(1, 2, 3, 1, "data/is/menu/obj/info_U03_oj000.NCLR");
    LoadFontPalette(3);
}

#define STEP_SELECT_STATE_SETUP 0
#define STEP_SELECT_STATE_WAIT_INTRO 1
#define STEP_SELECT_STATE_OPEN 2
#define STEP_SELECT_STATE_CHECK_CHANGE 3
#define STEP_SELECT_STATE_WAIT_OPEN 4
#define STEP_SELECT_STATE_WAIT_CHANGE_PICK 5
#define STEP_SELECT_STATE_SHOWN 0xa
#define STEP_SELECT_STATE_REOPEN_DELAY 0x42
#define STEP_SELECT_STATE_WAIT_NAME_CHANGE 0x56
#define STEP_SELECT_STATE_WAIT_NAME_HIDE 0x57
#define STEP_SELECT_STATE_REBUILD_CARDS 0x58
#define STEP_SELECT_STATE_CLOSE 0x63

// gStepCheerRequest: what the cheer bubble is asked to comment on.
#define STEP_CHEER_NONE 0
#define STEP_CHEER_NEXT 1
#define STEP_CHEER_CHANGED 2
#define STEP_CHEER_KEPT 3

void AdvanceStepSelect(void) {
    struct StepSelectWork *work;
    struct CookingState *cooking;
    s32 pick;
    struct RecipeChange *recipeChange;
    s32 clearIndex;
    s32 added;
    s32 stepPos;
    s32 stepId;
    struct Recipe *recipe;
    struct Picture *picture;

    GetPressedTouch();
    work = GetCurrentTask();
    cooking = GetCooking();
    switch (work->mState) {
        case STEP_SELECT_STATE_SETUP:
            cooking->mStepStatus = STEP_STATUS_IDLE;
            CreateStepSelectPictures(work);
            CreateStepCards(0);
            gStepCheerRequest = STEP_CHEER_NEXT;
            AddTask(AdvanceBackButton, 0x10);
            AddTask(AdvanceCheerBubble, 0x10);
            work->mState++;
            break;
        case STEP_SELECT_STATE_WAIT_INTRO:
            if (IsFadingIn() != 0) {
                return;
            }
            if (GetPictureAnimFrame(work->mIntroPicture) < 9) {
                return;
            }
            SetPictureAnimSpeed(work->mAfterIntroPicture, 0x3000);
            work->mAfterIntroPicture->mAlpha = 0x1f;
            PrintRecipeName();
            work->mState++;
            break;
        case STEP_SELECT_STATE_OPEN:
            if (cooking->mRecipe->mStepIds[cooking->mRecipeStepIndex] < RECIPE_CHANGE_ID_BASE) {
                SetPictureAnimSpeed(work->mOpenClosePicture, 0x2000);
                SetPictureAnimSpeed(work->mLeftOpenClosePicture, 0x2000);
                PlaySoundEffect(5);
            }
            work->mState++;
            break;
        case STEP_SELECT_STATE_CHECK_CHANGE:
            if (cooking->mCookMode == COOK_MODE_RECIPE) {
                if (cooking->mRecipe->mStepIds[cooking->mRecipeStepIndex] <= RECIPE_CHANGE_ID_BASE) {
                    work->mState = STEP_SELECT_STATE_WAIT_OPEN;
                    return;
                }
                AddTask(AdvanceRecipeChangeMenu, 0x10);
                work->mState = STEP_SELECT_STATE_WAIT_CHANGE_PICK;
                return;
            }
            work->mState = STEP_SELECT_STATE_WAIT_OPEN;
            break;
        case STEP_SELECT_STATE_WAIT_OPEN:
            if (GetPictureAnimFrame(work->mOpenClosePicture) < 3) {
                return;
            }
            PrintStepInfo();
            if (cooking->mCookMode == COOK_MODE_PRACTICE) {
                CreateStepArrows();
            }
            gStepSelectState = STEP_SELECT_READY;
            work->mState = STEP_SELECT_STATE_SHOWN;
            break;
        case STEP_SELECT_STATE_WAIT_CHANGE_PICK:
            pick = gRecipeChangePick;
            if (pick == -1) {
                return;
            }
            recipeChange = cooking->mRecipeChange;
            if (pick != recipeChange->mCount - 1) {
                cooking->mRecipeId = recipeChange->mOptions[pick].mRecipeId;
                cooking->mRecipe = GetRecipe(cooking->mRecipeId);
                cooking->mRecipeStepIndex = cooking->mRecipeChange->mOptions[gRecipeChangePick].mRecipeStepIndex;
                for (clearIndex = cooking->mStepIndex; clearIndex < 0x28; clearIndex++) {
                    cooking->mSteps[clearIndex].mStepId = 0;
                }
                added = 0;
                cooking->mStepCount = cooking->mStepIndex;
                for (stepPos = cooking->mRecipeStepIndex;
                     (stepId = (recipe = cooking->mRecipe)->mStepIds[stepPos]) != 0; stepPos++) {
                    if (stepId < STEP_ID_END) {
                        cooking->mSteps[cooking->mStepIndex + added].mStepId = recipe->mStepIds[stepPos];
                        added++;
                        cooking->mStepCount++;
                    }
                }
                RefreshCurrentStep();
                gRebuildStepCards = TRUE;
                work->mState = STEP_SELECT_STATE_REBUILD_CARDS;
                work->mStateFrames = 0;
                gStepCheerRequest = STEP_CHEER_CHANGED;
            } else {
                cooking->mRecipeStepIndex = cooking->mRecipeStepIndex + 1;
                work->mStateFrames = 0xa;
                work->mState = STEP_SELECT_STATE_REOPEN_DELAY;
                gStepCheerRequest = STEP_CHEER_KEPT;
            }
            gRecipeChangePick = 0;
            break;
        case STEP_SELECT_STATE_REOPEN_DELAY:
            work->mStateFrames--;
            if (work->mStateFrames >= 0) {
                return;
            }
            PlaySoundEffect(5);
            SetPictureAnimSpeed(work->mOpenClosePicture, 0x2000);
            SetPictureAnimSpeed(work->mLeftOpenClosePicture, 0x2000);
            work->mState = STEP_SELECT_STATE_WAIT_OPEN;
            break;
        case STEP_SELECT_STATE_SHOWN:
            if (work->mStateFrames == 0) {
                PlaySoundEffect(0x15);
            }
            work->mStateFrames++;
            if (gStepSelectState != STEP_SELECT_PICKED) {
                return;
            }
            RestartPictureAnim(3, work->mOpenClosePicture);
            RestartPictureAnim(3, work->mLeftOpenClosePicture);
            SetPictureAnimSpeed(work->mOpenClosePicture, 0x2000);
            SetPictureAnimSpeed(work->mLeftOpenClosePicture, 0x2000);
            PlaySoundEffect(0x16);
            gStepCheerRequest = STEP_CHEER_NONE;
            work->mStateFrames = 0;
            work->mState = STEP_SELECT_STATE_CLOSE;
            break;
        case STEP_SELECT_STATE_REBUILD_CARDS:
            CreateStepCards(cooking->mStepIndex);
            gRebuildStepCards = FALSE;
            RestartPictureAnim(3, work->mRecipeChangePicture);
            SetPictureAnimSpeed(work->mRecipeChangePicture, 0x4000);
            DeleteTextsOfKind(PICTURE_KIND_SUB);
            work->mState--;
            break;
        case STEP_SELECT_STATE_WAIT_NAME_HIDE:
            if (IsPictureAnimFinished(work->mRecipeChangePicture) != TRUE) {
                return;
            }
            picture = work->mRecipeChangePicture;
            SetPictureAnim(picture, picture->mImageIndex);
            SetPictureAnimSpeed(work->mRecipeChangePicture, 0x4000);
            work->mState--;
            break;
        case STEP_SELECT_STATE_WAIT_NAME_CHANGE:
            if (IsPictureAnimFinished(work->mRecipeChangePicture) != TRUE) {
                return;
            }
            PrintRecipeName();
            PlaySoundEffect(5);
            SetPictureAnimSpeed(work->mOpenClosePicture, 0x2000);
            SetPictureAnimSpeed(work->mLeftOpenClosePicture, 0x2000);
            work->mState = STEP_SELECT_STATE_CHECK_CHANGE;
            break;
        case STEP_SELECT_STATE_CLOSE:
            if (GetPictureAnimFrame(work->mOpenClosePicture) == 6 && work->mStateFrames == 0) {
                PlaySoundEffect(6);
                work->mStateFrames = 1;
            }
            if (IsPictureAnimFinished(work->mOpenClosePicture) == TRUE) {
                gStepSelectState = STEP_SELECT_LEAVING;
                if (work->mNextSceneFunc != NULL) {
                    work->mStateFrames++;
                    if (work->mStateFrames > 0x18) {
                        gStepSelectNextScene = work->mNextSceneFunc;
                        work->mNextSceneFunc = NULL;
                    }
                }
            }
            if (GetPictureAnimFrame(work->mOpenClosePicture) != 5) {
                return;
            }
            DeleteTextsOfKind(PICTURE_KIND_MAIN);
            break;
    }
}

void CreateStepSelectPictures(struct StepSelectWork *work) {
    GetCooking();
    work->mOpenClosePicture = CreatePicture(PICTURE_KIND_3D_CELL, gStepSelectFiles, -1, 0, 0);
    PlacePicture(work->mOpenClosePicture, 0x80, 0x60, 0x1e);
    SetPictureAnimSpeed(work->mOpenClosePicture, 0);
    work->mLeftOpenClosePicture = CreatePicture(PICTURE_KIND_3D_CELL, gStepSelectFiles, -1, 1, 0);
    PlacePicture(work->mLeftOpenClosePicture, 0x80, 0x60, 0x1e);
    SetPictureAnimSpeed(work->mLeftOpenClosePicture, 0);
    work->mCounterPicture = CreatePicture(PICTURE_KIND_3D_CELL, gStepSelectFiles, 1, -1, 0);
    PlacePicture(work->mCounterPicture, 0x80, 0x60, 0x3c);
    work->mBoardPicture = CreatePicture(PICTURE_KIND_3D_CELL, gStepSelectFiles, 0, -1, PICTURE_SCALED);
    PlacePicture(work->mBoardPicture, 0x80, 0x64, 0x3c);
    work->mBoardPicture->mScaleX = 0x1080;
    work->mBoardPicture->mScaleY = 0x1200;
    work->mRecipeChangePicture = CreatePicture(PICTURE_KIND_3D_CELL, gStepSelectFiles, 4, -1, 0);
    PlacePicture(work->mRecipeChangePicture, 0x80, 0x60, 0x1d);
    work->mRecipeChangePicture = CreatePicture(PICTURE_KIND_SUB, &gStepSelectFiles[3], -1, 5, 0);
    PlacePicture(work->mRecipeChangePicture, 0x80, 0x60, 2);
    SetPictureAnimSpeed(work->mRecipeChangePicture, 0x3000);
    work->mEyePicture = CreatePicture(PICTURE_KIND_SUB, &gStepSelectFiles[4], -1, 3, PICTURE_KEEP_LOOK);
    PlacePicture(work->mEyePicture, 0x80, 0x60, 0);
    work->mIntroPicture = CreatePicture(PICTURE_KIND_SUB, &gStepSelectFiles[3], -1, 1, 0);
    PlacePicture(work->mIntroPicture, 0x80, 0x60, 2);
    SetPictureAnimSpeed(work->mIntroPicture, 0x3000);
    work->mAfterIntroPicture = CreatePicture(PICTURE_KIND_SUB, &gStepSelectFiles[3], -1, 2, 0);
    PlacePicture(work->mAfterIntroPicture, 0x80, 0x60, 1);
    SetPictureAnimSpeed(work->mAfterIntroPicture, 0);
    work->mAfterIntroPicture->mAlpha = 0;
}

s32 gStepArrowMovedBits;
s32 gRecipeChangePick;
s32 gStepCheerRequest;

s32 gStepSelectState;
s32 gRebuildStepCards;

void CreateStepArrows(void) {
    s32 arrowIndex;

    GetCooking();
    for (arrowIndex = 0; arrowIndex < 2; arrowIndex++) {
        ((struct StepArrowWork *) AddTask(AdvanceStepArrow, 0x10))->mArrowIndex = arrowIndex;
    }
}

#define STEP_ARROW_SETUP 0
#define STEP_ARROW_POP_IN 1
#define STEP_ARROW_POP_OUT 2
#define STEP_ARROW_SHOWN 3
#define STEP_ARROW_REMOVE 0x63

void AdvanceStepArrow(void) {
    struct CookingState *cooking;
    struct StepArrowWork *work;
    s32 movedBits;
    s32 state;
    struct Picture *newPicture;
    s32 popFrame;
    struct Picture *growingPicture;
    struct Picture *growingPictureCopy;
    struct Picture *settlingPicture;
    struct Picture *settlingPictureCopy;
    struct Picture *restingPicture;
    s32 shrinkFrame;
    struct Picture *swellingPicture;
    struct Picture *swellingPictureCopy;
    struct Picture *shrinkingPicture;
    struct Picture *shrinkingPictureCopy;
    struct Picture *hiddenPicture;
    s32 downIndex;
    s32 upIndex;

    cooking = GetCooking();
    work = GetCurrentTask();
    movedBits = gStepArrowMovedBits;
    if (movedBits != 0 && (movedBits & (1 << work->mArrowIndex)) != 0) {
        gStepArrowMovedBits = 0;
    }
    state = work->mState;
    switch (state) {
        case STEP_ARROW_SETUP:
            gStepArrowBusy = FALSE;
            work->mPicture =
                CreatePicture(PICTURE_KIND_3D_CELL, gStepSelectFiles, -1, work->mArrowIndex + 0xa, PICTURE_SCALED);
            if (work->mArrowIndex == 0) {
                PlacePicture(work->mPicture, 0xe, 0x7e, 9);
            } else {
                PlacePicture(work->mPicture, 0xf2, 0x7e, 9);
            }
            work->mPicture->mScaleY = 0;
            newPicture = work->mPicture;
            newPicture->mScaleX = newPicture->mScaleY;
            if (CanStepArrowMove(work, cooking) == FALSE) {
                work->mState = STEP_ARROW_SHOWN;
            } else {
                work->mState = work->mState + 1;
            }
            break;
        case STEP_ARROW_POP_IN:
            gStepArrowBusy = TRUE;
            work->mStateFrames = work->mStateFrames + 1;
            popFrame = work->mStateFrames;
            if (popFrame <= 9) {
                growingPicture = work->mPicture;
                growingPicture->mScaleX = growingPicture->mScaleX + 0x200;
                growingPictureCopy = work->mPicture;
                growingPictureCopy->mScaleY = growingPictureCopy->mScaleX;
                return;
            }
            if (popFrame <= 0xb) {
                settlingPicture = work->mPicture;
                settlingPicture->mScaleX = settlingPicture->mScaleX - 0x100;
                settlingPictureCopy = work->mPicture;
                settlingPictureCopy->mScaleY = settlingPictureCopy->mScaleX;
                return;
            }
            work->mPicture->mScaleY = 0x1000;
            restingPicture = work->mPicture;
            restingPicture->mScaleX = restingPicture->mScaleY;
            gStepArrowBusy = FALSE;
            work->mStateFrames = 0;
            work->mState = STEP_ARROW_SHOWN;
            break;
        case STEP_ARROW_POP_OUT:
            gStepArrowBusy = TRUE;
            if (work->mPicture->mScaleX == 0) {
                work->mState = STEP_ARROW_REMOVE;
                return;
            }
            work->mStateFrames = work->mStateFrames + 1;
            shrinkFrame = work->mStateFrames;
            if (shrinkFrame <= 2) {
                swellingPicture = work->mPicture;
                swellingPicture->mScaleX = swellingPicture->mScaleX + 0x100;
                swellingPictureCopy = work->mPicture;
                swellingPictureCopy->mScaleY = swellingPictureCopy->mScaleX;
                return;
            }
            if (shrinkFrame <= 9) {
                shrinkingPicture = work->mPicture;
                shrinkingPicture->mScaleX = shrinkingPicture->mScaleX - 0x200;
                shrinkingPictureCopy = work->mPicture;
                shrinkingPictureCopy->mScaleY = shrinkingPictureCopy->mScaleX;
                return;
            }
            work->mPicture->mScaleY = 0;
            hiddenPicture = work->mPicture;
            hiddenPicture->mScaleX = hiddenPicture->mScaleY;
            work->mStateFrames = 0;
            if (gStepSelectState != STEP_SELECT_READY) {
                work->mState = STEP_ARROW_REMOVE;
            } else {
                work->mState = STEP_ARROW_SHOWN;
            }
            gStepArrowBusy = FALSE;
            break;
        case STEP_ARROW_SHOWN:
            if (gStepSelectState != STEP_SELECT_READY) {
                work->mState = STEP_ARROW_POP_OUT;
                return;
            }
            if (IsPicturePressed(work->mPicture, gStepArrowBusy) == 0 && gStepArrowMovedBits == 0) {
                return;
            }
            if (gStepArrowMovedBits == 0) {
                if (work->mArrowIndex == 0) {
                    downIndex = cooking->mStepIndex;
                    if (downIndex == 0) {
                        return;
                    }
                    cooking->mStepIndex = downIndex - 1;
                } else {
                    upIndex = cooking->mStepIndex;
                    if (upIndex == cooking->mStepCount - 1) {
                        return;
                    }
                    cooking->mStepIndex = upIndex + 1;
                }
                gStepArrowMovedBits = 1 << work->mArrowIndex;
                RefreshCurrentStep();
                PrintStepInfo();
                PlaySoundEffect(7);
            }
            if (CanStepArrowMove(work, cooking) == FALSE) {
                if (work->mPicture->mScaleX == 0) {
                    return;
                }
                gStepArrowBusy = TRUE;
                PlaySoundEffect(0x16);
                work->mState = STEP_ARROW_POP_OUT;
                return;
            }
            if (work->mPicture->mScaleX != 0) {
                return;
            }
            gStepArrowBusy = TRUE;
            PlaySoundEffect(0x15);
            work->mState = STEP_ARROW_POP_IN;
            break;
    }
}

BOOL CanStepArrowMove(struct StepArrowWork *work, struct CookingState *cooking) {
    if (work->mArrowIndex == 0) {
        if (cooking->mStepIndex == 0) {
            return FALSE;
        }
    } else if (cooking->mStepIndex == cooking->mStepCount - 1) {
        return FALSE;
    }
    return TRUE;
}

void CreateStepCards(s32 first) {
    s32 i;
    struct CookingState *cooking;

    i = first;
    cooking = GetCooking();
    if (cooking->mSteps[i].mStepId == 0) {
        return;
    }
    do {
        ((struct StepCardWork *) AddTask(AdvanceStepCard, 0x10))->mStepIndex = i;
        i++;
    } while (cooking->mSteps[i].mStepId != 0);
}

#define STEP_CARD_SETUP 0
#define STEP_CARD_SHOWN 1
#define STEP_CARD_REMOVE 0x63
#define STEP_CARD_LEAVE_SCENE 0xc7

void AdvanceStepCard(void) {
    s16 posX;
    s16 posY;
    struct CookingState *cooking;
    struct StepCardWork *work;
    s32 selectState;
    struct Picture *picture;
    s32 axis;
    s32 scaleX;
    s32 scaleY;
    u16 newScaleX;
    u16 newScaleY;
    s32 shrinking;
    struct Picture *smallPicture;
    s32 flippedToGrow;
    struct Picture *largePicture;
    s32 flippedToShrink;
    struct Picture *restScalePicture;
    struct RandomState *random;
    s32 moveFrames;
    s32 movingBack;
    struct Picture *lowPicture;
    s32 flippedForward;
    struct Picture *highPicture;
    s32 flippedBack;
    struct Picture *restPicture;
    struct RandomState *moveRandom;

    cooking = GetCooking();
    work = GetCurrentTask();
    switch (work->mState) {
        case STEP_CARD_SETUP:
            work->mPicture =
                CreatePicture(PICTURE_KIND_3D_CELL, &gStepSelectFiles[1],
                              GetStepInfo(cooking->mSteps[work->mStepIndex].mStepId)->mGameKind, -1, PICTURE_SCALED);
            PlaceStepCard(work);
            work->mState = work->mState + 1;
            break;
        case STEP_CARD_SHOWN:
            selectState = gStepSelectState;
            if (selectState <= STEP_SELECT_READY) {
                if (gStepArrowMovedBits != 0) {
                    PlaceStepCard(work);
                    work->mWaitFrames = work->mWaitFrames + 1;
                }
                if (gRebuildStepCards != FALSE && cooking->mStepIndex <= work->mStepIndex) {
                    work->mState = STEP_CARD_REMOVE;
                }
                if (work->mStepIndex - cooking->mStepIndex == 0 &&
                    IsPicturePressed(work->mPicture, gRecipeChangePick | gStepSelectState) != 0) {
                    PlaySoundEffect(2);
                    AddTask(AdvanceStepPickEffect, 0x10);
                    work->mNextSceneFunc = cooking->mStepInfo->mSceneFunc;
                    gStepSelectState = STEP_SELECT_PICKED;
                }
            } else if (selectState == STEP_SELECT_LEAVING && work->mNextSceneFunc != NULL) {
                work->mState = STEP_CARD_LEAVE_SCENE;
            }
            picture = work->mPicture;
            axis = work->mStretchAxis;
            scaleX = picture->mScaleX;
            scaleY = picture->mScaleY;
            posX = picture->mX;
            posY = picture->mY;
            if (axis != -1) {
                if (work->mShrinking != FALSE) {
                    newScaleX = scaleX - 0x100;
                    newScaleY = scaleY - 0x100;
                } else {
                    newScaleX = scaleX + 0x100;
                    newScaleY = scaleY + 0x100;
                }
                if (axis == 0) {
                    picture->mScaleX = newScaleX;
                    work->mPicture->mScaleY = newScaleY;
                } else if (axis == 1) {
                    picture->mScaleX = newScaleX;
                } else if (axis == 2) {
                    picture->mScaleY = newScaleY;
                }
                shrinking = work->mShrinking;
                if (shrinking != FALSE) {
                    smallPicture = work->mPicture;
                    if (smallPicture->mScaleX < 0xc00 || smallPicture->mScaleY < 0xc00) {
                        flippedToGrow = shrinking == FALSE;
                        work->mShrinking = flippedToGrow;
                        work->mStretchTurnCount = work->mStretchTurnCount + 1;
                    }
                } else {
                    largePicture = work->mPicture;
                    if (largePicture->mScaleX > 0x1400 || largePicture->mScaleY > 0x1400) {
                        flippedToShrink = shrinking == FALSE;
                        work->mShrinking = flippedToShrink;
                        work->mStretchTurnCount = work->mStretchTurnCount + 1;
                    }
                }
                if (work->mStretchTurnCount >= 2) {
                    restScalePicture = work->mPicture;
                    if (restScalePicture->mScaleX == 0x1000 && restScalePicture->mScaleY == 0x1000) {
                        work->mStretchTurnCount = 0;
                        random = GetRandomState();
                        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                        work->mStretchAxis = (u16) ((u32) ((random->mValue >> 0x10) * 3) >> 0x10);
                    }
                }
            }
            if (work->mMoveAxis == -1) {
                return;
            }
            work->mMoveFrames = work->mMoveFrames + 1;
            moveFrames = work->mMoveFrames;
            if (moveFrames % 3 != 0) {
                return;
            }
            if (work->mMoveBack != FALSE) {
                posX--;
                posY--;
            } else {
                posX++;
                posY++;
            }
            if (work->mMoveAxis == 0) {
                work->mPicture->mX = posX;
            } else {
                work->mPicture->mY = posY;
            }
            movingBack = work->mMoveBack;
            if (movingBack != FALSE) {
                lowPicture = work->mPicture;
                if (lowPicture->mX < work->mBaseX - 1 || lowPicture->mY < work->mBaseY - 1) {
                    flippedForward = movingBack == FALSE;
                    work->mMoveBack = flippedForward;
                    work->mMoveTurnCount = work->mMoveTurnCount + 1;
                }
            } else {
                highPicture = work->mPicture;
                if (highPicture->mX > work->mBaseX + 1 || highPicture->mY > work->mBaseY + 1) {
                    flippedBack = movingBack == FALSE;
                    work->mMoveBack = flippedBack;
                    work->mMoveTurnCount = work->mMoveTurnCount + 1;
                }
            }
            if (work->mMoveTurnCount < 2) {
                return;
            }
            restPicture = work->mPicture;
            if (restPicture->mX != work->mBaseX) {
                return;
            }
            if (restPicture->mY != work->mBaseY) {
                return;
            }
            work->mMoveTurnCount = 0;
            moveRandom = GetRandomState();
            moveRandom->mValue = moveRandom->mMultiplier * moveRandom->mValue + moveRandom->mIncrement;
            work->mMoveAxis = (u16) ((u32) ((moveRandom->mValue >> 0x10) * 2) >> 0x10);
            break;
        case STEP_CARD_REMOVE:
            FreePictureAndClearPointer((&work->mPicture));
            work->mRemoveRequested = TRUE;
            break;
        case STEP_CARD_LEAVE_SCENE:
            work->mWaitFrames = work->mWaitFrames + 1;
            if (work->mWaitFrames <= 0x14) {
                return;
            }
            FreePictureAndClearPointer((&work->mPicture));
            work->mRemoveRequested = TRUE;
            cooking->mSteps[cooking->mStepIndex].mResult = STEP_RESULT_POOR;
            gStepSelectNextScene = work->mNextSceneFunc;
            cooking->mStepStatus = STEP_STATUS_PLAYING;
            StopMusic();
            break;
    }
}

// Places the card of one step from its distance to the current step.
void PlaceStepCard(struct StepCardWork *work) {
    s32 offset;
    s32 distance;
    struct RandomState *stretchRandom;
    struct RandomState *shrinkRandom;
    struct RandomState *axisRandom;
    struct RandomState *backRandom;
    s16 posX;
    struct Picture *clampedPicture;
    struct Picture *scaledPicture;
    struct Picture *placedPicture;
    s32 centerDistance;

    offset = work->mStepIndex - GetCooking()->mStepIndex;
    distance = offset < 0 ? -offset : offset;
    if (offset == 0) {
        stretchRandom = GetRandomState();
        stretchRandom->mValue = stretchRandom->mMultiplier * stretchRandom->mValue + stretchRandom->mIncrement;
        work->mStretchAxis = (u16) ((u32) ((stretchRandom->mValue >> 0x10) * 3) >> 0x10);
        shrinkRandom = GetRandomState();
        shrinkRandom->mValue = shrinkRandom->mMultiplier * shrinkRandom->mValue + shrinkRandom->mIncrement;
        work->mShrinking = (u16) ((u32) ((shrinkRandom->mValue >> 0x10) * 2) >> 0x10);
        work->mMoveAxis = -1;
        work->mPicture->mScaleX = 0x1000;
        work->mPicture->mScaleY = 0x1000;
        PlacePicture(work->mPicture, (s16) (offset * 0x30 + 0x80), 0x96, 0x28);
    } else {
        work->mStretchAxis = -1;
        axisRandom = GetRandomState();
        axisRandom->mValue = axisRandom->mMultiplier * axisRandom->mValue + axisRandom->mIncrement;
        work->mMoveAxis = (u16) ((u32) ((axisRandom->mValue >> 0x10) * 2) >> 0x10);
        backRandom = GetRandomState();
        backRandom->mValue = backRandom->mMultiplier * backRandom->mValue + backRandom->mIncrement;
        work->mMoveBack = (u16) ((u32) ((backRandom->mValue >> 0x10) * 2) >> 0x10);
        posX = distance > 4 ? (s16) 0x12c : (s16) (offset * (0x30 - (distance << 2)) + 0x80);
        PlacePicture(work->mPicture, posX, 0x90, 0x28);
        work->mPicture->mScaleX = 0x1000 - distance * 0x300;
        clampedPicture = work->mPicture;
        if (clampedPicture->mScaleX > 0x1000) {
            clampedPicture->mScaleX = 0x1000;
        }
        scaledPicture = work->mPicture;
        scaledPicture->mScaleY = scaledPicture->mScaleX;
    }
    work->mUnk_34 = 0;
    work->mStretchTurnCount = work->mUnk_34;
    work->mMoveFrames = 0;
    work->mMoveTurnCount = work->mMoveFrames;
    placedPicture = work->mPicture;
    centerDistance = 0x80 - placedPicture->mX;
    if (centerDistance < 0) {
        centerDistance = -centerDistance;
    }
    SetPictureAlpha(placedPicture, 0x1f - centerDistance / 7);
    work->mBaseX = work->mPicture->mX;
    work->mBaseY = work->mPicture->mY;
}

void PrintRecipeName(void) {
    struct CookingState *cooking;
    struct TextParams *params;

    cooking = GetCooking();
    if (cooking->mCookMode == COOK_MODE_MIX) {
        params = SetupTextParams(7);
        StrcpyWrapper(params->mString, "%");
        StrcatWrapper(params->mString, GetMixName(cooking->mMixRecipeId, cooking->mBaseRecipeId));
        CreateTextFromTable(7, &gStepSelectFiles[6]);
        return;
    }
    SetupTextParams(4)->mString = cooking->mRecipe->mName;
    CreateTextFromTable(4, &gStepSelectFiles[6]);
}

void PrintStepInfo(void) {
    struct CookingState *cooking;

    cooking = GetCooking();
    DeleteTextsOfKind(PICTURE_KIND_MAIN);
    SetupTextParams(5)->mString = cooking->mStepInfo->mTitle;
    CreateTextFromTable(5, &gStepSelectFiles[2]);
    SetupTextParams(6)->mString = cooking->mStepInfo->mInstructions;
    CreateTextFromTable(6, &gStepSelectFiles[2]);
}

#define CHANGE_MENU_SETUP 0
#define CHANGE_MENU_POP_IN 1
#define CHANGE_MENU_SHOWN 3
#define CHANGE_MENU_PICKED 4
#define CHANGE_MENU_POP_OUT 5
#define CHANGE_MENU_REMOVE 0x63

void AdvanceRecipeChangeMenu(void) {
    s32 count;
    s32 textId;
    struct CookingState *cooking;
    struct RecipeChangeMenuWork *work;
    s32 i;
    s32 state;
    struct Picture *headingPicture;
    struct Picture *optionPicture;
    s32 startFrame;
    s32 frames;
    struct TextParams *params;
    struct TextParams *paramsCopy;
    s32 popFrame;
    struct Picture *settlingPicture;
    struct Picture *settlingPictureCopy;
    struct Picture *restingPicture;
    struct Picture *growingPicture;
    struct Picture *growingPictureCopy;
    s32 leaveStart;
    s32 leaveFrames;
    s32 shrinkFrame;
    struct Picture *shrinkingPicture;
    struct Picture *shrinkingPictureCopy;
    struct Picture *hiddenPicture;
    struct Picture *swellingPicture;
    struct Picture *swellingPictureCopy;

    cooking = GetCooking();
    work = GetCurrentTask();
    cooking->mRecipeChange = GetRecipeChange(cooking->mRecipeChangeIndex);
    state = work->mState;
    count = cooking->mRecipeChange->mCount;
    switch (state) {
        case CHANGE_MENU_SETUP:
            gRecipeChangePick = -1;
            work->mPictures[count] = CreatePicture(PICTURE_KIND_3D_CELL, gStepSelectFiles, 2, -1, PICTURE_SCALED);
            PlacePicture(work->mPictures[count], 0x80, 0x20, 6);
            work->mPictures[count]->mScaleY = 0;
            headingPicture = work->mPictures[count];
            headingPicture->mScaleX = headingPicture->mScaleY;
            for (i = 0; i < cooking->mRecipeChange->mCount; i++) {
                work->mPictures[i] = CreatePicture(PICTURE_KIND_3D_CELL, gStepSelectFiles, -1, 2, PICTURE_SCALED);
                PlacePicture(work->mPictures[i], 0x80, (s16) (i * 0x1e + 0x4e), 5);
                RandomizePictureAnimTime(work->mPictures[i]);
                work->mPopStarts[i] = i * 2 + 2;
                work->mPictures[i]->mScaleY = 0;
                optionPicture = work->mPictures[i];
                optionPicture->mScaleX = optionPicture->mScaleY;
            }
            work->mStateFrames = 0;
            SetTextsVisible(PICTURE_KIND_MAIN, FALSE);
            work->mState = work->mState + 1;
            break;
        case CHANGE_MENU_POP_IN:
            work->mStateFrames = work->mStateFrames + 1;
            for (i = 0; i < cooking->mRecipeChange->mCount + 1; i++) {
                startFrame = work->mPopStarts[i];
                frames = work->mStateFrames;
                if (frames >= startFrame) {
                    if (frames - startFrame == 8) {
                        if (i != count) {
                            textId = 2;
                            if (((struct SaveData *) GetSaveData())
                                    ->mRecipes[cooking->mRecipeChange->mOptions[i].mRecipeId]
                                    .mUnlockOrder != 0) {
                                textId = 1;
                            }
                            params = SetupTextParams(textId + 8);
                            paramsCopy = params;
                            params->mX = 0x80;
                            params->mY = i * 0x1e + 0x4e;
                            StrcpyWrapper(paramsCopy->mString + 1,
                                          cooking->mRecipeChange->mOptions[i].mNames[GetLanguage()]);
                            work->mTextSlots[i] = CreateTextFromTable(textId + 8, &gStepSelectFiles[2]);
                        } else {
                            PlaySoundEffect(0x15);
                            SetupTextParams(8);
                            work->mTextSlots[i] = CreateTextFromTable(8, &gStepSelectFiles[2]);
                        }
                    }
                    popFrame = work->mStateFrames - work->mPopStarts[i];
                    if (popFrame <= 9) {
                        growingPicture = work->mPictures[i];
                        growingPicture->mScaleX = growingPicture->mScaleX + 0x200;
                        growingPictureCopy = work->mPictures[i];
                        growingPictureCopy->mScaleY = growingPictureCopy->mScaleX;
                    } else if (popFrame <= 0xb) {
                        settlingPicture = work->mPictures[i];
                        settlingPicture->mScaleX = settlingPicture->mScaleX - 0x100;
                        settlingPictureCopy = work->mPictures[i];
                        settlingPictureCopy->mScaleY = settlingPictureCopy->mScaleX;
                    } else {
                        (work->mPictures[i])->mScaleY = 0x1000;
                        restingPicture = work->mPictures[i];
                        restingPicture->mScaleX = restingPicture->mScaleY;
                        if (i == cooking->mRecipeChange->mCount - 1) {
                            work->mStateFrames = 0;
                            work->mState = CHANGE_MENU_SHOWN;
                        }
                    }
                }
            }
            break;
        case CHANGE_MENU_SHOWN:
            for (i = 0; i < cooking->mRecipeChange->mCount; i++) {
                if (IsPicturePressed(work->mPictures[i], 0) != 0) {
                    work->mPickedIndex = i;
                    FreePictureAnim(work->mPictures[i]);
                    SetPictureCell(work->mPictures[i], 5);
                    work->mStateFrames = 0;
                    work->mState = work->mState + 1;
                    if (i == cooking->mRecipeChange->mCount - 1) {
                        PlaySoundEffect(3);
                    } else {
                        PlaySoundEffect(7);
                    }
                }
            }
            break;
        case CHANGE_MENU_PICKED:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= 4) {
                return;
            }
            for (i = cooking->mRecipeChange->mCount; i > 0; i--) {
                work->mPopStarts[i] = i * 2 + 2;
            }
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            break;
        case CHANGE_MENU_POP_OUT:
            work->mStateFrames = work->mStateFrames + 1;
            for (i = 0; i < cooking->mRecipeChange->mCount + 1; i++) {
                leaveStart = work->mPopStarts[i];
                leaveFrames = work->mStateFrames;
                if (leaveFrames >= leaveStart) {
                    if (leaveFrames - leaveStart == 4) {
                        if (i != count) {
                            DeleteText(SetupTextParams(9)->mPictureKind, work->mTextSlots[i]);
                        } else {
                            DeleteText(SetupTextParams(8)->mPictureKind, work->mTextSlots[i]);
                            gRecipeChangePick = work->mPickedIndex;
                            PlaySoundEffect(0x16);
                        }
                    }
                    shrinkFrame = work->mStateFrames - work->mPopStarts[i];
                    if (shrinkFrame <= 2) {
                        swellingPicture = work->mPictures[i];
                        swellingPicture->mScaleX = swellingPicture->mScaleX + 0x100;
                        swellingPictureCopy = work->mPictures[i];
                        swellingPictureCopy->mScaleY = swellingPictureCopy->mScaleX;
                    } else if (shrinkFrame <= 9) {
                        shrinkingPicture = work->mPictures[i];
                        shrinkingPicture->mScaleX = shrinkingPicture->mScaleX - 0x200;
                        shrinkingPictureCopy = work->mPictures[i];
                        shrinkingPictureCopy->mScaleY = shrinkingPictureCopy->mScaleX;
                    } else {
                        (work->mPictures[i])->mScaleY = 0;
                        hiddenPicture = work->mPictures[i];
                        hiddenPicture->mScaleX = hiddenPicture->mScaleY;
                        if (i == cooking->mRecipeChange->mCount) {
                            work->mStateFrames = 0;
                            work->mState = CHANGE_MENU_REMOVE;
                        }
                    }
                }
            }
            break;
        case CHANGE_MENU_REMOVE:
            for (i = 0; i < 5; i++) {
                FreePictureAndClearPointer(&work->mPictures[i]);
            }
            SetTextsVisible(PICTURE_KIND_MAIN, TRUE);
            work->mState = work->mState + 1;
            work->mRemoveRequested = TRUE;
            break;
    }
}

// 0: step select pictures
// 1: step card
// 2: main font
// 3: recipe info U00
// 4: recipe cook objects
// 5: cheer bubble
// 6: sub font
struct PictureFiles gStepSelectFiles[7];
void (*gStepSelectNextScene)();
s32 gStepArrowBusy;

#define BACK_BUTTON_SETUP 0
#define BACK_BUTTON_HIDDEN (-1)
#define BACK_BUTTON_POP_IN 1
#define BACK_BUTTON_POP_OUT 2
#define BACK_BUTTON_SHOWN 3
#define BACK_BUTTON_LEAVE_SCENE 0x63

void AdvanceBackButton(void) {
    struct BackButtonWork *work;
    s32 state;
    struct Picture *newPicture;
    s32 delay;
    s32 frames;
    s32 popFrame;
    struct Picture *growingPicture;
    struct Picture *growingPictureCopy;
    struct Picture *settlingPicture;
    struct Picture *settlingPictureCopy;
    struct Picture *restingPicture;
    s32 leaveDelay;
    s32 leaveFrames;
    s32 shrinkFrame;
    struct Picture *swellingPicture;
    struct Picture *swellingPictureCopy;
    struct Picture *shrinkingPicture;
    struct Picture *shrinkingPictureCopy;
    struct Picture *hiddenPicture;

    GetCooking();
    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case BACK_BUTTON_SETUP:
            work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gStepSelectFiles, -1, 4, PICTURE_SCALED);
            PlacePicture(work->mPicture, 0x30, 0xb4, 0x1f);
            work->mPopDelay = 5;
            RandomizePictureAnimTime(work->mPicture);
            work->mPicture->mScaleY = 0;
            newPicture = work->mPicture;
            newPicture->mScaleX = newPicture->mScaleY;
            work->mState = BACK_BUTTON_HIDDEN;
            break;
        case BACK_BUTTON_HIDDEN:
            if (gStepSelectState == STEP_SELECT_READY) {
                work->mStateFrames = 0;
                work->mState = BACK_BUTTON_POP_IN;
            }
            break;
        case BACK_BUTTON_POP_IN:
            work->mStateFrames = work->mStateFrames + 1;
            delay = work->mPopDelay;
            frames = work->mStateFrames;
            if (frames < delay) {
                return;
            }
            popFrame = frames - delay;
            if (popFrame <= 9) {
                growingPicture = work->mPicture;
                growingPicture->mScaleX = growingPicture->mScaleX + 0x200;
                growingPictureCopy = work->mPicture;
                growingPictureCopy->mScaleY = growingPictureCopy->mScaleX;
                return;
            }
            if (popFrame <= 0xb) {
                settlingPicture = work->mPicture;
                settlingPicture->mScaleX = settlingPicture->mScaleX - 0x100;
                settlingPictureCopy = work->mPicture;
                settlingPictureCopy->mScaleY = settlingPictureCopy->mScaleX;
                return;
            }
            work->mPicture->mScaleY = 0x1000;
            restingPicture = work->mPicture;
            restingPicture->mScaleX = restingPicture->mScaleY;
            work->mStateFrames = 0;
            work->mState = BACK_BUTTON_SHOWN;
            break;
        case BACK_BUTTON_POP_OUT:
            if (work->mPicture->mScaleX == 0) {
                return;
            }
            work->mStateFrames = work->mStateFrames + 1;
            leaveDelay = work->mPopDelay;
            leaveFrames = work->mStateFrames;
            if (leaveFrames < leaveDelay) {
                return;
            }
            shrinkFrame = leaveFrames - leaveDelay;
            if (shrinkFrame <= 2) {
                swellingPicture = work->mPicture;
                swellingPicture->mScaleX = swellingPicture->mScaleX + 0x100;
                swellingPictureCopy = work->mPicture;
                swellingPictureCopy->mScaleY = swellingPictureCopy->mScaleX;
                return;
            }
            if (shrinkFrame <= 9) {
                shrinkingPicture = work->mPicture;
                shrinkingPicture->mScaleX = shrinkingPicture->mScaleX - 0x200;
                shrinkingPictureCopy = work->mPicture;
                shrinkingPictureCopy->mScaleY = shrinkingPictureCopy->mScaleX;
                return;
            }
            work->mPicture->mScaleY = 0;
            hiddenPicture = work->mPicture;
            hiddenPicture->mScaleX = hiddenPicture->mScaleY;
            work->mStateFrames = 0;
            work->mState = BACK_BUTTON_LEAVE_SCENE;
            break;
        case BACK_BUTTON_SHOWN:
            if (gStepSelectState != STEP_SELECT_READY) {
                work->mState = BACK_BUTTON_POP_OUT;
                return;
            }
            if (IsPicturePressed(work->mPicture, 0) == 0) {
                return;
            }
            PlaySoundEffect(3);
            FreePictureAnim(work->mPicture);
            SetPictureCell(work->mPicture, 6);
            work->mNextSceneFunc = RecipeSelectInit;
            gStepSelectState = STEP_SELECT_PICKED;
            work->mState = BACK_BUTTON_POP_OUT;
            break;
        case BACK_BUTTON_LEAVE_SCENE:
            if (work->mNextSceneFunc == NULL) {
                return;
            }
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > 0xa) {
                gStepSelectNextScene = work->mNextSceneFunc;
                work->mNextSceneFunc = NULL;
            }
            break;
    }
}

#define CHEER_BUBBLE_SETUP 0
#define CHEER_BUBBLE_HIDDEN (-1)
#define CHEER_BUBBLE_POP_IN 1
#define CHEER_BUBBLE_POP_OUT 2
#define CHEER_BUBBLE_SHOWN 3
#define CHEER_BUBBLE_REMOVE 0x63

void AdvanceCheerBubble(void) {
    struct CheerBubbleWork *work;
    s32 state;
    struct Picture *newPicture;
    s32 popFrame;
    struct Picture *growingPicture;
    struct Picture *growingPictureCopy;
    struct Picture *settlingPicture;
    struct Picture *settlingPictureCopy;
    struct Picture *restingPicture;
    s32 shrinkFrame;
    struct Picture *swellingPicture;
    struct Picture *swellingPictureCopy;
    struct Picture *shrinkingPicture;
    struct Picture *shrinkingPictureCopy;
    struct Picture *hiddenPicture;
    s32 request;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case CHEER_BUBBLE_SETUP:
            work->mPicture = CreatePicture(PICTURE_KIND_SUB, &gStepSelectFiles[5], 9, -1, PICTURE_SCALED);
            PlacePicture(work->mPicture, 0x80, 0x60, 1);
            work->mPicture->mScaleY = 0;
            newPicture = work->mPicture;
            newPicture->mScaleX = newPicture->mScaleY;
            work->mState = CHEER_BUBBLE_HIDDEN;
            break;
        case CHEER_BUBBLE_HIDDEN:
            if (gStepCheerRequest == STEP_CHEER_NONE) {
                return;
            }
            if (gStepSelectState > STEP_SELECT_READY) {
                return;
            }
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= 0x1e) {
                return;
            }
            work->mStateFrames = 0;
            work->mState = CHEER_BUBBLE_POP_IN;
            work->mShownCheerRequest = gStepCheerRequest;
            break;
        case CHEER_BUBBLE_POP_IN:
            work->mStateFrames = work->mStateFrames + 1;
            popFrame = work->mStateFrames;
            if (popFrame <= 9) {
                growingPicture = work->mPicture;
                growingPicture->mScaleX = growingPicture->mScaleX + 0x200;
                growingPictureCopy = work->mPicture;
                growingPictureCopy->mScaleY = growingPictureCopy->mScaleX;
                if (work->mStateFrames != 6) {
                    return;
                }
                PrintStepCheer(work);
                return;
            }
            if (popFrame <= 0xb) {
                settlingPicture = work->mPicture;
                settlingPicture->mScaleX = settlingPicture->mScaleX - 0x100;
                settlingPictureCopy = work->mPicture;
                settlingPictureCopy->mScaleY = settlingPictureCopy->mScaleX;
                return;
            }
            work->mPicture->mScaleY = 0x1000;
            restingPicture = work->mPicture;
            restingPicture->mScaleX = restingPicture->mScaleY;
            work->mStateFrames = 0;
            work->mState = CHEER_BUBBLE_SHOWN;
            break;
        case CHEER_BUBBLE_POP_OUT:
            work->mStateFrames = work->mStateFrames + 1;
            shrinkFrame = work->mStateFrames;
            if (shrinkFrame <= 2) {
                swellingPicture = work->mPicture;
                swellingPicture->mScaleX = swellingPicture->mScaleX + 0x100;
                swellingPictureCopy = work->mPicture;
                swellingPictureCopy->mScaleY = swellingPictureCopy->mScaleX;
                return;
            }
            if (shrinkFrame <= 9) {
                shrinkingPicture = work->mPicture;
                shrinkingPicture->mScaleX = shrinkingPicture->mScaleX - 0x200;
                shrinkingPictureCopy = work->mPicture;
                shrinkingPictureCopy->mScaleY = shrinkingPictureCopy->mScaleX;
                if (work->mStateFrames != 4) {
                    return;
                }
                DeleteText(PICTURE_KIND_SUB, work->mTextSlot);
                return;
            }
            work->mPicture->mScaleY = 0;
            hiddenPicture = work->mPicture;
            hiddenPicture->mScaleX = hiddenPicture->mScaleY;
            work->mStateFrames = 0;
            work->mState = CHEER_BUBBLE_HIDDEN;
            break;
        case CHEER_BUBBLE_SHOWN:
            request = gStepCheerRequest;
            if (work->mShownCheerRequest != request) {
                work->mShownCheerRequest = request;
                work->mState = CHEER_BUBBLE_POP_OUT;
            }
            break;
        case CHEER_BUBBLE_REMOVE:
            FreePictureAndClearPointer((&work->mPicture));
            work->mRemoveRequested = TRUE;
            break;
    }
}

void PrintStepCheer(struct CheerBubbleWork *work) {
    struct CookingState *cooking;
    s32 mode;
    struct RandomState *random;
    s32 textId;
    s32 request;
    s32 stepIndex;

    cooking = GetCooking();
    DeleteText(PICTURE_KIND_SUB, work->mTextSlot);
    mode = cooking->mCookMode;
    if (mode == COOK_MODE_PRACTICE) {
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        textId = (u16) ((u32) ((random->mValue >> 0x10) * 2) >> 0x10) != 0 ? 0x39 : 0x40;
    } else {
        request = gStepCheerRequest;
        if ((u32) (request - STEP_CHEER_CHANGED) <= STEP_CHEER_KEPT - STEP_CHEER_CHANGED) {
            textId = request == STEP_CHEER_CHANGED ? 0x39 : 0x3f;
            if (cooking->mStepIndex == cooking->mStepCount - 1) {
                textId = 0x3a;
            }
        } else if (gRecipeChangePick != 0) {
            textId = 0x3e;
        } else {
            stepIndex = cooking->mStepIndex;
            if (stepIndex == 0) {
                textId = 0x39;
                if (mode == COOK_MODE_MIX && cooking->mRecipeId == cooking->mBaseRecipeId) {
                    textId = cooking->mSteps[stepIndex - 1].mResult + 0x3b;
                }
            } else if (stepIndex == cooking->mStepCount - 1) {
                textId = 0x3a;
                if (mode == COOK_MODE_MIX && cooking->mRecipeId == cooking->mMixRecipeId) {
                    textId = cooking->mSteps[stepIndex - 1].mResult + 0x3b;
                }
            } else {
                textId = cooking->mSteps[stepIndex - 1].mResult + 0x3b;
            }
        }
    }
    SetupTextParams(textId);
    work->mTextSlot = CreateTextFromTable(textId, &gStepSelectFiles[6]);
}

#define PICK_EFFECT_SETUP 0
#define PICK_EFFECT_APPEAR 1
#define PICK_EFFECT_FADE_OUT 2
#define PICK_EFFECT_SHOWN 3
#define PICK_EFFECT_REMOVE 0x63

void AdvanceStepPickEffect(void) {
    struct StepPickEffectWork *work;
    s32 state;
    s32 turnFrames;
    struct Picture *turnPicture;
    s32 fadeFrames;
    struct Picture *fadePicture;
    s32 alphaFrames;
    s32 spinFrames;
    struct Picture *spinPicture;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case PICK_EFFECT_SETUP:
            work->mFrontPicture = CreatePicture(PICTURE_KIND_3D_CELL, gStepSelectFiles, 0x4b, -1, PICTURE_ROTATED);
            PlacePicture(work->mFrontPicture, 0x80, 0x98, 0x25);
            SetPictureAlpha(work->mFrontPicture, 0x1b);
            work->mMiddlePicture = CreatePicture(PICTURE_KIND_3D_CELL, gStepSelectFiles, 0x4a, -1, PICTURE_ROTATED);
            PlacePicture(work->mMiddlePicture, 0x80, 0x98, 0x26);
            work->mMiddlePicture->mAngle = work->mFrontPicture->mAngle + 0xffffe002;
            SetPictureAlpha(work->mMiddlePicture, 0);
            work->mBackPicture = CreatePicture(PICTURE_KIND_3D_CELL, gStepSelectFiles, 0x49, -1, PICTURE_ROTATED);
            PlacePicture(work->mBackPicture, 0x80, 0x98, 0x27);
            work->mBackPicture->mAngle = work->mMiddlePicture->mAngle + 0xffffe002;
            SetPictureAlpha(work->mBackPicture, 0);
            work->mState = (u32) work->mState + 1;
            break;
        case PICK_EFFECT_APPEAR:
            work->mStateFrames = work->mStateFrames + 1;
            turnFrames = work->mStateFrames;
            if (turnFrames % 3 == 0) {
                turnPicture = work->mFrontPicture;
                turnPicture->mAngle = turnPicture->mAngle + 0x1ffe;
                work->mMiddlePicture->mAngle = work->mFrontPicture->mAngle + 0xffffe002;
                work->mBackPicture->mAngle = work->mMiddlePicture->mAngle + 0xffffe002;
            }
            SetPictureAlpha(work->mMiddlePicture, 0x17);
            SetPictureAlpha(work->mBackPicture, 0x13);
            work->mStateFrames = 0;
            work->mState = PICK_EFFECT_SHOWN;
            break;
        case PICK_EFFECT_FADE_OUT:
            work->mStateFrames = work->mStateFrames + 1;
            fadeFrames = work->mStateFrames;
            if (fadeFrames % 3 == 0) {
                fadePicture = work->mFrontPicture;
                fadePicture->mAngle = fadePicture->mAngle + 0x1ffe;
                work->mMiddlePicture->mAngle = work->mFrontPicture->mAngle + 0xffffe002;
                work->mBackPicture->mAngle = work->mMiddlePicture->mAngle + 0xffffe002;
            }
            alphaFrames = work->mStateFrames;
            if (0x1f - (alphaFrames << 1) <= 0) {
                work->mStateFrames = 0;
                work->mState = PICK_EFFECT_REMOVE;
                return;
            }
            SetPictureAlpha(work->mFrontPicture, 0x1f - alphaFrames);
            SetPictureAlpha(work->mMiddlePicture, 0x1f - work->mStateFrames);
            SetPictureAlpha(work->mBackPicture, 0x1f - work->mStateFrames);
            break;
        case PICK_EFFECT_SHOWN:
            work->mStateFrames = work->mStateFrames + 1;
            spinFrames = work->mStateFrames;
            if (spinFrames % 3 != 0) {
                return;
            }
            spinPicture = work->mFrontPicture;
            spinPicture->mAngle = spinPicture->mAngle + 0x1ffe;
            work->mMiddlePicture->mAngle = work->mFrontPicture->mAngle + 0xffffe002;
            work->mBackPicture->mAngle = work->mMiddlePicture->mAngle + 0xffffe002;
            break;
        case PICK_EFFECT_REMOVE:
            FreePictureAndClearPointer((&work->mFrontPicture));
            FreePictureAndClearPointer((&work->mMiddlePicture));
            FreePictureAndClearPointer((&work->mBackPicture));
            work->mRemoveRequested = TRUE;
            break;
    }
}
