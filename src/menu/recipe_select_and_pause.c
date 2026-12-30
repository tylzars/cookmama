#include "menu/recipe_select_and_pause.h"
#include "file_path_and_open_close_commands.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/step_select.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "graphics/picture.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "system/memory_and_string_wrappers.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "steps/deep_fry.h"
#include "system/touch.h"
#include "graphics/text_table.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "graphics/text.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "registers.h"

s16 gRecipeTable[81];
s32 gNewRecipeShowing;

// The files of each element:
// 0: info_D00_oj00*
// 1: dish icons 0 to 15 (info_D03_oj01)
// 2: dish icons 16 to 31
// 3: dish icons 32 to 47
// 4: dish icons 48 to 63
// 5: dish icons 64 and up
// 6: the rank marks
// 7: the steam
// 8: the filler icons (info_anim00)
// 9: the font of the pop-up
// 10: the speech bubble (info_U03_oj00*)
// 11: cook_U_oj00
// 12: the font of the prompt
struct PictureFiles gRecipeSelectFiles[13];

struct PictureFiles gRecipeFoodFiles[2];
s32 gFirstMixRecipe;
s32 gSelectedRecipe;
s32 gRecipeCloseRequested;
s32 gRecipeSelectState;
s32 gRecipePageCount;
s32 gRecipePageTurning;
s32 gMixBackgroundShown;
s32 gRecipePage;
s32 gRecipeCount;
void (*gRecipeSelectNextScene)();

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s32 gRecipeSelectUnused;

s32 gConfirmingMix;

void RecipeSelectInit(void) {
    struct SceneTask *task;
    struct CookingState *cooking;

    task = GetCurrentTask();
    cooking = GetCooking();
    gRecipeSelectNextScene = NULL;
    gConfirmingMix = FALSE;
    gSelectedRecipe = 0;
    gNewRecipeShowing = FALSE;
    gRecipeCloseRequested = FALSE;
    gRecipeSelectState = RECIPE_SCREEN_LIST;
    if (cooking->mCookMode == COOK_MODE_MIX) {
        if (gFirstMixRecipe != 0) {
            BuildRecipeTable(RECIPE_TABLE_MIX_WITH);
        } else {
            BuildRecipeTable(RECIPE_TABLE_MIX_BASE);
        }
    } else {
        cooking->mCookMode = COOK_MODE_RECIPE;
        BuildRecipeTable(RECIPE_TABLE_ALL);
    }
    RecipeSelectInitDisplay();
    RecipeSelectLoadBg(RECIPE_BG_ALL);
    RecipeSelectLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(0);
    AddTask(AdvanceRecipeSelect, 0x10);
    AddTask(AdvanceRecipeSelectScroll, 0x10);
    task->mUpdateCallback = RecipeSelectUpdate;
    task->mExitCallback = RecipeSelectExit;
    SetDisplaysOn(TRUE);
    PlayMusic(1);
}

void RecipeSelectUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gRecipeSelectNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
    }
}

void RecipeSelectExit(void) {
    s32 fileIndex;
    struct PictureFiles *files;

    DeleteAllTexts();
    FreeAllPictures();
    FreeAllShapes();
    files = gRecipeSelectFiles;
    fileIndex = 0;
    do {
        ReleasePictureFiles(files);
        fileIndex++;
        files++;
    } while (fileIndex < 0xd);
    ReleaseRecipeFoodFiles();
}

void RecipeSelectInitDisplay(void) {
    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    reg_GXS_DB_DISPCNT =
        (reg_GXS_DB_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    reg_GX_POWCNT = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
}

void RecipeSelectLoadBg(s32 layout) {
    struct BackgroundFileNames backgrounds[4] = {
        {{3, "data/is/menu/bg/info_D03_bg02.NCGR", "data/is/menu/bg/info_D03_bg02.NCLR",
          "data/is/menu/bg/info_D03_bg02.NSCR"},
         0,
         0,
         1},
        {{3, "data/is/menu/bg/info_D03_bg01.NCGR", "data/is/menu/bg/info_D03_bg01.NCLR",
          "data/is/menu/bg/info_D03_bg01.NSCR"},
         0,
         0,
         1},
        {{7, "data/com/bg/cook_U_BG00.NCGR", "data/com/bg/cook_U_BG00.NCLR", "data/com/bg/cook_U_BG00.NSCR"}, 0, 0, 1},
        {{4, "data/com/bg/cook_U_BG00.NCGR", 0, "data/com/bg/cook_U_BG02.NSCR"}, 0, 2, 3},
    };

    switch (layout) {
        case RECIPE_BG_ALL:
            if (GetCooking()->mCookMode == COOK_MODE_MIX) {
                LoadBackground(&backgrounds[0], NULL);
            } else {
                LoadBackground(&backgrounds[1], NULL);
            }
            LoadBackground(&backgrounds[2], NULL);
            LoadBackground(&backgrounds[3], NULL);
            gMixBackgroundShown = FALSE;
            break;
        case RECIPE_BG_LIST:
            reg_GX_DISPCNT =
                (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
            if (GetCooking()->mCookMode == COOK_MODE_MIX) {
                LoadBackground(&backgrounds[0], NULL);
            } else {
                LoadBackground(&backgrounds[1], NULL);
            }
            reg_G2_BG2OFS = 0;
            gMixBackgroundShown = FALSE;
            break;
        case RECIPE_BG_MIX_CONFIRM:
            LoadMixRecipeBg();
            reg_GX_DISPCNT =
                (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
            reg_G2_BG3OFS = 0;
            gMixBackgroundShown = TRUE;
            break;
    }
}

void LoadMixRecipeBg(void) {
    struct BackgroundFileNames background = {
        {3, "data/is/food/bg/menu_070b.NCGR", "data/is/food/bg/menu_070b.NCLR", "data/is/food/bg/menu_070b.NSCR"},
        0,
        0,
        1};

    SetBgFileNumberOfRecipe(&background, gFirstMixRecipe);
    LoadBackground(&background, NULL);
}

void RecipeSelectLoad(void) {
    struct PictureFileNames fileNames[13] = {
        {{0, 0, "data/is/menu/obj/info_D00_oj00*.NCBR", "data/is/menu/obj/info_D00_oj000.NCER",
          "data/is/menu/obj/info_D00_oj000.NANR", "data/is/menu/obj/info_D00_oj000.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_D03_oj01.NCBR", "data/is/menu/obj/info_D03_oj01.NCER", 0,
          "data/is/menu/obj/info_D03_oj01.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_D03_oj02.NCBR", "data/is/menu/obj/info_D03_oj02.NCER", 0,
          "data/is/menu/obj/info_D03_oj02.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_D03_oj03.NCBR", "data/is/menu/obj/info_D03_oj03.NCER", 0,
          "data/is/menu/obj/info_D03_oj03.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_D03_oj04.NCBR", "data/is/menu/obj/info_D03_oj04.NCER", 0,
          "data/is/menu/obj/info_D03_oj04.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_D03_oj05.NCBR", "data/is/menu/obj/info_D03_oj05.NCER", 0,
          "data/is/menu/obj/info_D03_oj05.NCLR"}},
        {{0, 0, "data/is/menu/obj/rank_obj.NCBR", "data/is/menu/obj/rank_obj.NCER", "data/is/menu/obj/rank_obj.NANR",
          "data/is/menu/obj/rank_obj.NCLR"}},
        {{0, 0, "data/is/menu/obj/MG_steam.NCBR", "data/is/menu/obj/MG_steam.NCER", "data/is/menu/obj/MG_steam.NANR",
          "data/is/menu/obj/MG_steam.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_anim00.NCBR", "data/is/menu/obj/info_anim00.NCER",
          "data/is/menu/obj/info_anim00.NANR", "data/is/menu/obj/info_anim00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/is/menu/obj/info_U03_oj00*.NCGR", 0, "data/is/menu/obj/info_U03_oj000.NCER",
          "data/is/menu/obj/info_U03_oj000.NANR", "data/is/menu/obj/info_U03_oj000.NCLR"}},
        {{2, "data/com/obj/cook_U_oj00.NCGR", 0, "data/com/obj/cook_U_oj00.NCER", "data/com/obj/cook_U_oj00.NANR"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };
    s32 fileIndex;
    struct PictureFiles *files;
    struct PictureFileNames *fileName;

    fileName = fileNames;
    files = gRecipeSelectFiles;
    for (fileIndex = 0; fileIndex < 0xd; fileIndex++) {
        LoadPictureFiles(fileName, files);
        files++;
        fileName++;
    }
    LoadPaletteRange(1, 2, 5, 3, "data/com/obj/cook_U_oj00.NCLR");
    LoadFontPalette(3);
}

void LoadRecipeFoodFiles(void) {
    struct PictureFileNames fileNames = {{0, 0, "data/is/food/obj/menu_120c.NCBR", "data/is/food/obj/menu_120c.NCER", 0,
                                          "data/is/food/obj/menu_120c.NCLR"}};

    SetPictureFileNumberOfRecipe(&fileNames, gSelectedRecipe);
    LoadPictureFiles(&fileNames, gRecipeFoodFiles);
}

void ReleaseRecipeFoodFiles(void) {
    ReleasePictureFiles(gRecipeFoodFiles);
}

void AdvanceRecipeSelectScroll(void) {
    struct StepSelectScrollWork *work;
    s32 subScroll;
    s32 mainScroll;

    work = GetCurrentTask();
    work->mScrollFrames = work->mScrollFrames + 1;
    subScroll = -work->mScrollFrames;
    reg_G2S_DB_BG3OFS = 0x1ff & (subScroll / 4);
    if (gMixBackgroundShown != FALSE) {
        return;
    }
    mainScroll = work->mScrollFrames;
    reg_G2_BG3OFS = 0x1ff & (mainScroll / 4);
}

#define RECIPE_SELECT_STATE_SETUP 0
#define RECIPE_SELECT_STATE_WAIT_FADE 1
#define RECIPE_SELECT_STATE_OPEN 2
#define RECIPE_SELECT_STATE_SHOWN 0xa
#define RECIPE_SELECT_STATE_CLOSE 0x4d
#define RECIPE_SELECT_STATE_NEW_RECIPE 0x58
#define RECIPE_SELECT_STATE_WAIT_NEW_RECIPE 0x59

void AdvanceRecipeSelect(void) {
    struct RecipeSelectWork *work;
    struct CookingState *cooking;
    s32 confirming;

    GetPressedTouch();
    work = GetCurrentTask();
    cooking = GetCooking();
    switch (work->mState) {
        case RECIPE_SELECT_STATE_SETUP:
            cooking->mStepStatus = STEP_STATUS_IDLE;
            gRecipeSelectState = RECIPE_SCREEN_OPENING;
            CreateRecipeSelectPictures(work);
            AddRecipeIcons(gRecipePage);
            AddTask(AdvanceRecipePrompt, 0x10);
            ((struct MenuButtonWork *) AddTask(AdvanceRecipeButton, 0x10))->mKind = RECIPE_BUTTON_BACK;
            ((struct MenuButtonWork *) AddTask(AdvanceRecipeButton, 0x10))->mKind = RECIPE_BUTTON_YES;
            ((struct MenuButtonWork *) AddTask(AdvanceRecipeButton, 0x10))->mKind = RECIPE_BUTTON_PRACTICE;
            ((struct MenuButtonWork *) AddTask(AdvanceRecipeButton, 0x10))->mKind = RECIPE_BUTTON_NO;
            work->mState = work->mState + 1;
            break;
        case RECIPE_SELECT_STATE_WAIT_FADE:
            if (IsFadingIn() != 0) {
                return;
            }
            SetPictureAnimSpeed(work->mModePicture, 0x1000);
            SetPictureAnimSpeed(work->mKitchenPicture, 0x1000);
            if (GetNewRecipeId() != 0) {
                gNewRecipeShowing = TRUE;
                work->mState = RECIPE_SELECT_STATE_NEW_RECIPE;
                return;
            }
            SetPictureAnimSpeed(work->mOpenClosePicture, 0x2000);
            SetPictureAnimSpeed(work->mLeftOpenClosePicture, 0x2000);
            PlaySoundEffect(5);
            work->mState = work->mState + 1;
            break;
        case RECIPE_SELECT_STATE_OPEN:
            if (IsPictureAnimFinished(work->mOpenClosePicture) != TRUE) {
                return;
            }
            PlaySoundEffect(0x15);
            gRecipeSelectState = RECIPE_SCREEN_LIST;
            AddRecipePageArrows();
            work->mState = RECIPE_SELECT_STATE_SHOWN;
            break;
        case RECIPE_SELECT_STATE_SHOWN:
            if (gRecipeCloseRequested != TRUE) {
                return;
            }
            gRecipeSelectState = RECIPE_SCREEN_CLOSING;
            RestartPictureAnim(3, work->mOpenClosePicture);
            RestartPictureAnim(3, work->mLeftOpenClosePicture);
            SetPictureAnimSpeed(work->mOpenClosePicture, 0x2000);
            SetPictureAnimSpeed(work->mLeftOpenClosePicture, 0x2000);
            work->mStateFrames = 0;
            work->mState = RECIPE_SELECT_STATE_CLOSE;
            PlaySoundEffect(0x16);
            break;
        case RECIPE_SELECT_STATE_CLOSE:
            if (GetPictureAnimFrame(work->mOpenClosePicture) == 6 && work->mStateFrames == 0) {
                PlaySoundEffect(6);
                work->mStateFrames = 1;
            }
            if (gRecipeSelectState == RECIPE_SCREEN_LEAVING) {
                return;
            }
            if (IsPictureAnimFinished(work->mOpenClosePicture) != TRUE) {
                return;
            }
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > 8) {
                PlaySoundEffect(5);
                RestartPictureAnim(1, work->mOpenClosePicture);
                RestartPictureAnim(1, work->mLeftOpenClosePicture);
                confirming = gConfirmingMix;
                gRecipeCloseRequested = FALSE;
                gRecipeSelectState = RECIPE_SCREEN_REOPENING;
                if (confirming == 0) {
                    if (cooking->mCookMode == COOK_MODE_MIX) {
                        if (gFirstMixRecipe != 0) {
                            BuildRecipeTable(RECIPE_TABLE_MIX_WITH);
                        } else {
                            BuildRecipeTable(RECIPE_TABLE_MIX_BASE);
                        }
                    }
                    AddRecipeIcons(gRecipePage);
                } else {
                    AddTask(AdvanceMixBanner, 0x10);
                    AddTask(AdvanceMixPicture, 0x10);
                }
                RefreshRecipeListPictures(work);
                work->mState = RECIPE_SELECT_STATE_OPEN;
            } else {
                gRecipeSelectState = RECIPE_SCREEN_SWITCHING;
            }
            if (work->mStateFrames != 3) {
                return;
            }
            if (gConfirmingMix == FALSE) {
                RecipeSelectLoadBg(RECIPE_BG_LIST);
                return;
            }
            RecipeSelectLoadBg(RECIPE_BG_MIX_CONFIRM);
            break;
        case RECIPE_SELECT_STATE_NEW_RECIPE:
            gRecipeSelectState = RECIPE_SCREEN_LIST;
            AddTask(AdvanceNewRecipePopup, 0x10);
            work->mState = work->mState + 1;
            break;
        case RECIPE_SELECT_STATE_WAIT_NEW_RECIPE:
            if (gRecipeSelectState != RECIPE_SCREEN_CLOSING) {
                return;
            }
            SetNewRecipeId(0);
            work->mStateFrames = 0;
            work->mState = RECIPE_SELECT_STATE_WAIT_FADE;
            gNewRecipeShowing = FALSE;
            break;
    }
}

void CreateRecipeSelectPictures(struct RecipeSelectWork *work) {
    work->mValancePicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, 4, -1, 0);
    PlacePicture(work->mValancePicture, 0x80, 0x60, 0x1d);
    work->mOpenClosePicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, -1, 0, 0);
    PlacePicture(work->mOpenClosePicture, 0x80, 0x60, 0x1e);
    SetPictureAnimSpeed(work->mOpenClosePicture, 0);
    work->mLeftOpenClosePicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, -1, 1, 0);
    PlacePicture(work->mLeftOpenClosePicture, 0x80, 0x60, 0x1e);
    SetPictureAnimSpeed(work->mLeftOpenClosePicture, 0);
    work->mListFrontPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, 0xd, -1, 0);
    PlacePicture(work->mListFrontPicture, 0x80, 0x60, 0x28);
    work->mListBackPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, 0xe, -1, 0);
    PlacePicture(work->mListBackPicture, 0x80, 0x60, 0x3c);
    if (GetCooking()->mCookMode == COOK_MODE_MIX) {
        work->mModePicture = CreatePicture(PICTURE_KIND_SUB, &gRecipeSelectFiles[10], -1, 2, 0);
    } else {
        work->mModePicture = CreatePicture(PICTURE_KIND_SUB, &gRecipeSelectFiles[10], -1, 1, 0);
    }
    PlacePicture(work->mModePicture, 0x80, 0x60, 2);
    work->mEyePicture = CreatePicture(PICTURE_KIND_SUB, &gRecipeSelectFiles[11], -1, 3, PICTURE_KEEP_LOOK);
    PlacePicture(work->mEyePicture, 0x80, 0x60, 0);
    work->mKitchenPicture = CreatePicture(PICTURE_KIND_SUB, &gRecipeSelectFiles[10], -1, 0, 0);
    PlacePicture(work->mKitchenPicture, 0x80, 0x60, 3);
    SetPictureAnimSpeed(work->mModePicture, 0);
    SetPictureAnimSpeed(work->mKitchenPicture, 0);
}

void RefreshRecipeListPictures(struct RecipeSelectWork *work) {
    s32 i;
    s32 alpha;

    GetCooking();
    i = 3;
    alpha = gConfirmingMix != FALSE ? 0 : 0x1f;
    do {
        SetPictureAlpha((&work->mValancePicture)[i], alpha);
        i++;
    } while (i < 5);
}

void AddRecipePageArrows(void) {
    s32 i;

    if (gConfirmingMix != FALSE) {
        return;
    }
    if (gRecipePageCount == 1) {
        return;
    }
    for (i = 0; i < 2; i++) {
        ((struct IntroWork *) AddTask(AdvanceRecipePageArrow, 0x20))->mImageIndex = i;
    }
}

#define RECIPE_ARROW_SETUP 0
#define RECIPE_ARROW_POP_IN 1
#define RECIPE_ARROW_POP_OUT 2
#define RECIPE_ARROW_SHOWN 3
#define RECIPE_ARROW_REMOVE 0x63

void AdvanceRecipePageArrow(void) {
    struct IntroWork *work;
    s32 state;
    struct Picture *flatPicture;
    s32 frames;
    struct Picture *growX;
    struct Picture *growY;
    struct Picture *settleX;
    struct Picture *settleY;
    struct Picture *full;
    s32 outFrames;
    struct Picture *swellX;
    struct Picture *swellY;
    struct Picture *shrinkX;
    struct Picture *shrinkY;
    struct Picture *gone;
    struct Picture *arrow;
    s32 prevPage;
    s32 nextPage;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case RECIPE_ARROW_SETUP:
            work->mPicture =
                CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, -1, work->mImageIndex + 0xa, PICTURE_SCALED);
            if (work->mImageIndex == 0) {
                PlacePicture(work->mPicture, 0xe, 0x7e, 9);
            } else {
                PlacePicture(work->mPicture, 0xf2, 0x7e, 9);
            }
            work->mPicture->mScaleY = 0;
            flatPicture = work->mPicture;
            flatPicture->mScaleX = flatPicture->mScaleY;
            work->mState = work->mState + 1;
            break;
        case RECIPE_ARROW_POP_IN:
            work->mStateFrames = work->mStateFrames + 1;
            frames = work->mStateFrames;
            if (frames <= 9) {
                growX = work->mPicture;
                growX->mScaleX = growX->mScaleX + 0x200;
                growY = work->mPicture;
                growY->mScaleY = growY->mScaleX;
                return;
            }
            if (frames <= 0xb) {
                settleX = work->mPicture;
                settleX->mScaleX = settleX->mScaleX - 0x100;
                settleY = work->mPicture;
                settleY->mScaleY = settleY->mScaleX;
                return;
            }
            work->mPicture->mScaleY = 0x1000;
            full = work->mPicture;
            full->mScaleX = full->mScaleY;
            work->mStateFrames = 0;
            work->mState = RECIPE_ARROW_SHOWN;
            break;
        case RECIPE_ARROW_POP_OUT:
            work->mStateFrames = work->mStateFrames + 1;
            outFrames = work->mStateFrames;
            if (outFrames <= 2) {
                swellX = work->mPicture;
                swellX->mScaleX = swellX->mScaleX + 0x100;
                swellY = work->mPicture;
                swellY->mScaleY = swellY->mScaleX;
                return;
            }
            if (outFrames <= 9) {
                shrinkX = work->mPicture;
                shrinkX->mScaleX = shrinkX->mScaleX - 0x200;
                shrinkY = work->mPicture;
                shrinkY->mScaleY = shrinkY->mScaleX;
                return;
            }
            work->mPicture->mScaleY = 0;
            gone = work->mPicture;
            gone->mScaleX = gone->mScaleY;
            if (gRecipeCloseRequested == FALSE) {
                gRecipeCloseRequested = TRUE;
            }
            work->mStateFrames = 0;
            work->mState = RECIPE_ARROW_REMOVE;
            gRecipePageTurning = FALSE;
            break;
        case RECIPE_ARROW_SHOWN:
            arrow = work->mPicture;
            if (IsPicturePressed(arrow, (arrow->mScaleX == 0) | gNewRecipeShowing) == 0 &&
                gRecipeCloseRequested != TRUE && gConfirmingMix == FALSE) {
                return;
            }
            if (IsPicturePressed(work->mPicture, gNewRecipeShowing) != 0) {
                if (work->mImageIndex == 0) {
                    prevPage = gRecipePage - 1;
                    gRecipePage = prevPage;
                    if (prevPage < 0) {
                        gRecipePage = gRecipePageCount - 1;
                    }
                } else {
                    nextPage = gRecipePage + 1;
                    gRecipePage = nextPage;
                    if (nextPage > gRecipePageCount - 1) {
                        gRecipePage = 0;
                    }
                }
                PlaySoundEffect(7);
                gRecipePageTurning = TRUE;
            }
            work->mState = RECIPE_ARROW_POP_OUT;
            break;
        case RECIPE_ARROW_REMOVE:
            FreePictureAndClearPointer(&work->mPicture);
            work->mRemoveRequested = TRUE;
            break;
    }
}

#define MIX_BANNER_SETUP 0
#define MIX_BANNER_POP_IN 1
#define MIX_BANNER_POP_OUT 2
#define MIX_BANNER_SHOWN 3
#define MIX_BANNER_REMOVE 0x63

void AdvanceMixBanner(void) {
    struct MixBannerWork *work;
    s32 state;
    struct Picture *flatPicture;
    s32 frames;
    struct Picture *growX;
    struct Picture *growY;
    struct Picture *settleX;
    struct Picture *settleY;
    struct Picture *full;
    s32 outFrames;
    struct Picture *swellX;
    struct Picture *swellY;
    struct Picture *shrinkX;
    struct Picture *shrinkY;
    struct Picture *gone;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case MIX_BANNER_SETUP:
            work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, 0x10, -1, PICTURE_SCALED);
            SetPictureAlpha(work->mPicture, 0x1a);
            PlacePicture(work->mPicture, 0x80, 0x28, 0xa);
            work->mPicture->mScaleY = 0;
            flatPicture = work->mPicture;
            flatPicture->mScaleX = flatPicture->mScaleY;
            work->mState = work->mState + 1;
            break;
        case MIX_BANNER_POP_IN:
            work->mStateFrames = work->mStateFrames + 1;
            frames = work->mStateFrames;
            if (frames <= 9) {
                growX = work->mPicture;
                growX->mScaleX = growX->mScaleX + 0x200;
                growY = work->mPicture;
                growY->mScaleY = growY->mScaleX;
                if (work->mStateFrames != 6) {
                    return;
                }
                PrintMixName();
                return;
            }
            if (frames <= 0xb) {
                settleX = work->mPicture;
                settleX->mScaleX = settleX->mScaleX - 0x100;
                settleY = work->mPicture;
                settleY->mScaleY = settleY->mScaleX;
                return;
            }
            work->mPicture->mScaleY = 0x1000;
            full = work->mPicture;
            full->mScaleX = full->mScaleY;
            work->mStateFrames = 0;
            work->mState = MIX_BANNER_SHOWN;
            break;
        case MIX_BANNER_POP_OUT:
            work->mStateFrames = work->mStateFrames + 1;
            outFrames = work->mStateFrames;
            if (outFrames <= 2) {
                swellX = work->mPicture;
                swellX->mScaleX = swellX->mScaleX + 0x100;
                swellY = work->mPicture;
                swellY->mScaleY = swellY->mScaleX;
                return;
            }
            if (outFrames <= 9) {
                shrinkX = work->mPicture;
                shrinkX->mScaleX = shrinkX->mScaleX - 0x200;
                shrinkY = work->mPicture;
                shrinkY->mScaleY = shrinkY->mScaleX;
                if (work->mStateFrames != 4) {
                    return;
                }
                DeleteTextsOfKind(PICTURE_KIND_MAIN);
                return;
            }
            work->mPicture->mScaleY = 0;
            gone = work->mPicture;
            gone->mScaleX = gone->mScaleY;
            work->mStateFrames = 0;
            work->mState = MIX_BANNER_REMOVE;
            break;
        case MIX_BANNER_SHOWN:
            if (gRecipeCloseRequested == TRUE) {
                work->mState = MIX_BANNER_POP_OUT;
            }
            break;
        case MIX_BANNER_REMOVE:
            FreePictureAndClearPointer(&work->mPicture);
            work->mRemoveRequested = TRUE;
            break;
    }
}

#define MIX_PICTURE_SETUP 0
#define MIX_PICTURE_FADE_IN 1
#define MIX_PICTURE_POP_OUT 2
#define MIX_PICTURE_SHOWN 3
#define MIX_PICTURE_REMOVE 0x63

void AdvanceMixPicture(void) {
    struct MixPictureWork *work;
    s32 state;
    s32 frames;
    struct Picture *swellX;
    struct Picture *swellY;
    struct Picture *shrinkX;
    struct Picture *shrinkY;
    struct Picture *gone;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case MIX_PICTURE_SETUP:
            LoadRecipeFoodFiles();
            if (GetRecipe(gSelectedRecipe)->mSteamAreaIndex != STEAM_AREA_NONE) {
                StartSteam(&gRecipeSelectFiles[7]);
            }
            work->mRecipePicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeFoodFiles, 0, -1, 0);
            PlacePicture(work->mRecipePicture, 0x80, 0x60, 0x32);
            work->mFoodPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeFoodFiles, 1, -1, 0);
            PlacePicture(work->mFoodPicture, 0x80, 0x60, 0x33);
            work->mTranslucentPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeFoodFiles, 2, -1, 0);
            PlacePicture(work->mTranslucentPicture, 0x80, 0x60, 0x34);
            SetPictureAlpha(work->mTranslucentPicture, 0xf);
            work->mState = work->mState + 1;
            work->mState = MIX_PICTURE_SHOWN;
            break;
        case MIX_PICTURE_FADE_IN:
            work->mStateFrames = work->mStateFrames + 2;
            SetPictureAlpha(work->mRecipePicture, work->mStateFrames);
            if (work->mStateFrames < 0x1f) {
                return;
            }
            SetPictureAlpha(work->mRecipePicture, 0x1f);
            SetPictureAlpha(work->mFoodPicture, 0x1f);
            work->mState = MIX_PICTURE_SHOWN;
            break;
        case MIX_PICTURE_POP_OUT:
            work->mStateFrames = work->mStateFrames + 1;
            frames = work->mStateFrames;
            if (frames <= 2) {
                swellX = work->mRecipePicture;
                swellX->mScaleX = swellX->mScaleX + 0x100;
                swellY = work->mRecipePicture;
                swellY->mScaleY = swellY->mScaleX;
                return;
            }
            if (frames <= 9) {
                shrinkX = work->mRecipePicture;
                shrinkX->mScaleX = shrinkX->mScaleX - 0x200;
                shrinkY = work->mRecipePicture;
                shrinkY->mScaleY = shrinkY->mScaleX;
                if (work->mStateFrames != 4) {
                    return;
                }
                DeleteTextsOfKind(PICTURE_KIND_MAIN);
                return;
            }
            work->mRecipePicture->mScaleY = 0;
            gone = work->mRecipePicture;
            gone->mScaleX = gone->mScaleY;
            work->mStateFrames = 0;
            work->mState = MIX_PICTURE_REMOVE;
            break;
        case MIX_PICTURE_SHOWN:
            if (gRecipeCloseRequested == TRUE) {
                work->mState = MIX_PICTURE_REMOVE;
            }
            break;
        case MIX_PICTURE_REMOVE:
            if (gRecipeSelectState != RECIPE_SCREEN_REOPENING) {
                return;
            }
            FreePictureAndClearPointer(&work->mRecipePicture);
            FreePictureAndClearPointer(&work->mFoodPicture);
            FreePictureAndClearPointer(&work->mTranslucentPicture);
            StopSteamGrowPuffs();
            ReleaseRecipeFoodFiles();
            work->mRemoveRequested = TRUE;
            break;
    }
}

void AddRecipeIcons(s32 page) {
    s32 slot;
    s32 remainder;
    s32 cookMode;
    s32 count;
    s32 total;
    s32 recipeIndex;
    struct RecipeIconWork *iconTask;
    struct CookingState *cooking;

    cooking = GetCooking();
    count = 0xa;
    if (page == gRecipePageCount - 1) {
        total = gRecipeCount;
        remainder = total % 0xa;
        cookMode = cooking->mCookMode;
        if (remainder != 0) {
            count = remainder;
        }
        if ((cookMode == COOK_MODE_RECIPE || (cookMode == COOK_MODE_MIX && gFirstMixRecipe == 0)) &&
            GetUnlockedRecipeCount() == 0x4c) {
            AddTask(AdvanceFillerIcons, 0x21);
        }
    }
    slot = 0;
    if (count <= 0) {
        return;
    }
    recipeIndex = page * 0xa;
    do {
        iconTask = (struct RecipeIconWork *) AddTask(AdvanceRecipeIcon, 0x21);
        iconTask->mSlot = slot;
        slot++;
        iconTask->mRecipeId = gRecipeTable[recipeIndex];
        recipeIndex++;
    } while (slot < count);
}

#define FILLER_ICONS_SETUP 0
#define FILLER_ICONS_SHOWN 1
#define FILLER_ICONS_REMOVE 0x63

void AdvanceFillerIcons(void) {
    struct CookingState *cooking;
    s32 placed;
    s32 usedMask;
    s32 state;
    struct FillerIconWork *work;
    struct RandomState *random;
    u16 pick;
    s32 bit;
    struct Picture *first;
    s32 i;

    cooking = GetCooking();
    work = GetCurrentTask();
    if (gRecipeSelectState == RECIPE_SCREEN_SWITCHING) {
        work->mState = FILLER_ICONS_REMOVE;
    }
    state = work->mState;
    switch (state) {
        case FILLER_ICONS_SETUP:
            usedMask = 0;
            placed = 0;
            while (TRUE) {
                random = GetRandomState();
                random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                pick = (u16) ((u32) ((random->mValue >> 0x10) * 4) >> 0x10);
                bit = 1 << pick;
                if ((usedMask & bit) != 0) {
                    continue;
                }
                usedMask |= bit;
                work->mPictures[placed] = CreatePicture(PICTURE_KIND_3D_CELL, &gRecipeSelectFiles[8], -1, pick, 0);
                RandomizePictureAnimTime(work->mPictures[placed]);
                work->mSlot = placed + 6;
                if (placed == 0) {
                    PlaceRecipeIcon((struct RecipeIconWork *) work);
                } else {
                    work->mPictures[placed]->mX = work->mPictures[0]->mX + placed * 0x28;
                    work->mPictures[placed]->mY = work->mPictures[0]->mY;
                    work->mPictures[placed]->mPriority = work->mPictures[0]->mPriority;
                }
                placed++;
                if (placed < 4) {
                    continue;
                }
                break;
            }
            if (cooking->mCookMode == COOK_MODE_MIX) {
                work->mPictures[0]->mScaleY = 0;
                first = work->mPictures[0];
                first->mScaleX = first->mScaleY;
            }
            work->mState = work->mState + 1;
            break;
        case FILLER_ICONS_SHOWN:
            for (i = 0; i < 4; i++) {
                if (IsPicturePressed(work->mPictures[i], 0) != 0 && work->mPictures[i]->mScaleX != 0) {
                    PlaySoundEffect(0x73);
                }
            }
            break;
        case FILLER_ICONS_REMOVE:
            FreePictureAndClearPointer(&work->mPictures[0]);
            FreePictureAndClearPointer(&work->mPictures[1]);
            FreePictureAndClearPointer(&work->mPictures[2]);
            FreePictureAndClearPointer(&work->mPictures[3]);
            work->mRemoveRequested = TRUE;
            break;
    }
}

#define RECIPE_ICON_SETUP 0
#define RECIPE_ICON_IDLE 1
#define RECIPE_ICON_PICK 0x4d
#define RECIPE_ICON_PICKED 0x4e
#define RECIPE_ICON_UNPICK 0x4f
#define RECIPE_ICON_REMOVE 0x63

void AdvanceRecipeIcon(void) {
    struct RecipeIconWork *work;
    s32 ignoreTouch;
    struct CookingState *cooking;
    s32 recipeIndex;
    s16 posX;
    s16 posY;
    s32 state;
    s32 growStep;
    struct Picture *settleX;
    struct Picture *settleY;
    struct Picture *settledPicture;
    struct Picture *growX;
    struct Picture *growY;
    struct Picture *grownPicture;
    s32 selectState;
    s32 oldSelectState;
    s32 frames;
    s32 startState;
    s32 shrinkStep;
    struct Picture *shrinkX;
    struct Picture *shrinkY;
    struct Picture *shrunkPicture;
    struct Picture *regrowX;
    struct Picture *regrowY;
    struct Picture *regrownPicture;
    struct Picture *picture;
    s32 screenState;
    struct Picture *stretchPicture;
    s32 scaleAxis;
    s32 scaleX;
    s32 scaleY;
    u16 nextScaleX;
    u16 nextScaleY;
    s32 shrinking;
    struct Picture *smallPicture;
    s32 nowGrowing;
    struct Picture *bigPicture;
    s32 nowShrinking;
    struct Picture *restPicture;
    s32 swayFrames;
    s32 backward;
    struct Picture *lowPicture;
    s32 nowForward;
    struct Picture *highPicture;
    s32 nowBackward;
    struct Picture *homePicture;
    struct RecipeMarkerWorkView *marker;

    ignoreTouch = 0;
    GetPressedTouch();
    cooking = GetCooking();
    work = GetCurrentTask();
    if (gRecipeSelectState == RECIPE_SCREEN_SWITCHING) {
        work->mState = RECIPE_ICON_REMOVE;
    }
    state = work->mState;
    switch (state) {
        case RECIPE_ICON_SETUP:
            recipeIndex = work->mRecipeId - 1;
            work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRecipeSelectFiles[recipeIndex / 0x10 + 1],
                                           recipeIndex % 0x10, -1, PICTURE_SCALED);
            PlaceRecipeIcon(work);
            if (GetCooking()->mCookMode != COOK_MODE_MIX) {
                work->mRankPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRecipeSelectFiles[6], -1,
                                                   GetScoreRank(0, work->mRecipeId), PICTURE_SCALED);
                RandomizePictureAnimTime(work->mRankPicture);
                picture = work->mPicture;
                PlacePicture(work->mRankPicture, picture->mX, (s16) (picture->mY - 0x10), 0x2e);
                RandomizePictureAnimTime(work->mRankPicture);
            }
            work->mState = work->mState + 1;
            break;
        case RECIPE_ICON_IDLE:
            screenState = gRecipeSelectState;
            if (screenState != RECIPE_SCREEN_LIST && screenState != RECIPE_SCREEN_RECIPE) {
                ignoreTouch = 1;
            }
            if (screenState == RECIPE_SCREEN_RECIPE) {
                SetPictureColor(work->mPicture, 0x14, 0x14, 0x14);
            } else if (screenState == RECIPE_SCREEN_LIST) {
                SetPictureColor(work->mPicture, 0x1f, 0x1f, 0x1f);
            }
            if (IsPicturePressed(work->mPicture, gRecipePageTurning | (ignoreTouch | gNewRecipeShowing)) != 0) {
                SetPictureColor(work->mPicture, 0x1f, 0x1f, 0x1f);
                gRecipeSelectState = RECIPE_SCREEN_RECIPE;
                gSelectedRecipe = work->mRecipeId;
                work->mState = RECIPE_ICON_PICK;
            }
            stretchPicture = work->mPicture;
            scaleAxis = work->mScaleAxis;
            scaleX = stretchPicture->mScaleX;
            scaleY = stretchPicture->mScaleY;
            posX = stretchPicture->mX;
            posY = stretchPicture->mY;
            if (scaleAxis != -1) {
                if (work->mShrinking != 0) {
                    nextScaleX = scaleX - 0x80;
                    nextScaleY = scaleY - 0x80;
                } else {
                    nextScaleX = scaleX + 0x80;
                    nextScaleY = scaleY + 0x80;
                }
                if (scaleAxis == 0) {
                    stretchPicture->mScaleX = nextScaleX;
                    work->mPicture->mScaleY = nextScaleY;
                } else if (scaleAxis == 1) {
                    stretchPicture->mScaleX = nextScaleX;
                } else if (scaleAxis == 2) {
                    stretchPicture->mScaleY = nextScaleY;
                }
                shrinking = work->mShrinking;
                if (shrinking != 0) {
                    smallPicture = work->mPicture;
                    if (smallPicture->mScaleX < 0xe00 || smallPicture->mScaleY < 0xe00) {
                        nowGrowing = shrinking == 0;
                        work->mShrinking = nowGrowing;
                        work->mScaleTurnCount = work->mScaleTurnCount + 1;
                    }
                } else {
                    bigPicture = work->mPicture;
                    if (bigPicture->mScaleX > 0x1200 || bigPicture->mScaleY > 0x1200) {
                        nowShrinking = shrinking == 0;
                        work->mShrinking = nowShrinking;
                        work->mScaleTurnCount = work->mScaleTurnCount + 1;
                    }
                }
                if (work->mScaleTurnCount >= 2) {
                    restPicture = work->mPicture;
                    if (restPicture->mScaleX == 0x1000 && restPicture->mScaleY == 0x1000) {
                        SetupRecipeIconWobble(work);
                    }
                }
            }
            if (work->mSwayAxis == -1) {
                return;
            }
            work->mSwayFrames = work->mSwayFrames + 1;
            swayFrames = work->mSwayFrames;
            if (swayFrames % 3 != 0) {
                return;
            }
            if (work->mSwayBackward != 0) {
                posX--;
                posY--;
            } else {
                posX++;
                posY++;
            }
            if (work->mSwayAxis == 0) {
                work->mPicture->mX = posX;
            } else {
                work->mPicture->mY = posY;
            }
            backward = work->mSwayBackward;
            if (backward != 0) {
                lowPicture = work->mPicture;
                if (lowPicture->mX < work->mHomeX - 1 || lowPicture->mY < work->mHomeY - 1) {
                    nowForward = backward == 0;
                    work->mSwayBackward = nowForward;
                    work->mSwayTurnCount = work->mSwayTurnCount + 1;
                }
            } else {
                highPicture = work->mPicture;
                if (highPicture->mX > work->mHomeX + 1 || highPicture->mY > work->mHomeY + 1) {
                    nowBackward = backward == 0;
                    work->mSwayBackward = nowBackward;
                    work->mSwayTurnCount = work->mSwayTurnCount + 1;
                }
            }
            if (work->mSwayTurnCount < 2) {
                return;
            }
            homePicture = work->mPicture;
            if (homePicture->mX != work->mHomeX) {
                return;
            }
            if (homePicture->mY != work->mHomeY) {
                return;
            }
            SetupRecipeIconWobble(work);
            break;
        case RECIPE_ICON_PICK:
            PlaySoundEffect(1);
            work->mScaleAxis = 0;
            work->mPicture->mX = work->mHomeX;
            work->mPicture->mY = work->mHomeY;
            work->mPicture->mY = work->mHomeY - 8;
            marker = (struct RecipeMarkerWorkView *) AddTask(AdvanceRecipeMarker, 0x21);
            marker->mRecipeId = gSelectedRecipe;
            marker->mX = work->mPicture->mX;
            marker->mY = work->mPicture->mY;
            work->mState = work->mState + 1;
            break;
        case RECIPE_ICON_PICKED:
            growStep = work->mScaleAxis;
            if (growStep == 0) {
                growX = work->mPicture;
                growX->mScaleX = growX->mScaleX + 0x200;
                growY = work->mPicture;
                growY->mScaleY = growY->mScaleX;
                ClampU16(&work->mPicture->mScaleX, 0, 0x1c00);
                ClampU16(&work->mPicture->mScaleY, 0, 0x1c00);
                grownPicture = work->mPicture;
                if (grownPicture->mScaleX == 0x1c00 && grownPicture->mScaleY == 0x1c00) {
                    work->mScaleAxis = work->mScaleAxis + 1;
                }
            } else if (growStep == 1) {
                settleX = work->mPicture;
                settleX->mScaleX = settleX->mScaleX - 0x100;
                settleY = work->mPicture;
                settleY->mScaleY = settleY->mScaleX;
                settledPicture = work->mPicture;
                if (settledPicture->mScaleX == 0x1000 && settledPicture->mScaleY == 0x1000) {
                    work->mScaleAxis = 2;
                }
            }
            if (gConfirmingMix != FALSE) {
                return;
            }
            selectState = gRecipeSelectState;
            if (selectState == RECIPE_SCREEN_LEAVING) {
                return;
            }
            if (selectState == RECIPE_SCREEN_RECIPE && gSelectedRecipe == work->mRecipeId) {
                return;
            }
            if (IsPicturePressed(work->mPicture, gNewRecipeShowing) != 0) {
                PlaySoundEffect(3);
            }
            if (gSelectedRecipe == work->mRecipeId) {
                oldSelectState = gRecipeSelectState;
                gSelectedRecipe = 0;
                if (oldSelectState == RECIPE_SCREEN_RECIPE) {
                    gRecipeSelectState = RECIPE_SCREEN_LIST;
                }
            }
            work->mScaleAxis = 0;
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            break;
        case RECIPE_ICON_UNPICK:
            frames = work->mStateFrames;
            work->mStateFrames = frames + 1;
            if (frames == 0 && (startState = gRecipeSelectState) != RECIPE_SCREEN_LIST &&
                startState == RECIPE_SCREEN_RECIPE) {
                SetPictureColor(work->mPicture, 0x14, 0x14, 0x14);
            }
            if (gRecipeSelectState >= RECIPE_SCREEN_CLOSING && cooking->mRecipeId != 0) {
                return;
            }
            shrinkStep = work->mScaleAxis;
            if (shrinkStep == 0) {
                shrinkX = work->mPicture;
                shrinkX->mScaleX = shrinkX->mScaleX - 0x200;
                shrinkY = work->mPicture;
                shrinkY->mScaleY = shrinkY->mScaleX;
                ClampU16(&work->mPicture->mScaleX, 0x400, 0x1000);
                ClampU16(&work->mPicture->mScaleY, 0x400, 0x1000);
                shrunkPicture = work->mPicture;
                if (shrunkPicture->mScaleX != 0x400) {
                    return;
                }
                if (shrunkPicture->mScaleY != 0x400) {
                    return;
                }
                shrunkPicture->mY = work->mHomeY;
                work->mScaleAxis = work->mScaleAxis + 1;
                return;
            }
            if (shrinkStep == 1) {
                regrowX = work->mPicture;
                regrowX->mScaleX = regrowX->mScaleX + 0x100;
                regrowY = work->mPicture;
                regrowY->mScaleY = regrowY->mScaleX;
                ClampU16(&work->mPicture->mScaleX, 0x400, 0x1000);
                ClampU16(&work->mPicture->mScaleY, 0x400, 0x1000);
                regrownPicture = work->mPicture;
                if (regrownPicture->mScaleX != 0x1000) {
                    return;
                }
                if (regrownPicture->mScaleY == 0x1000) {
                    work->mScaleAxis = 2;
                }
                return;
            }
            SetupRecipeIconWobble(work);
            work->mState = RECIPE_ICON_IDLE;
            break;
        case RECIPE_ICON_REMOVE:
            FreePictureAndClearPointer(&work->mPicture);
            FreePictureAndClearPointer(&work->mRankPicture);
            work->mRemoveRequested = TRUE;
            break;
    }
}

void PlaceRecipeIcon(struct RecipeIconWork *work) {
    s32 slot;
    s16 x;
    s16 y;

    slot = work->mSlot;
    if (slot < 5) {
        x = (slot - 2) * 0x2c + 0x80;
        y = 0x60;
    } else {
        x = (slot - 7) * 0x28 + 0x80;
        y = 0x98;
    }
    PlacePicture(work->mPicture, x, y, 0x28);
    work->mHomeX = work->mPicture->mX;
    work->mHomeY = work->mPicture->mY;
    SetupRecipeIconWobble(work);
}

void SetupRecipeIconWobble(struct RecipeIconWork *work) {
    struct RandomState *scaleRandom;
    struct RandomState *shrinkRandom;
    struct RandomState *axisRandom;
    struct RandomState *backRandom;
    struct RandomState *pickRandom;

    scaleRandom = GetRandomState();
    scaleRandom->mValue = scaleRandom->mMultiplier * scaleRandom->mValue + scaleRandom->mIncrement;
    work->mScaleAxis = (u16) ((u32) ((scaleRandom->mValue >> 0x10) * 3) >> 0x10);
    shrinkRandom = GetRandomState();
    shrinkRandom->mValue = shrinkRandom->mMultiplier * shrinkRandom->mValue + shrinkRandom->mIncrement;
    work->mShrinking = (u16) ((u32) ((shrinkRandom->mValue >> 0x10) * 2) >> 0x10);
    axisRandom = GetRandomState();
    axisRandom->mValue = axisRandom->mMultiplier * axisRandom->mValue + axisRandom->mIncrement;
    work->mSwayAxis = (u16) ((u32) ((axisRandom->mValue >> 0x10) * 2) >> 0x10);
    backRandom = GetRandomState();
    backRandom->mValue = backRandom->mMultiplier * backRandom->mValue + backRandom->mIncrement;
    work->mSwayBackward = (u16) ((u32) ((backRandom->mValue >> 0x10) * 2) >> 0x10);
    pickRandom = GetRandomState();
    pickRandom->mValue = pickRandom->mMultiplier * pickRandom->mValue + pickRandom->mIncrement;
    if ((u16) ((u32) ((pickRandom->mValue >> 0x10) * 2) >> 0x10) != 0) {
        work->mSwayAxis = -1;
    } else {
        work->mScaleAxis = -1;
    }
    work->mUnk_38 = 0;
    work->mScaleTurnCount = work->mUnk_38;
    work->mSwayFrames = 0;
    work->mSwayTurnCount = work->mSwayFrames;
    work->mPicture->mScaleX = 0x1000;
    work->mPicture->mScaleY = 0x1000;
}

#define RECIPE_PROMPT_SETUP 0
#define RECIPE_PROMPT_WAIT_LIST (-1)
#define RECIPE_PROMPT_POP_IN 1
#define RECIPE_PROMPT_POP_OUT 2
#define RECIPE_PROMPT_SHOWN 3
#define RECIPE_PROMPT_REMOVE 0x63

void AdvanceRecipePrompt(void) {
    struct PromptWork *work;
    struct Picture *flatPicture;
    s32 frames;
    struct Picture *growX;
    struct Picture *growY;
    struct Picture *settleX;
    struct Picture *settleY;
    struct Picture *full;
    s32 outFrames;
    struct Picture *swellX;
    struct Picture *swellY;
    struct Picture *shrinkX;
    struct Picture *shrinkY;
    struct Picture *gone;
    s32 selectState;

    work = GetCurrentTask();
    switch (work->mState) {
        case RECIPE_PROMPT_SETUP:
            work->mPicture = CreatePicture(PICTURE_KIND_SUB, &gRecipeSelectFiles[10], 1, -1, PICTURE_SCALED);
            PlacePicture(work->mPicture, 0x80, 0x60, 2);
            work->mPicture->mScaleY = 0;
            flatPicture = work->mPicture;
            flatPicture->mScaleX = flatPicture->mScaleY;
            work->mState = RECIPE_PROMPT_WAIT_LIST;
            break;
        case RECIPE_PROMPT_WAIT_LIST:
            if (gRecipeSelectState != RECIPE_SCREEN_LIST) {
                return;
            }
            work->mStateFrames = 0;
            work->mState = RECIPE_PROMPT_POP_IN;
            work->mPrevScreenState = gRecipeSelectState;
            work->mPrevSelected = gSelectedRecipe;
            work->mPrevFirstMix = gFirstMixRecipe;
            break;
        case RECIPE_PROMPT_POP_IN:
            work->mStateFrames = work->mStateFrames + 1;
            frames = work->mStateFrames;
            if (frames <= 9) {
                growX = work->mPicture;
                growX->mScaleX = growX->mScaleX + 0x200;
                growY = work->mPicture;
                growY->mScaleY = growY->mScaleX;
                if (work->mStateFrames != 6) {
                    return;
                }
                PrintRecipePrompt();
                return;
            }
            if (frames <= 0xb) {
                settleX = work->mPicture;
                settleX->mScaleX = settleX->mScaleX - 0x100;
                settleY = work->mPicture;
                settleY->mScaleY = settleY->mScaleX;
                return;
            }
            work->mPicture->mScaleY = 0x1000;
            full = work->mPicture;
            full->mScaleX = full->mScaleY;
            work->mStateFrames = 0;
            work->mState = RECIPE_PROMPT_SHOWN;
            break;
        case RECIPE_PROMPT_POP_OUT:
            work->mStateFrames = work->mStateFrames + 1;
            outFrames = work->mStateFrames;
            if (outFrames <= 2) {
                swellX = work->mPicture;
                swellX->mScaleX = swellX->mScaleX + 0x100;
                swellY = work->mPicture;
                swellY->mScaleY = swellY->mScaleX;
                return;
            }
            if (outFrames <= 9) {
                shrinkX = work->mPicture;
                shrinkX->mScaleX = shrinkX->mScaleX - 0x200;
                shrinkY = work->mPicture;
                shrinkY->mScaleY = shrinkY->mScaleX;
                if (work->mStateFrames != 4) {
                    return;
                }
                DeleteTextsOfKind(PICTURE_KIND_SUB);
                return;
            }
            work->mPicture->mScaleY = 0;
            gone = work->mPicture;
            gone->mScaleX = gone->mScaleY;
            work->mStateFrames = 0;
            if (work->mPrevScreenState == RECIPE_SCREEN_CLOSING) {
                work->mState = RECIPE_PROMPT_WAIT_LIST;
            } else {
                work->mState = RECIPE_PROMPT_POP_IN;
            }
            break;
        case RECIPE_PROMPT_SHOWN:
            selectState = gRecipeSelectState;
            if (work->mPrevScreenState == selectState && work->mPrevSelected == gSelectedRecipe &&
                work->mPrevFirstMix == gFirstMixRecipe) {
                return;
            }
            if (selectState == RECIPE_SCREEN_LIST) {
                work->mPrevScreenState = selectState;
                work->mPrevSelected = 0;
                work->mPrevFirstMix = gFirstMixRecipe;
                work->mState = RECIPE_PROMPT_POP_OUT;
                return;
            }
            if (selectState == RECIPE_SCREEN_RECIPE) {
                if (work->mPrevSelected == gSelectedRecipe) {
                    return;
                }
                work->mPrevScreenState = selectState;
                work->mPrevSelected = gSelectedRecipe;
                work->mPrevFirstMix = gFirstMixRecipe;
                work->mState = RECIPE_PROMPT_POP_OUT;
                return;
            }
            if (selectState != RECIPE_SCREEN_CLOSING) {
                return;
            }
            work->mPrevScreenState = selectState;
            work->mPrevSelected = 0;
            work->mPrevFirstMix = gFirstMixRecipe;
            work->mState = RECIPE_PROMPT_POP_OUT;
            break;
        case RECIPE_PROMPT_REMOVE:
            FreePictureAndClearPointer(&work->mPicture);
            work->mRemoveRequested = TRUE;
            break;
    }
}

void PrintMixName(void) {
    struct TextParams *params;

    GetCooking();
    DeleteTextsOfKind(PICTURE_KIND_MAIN);
    params = SetupTextParams(0x23);
    StrcpyWrapper(params->mString, "%");
    StrcatWrapper(params->mString, GetMixName(gFirstMixRecipe, gSelectedRecipe));
    CreateTextFromTable(0x23, &gRecipeSelectFiles[9]);
}

void PrintNewRecipeText(void) {
    struct TextParams *params;

    GetCooking();
    DeleteTextsOfKind(PICTURE_KIND_MAIN);
    SetupTextParams(0x35);
    CreateTextFromTable(0x35, &gRecipeSelectFiles[9]);
    SetupTextParams(0x37);
    CreateTextFromTable(0x37, &gRecipeSelectFiles[9]);
    params = SetupTextParams(0x36);
    StrcpyWrapper(params->mString, GetRecipe(GetNewRecipeId())->mName);
    CreateTextFromTable(0x36, &gRecipeSelectFiles[9]);
}

void PrintRecipePrompt(void) {
    struct CookingState *cooking;
    s32 selected;
    s32 firstMix;
    struct Recipe *firstRecipe;
    struct TextParams *partnerParams;
    struct Recipe *recipe;
    struct TextParams *pairParams;
    struct TextParams *mixParams;
    struct TextParams *singleParams;

    cooking = GetCooking();
    DeleteTextsOfKind(PICTURE_KIND_SUB);
    if (GetNewRecipeId() != 0) {
        if (GetUnlockedRecipeCount() == 0x4c) {
            PlaySoundEffect(0x14);
            SetupTextParams(0x38);
            CreateTextFromTable(0x38, &gRecipeSelectFiles[12]);
            return;
        }
        SetupTextParams(0x34);
        CreateTextFromTable(0x34, &gRecipeSelectFiles[12]);
        return;
    }
    selected = gSelectedRecipe;
    if (selected == 0) {
        if (cooking->mCookMode == COOK_MODE_MIX) {
            firstMix = gFirstMixRecipe;
            if (firstMix != 0) {
                firstRecipe = GetRecipe(firstMix);
                partnerParams = SetupTextParams(0x1d);
                partnerParams->mString = firstRecipe->mNameQuestion;
                CreateTextFromTable(0x1d, &gRecipeSelectFiles[12]);
                if (StrstrWrapper(partnerParams->mString, "$")) {
                    SetupTextParams(0x1f);
                    CreateTextFromTable(0x1f, &gRecipeSelectFiles[12]);
                    return;
                }
                SetupTextParams(0x1e);
                CreateTextFromTable(0x1e, &gRecipeSelectFiles[12]);
                return;
            }
            SetupTextParams(0x19);
            CreateTextFromTable(0x19, &gRecipeSelectFiles[12]);
            return;
        }
        SetupTextParams(0x19);
        CreateTextFromTable(0x19, &gRecipeSelectFiles[12]);
        return;
    }
    if (gConfirmingMix != FALSE) {
        SetupTextParams(0x24);
        CreateTextFromTable(0x24, &gRecipeSelectFiles[12]);
        return;
    }
    recipe = GetRecipe(selected);
    if (cooking->mCookMode == COOK_MODE_MIX) {
        if (gFirstMixRecipe != 0) {
            pairParams = SetupTextParams(0x20);
            pairParams->mString = recipe->mNameQuestion;
            CreateTextFromTable(0x20, &gRecipeSelectFiles[12]);
            if (StrstrWrapper(pairParams->mString, "$")) {
                SetupTextParams(0x22);
                CreateTextFromTable(0x22, &gRecipeSelectFiles[12]);
                return;
            }
            SetupTextParams(0x21);
            CreateTextFromTable(0x21, &gRecipeSelectFiles[12]);
            return;
        }
        mixParams = SetupTextParams(0x1a);
        mixParams->mString = recipe->mNameQuestion;
        CreateTextFromTable(0x1a, &gRecipeSelectFiles[12]);
        if (StrstrWrapper(mixParams->mString, "$")) {
            SetupTextParams(0x1c);
            CreateTextFromTable(0x1c, &gRecipeSelectFiles[12]);
            return;
        }
        SetupTextParams(0x1b);
        CreateTextFromTable(0x1b, &gRecipeSelectFiles[12]);
        return;
    }
    singleParams = SetupTextParams(0x1a);
    singleParams->mString = recipe->mNameQuestion;
    CreateTextFromTable(0x1a, &gRecipeSelectFiles[12]);
    if (StrstrWrapper(singleParams->mString, "$")) {
        SetupTextParams(0x1c);
        CreateTextFromTable(0x1c, &gRecipeSelectFiles[12]);
        return;
    }
    SetupTextParams(0x1b);
    CreateTextFromTable(0x1b, &gRecipeSelectFiles[12]);
}

#define RECIPE_BUTTON_STATE_SETUP 0
#define RECIPE_BUTTON_STATE_HIDDEN (-1)
#define RECIPE_BUTTON_STATE_POP_IN 1
#define RECIPE_BUTTON_STATE_POP_OUT 2
#define RECIPE_BUTTON_STATE_SHOWN 3
#define RECIPE_BUTTON_STATE_LEAVE_SCENE 0x63

void AdvanceRecipeButton(void) {
    struct CookingState *cooking;
    struct MenuButtonWork *work;
    s32 kind;
    struct Picture *flatPicture;
    s32 show;
    s32 selectState;
    s32 confirmKind;
    s32 pickedKind;
    s32 delay;
    s32 frames;
    s32 elapsed;
    struct Picture *growX;
    struct Picture *growY;
    struct Picture *settleX;
    struct Picture *settleY;
    struct Picture *full;
    s32 outDelay;
    s32 outFrames;
    s32 outElapsed;
    struct Picture *swellX;
    struct Picture *swellY;
    struct Picture *shrinkX;
    struct Picture *shrinkY;
    struct Picture *gone;
    s32 goneKind;
    struct Picture *backButton;
    struct Picture *rightButton;
    s32 pressedKind;

    cooking = GetCooking();
    work = GetCurrentTask();
    switch (work->mState) {
        case RECIPE_BUTTON_STATE_SETUP:
            kind = work->mKind;
            switch (kind) {
                case RECIPE_BUTTON_YES:
                    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, -1, 9, PICTURE_SCALED);
                    PlacePicture(work->mPicture, 0xd0, 0xb4, 0x1f);
                    work->mDelayFrameCount = 0xa;
                    break;
                case RECIPE_BUTTON_PRACTICE:
                    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, -1, 8, PICTURE_SCALED);
                    PlacePicture(work->mPicture, 0x80, 0xb4, 0x1f);
                    work->mDelayFrameCount = 0;
                    break;
                case RECIPE_BUTTON_BACK:
                    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, -1, 4, PICTURE_SCALED);
                    PlacePicture(work->mPicture, 0x30, 0xb4, 0x1f);
                    work->mDelayFrameCount = 5;
                    break;
                case RECIPE_BUTTON_NO:
                    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, -1, 7, PICTURE_SCALED);
                    PlacePicture(work->mPicture, 0x30, 0xb4, 0x1f);
                    work->mDelayFrameCount = 5;
                    break;
            }
            RandomizePictureAnimTime(work->mPicture);
            work->mPicture->mScaleY = 0;
            flatPicture = work->mPicture;
            flatPicture->mScaleX = flatPicture->mScaleY;
            work->mState = RECIPE_BUTTON_STATE_HIDDEN;
            break;
        case RECIPE_BUTTON_STATE_HIDDEN:
            show = 0;
            selectState = gRecipeSelectState;
            switch (selectState) {
                case RECIPE_SCREEN_LIST:
                    if (gConfirmingMix == FALSE) {
                        if (work->mKind == RECIPE_BUTTON_BACK) {
                            show = 1;
                        }
                    } else {
                        confirmKind = work->mKind;
                        if (confirmKind == RECIPE_BUTTON_NO || confirmKind == RECIPE_BUTTON_YES) {
                            show = 1;
                        }
                    }
                    break;
                case RECIPE_SCREEN_RECIPE:
                    pickedKind = work->mKind;
                    if (pickedKind == RECIPE_BUTTON_NO || pickedKind == RECIPE_BUTTON_YES) {
                        show = 1;
                    } else if (pickedKind == RECIPE_BUTTON_PRACTICE && cooking->mCookMode != COOK_MODE_MIX) {
                        show = 1;
                    }
                    break;
            }
            if (show == 0) {
                return;
            }
            if (work->mKind == RECIPE_BUTTON_NO) {
                PlaySoundEffect(0x15);
            }
            work->mStateFrames = 0;
            work->mState = RECIPE_BUTTON_STATE_POP_IN;
            break;
        case RECIPE_BUTTON_STATE_POP_IN:
            work->mStateFrames = work->mStateFrames + 1;
            delay = work->mDelayFrameCount;
            frames = work->mStateFrames;
            if (frames < delay) {
                return;
            }
            elapsed = frames - delay;
            if (elapsed <= 9) {
                growX = work->mPicture;
                growX->mScaleX = growX->mScaleX + 0x200;
                growY = work->mPicture;
                growY->mScaleY = growY->mScaleX;
                return;
            }
            if (elapsed <= 0xb) {
                settleX = work->mPicture;
                settleX->mScaleX = settleX->mScaleX - 0x100;
                settleY = work->mPicture;
                settleY->mScaleY = settleY->mScaleX;
                return;
            }
            work->mPicture->mScaleY = 0x1000;
            full = work->mPicture;
            full->mScaleX = full->mScaleY;
            work->mStateFrames = 0;
            work->mState = RECIPE_BUTTON_STATE_SHOWN;
            break;
        case RECIPE_BUTTON_STATE_POP_OUT:
            work->mStateFrames = work->mStateFrames + 1;
            outDelay = work->mDelayFrameCount;
            outFrames = work->mStateFrames;
            if (outFrames < outDelay) {
                return;
            }
            outElapsed = outFrames - outDelay;
            if (outElapsed <= 2) {
                swellX = work->mPicture;
                swellX->mScaleX = swellX->mScaleX + 0x100;
                swellY = work->mPicture;
                swellY->mScaleY = swellY->mScaleX;
                return;
            }
            if (outElapsed <= 9) {
                if (outElapsed == 4 && work->mKind == RECIPE_BUTTON_NO && gRecipeSelectState == RECIPE_SCREEN_LIST) {
                    PlaySoundEffect(0x16);
                }
                shrinkX = work->mPicture;
                shrinkX->mScaleX = shrinkX->mScaleX - 0x200;
                shrinkY = work->mPicture;
                shrinkY->mScaleY = shrinkY->mScaleX;
                return;
            }
            work->mPicture->mScaleY = 0;
            gone = work->mPicture;
            gone->mScaleX = gone->mScaleY;
            work->mStateFrames = 0;
            goneKind = work->mKind;
            if (goneKind == RECIPE_BUTTON_NO) {
                SetPictureAnim(work->mPicture, 7);
            } else if (goneKind == RECIPE_BUTTON_YES) {
                rightButton = work->mPicture;
                if (rightButton->mCellAnim == NULL) {
                    SetPictureAnim(rightButton, 9);
                }
            } else if (goneKind == RECIPE_BUTTON_BACK) {
                backButton = work->mPicture;
                if (backButton->mCellAnim == NULL) {
                    SetPictureAnim(backButton, 4);
                }
            }
            work->mState = RECIPE_BUTTON_STATE_HIDDEN;
            if (work->mNextSceneFunc != NULL) {
                work->mState = RECIPE_BUTTON_STATE_LEAVE_SCENE;
            }
            break;
        case RECIPE_BUTTON_STATE_SHOWN:
            pressedKind = work->mKind;
            switch (pressedKind) {
                case RECIPE_BUTTON_NO:
                case RECIPE_BUTTON_PRACTICE:
                case RECIPE_BUTTON_YES:
                    if (gConfirmingMix == FALSE) {
                        if (gRecipeSelectState != RECIPE_SCREEN_RECIPE) {
                            work->mState = RECIPE_BUTTON_STATE_POP_OUT;
                            return;
                        }
                    } else if (gRecipeCloseRequested != FALSE) {
                        work->mState = RECIPE_BUTTON_STATE_POP_OUT;
                        return;
                    }
                    work->mPicture->mHeight = 0x10;
                    if (IsPicturePressed(work->mPicture, gRecipePageTurning | gNewRecipeShowing) == 0) {
                        return;
                    }
                    FreePictureAnim(work->mPicture);
                    SetPictureCell(work->mPicture, work->mKind + 9);
                    if (work->mKind == RECIPE_BUTTON_NO) {
                        gRecipeSelectState = RECIPE_SCREEN_LIST;
                        PlaySoundEffect(3);
                        if (gConfirmingMix == FALSE) {
                            return;
                        }
                        gSelectedRecipe = 0;
                        gRecipeCloseRequested = TRUE;
                        gConfirmingMix = FALSE;
                        return;
                    }
                    if (cooking->mCookMode != COOK_MODE_MIX) {
                        MemsetWrapper(cooking, 0, 0x180);
                        cooking->mCookMode = COOK_MODE_RECIPE;
                        cooking->mRecipeId = gSelectedRecipe;
                        cooking->mCookMode = COOK_MODE_RECIPE;
                        if (work->mKind == RECIPE_BUTTON_PRACTICE) {
                            cooking->mCookMode = COOK_MODE_PRACTICE;
                        }
                        work->mNextSceneFunc = AdvanceCooking;
                        gRecipeCloseRequested = TRUE;
                        work->mState = RECIPE_BUTTON_STATE_POP_OUT;
                    } else if (gFirstMixRecipe != 0) {
                        if (gConfirmingMix != FALSE) {
                            MemsetWrapper(cooking, 0, 0x180);
                            cooking->mCookMode = COOK_MODE_MIX;
                            cooking->mRecipeId = gSelectedRecipe;
                            cooking->mMixRecipeId = gFirstMixRecipe;
                            work->mNextSceneFunc = AdvanceCooking;
                            gRecipeCloseRequested = TRUE;
                            work->mState = RECIPE_BUTTON_STATE_POP_OUT;
                        } else {
                            gConfirmingMix = TRUE;
                            gRecipeCloseRequested = TRUE;
                            work->mState = RECIPE_BUTTON_STATE_POP_OUT;
                        }
                    } else {
                        gFirstMixRecipe = gSelectedRecipe;
                        gRecipeCloseRequested = TRUE;
                    }
                    PlaySoundEffect(2);
                    break;
                case RECIPE_BUTTON_BACK:
                    if (gRecipeSelectState != RECIPE_SCREEN_LIST) {
                        work->mState = RECIPE_BUTTON_STATE_POP_OUT;
                        return;
                    }
                    work->mPicture->mHeight = 0x10;
                    if (IsPicturePressed(work->mPicture, gNewRecipeShowing) == 0) {
                        return;
                    }
                    FreePictureAnim(work->mPicture);
                    SetPictureCell(work->mPicture, 6);
                    if (GetCooking()->mCookMode == COOK_MODE_MIX && gFirstMixRecipe != 0) {
                        if (gFirstMixRecipe == 0) {
                            return;
                        }
                        gFirstMixRecipe = 0;
                        gSelectedRecipe = 0;
                        gRecipeCloseRequested = TRUE;
                        PlaySoundEffect(3);
                        work->mState = RECIPE_BUTTON_STATE_POP_OUT;
                        return;
                    }
                    gFirstMixRecipe = 0;
                    gSelectedRecipe = 0;
                    gRecipeCloseRequested = FALSE;
                    gRecipePageCount = 0;
                    gRecipeCount = 0;
                    gRecipePage = 0;
                    gRecipeSelectState = RECIPE_SCREEN_LIST;
                    work->mNextSceneFunc = TitleMenuInit;
                    PlaySoundEffect(3);
                    gRecipeCloseRequested = TRUE;
                    work->mState = RECIPE_BUTTON_STATE_POP_OUT;
                    return;
            }
            break;
        case RECIPE_BUTTON_STATE_LEAVE_SCENE:
            if (work->mNextSceneFunc == NULL) {
                return;
            }
            gRecipeSelectState = RECIPE_SCREEN_LEAVING;
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > 0xa) {
                gRecipeSelectNextScene = work->mNextSceneFunc;
                work->mNextSceneFunc = NULL;
            }
            break;
    }
}

void BuildRecipeTable(s32 filter) {
    s32 unlockedCount;
    struct Recipe *recipes;
    s32 i;

    unlockedCount = GetUnlockedRecipeCount();
    recipes = GetRecipe(0);
    GetSaveData();
    MemsetWrapper(gRecipeTable, 0, 0xa2);
    switch (filter) {
        case RECIPE_TABLE_ALL:
            gRecipeCount = 0;
            for (i = 0; i < unlockedCount; i++) {
                gRecipeTable[gRecipeCount] = GetRecipeIdByOrder(i + 1);
                gRecipeCount++;
            }
            gRecipePageCount = gRecipeCount / 0xa;
            if (gRecipeCount % 0xa != 0) {
                gRecipePageCount++;
            }
            break;
        case RECIPE_TABLE_MIX_BASE:
            gRecipeCount = 0;
            for (i = 0; i < unlockedCount; i++) {
                if (recipes[GetRecipeIdByOrder(i + 1)].mMixGroup == MIX_GROUP_BASE) {
                    gRecipeTable[gRecipeCount] = GetRecipeIdByOrder(i + 1);
                    gRecipeCount++;
                }
            }
            gRecipePageCount = gRecipeCount / 0xa;
            if (gRecipeCount % 0xa != 0) {
                gRecipePageCount++;
            }
            gRecipePage = 0;
            break;
        case RECIPE_TABLE_MIX_WITH:
            gRecipeCount = 0;
            for (i = 0; i < unlockedCount; i++) {
                if (recipes[GetRecipeIdByOrder(i + 1)].mMixGroup == MIX_GROUP_WITH) {
                    gRecipeTable[gRecipeCount] = GetRecipeIdByOrder(i + 1);
                    gRecipeCount++;
                }
            }
            gRecipePageCount = gRecipeCount / 0xa;
            if (gRecipeCount % 0xa != 0) {
                gRecipePageCount++;
            }
            break;
    }
}

#define NEW_RECIPE_POPUP_SETUP 0
#define NEW_RECIPE_POPUP_POP_IN 1
#define NEW_RECIPE_POPUP_POP_OUT 2
#define NEW_RECIPE_POPUP_SHOWN 3
#define NEW_RECIPE_POPUP_REMOVE 0x63

void AdvanceNewRecipePopup(void) {
    struct TouchPoint *touch;
    struct NewRecipeWork *work;
    s32 recipeIndex;

    touch = GetPressedTouch();
    work = GetCurrentTask();
    switch (work->mState) {
        case NEW_RECIPE_POPUP_SETUP:
            work->mFramePicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, 0, -1, PICTURE_SCALED);
            PlacePicture(work->mFramePicture, 0x80, 0x6e, 9);
            work->mFramePicture->mScaleX = 0x340;
            work->mFramePicture->mScaleY = 0x100;
            recipeIndex = GetNewRecipeId();
            recipeIndex--;
            work->mRecipePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRecipeSelectFiles[recipeIndex / 0x10 + 1],
                                                 recipeIndex % 0x10, -1, PICTURE_SCALED);
            PlacePicture(work->mRecipePicture, 0x80, 0x5c, 8);
            work->mRecipePicture->mScaleX = work->mFramePicture->mScaleY = 0;
            work->mState = work->mState + 1;
            break;
        case NEW_RECIPE_POPUP_POP_IN:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= 9) {
                work->mFramePicture->mScaleX += 0x200;
                work->mFramePicture->mScaleY += 0x200;
                if (work->mStateFrames == 6) {
                    PrintNewRecipeText();
                    PlaySoundEffect(0x15);
                }
            } else if (work->mStateFrames <= 0xb) {
                work->mFramePicture->mScaleX -= 0x100;
                work->mFramePicture->mScaleY -= 0x100;
            } else {
                work->mFramePicture->mScaleX = 0x1340;
                work->mFramePicture->mScaleY = 0x1100;
                work->mStateFrames = 0;
                work->mState = NEW_RECIPE_POPUP_SHOWN;
            }
            work->mRecipePicture->mScaleY = work->mFramePicture->mScaleX - 0x340;
            work->mRecipePicture->mScaleX = work->mRecipePicture->mScaleY;
            break;
        case NEW_RECIPE_POPUP_POP_OUT:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= 2) {
                work->mFramePicture->mScaleX += 0x100;
                work->mFramePicture->mScaleY = work->mFramePicture->mScaleX;
            } else if (work->mStateFrames <= 9) {
                work->mFramePicture->mScaleX -= 0x200;
                work->mFramePicture->mScaleY = work->mFramePicture->mScaleX;
                if (work->mStateFrames == 4) {
                    DeleteTextsOfKind(PICTURE_KIND_MAIN);
                    PlaySoundEffect(0x16);
                }
            } else {
                work->mFramePicture->mScaleY = 0;
                work->mFramePicture->mScaleX = work->mFramePicture->mScaleY;
                work->mStateFrames = 0;
                work->mState = NEW_RECIPE_POPUP_REMOVE;
            }
            SetPictureAlpha(work->mRecipePicture, 0x1f - (work->mStateFrames << 1));
            work->mRecipePicture->mScaleY = work->mFramePicture->mScaleX;
            work->mRecipePicture->mScaleX = work->mRecipePicture->mScaleY;
            break;
        case NEW_RECIPE_POPUP_SHOWN:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > 0xf0) {
                work->mStateFrames = 0;
                work->mState = NEW_RECIPE_POPUP_POP_OUT;
            } else if (work->mStateFrames > 0x78 && touch->mPressed == 1) {
                work->mStateFrames = 0;
                work->mState = NEW_RECIPE_POPUP_POP_OUT;
            }
            break;
        case NEW_RECIPE_POPUP_REMOVE:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > 0xc) {
                gRecipeSelectState = RECIPE_SCREEN_CLOSING;
                FreePictureAndClearPointer(&work->mFramePicture);
                FreePictureAndClearPointer(&work->mRecipePicture);
                work->mRemoveRequested = TRUE;
            }
            break;
    }
}

#define RECIPE_MARKER_SETUP 0
#define RECIPE_MARKER_APPEAR 1
#define RECIPE_MARKER_FADE_OUT 2
#define RECIPE_MARKER_SHOWN 3
#define RECIPE_MARKER_REMOVE 0x63

void AdvanceRecipeMarker(void) {
    struct RecipeMarkerWork *work;
    s32 frames;
    struct Picture *turnPicture;
    s32 fadeFrames;
    struct Picture *fadeTurnPicture;
    s32 fadeStep;
    s32 waitFrames;
    struct Picture *waitTurnPicture;

    work = GetCurrentTask();
    switch (work->mState) {
        case RECIPE_MARKER_SETUP:
            work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, -1, 0xc, PICTURE_ROTATED);
            PlacePicture(work->mPicture, work->mX, work->mY, 0x29);
            SetPictureAlpha(work->mPicture, 0x19);
            work->mTrailPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, 0x4a, -1, PICTURE_ROTATED);
            PlacePicture(work->mTrailPicture, work->mX, work->mY, 0x2a);
            work->mTrailPicture->mAngle = work->mPicture->mAngle + 0xffffe002;
            SetPictureAlpha(work->mTrailPicture, 0);
            work->mTailPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, 0x49, -1, PICTURE_ROTATED);
            PlacePicture(work->mTailPicture, work->mX, work->mY, 0x2b);
            work->mTailPicture->mAngle = work->mTrailPicture->mAngle + 0xffffe002;
            SetPictureAlpha(work->mTailPicture, 0);
            if (GetCooking()->mCookMode == COOK_MODE_RECIPE &&
                GetRecipeChangeStatus(gSelectedRecipe) == RECIPE_CHANGE_STATUS_HAS_LOCKED) {
                SetPictureColor(work->mPicture, 0x1a, 0x1b, 0x1e);
                SetPictureColor(work->mTrailPicture, 0x18, 0x19, 0x1c);
                SetPictureColor(work->mTailPicture, 0x18, 0x19, 0x1c);
            }
            work->mState = work->mState + 1;
            break;
        case RECIPE_MARKER_APPEAR:
            work->mStateFrames = work->mStateFrames + 1;
            frames = work->mStateFrames;
            if (frames % 6 == 0) {
                turnPicture = work->mPicture;
                turnPicture->mAngle = turnPicture->mAngle + 0x1ffe;
                work->mTrailPicture->mAngle = work->mPicture->mAngle + 0xffffe002;
                work->mTailPicture->mAngle = work->mTrailPicture->mAngle + 0xffffe002;
            }
            if (IsPictureAnimFinished(work->mPicture) != TRUE) {
                return;
            }
            FreePictureAnim(work->mPicture);
            SetPictureCell(work->mPicture, 0x4b);
            SetPictureAlpha(work->mTrailPicture, 0x13);
            SetPictureAlpha(work->mTailPicture, 0xd);
            work->mStateFrames = 0;
            work->mState = RECIPE_MARKER_SHOWN;
            break;
        case RECIPE_MARKER_FADE_OUT:
            work->mStateFrames = work->mStateFrames + 1;
            fadeFrames = work->mStateFrames;
            if (fadeFrames % 6 == 0) {
                fadeTurnPicture = work->mPicture;
                fadeTurnPicture->mAngle = fadeTurnPicture->mAngle + 0x1ffe;
                work->mTrailPicture->mAngle = work->mPicture->mAngle + 0xffffe002;
                work->mTailPicture->mAngle = work->mTrailPicture->mAngle + 0xffffe002;
            }
            fadeStep = work->mStateFrames;
            if (0x1f - (fadeStep << 1) <= 0) {
                work->mStateFrames = 0;
                work->mState = RECIPE_MARKER_REMOVE;
                return;
            }
            SetPictureAlpha(work->mPicture, 0x1f - fadeStep);
            SetPictureAlpha(work->mTrailPicture, 0x1f - work->mStateFrames);
            SetPictureAlpha(work->mTailPicture, 0x1f - work->mStateFrames);
            break;
        case RECIPE_MARKER_SHOWN:
            work->mStateFrames = work->mStateFrames + 1;
            waitFrames = work->mStateFrames;
            if (waitFrames % 6 == 0) {
                waitTurnPicture = work->mPicture;
                waitTurnPicture->mAngle = waitTurnPicture->mAngle + 0x1ffe;
                work->mTrailPicture->mAngle = work->mPicture->mAngle + 0xffffe002;
                work->mTailPicture->mAngle = work->mTrailPicture->mAngle + 0xffffe002;
            }
            if (work->mRecipeId == gSelectedRecipe && gRecipeSelectState != RECIPE_SCREEN_CLOSING) {
                return;
            }
            work->mStateFrames = 0;
            work->mState = RECIPE_MARKER_FADE_OUT;
            break;
        case RECIPE_MARKER_REMOVE:
            FreePictureAndClearPointer(&work->mPicture);
            FreePictureAndClearPointer(&work->mTrailPicture);
            FreePictureAndClearPointer(&work->mTailPicture);
            work->mRemoveRequested = TRUE;
            break;
    }
}

s32 GetScoreRank(s32 useCurrent, s32 recipeId) {
    s32 rank;
    struct CookingState *cooking;
    struct SaveData *save;
    s32 cookMode;
    s32 mixBest;
    s32 best;
    s32 current;

    rank = 3;
    cooking = GetCooking();
    save = GetSaveData();
    if (useCurrent == 0) {
        cookMode = cooking->mCookMode;
        if ((u16) (s16) (cookMode - COOK_MODE_RECIPE) <= COOK_MODE_PRACTICE - COOK_MODE_RECIPE) {
            best = save->mRecipes[recipeId].mBestScore;
            if (best == 0x64) {
                rank = 0;
            } else if (best >= 0x50) {
                rank = 1;
            } else if (best >= 0x3c) {
                rank = 2;
            } else if (best < 0 && save->mRecipes[recipeId].mUnlockOrder > 0xf) {
                rank = 4;
            }
        } else if (cookMode == COOK_MODE_MIX) {
            mixBest = save->mRecipes[recipeId].mBestScore;
            if (mixBest == 0x64) {
                rank = 0;
            } else if (mixBest >= 0x50) {
                rank = 1;
            } else if (mixBest >= 0x3c) {
                rank = 2;
            }
        }
    } else {
        current = ComputeRecipeScore();
        if (current == 0x64) {
            rank = 0;
        } else if (current >= 0x50) {
            rank = 1;
        } else if (current >= 0x3c) {
            rank = 2;
        }
    }
    return rank;
}

void SetBgFileNumberOfRecipe(struct BackgroundFileNames *fileNames, s32 recipeId) {
    char *chars;
    struct Recipe *recipe;
    char *palette;
    char *screenMap;

    recipe = GetRecipe(recipeId);
    chars = fileNames->mSource.mCharsName;
    MemcpyWrapper(chars + (StrlenWrapper(chars) - 9), recipe->mNumber, 3);
    palette = fileNames->mSource.mPaletteName;
    MemcpyWrapper(palette + (StrlenWrapper(palette) - 9), recipe->mNumber, 3);
    screenMap = fileNames->mSource.mScreenMapName;
    MemcpyWrapper(screenMap + (StrlenWrapper(screenMap) - 9), recipe->mNumber, 3);
}

BOOL SetPictureFileNumberOfRecipe(struct PictureFileNames *fileNames, s32 recipeId) {
    char *chars;
    struct Recipe *recipe;
    char *palette;
    char *cells;

    recipe = GetRecipe(recipeId);
    chars = fileNames->mSource.mNcbrName;
    MemcpyWrapper(chars + (StrlenWrapper(chars) - 9), recipe->mNumber, 3);
    palette = fileNames->mSource.mPaletteName;
    MemcpyWrapper(palette + (StrlenWrapper(palette) - 9), recipe->mNumber, 3);
    cells = fileNames->mSource.mCellsName;
    MemcpyWrapper(cells + (StrlenWrapper(cells) - 9), recipe->mNumber, 3);
    return TRUE;
}

s32 GetRecipeChangeStatus(s32 recipeId) {
    s32 i;
    s32 status;
    struct Recipe *recipe;
    struct SaveData *save;
    s32 stepId;
    struct RecipeChangeView *recipeChange;
    s32 j;
    s32 count;

    status = RECIPE_CHANGE_STATUS_NONE;
    recipe = GetRecipe(recipeId);
    save = GetSaveData();
    for (i = 0; recipe->mStepIds[i] != 0; i++) {
        stepId = recipe->mStepIds[i];
        if (stepId > RECIPE_CHANGE_ID_BASE - 1) {
            status = RECIPE_CHANGE_STATUS_ALL_UNLOCKED;
            recipeChange = GetRecipeChange(stepId - RECIPE_CHANGE_ID_BASE);
            count = recipeChange->mCount;
            for (j = 0; j < count; j++, recipeChange++) {
                if (save->mRecipes[recipeChange->mRecipeId].mUnlockOrder == 0) {
                    return RECIPE_CHANGE_STATUS_HAS_LOCKED;
                }
            }
        }
    }
    return status;
}

#define PAUSE_STATE_SETUP 0
#define PAUSE_STATE_FADE_IN (-1)
#define PAUSE_STATE_WAIT_FRAME 1
#define PAUSE_STATE_SHOWN 2
#define PAUSE_STATE_FADE_OUT 3
#define PAUSE_STATE_RESUME 4
#define PAUSE_STATE_UNUSED 0x63

void AdvancePauseWait(void) {
    struct PauseWaitWork *work;
    struct CookingState *cooking;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (GetKeys(1) != 8) {
        return;
    }
    if (cooking->mStepStatus != STEP_STATUS_PLAYING) {
        return;
    }
    if (IsIntroPlaying() != 0) {
        return;
    }
    work->mSavedClockState = GetClockState();
    SetClockState(CLOCK_STOPPED);
    SetTasksPaused(TRUE);
    work->mState = PAUSE_STATE_SETUP;
    work->mUpdateCallback = AdvancePause;
}

void AdvancePause(void) {
    struct PauseWork *work;

    GetPressedTouch();
    GetCooking();
    work = GetCurrentTask();
    switch (work->mState) {
        case PAUSE_STATE_SETUP:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames == 0) {
                return;
            }
            work->mStateFrames = 0;
            work->mState = PAUSE_STATE_FADE_IN;
            SetPictureAnimsPaused(PICTURE_KIND_SUB, TRUE);
            SetPictureAnimsPaused(PICTURE_KIND_3D_CELL, TRUE);
            SetPicturesHiddenByFlags(0x8000, 1);
            break;
        case PAUSE_STATE_FADE_IN:
            work->mFirstWeight = 0xf - work->mStateFrames;
            ClampS32(&work->mFirstWeight, 1, 0xf);
            work->mSecondWeight = work->mStateFrames;
            ClampS32(&work->mSecondWeight, 0, 0xf);
            G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0, 0xe, work->mFirstWeight, work->mSecondWeight);
            work->mStateFrames = work->mStateFrames + 2;
            if (work->mFirstWeight != 1) {
                return;
            }
            if (work->mSecondWeight != 0xf) {
                return;
            }
            SetSubPicturesHidden(TRUE);
            work->mStateFrames = 0;
            work->mState = PAUSE_STATE_WAIT_FRAME;
            ShowPauseTexts();
            work->mPausePicture = CreatePicture(PICTURE_KIND_SUB, GetCookUFiles(), 4, -1, PICTURE_KEEP_LOOK);
            PlacePicture(work->mPausePicture, 0x80, 0x60, 1);
            SetMasterVolume(0);
            break;
        case PAUSE_STATE_WAIT_FRAME:
            work->mState = work->mState + 1;
            break;
        case PAUSE_STATE_SHOWN:
            if (GetKeys(1) != 8) {
                return;
            }
            work->mState = work->mState + 1;
            work->mStateFrames = 0;
            HidePauseTexts();
            SetSubPicturesHidden(FALSE);
            FreePictureAndClearPointer(&work->mPausePicture);
            break;
        case PAUSE_STATE_FADE_OUT:
            work->mFirstWeight = work->mStateFrames;
            ClampS32(&work->mFirstWeight, 0, 0xf);
            work->mSecondWeight = 0xf - work->mStateFrames;
            ClampS32(&work->mSecondWeight, 1, 0xf);
            G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0, 0xe, work->mFirstWeight, work->mSecondWeight);
            work->mStateFrames = work->mStateFrames + 2;
            if (work->mFirstWeight != 0xf) {
                return;
            }
            if (work->mSecondWeight != 1) {
                return;
            }
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            break;
        case PAUSE_STATE_RESUME:
            if (work->mSavedClockState != 0) {
                SetClockState(CLOCK_RUNNING);
            }
            SetPictureAnimsPaused(PICTURE_KIND_SUB, FALSE);
            SetPictureAnimsPaused(PICTURE_KIND_3D_CELL, FALSE);
            SetPicturesHiddenByFlags(0x8000, 0);
            SetMasterVolume(0x7f);
            work->mUpdateCallback = AdvancePauseWait;
            SetTasksPaused(FALSE);
            break;
        case PAUSE_STATE_UNUSED:
            break;
    }
}
