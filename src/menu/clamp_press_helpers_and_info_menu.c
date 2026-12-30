#include "menu/clamp_press_helpers_and_info_menu.h"
#include "file_path_and_open_close_commands.h"
#include "menu/opening.h"
#include "graphics/picture.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "menu/info_pages.h"
#include "wireless/download_host.h"
#include "system/touch.h"
#include "menu/title_menu_and_step_intro.h"
#include "graphics/text_table.h"
#include "menu/recipe_select_and_pause.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "graphics/text.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/memory_and_string_wrappers.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "registers.h"

void (*gInfoMenuSceneFuncs[4])() = {OpeningInit, 0, 0, InitInfoPages};
s16 gSingleStepTable[81];
s32 gInfoMenuSelectedRecipe;

// The files of each element:
// 0: info_D00_oj00*
// 1: the entries (info_D04_oj00* or info_D05_oj00*)
// 2: the font of the main screen
// 3: the speech bubble (info_U03_oj00*)
// 4: the eyes (info_U_eye)
// 5: the level icons
// 6: the font of the prompt
struct PictureFiles gInfoMenuFiles[7];

s32 gInfoMenuState;
s32 gSingleStepPage;
s32 gInfoMenuMode;
s32 gInfoMenuFirstMixRecipe;
s32 gInfoMenuCloseRequested;
s32 gInfoMenuPick;
void (*gInfoMenuNextScene)();
s32 gSingleStepPageTurning;
s32 gSingleStepTableCount;

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s32 gInfoMenuUnused;

s32 gSingleStepPageCount;

BOOL DoRectsOverlap(struct Rect *first, struct Rect *second) {
    if (first->mLeft <= second->mRight && first->mRight >= second->mLeft && first->mTop <= second->mBottom &&
        first->mBottom >= second->mTop) {
        return TRUE;
    }
    return FALSE;
}

void ClampS32(s32 *value, s32 low, s32 high) {
    if (*value < low) {
        *value = low;
    }
    if (*value > high) {
        *value = high;
    }
}

void ClampS16(s16 *value, s32 low, s32 high) {
    if (*value < low) {
        *value = low;
    }
    if (*value > high) {
        *value = high;
    }
}

void ClampU16(u16 *value, u32 low, u32 high) {
    if (*value < low) {
        *value = low;
    }
    if (*value > high) {
        *value = high;
    }
}

void ClampS8(s8 *value, s32 low, s32 high) {
    if (*value < low) {
        *value = low;
    }
    if (*value > high) {
        *value = high;
    }
}

void ClampU8(u8 *value, u32 low, u32 high) {
    if (*value < low) {
        *value = low;
    }
    if (*value > high) {
        *value = high;
    }
}

BOOL IsPictureDown(void *picture, s32 blocked) {
    struct TouchState *touch;
    struct Rect point;
    struct Rect rect;

    touch = GetTouch();
    if (blocked != 0) {
        return FALSE;
    }
    if (touch->mTouch == 1 && IsFadingIn() == 0) {
        GetPictureRect(picture, &rect);
        point.mRight = touch->mX;
        point.mLeft = point.mRight;
        point.mBottom = touch->mY;
        point.mTop = point.mBottom;
        return DoRectsOverlap(&point, &rect);
    }
    return FALSE;
}

BOOL IsPicturePressed(void *picture, s32 blocked) {
    struct TouchPoint *touch;
    struct Rect point;
    struct Rect rect;

    touch = GetPressedTouch();
    if (blocked != 0) {
        return FALSE;
    }
    if (touch->mPressed == 1 && IsFadingIn() == 0) {
        GetPictureRect(picture, &rect);
        point.mRight = touch->mX;
        point.mLeft = point.mRight;
        point.mBottom = touch->mY;
        point.mTop = point.mBottom;
        return DoRectsOverlap(&point, &rect);
    }
    return FALSE;
}

void InitSingleStepMenu(void) {
    gInfoMenuMode = 0;
    InitInfoMenu();
}

void InitOptionsMenu(void) {
    gInfoMenuMode = 1;
    InitInfoMenu();
}

void InitInfoMenu(void) {
    struct SceneTask *task;

    GetSingleStep(0);
    GetSaveData();
    task = GetCurrentTask();
    GetCooking();
    gInfoMenuNextScene = NULL;
    gInfoMenuPick = INFO_MENU_PICK_NONE;
    gInfoMenuSelectedRecipe = 0;
    gInfoMenuCloseRequested = FALSE;
    gInfoMenuState = INFO_SCREEN_LIST;
    BuildSingleStepTable();
    InitInfoMenuDisplay();
    LoadInfoMenuBackgrounds();
    LoadInfoMenuPictures();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(0);
    AddTask(AdvanceInfoMenu, 0x10);
    AddTask(AdvanceInfoMenuScroll, 0x10);
    task->mUpdateCallback = CheckInfoMenuExit;
    task->mExitCallback = ExitInfoMenu;
    SetDisplaysOn(TRUE);
    PlayMusic(1);
}

void CheckInfoMenuExit(void) {
    struct SceneTask *task;
    void (*nextFunc)();

    task = GetCurrentTask();
    nextFunc = gInfoMenuNextScene;
    if (nextFunc != NULL) {
        task->mNextSceneFunc = nextFunc;
        task->mUpdateCallback = FadeOutToNextScene;
    }
}

void ExitInfoMenu(void) {
    s32 index;
    struct PictureFiles *files;

    DeleteAllTexts();
    FreeAllPictures();
    FreeAllShapes();
    files = gInfoMenuFiles;
    index = 0;
    do {
        ReleasePictureFiles(files);
        index++;
        files++;
    } while (index < 7);
}

s32 InitInfoMenuDisplay(void) {
    s32 powerControl;

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    reg_GXS_DB_DISPCNT =
        (reg_GXS_DB_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    powerControl = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = powerControl;
    return powerControl;
}

void LoadInfoMenuBackgrounds(void) {
    struct BackgroundFileNames backgrounds[5] = {
        {{3, "data/is/menu/bg/info_D03_bg00.NCGR", "data/is/menu/bg/info_D03_bg00.NCLR",
          "data/is/menu/bg/info_D03_bg00.NSCR"},
         0,
         0,
         1},
        {{3, "data/is/menu/bg/info_D03_bg03.NCGR", "data/is/menu/bg/info_D03_bg03.NCLR",
          "data/is/menu/bg/info_D03_bg03.NSCR"},
         0,
         0,
         1},
        {{2, "data/is/menu/bg/info_D04_bg00.NCGR", 0, "data/is/menu/bg/info_D04_bg00.NSCR"}, 0, 2, 3},
        {{7, "data/com/bg/cook_U_BG00.NCGR", "data/com/bg/cook_U_BG00.NCLR", "data/com/bg/cook_U_BG00.NSCR"}, 0, 0, 1},
        {{4, "data/com/bg/cook_U_BG00.NCGR", 0, "data/com/bg/cook_U_BG02.NSCR"}, 0, 2, 3},
    };

    if (gInfoMenuMode == 1) {
        LoadBackground(&backgrounds[0], NULL);
    } else {
        LoadBackground(&backgrounds[1], NULL);
    }
    LoadBackground(&backgrounds[2], NULL);
    LoadBackground(&backgrounds[3], NULL);
    LoadBackground(&backgrounds[4], NULL);
    LoadPaletteRange(0, 1, 1, 1, "data/is/menu/bg/info_D04_bg00.NCLR");
}

void LoadInfoMenuPictures(void) {
    s32 index;
    struct PictureFileNames pictureNames[7] = {
        {{0, 0, "data/is/menu/obj/info_D00_oj00*.NCBR", "data/is/menu/obj/info_D00_oj000.NCER",
          "data/is/menu/obj/info_D00_oj000.NANR", "data/is/menu/obj/info_D00_oj000.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_D04_oj00*.NCBR", "data/is/menu/obj/info_D04_oj000.NCER",
          "data/is/menu/obj/info_D04_oj000.NANR", "data/is/menu/obj/info_D04_oj000.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/is/menu/obj/info_U03_oj00*.NCGR", 0, "data/is/menu/obj/info_U03_oj000.NCER",
          "data/is/menu/obj/info_U03_oj000.NANR", "data/is/menu/obj/info_U03_oj000.NCLR"}},
        {{2, "data/is/menu/obj/info_U_eye.NCGR", 0, "data/is/menu/obj/info_U_eye.NCER",
          "data/is/menu/obj/info_U_eye.NANR"}},
        {{2, "data/is/menu/obj/level_icon.NCGR", 0, "data/is/menu/obj/level_icon.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };
    struct PictureFileNames modeNames[2] = {
        {{0, 0, "data/is/menu/obj/info_D05_oj00*.NCBR", "data/is/menu/obj/info_D05_oj000.NCER",
          "data/is/menu/obj/info_D05_oj000.NANR", "data/is/menu/obj/info_D05_oj000.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_D04_oj00*.NCBR", "data/is/menu/obj/info_D04_oj000.NCER",
          "data/is/menu/obj/info_D04_oj000.NANR", "data/is/menu/obj/info_D04_oj000.NCLR"}},
    };

    if (gInfoMenuMode == 0) {
        MemcpyWrapper(&pictureNames[1], &modeNames[0], 0x28);
    } else {
        MemcpyWrapper(&pictureNames[1], &modeNames[1], 0x28);
    }
    for (index = 0; index < 7; index++) {
        LoadPictureFiles(&pictureNames[index], &gInfoMenuFiles[index]);
    }
    LoadPaletteRange(1, 2, 5, 3, "data/is/menu/obj/info_U_eye.NCLR");
    LoadFontPalette(3);
}

void AdvanceInfoMenuScroll(void) {
    struct StepSelectScrollWork *task;
    s32 subScroll;
    s32 mainScroll;

    task = GetCurrentTask();
    task->mScrollFrames = task->mScrollFrames + 1;
    subScroll = -task->mScrollFrames;
    reg_G2S_DB_BG3OFS = 0x1ff & (subScroll / 4);
    mainScroll = task->mScrollFrames;
    reg_G2_BG3OFS = 0x1ff & (mainScroll / 4);
}

#define INFO_MENU_STATE_SETUP 0
#define INFO_MENU_STATE_WAIT_FADE 1
#define INFO_MENU_STATE_OPEN 2
#define INFO_MENU_STATE_SHOWN 0xa
#define INFO_MENU_STATE_CLOSE 0x4d
#define INFO_MENU_STATE_SEND_DEMO 0x58

void AdvanceInfoMenu(void) {
    struct InfoMenuWork *task;
    struct CookingState *cooking;
    s32 mode;

    GetPressedTouch();
    task = GetCurrentTask();
    cooking = GetCooking();
    switch (task->mState) {
        case INFO_MENU_STATE_SETUP:
            cooking->mStepStatus = STEP_STATUS_IDLE;
            gInfoMenuState = INFO_SCREEN_OPENING;
            CreateInfoMenuPictures(task);
            AddTask(AdvanceInfoMenuPrompt, 0x10);
            ((struct MenuButtonWork *) AddTask(AdvanceInfoMenuButton, 0x10))->mKind = INFO_BUTTON_BACK;
            ((struct MenuButtonWork *) AddTask(AdvanceInfoMenuButton, 0x10))->mKind = INFO_BUTTON_YES;
            ((struct MenuButtonWork *) AddTask(AdvanceInfoMenuButton, 0x10))->mKind = INFO_BUTTON_NO;
            task->mState = task->mState + 1;
            break;
        case INFO_MENU_STATE_WAIT_FADE:
            if (IsFadingIn() != 0) {
                return;
            }
            SetPictureAnimSpeed(task->mModePicture, 0x1000);
            SetPictureAnimSpeed(task->mKitchenPicture, 0x1000);
            SetPictureAnimSpeed(task->mOpenClosePicture, 0x2000);
            SetPictureAnimSpeed(task->mLeftOpenClosePicture, 0x2000);
            PlaySoundEffect(5);
            task->mState = task->mState + 1;
            break;
        case INFO_MENU_STATE_OPEN:
            task->mStateFrames = task->mStateFrames + 1;
            if (task->mStateFrames == 1) {
                AddInfoMenuEntries(gSingleStepPage);
            }
            if (IsPictureAnimFinished(task->mOpenClosePicture) != TRUE) {
                return;
            }
            PlaySoundEffect(0x15);
            mode = gInfoMenuMode;
            gInfoMenuState = INFO_SCREEN_LIST;
            if (mode == 0 && gInfoMenuPick == INFO_MENU_PICK_NONE) {
                AddInfoMenuPageArrows();
            }
            task->mState = INFO_MENU_STATE_SHOWN;
            break;
        case INFO_MENU_STATE_SHOWN:
            if (gInfoMenuCloseRequested != TRUE) {
                return;
            }
            gInfoMenuState = INFO_SCREEN_CLOSING;
            RestartPictureAnim(3, task->mOpenClosePicture);
            RestartPictureAnim(3, task->mLeftOpenClosePicture);
            SetPictureAnimSpeed(task->mOpenClosePicture, 0x2000);
            SetPictureAnimSpeed(task->mLeftOpenClosePicture, 0x2000);
            task->mStateFrames = 0;
            task->mState = INFO_MENU_STATE_CLOSE;
            PlaySoundEffect(0x16);
            break;
        case INFO_MENU_STATE_CLOSE:
            if (GetPictureAnimFrame(task->mOpenClosePicture) == 6 && task->mStateFrames == 0) {
                PlaySoundEffect(6);
                task->mStateFrames = 1;
            }
            if (gInfoMenuState == INFO_SCREEN_LEAVING) {
                return;
            }
            if (IsPictureAnimFinished(task->mOpenClosePicture) != TRUE) {
                return;
            }
            task->mStateFrames = task->mStateFrames + 1;
            if (task->mStateFrames > 8) {
                switch (gInfoMenuPick) {
                    case INFO_MENU_PICK_NONE:
                    case INFO_MENU_PICK_INITIALIZE:
                    case INFO_MENU_PICK_SINGLE_STEP:
                        PlaySoundEffect(5);
                        RestartPictureAnim(1, task->mOpenClosePicture);
                        RestartPictureAnim(1, task->mLeftOpenClosePicture);
                        gInfoMenuCloseRequested = FALSE;
                        if (gInfoMenuPick == INFO_MENU_PICK_SINGLE_STEP) {
                            AddTask(AdvanceSingleStepDetail, 0x10);
                        } else if (gInfoMenuPick == INFO_MENU_PICK_INITIALIZE) {
                            AddTask(AdvanceInitializeConfirm, 0x10);
                        } else {
                            AddInfoMenuEntries(gSingleStepPage);
                        }
                        gInfoMenuState = INFO_SCREEN_REOPENING;
                        task->mState = INFO_MENU_STATE_OPEN;
                        break;
                    case INFO_MENU_PICK_SEND_DEMO:
                        AddTask(AdvanceSendDemo, 0x10);
                        StopMusic();
                        task->mState = INFO_MENU_STATE_SEND_DEMO;
                        break;
                }
                break;
            }
            gInfoMenuState = INFO_SCREEN_SWITCHING;
            break;
        case INFO_MENU_STATE_SEND_DEMO:
            if (GetDownloadState() == DOWNLOAD_STATE_STARTING) {
                return;
            }
            PlaySoundEffect(5);
            RestartPictureAnim(1, task->mOpenClosePicture);
            RestartPictureAnim(1, task->mLeftOpenClosePicture);
            gInfoMenuCloseRequested = FALSE;
            gInfoMenuState = INFO_SCREEN_REOPENING;
            task->mState = INFO_MENU_STATE_OPEN;
            break;
    }
}

void CreateInfoMenuPictures(struct InfoMenuWork *task) {
    task->mValancePicture = CreatePicture(PICTURE_KIND_3D_CELL, gInfoMenuFiles, 4, -1, 0);
    PlacePicture(task->mValancePicture, 0x80, 0x60, 0x1d);
    task->mOpenClosePicture = CreatePicture(PICTURE_KIND_3D_CELL, gInfoMenuFiles, -1, 0, 0);
    PlacePicture(task->mOpenClosePicture, 0x80, 0x60, 0x1e);
    SetPictureAnimSpeed(task->mOpenClosePicture, 0);
    task->mLeftOpenClosePicture = CreatePicture(PICTURE_KIND_3D_CELL, gInfoMenuFiles, -1, 1, 0);
    PlacePicture(task->mLeftOpenClosePicture, 0x80, 0x60, 0x1e);
    SetPictureAnimSpeed(task->mLeftOpenClosePicture, 0);
    if (gInfoMenuMode == 0) {
        task->mModePicture = CreatePicture(PICTURE_KIND_SUB, &gInfoMenuFiles[3], -1, 3, 0);
    } else {
        task->mModePicture = CreatePicture(PICTURE_KIND_SUB, &gInfoMenuFiles[3], -1, 4, 0);
    }
    PlacePicture(task->mModePicture, 0x80, 0x60, 2);
    task->mEyePicture = CreatePicture(PICTURE_KIND_SUB, &gInfoMenuFiles[4], -1, 0, PICTURE_KEEP_LOOK);
    PlacePicture(task->mEyePicture, 0x80, 0x60, 0);
    task->mKitchenPicture = CreatePicture(PICTURE_KIND_SUB, &gInfoMenuFiles[3], -1, 0, 0);
    PlacePicture(task->mKitchenPicture, 0x80, 0x60, 3);
    SetPictureAnimSpeed(task->mModePicture, 0);
    SetPictureAnimSpeed(task->mKitchenPicture, 0);
}

void AddInfoMenuPageArrows(void) {
    s32 i;

    if (gInfoMenuPick != INFO_MENU_PICK_NONE) {
        return;
    }
    if (gSingleStepPageCount <= 1) {
        return;
    }
    for (i = 0; i < 2; i++) {
        ((struct IntroWork *) AddTask(AdvanceInfoMenuPageArrow, 0x20))->mImageIndex = i;
    }
}

#define INFO_ARROW_SETUP 0
#define INFO_ARROW_POP_IN 1
#define INFO_ARROW_POP_OUT 2
#define INFO_ARROW_SHOWN 3
#define INFO_ARROW_REMOVE 0x63

void AdvanceInfoMenuPageArrow(void) {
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
    s32 prevPage;
    s32 nextPage;
    s32 lastPage;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case INFO_ARROW_SETUP:
            gSingleStepPageTurning = FALSE;
            work->mPicture =
                CreatePicture(PICTURE_KIND_3D_CELL, gInfoMenuFiles, -1, work->mImageIndex + 0xa, PICTURE_SCALED);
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
        case INFO_ARROW_POP_IN:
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
            work->mState = INFO_ARROW_SHOWN;
            break;
        case INFO_ARROW_POP_OUT:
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
            if (gInfoMenuCloseRequested == FALSE) {
                gInfoMenuCloseRequested = TRUE;
            }
            work->mStateFrames = 0;
            work->mState = INFO_ARROW_REMOVE;
            break;
        case INFO_ARROW_SHOWN:
            if (IsPicturePressed(work->mPicture, gSingleStepPageTurning) == 0 && gInfoMenuCloseRequested != TRUE &&
                gInfoMenuPick == INFO_MENU_PICK_NONE) {
                return;
            }
            if (IsPicturePressed(work->mPicture, 0) != 0) {
                if (work->mImageIndex == 0) {
                    prevPage = gSingleStepPage - 1;
                    gSingleStepPage = prevPage;
                    if (prevPage < 0) {
                        gSingleStepPage = gSingleStepPageCount - 1;
                    }
                } else {
                    nextPage = gSingleStepPage + 1;
                    lastPage = gSingleStepPageCount - 1;
                    gSingleStepPage = nextPage;
                    if (nextPage > lastPage) {
                        gSingleStepPage = 0;
                    }
                }
                PlaySoundEffect(7);
            }
            gSingleStepPageTurning = TRUE;
            work->mState = INFO_ARROW_POP_OUT;
            break;
        case INFO_ARROW_REMOVE:
            gSingleStepPageTurning = FALSE;
            FreePictureAndClearPointer(&work->mPicture);
            work->mRemoveRequested = TRUE;
            break;
    }
}

#define STEP_DETAIL_SETUP 0
#define STEP_DETAIL_WAIT_TEXT (-1)
#define STEP_DETAIL_SHOWN 1
#define STEP_DETAIL_REMOVE 0x63

void AdvanceSingleStepDetail(void) {
    struct CookingState *cooking;
    struct SingleStepDetailWork *work;
    s32 state;
    struct TextParams *params;

    cooking = GetCooking();
    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case STEP_DETAIL_SETUP:
            work->mFramePicture = CreatePicture(PICTURE_KIND_3D_CELL, gInfoMenuFiles, 0x11, -1, 0);
            PlacePicture(work->mFramePicture, 0x80, 0x6c, 0x28);
            work->mRowPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuFiles[1], 0x1e, -1, PICTURE_SCALED);
            PlacePicture(work->mRowPicture, 0x80, 0x26, 0x28);
            work->mSingleStepPicture =
                CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuFiles[1],
                              GetInfoMenuSingleStepIndex(cooking->mStepId) + 2, -1, PICTURE_SCALED);
            PlacePicture(work->mSingleStepPicture, 0x80, 0x26, 0x26);
            work->mState = STEP_DETAIL_WAIT_TEXT;
            break;
        case STEP_DETAIL_WAIT_TEXT:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= 7) {
                return;
            }
            params = SetupTextParams(0x33);
            params->mString = GetSingleStep(GetInfoMenuSingleStepIndex(cooking->mStepId))->mText;
            CreateTextFromTable(0x33, &gInfoMenuFiles[2]);
            work->mStateFrames = 0;
            work->mState = STEP_DETAIL_SHOWN;
            break;
        case STEP_DETAIL_SHOWN:
            if (gInfoMenuState == INFO_SCREEN_CLOSING && gInfoMenuPick == INFO_MENU_PICK_NONE &&
                (work->mStateFrames = work->mStateFrames + 1) > 0x11) {
                DeleteTextsOfKind(PICTURE_KIND_MAIN);
            }
            if (gInfoMenuState != INFO_SCREEN_REOPENING) {
                return;
            }
            if (gInfoMenuPick == INFO_MENU_PICK_NONE) {
                work->mState = STEP_DETAIL_REMOVE;
            }
            break;
        case STEP_DETAIL_REMOVE:
            FreePictureAndClearPointer(&work->mFramePicture);
            FreePictureAndClearPointer(&work->mRowPicture);
            FreePictureAndClearPointer(&work->mSingleStepPicture);
            work->mRemoveRequested = TRUE;
            break;
    }
}

#define INIT_CONFIRM_SETUP 0
#define INIT_CONFIRM_SHOWN 1
#define INIT_CONFIRM_REMOVE 0x63

void AdvanceInitializeConfirm(void) {
    struct Picture **slot;
    s32 freeIndex;
    s32 pictureIndex;
    s32 priority;
    s32 i;
    s32 state;
    struct InitializeConfirmWork *work;

    GetPressedTouch();
    GetCooking();
    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case INIT_CONFIRM_SETUP:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                             (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
            reg_G2_BG2OFS = 0x1f00000;
            if (gInfoMenuPick == INFO_MENU_PICK_NONE) {
                SetupTextParams(0x25);
                CreateTextFromTable(0x25, &gInfoMenuFiles[2]);
            } else {
                SetupTextParams(0x26);
                CreateTextFromTable(0x26, &gInfoMenuFiles[2]);
            }
            if (gInfoMenuPick == INFO_MENU_PICK_SEND_DEMO) {
                i = 0;
                priority = 0x28;
                do {
                    pictureIndex = i + 1;
                    work->mPictures[pictureIndex] =
                        CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuFiles[1], -1, pictureIndex, 0);
                    PlacePicture(work->mPictures[pictureIndex], 0x80, 0x58, priority);
                    i++;
                } while (i < 5);
            }
            work->mState = work->mState + 1;
            break;
        case INIT_CONFIRM_SHOWN:
            if (gInfoMenuState != INFO_SCREEN_REOPENING) {
                return;
            }
            if (gInfoMenuPick == INFO_MENU_PICK_NONE) {
                work->mState = INIT_CONFIRM_REMOVE;
            }
            break;
        case INIT_CONFIRM_REMOVE:
            DeleteTextsOfKind(PICTURE_KIND_MAIN);
            reg_GX_DISPCNT =
                (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
            freeIndex = 0;
            reg_G2_BG2OFS = freeIndex;
            slot = work->mPictures;
            do {
                FreePictureAndClearPointer(slot);
                freeIndex++;
                slot++;
            } while (freeIndex < 6);
            work->mRemoveRequested = TRUE;
            break;
    }
}

#define SEND_DEMO_SETUP 0
#define SEND_DEMO_HOSTING 1
#define SEND_DEMO_REMOVE 0x63
#define SEND_DEMO_FINISH 0xc7
#define SEND_DEMO_FINISHED 0xc8

void AdvanceSendDemo(void) {
    s32 i;
    struct SendDemoWork *work;
    s32 state;
    s32 firstFlags;
    s32 secondFlags;
    s32 pictureIndex;
    s32 j;
    s32 firstIndex;
    s32 secondIndex;
    s32 waited;

    GetPressedTouch();
    GetCooking();
    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case SEND_DEMO_SETUP:
            AddTask(UpdateLinkLevelIcon, 0x10);
            reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                             (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
            reg_G2_BG2OFS = 0x1f00000;
            SetupTextParams(0x25);
            CreateTextFromTable(0x25, &gInfoMenuFiles[2]);
            i = 0;
            firstFlags = 0;
            secondFlags = PICTURE_FLIP_X;
            do {
                pictureIndex = i + 1;
                work->mPictures[pictureIndex] =
                    CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuFiles[1], -1, pictureIndex, firstFlags);
                PlacePicture(work->mPictures[pictureIndex], 0x80, 0x58, 0x28);
                work->mPictures[i + 4] =
                    CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuFiles[1], -1, i + 1, secondFlags);
                PlacePicture(work->mPictures[i + 4], 0x80, 0x58, 0x28);
                i++;
            } while (i < 3);
            ReleaseSound();
            SetupSoundSmallHeap();
            ResetDownloadState();
            UpdateDownloadHost();
            work->mState = work->mState + 1;
            work->mStateFrames = 0;
            break;
        case SEND_DEMO_HOSTING:
            if (gInfoMenuState == INFO_SCREEN_REOPENING && gInfoMenuPick == INFO_MENU_PICK_NONE) {
                StopDownloadHost();
                work->mState = SEND_DEMO_REMOVE;
            } else if (GetDownloadState() == DOWNLOAD_STATE_STOPPED) {
                work->mState = SEND_DEMO_FINISH;
            }
            if (GetPictureAnimFrame(work->mPictures[2]) == 2 && work->mStateFrames > 0xa) {
                work->mStateFrames = 0;
                if (gInfoMenuCloseRequested == FALSE) {
                    PlaySoundEffect(0x73);
                }
            }
            if (work->mState == SEND_DEMO_HOSTING) {
                UpdateDownloadHost();
            }
            work->mStateFrames = work->mStateFrames + 1;
            break;
        case SEND_DEMO_REMOVE:
            DeleteTextsOfKind(PICTURE_KIND_MAIN);
            reg_GX_DISPCNT =
                (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
            reg_G2_BG2OFS = 0;
            for (i = 0; i < 0x10; i++) {
                FreePictureAndClearPointer(&work->mPictures[i]);
            }
            work->mRemoveRequested = TRUE;
            ReleaseSound();
            InitSound();
            PlayMusic(1);
            break;
        case SEND_DEMO_FINISH:
            DeleteAllTexts();
            for (j = 0; j < 3; j++) {
                firstIndex = j + 1;
                FreePictureAnim(work->mPictures[firstIndex]);
                SetPictureAnim(work->mPictures[firstIndex], firstIndex);
                SetPictureAnimSpeed(work->mPictures[firstIndex], 0);
                secondIndex = j + 4;
                FreePictureAnim(work->mPictures[secondIndex]);
                SetPictureAnim(work->mPictures[secondIndex], j + 1);
                SetPictureAnimSpeed(work->mPictures[secondIndex], 0);
            }
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            break;
        case SEND_DEMO_FINISHED:
            waited = work->mStateFrames;
            work->mStateFrames = waited + 1;
            if (waited == 0) {
                SetupTextParams(0x2a);
                CreateTextFromTable(0x2a, &gInfoMenuFiles[2]);
                SetupTextParams(0x2b);
                CreateTextFromTable(0x2b, &gInfoMenuFiles[6]);
            }
            if (gInfoMenuState != INFO_SCREEN_REOPENING) {
                return;
            }
            if (gInfoMenuPick == INFO_MENU_PICK_NONE) {
                work->mState = SEND_DEMO_REMOVE;
            }
            break;
    }
}

void AddInfoMenuEntries(s32 page) {
    s32 count;
    s32 total;
    s32 remainder;
    s32 i;

    GetCooking();
    count = 4;
    if (gInfoMenuMode == 0 && gSingleStepPageCount == 0) {
        AddTask(AdvanceNoSingleStepsMessage, 0x20);
        return;
    }
    if (page == gSingleStepPageCount - 1) {
        total = gSingleStepTableCount;
        remainder = total % 4;
        if (remainder != 0) {
            count = remainder;
        }
    }
    i = 0;
    if (count <= 0) {
        return;
    }
    do {
        ((struct TitlePictureWork *) AddTask(AdvanceInfoMenuEntry, 0x20))->mRow = i;
        i++;
    } while (i < count);
}

#define NO_STEPS_SETUP 0
#define NO_STEPS_SHOWN 1
#define NO_STEPS_REMOVE 0x63

void AdvanceNoSingleStepsMessage(void) {
    struct NoSingleStepsWork *work;
    s32 state;

    GetCooking();
    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case NO_STEPS_SETUP:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                             (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
            reg_G2_BG2OFS = 0x1f00000;
            SetupTextParams(0x2d);
            CreateTextFromTable(0x2d, &gInfoMenuFiles[2]);
            work->mState = work->mState + 1;
            break;
        case NO_STEPS_SHOWN:
            if (gInfoMenuState == INFO_SCREEN_SWITCHING) {
                work->mState = NO_STEPS_REMOVE;
            }
            break;
        case NO_STEPS_REMOVE:
            DeleteTextsOfKind(PICTURE_KIND_MAIN);
            reg_GX_DISPCNT =
                (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
            reg_G2_BG2OFS = 0;
            work->mRemoveRequested = TRUE;
            break;
    }
}

#define INFO_ENTRY_SETUP 0
#define INFO_ENTRY_SHOWN 1
#define INFO_ENTRY_REFUSED 0x58
#define INFO_ENTRY_PICKED 0x62
#define INFO_ENTRY_REMOVE 0x63
#define INFO_ENTRY_LEAVE_SCENE 0xc7

void AdvanceInfoMenuEntry(void) {
    struct CookingState *cooking;
    struct SingleStepRecord *records;
    struct TitlePictureWork *work;
    s32 state;
    s32 stepIndex;
    struct SingleStep *singleStep;
    s32 record;
    s32 goal;
    s32 percent;
    void (*sceneFunc)();
    s32 row;
    struct Picture *anchor;
    struct Picture *anchorCopy;
    s32 waited;

    GetPressedTouch();
    cooking = GetCooking();
    records = GetSaveData()->mSingleSteps;
    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case INFO_ENTRY_SETUP:
            if (gInfoMenuMode == 0) {
                work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuFiles[1], 0x1e, -1, 0);
                stepIndex = GetEntrySingleStepIndex(work);
                work->mLabelPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuFiles[1], stepIndex + 2, -1, 0);
                if (records[stepIndex].mPlayed == 0) {
                    work->mRecordPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuFiles[1], -1, 0, 0);
                    RandomizePictureAnimTime(work->mRecordPicture);
                } else {
                    singleStep = GetSingleStep(stepIndex);
                    record = records[stepIndex].mRecord;
                    goal = singleStep->mPointGoal;
                    if ((record >= goal && singleStep->mRecordKind == RECORD_KIND_STAGES) ||
                        (record >= goal && singleStep->mRecordKind == RECORD_KIND_POINTS)) {
                        work->mRecordPicture =
                            CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuFiles[1], 0x22, -1, PICTURE_SCALED);
                    } else if (record == 0) {
                        work->mRecordPicture =
                            CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuFiles[1], 0, -1, PICTURE_SCALED);
                        SetPictureAlpha(work->mRecordPicture, 0);
                    } else {
                        percent = record * 0x64 / goal;
                        if (percent <= 0x21) {
                            work->mRecordPicture =
                                CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuFiles[1], 0x1f, -1, PICTURE_SCALED);
                        } else if (percent <= 0x42) {
                            work->mRecordPicture =
                                CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuFiles[1], 0x20, -1, PICTURE_SCALED);
                        } else {
                            work->mRecordPicture =
                                CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuFiles[1], 0x21, -1, PICTURE_SCALED);
                        }
                    }
                }
            } else {
                work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuFiles[1], 7, -1, 0);
                work->mLabelPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuFiles[1], work->mRow + 1, -1, 0);
                work->mRecordPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuFiles[1], 0x1f, -1, 0);
                SetPictureAlpha(work->mRecordPicture, 0);
            }
            RandomizePictureAnimTime(work->mPicture);
            PlaceInfoMenuEntry(work, 0);
            work->mState = work->mState + 1;
            break;
        case INFO_ENTRY_SHOWN:
            if (IsPicturePressed(work->mPicture, gSingleStepPageTurning | (gInfoMenuCloseRequested | gInfoMenuState)) !=
                0) {
                FreePictureAnim(work->mPicture);
                SetPictureCell(work->mPicture, 0);
                if (gInfoMenuMode == 0) {
                    if (gSingleStepTable[work->mRow + (gSingleStepPage << 2)] == 0) {
                        PlaySoundEffect(4);
                        work->mState = INFO_ENTRY_REFUSED;
                    } else {
                        PlaySoundEffect(2);
                        MemsetWrapper(cooking, 0, 0x180);
                        cooking->mCookMode = COOK_MODE_SINGLE_STEP;
                        cooking->mStepId = gSingleStepTable[work->mRow + (gSingleStepPage << 2)];
                        gInfoMenuPick = INFO_MENU_PICK_SINGLE_STEP;
                        gInfoMenuCloseRequested = TRUE;
                        work->mState = INFO_ENTRY_LEAVE_SCENE;
                        work->mState = INFO_ENTRY_PICKED;
                    }
                } else {
                    PlaySoundEffect(2);
                    sceneFunc = gInfoMenuSceneFuncs[work->mRow];
                    if (sceneFunc != NULL) {
                        work->mNextSceneFunc = sceneFunc;
                        gInfoMenuCloseRequested = TRUE;
                        work->mState = INFO_ENTRY_LEAVE_SCENE;
                    } else {
                        gInfoMenuCloseRequested = TRUE;
                        row = work->mRow;
                        if (row == 2) {
                            gInfoMenuPick = INFO_MENU_PICK_SEND_DEMO;
                        } else if (row == 1) {
                            gInfoMenuPick = INFO_MENU_PICK_INITIALIZE;
                        }
                        work->mState = INFO_ENTRY_PICKED;
                    }
                }
            }
            UpdateTitleWobble(work);
            anchor = work->mPicture;
            PlacePicture(work->mLabelPicture, anchor->mX, anchor->mY, 0x26);
            anchorCopy = work->mPicture;
            PlacePicture(work->mRecordPicture, anchorCopy->mX, anchorCopy->mY, 0x24);
            if (gInfoMenuState == INFO_SCREEN_SWITCHING) {
                work->mState = INFO_ENTRY_REMOVE;
            }
            break;
        case INFO_ENTRY_REFUSED:
            waited = work->mStateFrames;
            work->mStateFrames = waited + 1;
            if (waited <= 8) {
                return;
            }
            SetPictureAnim(work->mPicture, 0);
            work->mStateFrames = 0;
            break;
        case INFO_ENTRY_PICKED:
            if (gInfoMenuState == INFO_SCREEN_SWITCHING) {
                work->mState = INFO_ENTRY_REMOVE;
            }
            break;
        case INFO_ENTRY_REMOVE:
            FreePictureAndClearPointer(&work->mPicture);
            FreePictureAndClearPointer(&work->mLabelPicture);
            FreePictureAndClearPointer(&work->mRecordPicture);
            work->mRemoveRequested = TRUE;
            break;
        case INFO_ENTRY_LEAVE_SCENE:
            if (work->mNextSceneFunc == NULL) {
                return;
            }
            gInfoMenuState = INFO_SCREEN_LEAVING;
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > 0x1e) {
                gInfoMenuNextScene = work->mNextSceneFunc;
                work->mNextSceneFunc = NULL;
            }
            break;
    }
}

void PlaceInfoMenuEntry(struct TitlePictureWork *work, s32 centered) {
    s16 y;

    GetCooking();
    if (centered == 0) {
        y = work->mRow * 0x24 + 0x28;
        PlacePicture(work->mPicture, 0x80, y, 0x28);
        PlacePicture(work->mLabelPicture, 0x80, y, 0x26);
    } else {
        PlacePicture(work->mPicture, 0x80, 0x68, 0x28);
    }
    work->mHomeX = work->mPicture->mX;
    work->mHomeY = work->mPicture->mY;
    SetupInfoMenuWobble(work, centered);
}

void SetupInfoMenuWobble(struct TitlePictureWork *work, s32 centered) {
    struct RandomState *scaleRandom;
    struct RandomState *shrinkRandom;
    struct RandomState *axisRandom;
    struct RandomState *backRandom;
    struct RandomState *pickRandom;
    struct RandomState *swayRandom;
    struct RandomState *centerRandom;

    scaleRandom = GetRandomState();
    scaleRandom->mValue = scaleRandom->mMultiplier * scaleRandom->mValue + scaleRandom->mIncrement;
    work->mScaleAxis = (u16) ((u32) ((scaleRandom->mValue >> 0x10) * 3) >> 0x10);
    work->mScaleAxis = 0;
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
    work->mSwayExtent = 2;
    if (centered == 0) {
        if (work->mSide == 0) {
            work->mSwayExtent = 1;
            if (work->mScaleAxis != -1) {
                work->mScaleAxis = -1;
                swayRandom = GetRandomState();
                swayRandom->mValue = swayRandom->mMultiplier * swayRandom->mValue + swayRandom->mIncrement;
                work->mSwayAxis = (u16) ((u32) ((swayRandom->mValue >> 0x10) * 2) >> 0x10);
            }
        }
    } else {
        work->mSwayAxis = -1;
        centerRandom = GetRandomState();
        centerRandom->mValue = centerRandom->mMultiplier * centerRandom->mValue + centerRandom->mIncrement;
        work->mScaleAxis = (u16) ((u32) ((centerRandom->mValue >> 0x10) * 3) >> 0x10);
    }
    work->mUnk_38 = 0;
    work->mScaleTurnCount = work->mUnk_38;
    work->mSwayFrames = 0;
    work->mSwayTurnCount = work->mSwayFrames;
    work->mPicture->mScaleX = 0x1000;
    work->mPicture->mScaleY = 0x1000;
}

#define INFO_PROMPT_SETUP 0
#define INFO_PROMPT_WAIT_LIST (-1)
#define INFO_PROMPT_POP_IN 1
#define INFO_PROMPT_POP_OUT 2
#define INFO_PROMPT_SHOWN 3
#define INFO_PROMPT_REMOVE 0x63

void AdvanceInfoMenuPrompt(void) {
    struct PromptWork *work;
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
    s32 menuState;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case INFO_PROMPT_SETUP:
            work->mPicture = CreatePicture(PICTURE_KIND_SUB, &gInfoMenuFiles[3], 1, -1, PICTURE_SCALED);
            PlacePicture(work->mPicture, 0x80, 0x60, 2);
            work->mPicture->mScaleY = 0;
            flatPicture = work->mPicture;
            flatPicture->mScaleX = flatPicture->mScaleY;
            work->mState = INFO_PROMPT_WAIT_LIST;
            break;
        case INFO_PROMPT_WAIT_LIST:
            if (gInfoMenuState != INFO_SCREEN_LIST) {
                return;
            }
            work->mStateFrames = 0;
            work->mState = INFO_PROMPT_POP_IN;
            work->mPrevScreenState = gInfoMenuState;
            work->mPrevSelected = gInfoMenuSelectedRecipe;
            work->mPrevFirstMix = gInfoMenuFirstMixRecipe;
            break;
        case INFO_PROMPT_POP_IN:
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
                PrintInfoMenuPrompt();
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
            work->mState = INFO_PROMPT_SHOWN;
            break;
        case INFO_PROMPT_POP_OUT:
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
            if (work->mPrevScreenState == INFO_SCREEN_CLOSING) {
                work->mState = INFO_PROMPT_WAIT_LIST;
            } else {
                work->mState = INFO_PROMPT_POP_IN;
            }
            break;
        case INFO_PROMPT_SHOWN:
            menuState = gInfoMenuState;
            if (work->mPrevScreenState == menuState && work->mPrevSelected == gInfoMenuSelectedRecipe &&
                work->mPrevFirstMix == gInfoMenuFirstMixRecipe) {
                return;
            }
            if (menuState == INFO_SCREEN_LIST) {
                work->mPrevScreenState = menuState;
                work->mPrevSelected = 0;
                work->mPrevFirstMix = gInfoMenuFirstMixRecipe;
                work->mState = INFO_PROMPT_POP_OUT;
                return;
            }
            if (menuState == INFO_SCREEN_RECIPE) {
                if (work->mPrevSelected == gInfoMenuSelectedRecipe) {
                    return;
                }
                work->mPrevScreenState = menuState;
                work->mPrevSelected = gInfoMenuSelectedRecipe;
                work->mPrevFirstMix = gInfoMenuFirstMixRecipe;
                work->mState = INFO_PROMPT_POP_OUT;
                return;
            }
            if (menuState != INFO_SCREEN_CLOSING) {
                return;
            }
            work->mPrevScreenState = menuState;
            work->mPrevSelected = 0;
            work->mPrevFirstMix = gInfoMenuFirstMixRecipe;
            work->mState = INFO_PROMPT_POP_OUT;
            break;
        case INFO_PROMPT_REMOVE:
            FreePictureAndClearPointer(&work->mPicture);
            work->mRemoveRequested = TRUE;
            break;
    }
}

void PrintInfoMenuPrompt(void) {
    struct CookingState *cooking = GetCooking();
    s32 stepIndex;
    struct SingleStep *singleStep;
    struct TextParams *params;
    struct SingleStepRecord *records = GetSaveData()->mSingleSteps;
    char *digits[11] = {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9", " "};

    DeleteTextsOfKind(PICTURE_KIND_SUB);
    if (gInfoMenuMode == 0) {
        if (gInfoMenuPick != INFO_MENU_PICK_NONE) {
            SetupTextParams(0x2f);
            CreateTextFromTable(0x2f, &gInfoMenuFiles[6]);
            stepIndex = GetInfoMenuSingleStepIndex(cooking->mStepId);
            singleStep = GetSingleStep(stepIndex);
            SetupTextParams(singleStep->mRecordKind + 0x30);
            CreateTextFromTable(singleStep->mRecordKind + 0x30, &gInfoMenuFiles[6]);
            params = SetupTextParams(0x32);
            StrncpyWrapper(params->mString + 1, digits[10], 1);
            if (singleStep->mRecordKind != RECORD_KIND_STAGES) {
                params->mX = 0x2c;
            } else {
                params->mX = 0x58;
            }
            if (records[stepIndex].mRecord > 9) {
                StrncpyWrapper(params->mString + 1, digits[records[stepIndex].mRecord / 10], 1);
            }
            StrncpyWrapper(params->mString + 2, digits[records[stepIndex].mRecord % 10], 1);
            CreateTextFromTable(0x32, &gInfoMenuFiles[6]);
        } else {
            SetupTextParams(0x2c);
            CreateTextFromTable(0x2c, &gInfoMenuFiles[6]);
        }
    } else {
        switch (gInfoMenuPick) {
            case INFO_MENU_PICK_NONE:
                SetupTextParams(0x27);
                CreateTextFromTable(0x27, &gInfoMenuFiles[6]);
                break;
            case INFO_MENU_PICK_SEND_DEMO:
                if (GetDownloadState() != DOWNLOAD_STATE_STOPPED) {
                    SetupTextParams(0x28);
                    CreateTextFromTable(0x28, &gInfoMenuFiles[6]);
                } else {
                    SetupTextParams(0x2b);
                    CreateTextFromTable(0x2b, &gInfoMenuFiles[6]);
                }
                break;
            case INFO_MENU_PICK_INITIALIZE:
                SetupTextParams(0x29);
                CreateTextFromTable(0x29, &gInfoMenuFiles[6]);
                break;
        }
    }
}

#define INFO_BUTTON_STATE_SETUP 0
#define INFO_BUTTON_STATE_HIDDEN (-1)
#define INFO_BUTTON_STATE_POP_IN 1
#define INFO_BUTTON_STATE_POP_OUT 2
#define INFO_BUTTON_STATE_SHOWN 3
#define INFO_BUTTON_STATE_LEAVE_SCENE 0x63

void AdvanceInfoMenuButton(void) {
    struct CookingState *cooking;
    struct MenuButtonWork *work;
    s32 state;
    s32 kind;
    struct Picture *flatPicture;
    s32 show;
    s32 menuState;
    s32 menuPick;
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
    s32 firstMix;
    s32 oldPick;
    s32 cellKind;
    s32 actionKind;
    s32 confirmedPick;

    cooking = GetCooking();
    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case INFO_BUTTON_STATE_SETUP:
            kind = work->mKind;
            switch (kind) {
                case INFO_BUTTON_YES:
                    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gInfoMenuFiles, -1, 5, PICTURE_SCALED);
                    PlacePicture(work->mPicture, 0xd0, 0xb4, 0x1f);
                    work->mDelayFrameCount = 0xa;
                    break;
                case INFO_BUTTON_PRACTICE:
                    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gInfoMenuFiles, -1, 8, PICTURE_SCALED);
                    PlacePicture(work->mPicture, 0x80, 0xb4, 0x1f);
                    work->mDelayFrameCount = 0;
                    break;
                case INFO_BUTTON_BACK:
                    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gInfoMenuFiles, -1, 4, PICTURE_SCALED);
                    PlacePicture(work->mPicture, 0x30, 0xb4, 0x1f);
                    work->mDelayFrameCount = 5;
                    break;
                case INFO_BUTTON_NO:
                    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gInfoMenuFiles, -1, 7, PICTURE_SCALED);
                    PlacePicture(work->mPicture, 0x30, 0xb4, 0x1f);
                    work->mDelayFrameCount = 5;
                    break;
            }
            RandomizePictureAnimTime(work->mPicture);
            work->mPicture->mScaleY = 0;
            flatPicture = work->mPicture;
            flatPicture->mScaleX = flatPicture->mScaleY;
            work->mState = INFO_BUTTON_STATE_HIDDEN;
            break;
        case INFO_BUTTON_STATE_HIDDEN:
            show = 0;
            menuState = gInfoMenuState;
            switch (menuState) {
                case INFO_SCREEN_LIST:
                    menuPick = gInfoMenuPick;
                    switch (menuPick) {
                        case INFO_MENU_PICK_NONE:
                        case INFO_MENU_PICK_SEND_DEMO:
                            if (work->mKind == INFO_BUTTON_BACK) {
                                show = 1;
                            }
                            break;
                        case INFO_MENU_PICK_INITIALIZE:
                        case INFO_MENU_PICK_SINGLE_STEP:
                            confirmKind = work->mKind;
                            if (confirmKind == INFO_BUTTON_YES) {
                                show = 1;
                            }
                            if (confirmKind == INFO_BUTTON_NO) {
                                show = 1;
                            }
                            break;
                    }
                    break;
                case INFO_SCREEN_RECIPE:
                    pickedKind = work->mKind;
                    if (pickedKind == INFO_BUTTON_NO || pickedKind == INFO_BUTTON_YES) {
                        show = 1;
                    } else if (pickedKind == INFO_BUTTON_PRACTICE && cooking->mCookMode != COOK_MODE_MIX) {
                        show = 1;
                    }
                    break;
            }
            if (show != 0) {
                work->mStateFrames = 0;
                work->mState = INFO_BUTTON_STATE_POP_IN;
            }
            break;
        case INFO_BUTTON_STATE_POP_IN:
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
            work->mState = INFO_BUTTON_STATE_SHOWN;
            break;
        case INFO_BUTTON_STATE_POP_OUT:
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
            if (goneKind == INFO_BUTTON_NO) {
                SetPictureAnim(work->mPicture, 7);
            } else if (goneKind == INFO_BUTTON_YES) {
                rightButton = work->mPicture;
                if (rightButton->mCellAnim == NULL) {
                    SetPictureAnim(rightButton, 9);
                }
            } else if (goneKind == INFO_BUTTON_BACK) {
                backButton = work->mPicture;
                if (backButton->mCellAnim == NULL) {
                    SetPictureAnim(backButton, 4);
                }
            }
            work->mState = INFO_BUTTON_STATE_HIDDEN;
            if (work->mNextSceneFunc != NULL) {
                work->mState = INFO_BUTTON_STATE_LEAVE_SCENE;
            }
            break;
        case INFO_BUTTON_STATE_SHOWN:
            pressedKind = work->mKind;
            switch (pressedKind) {
                case INFO_BUTTON_NO:
                case INFO_BUTTON_PRACTICE:
                case INFO_BUTTON_YES:
                    if (gInfoMenuPick == INFO_MENU_PICK_NONE) {
                        if (gInfoMenuState != INFO_SCREEN_RECIPE) {
                            work->mState = INFO_BUTTON_STATE_POP_OUT;
                            return;
                        }
                    } else if (gInfoMenuCloseRequested != FALSE) {
                        work->mState = INFO_BUTTON_STATE_POP_OUT;
                        return;
                    }
                    if (IsPicturePressed(work->mPicture, 0) == 0) {
                        return;
                    }
                    FreePictureAnim(work->mPicture);
                    cellKind = work->mKind;
                    if (cellKind == INFO_BUTTON_YES) {
                        SetPictureCell(work->mPicture, 7);
                    } else {
                        SetPictureCell(work->mPicture, cellKind + 9);
                    }
                    actionKind = work->mKind;
                    if (actionKind == INFO_BUTTON_NO) {
                        gInfoMenuState = INFO_SCREEN_LIST;
                        PlaySoundEffect(3);
                        if (gInfoMenuPick == INFO_MENU_PICK_NONE) {
                            return;
                        }
                        gInfoMenuPick = INFO_MENU_PICK_NONE;
                        gInfoMenuCloseRequested = TRUE;
                        return;
                    }
                    if (actionKind == INFO_BUTTON_YES) {
                        gInfoMenuState = INFO_SCREEN_LIST;
                        PlaySoundEffect(3);
                        confirmedPick = gInfoMenuPick;
                        if (confirmedPick == INFO_MENU_PICK_INITIALIZE) {
                            work->mNextSceneFunc = TitleMenuInit;
                            ResetSaveData();
                        } else if (confirmedPick == INFO_MENU_PICK_SINGLE_STEP) {
                            work->mNextSceneFunc = AdvanceCooking;
                        }
                        gInfoMenuPick = INFO_MENU_PICK_NONE;
                        gInfoMenuCloseRequested = TRUE;
                        work->mState = INFO_BUTTON_STATE_POP_OUT;
                        return;
                    }
                    if (cooking->mCookMode != COOK_MODE_MIX) {
                        MemsetWrapper(cooking, 0, 0x180);
                        cooking->mCookMode = COOK_MODE_RECIPE;
                        cooking->mRecipeId = gInfoMenuSelectedRecipe;
                        cooking->mCookMode = COOK_MODE_RECIPE;
                        if (work->mKind == INFO_BUTTON_PRACTICE) {
                            cooking->mCookMode = COOK_MODE_PRACTICE;
                        }
                        work->mNextSceneFunc = AdvanceCooking;
                        gInfoMenuCloseRequested = TRUE;
                        work->mState = INFO_BUTTON_STATE_POP_OUT;
                    } else if (gInfoMenuFirstMixRecipe != 0) {
                        if (gInfoMenuPick != INFO_MENU_PICK_NONE) {
                            MemsetWrapper(cooking, 0, 0x180);
                            cooking->mCookMode = COOK_MODE_MIX;
                            cooking->mRecipeId = gInfoMenuSelectedRecipe;
                            cooking->mMixRecipeId = gInfoMenuFirstMixRecipe;
                            work->mNextSceneFunc = AdvanceCooking;
                            gInfoMenuCloseRequested = TRUE;
                            work->mState = INFO_BUTTON_STATE_POP_OUT;
                        } else {
                            gInfoMenuPick = INFO_MENU_PICK_SEND_DEMO;
                            gInfoMenuCloseRequested = TRUE;
                            work->mState = INFO_BUTTON_STATE_POP_OUT;
                        }
                    } else {
                        gInfoMenuFirstMixRecipe = gInfoMenuSelectedRecipe;
                        gInfoMenuCloseRequested = TRUE;
                    }
                    PlaySoundEffect(2);
                    break;
                case INFO_BUTTON_BACK:
                    if (gInfoMenuState != INFO_SCREEN_LIST) {
                        work->mState = INFO_BUTTON_STATE_POP_OUT;
                        return;
                    }
                    if (IsPicturePressed(work->mPicture, 0) == 0) {
                        return;
                    }
                    FreePictureAnim(work->mPicture);
                    SetPictureCell(work->mPicture, 6);
                    if (GetCooking()->mCookMode == COOK_MODE_MIX && (firstMix = gInfoMenuFirstMixRecipe) != 0) {
                        if (firstMix == 0) {
                            return;
                        }
                        gInfoMenuFirstMixRecipe = 0;
                        gInfoMenuSelectedRecipe = 0;
                        gInfoMenuCloseRequested = TRUE;
                        PlaySoundEffect(3);
                        work->mState = INFO_BUTTON_STATE_POP_OUT;
                        return;
                    }
                    oldPick = gInfoMenuPick;
                    gInfoMenuFirstMixRecipe = 0;
                    gInfoMenuSelectedRecipe = 0;
                    gInfoMenuCloseRequested = FALSE;
                    gSingleStepPageCount = 0;
                    gSingleStepTableCount = 0;
                    gSingleStepPage = 0;
                    gInfoMenuState = INFO_SCREEN_LIST;
                    switch (oldPick) {
                        default:
                            return;
                        case INFO_MENU_PICK_NONE:
                            work->mNextSceneFunc = TitleMenuInit;
                            PlaySoundEffect(3);
                            gInfoMenuCloseRequested = TRUE;
                            work->mState = INFO_BUTTON_STATE_POP_OUT;
                            return;
                        case INFO_MENU_PICK_SEND_DEMO:
                            gInfoMenuPick = INFO_MENU_PICK_NONE;
                            PlaySoundEffect(3);
                            gInfoMenuCloseRequested = TRUE;
                            work->mState = INFO_BUTTON_STATE_POP_OUT;
                            return;
                    }
                    break;
            }
            break;
        case INFO_BUTTON_STATE_LEAVE_SCENE:
            if (work->mNextSceneFunc == NULL) {
                return;
            }
            gInfoMenuState = INFO_SCREEN_LEAVING;
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > 0xa) {
                gInfoMenuNextScene = work->mNextSceneFunc;
                work->mNextSceneFunc = NULL;
            }
            break;
    }
}

s32 GetEntrySingleStepIndex(struct TitlePictureWork *work) {
    struct SingleStep *singleSteps;
    s32 i;

    singleSteps = GetSingleStep(0);
    for (i = 0; singleSteps[i].mRecordKind != RECORD_KIND_END; i++) {
        if (singleSteps[i].mStepId == gSingleStepTable[work->mRow + (gSingleStepPage << 2)]) {
            return i;
        }
    }
    return 0;
}

s32 GetInfoMenuSingleStepIndex(s32 stepId) {
    struct SingleStep *singleSteps;
    s32 i;

    singleSteps = GetSingleStep(0);
    i = 0;
    if (singleSteps[0].mRecordKind != RECORD_KIND_END) {
        do {
            if (stepId == singleSteps[i].mStepId) {
                return i;
            }
            i++;
        } while (singleSteps[i].mRecordKind != RECORD_KIND_END);
    }
    return 0;
}

s32 BuildSingleStepTable(void) {
    s32 i;
    s32 unlockedCount;
    struct SingleStep *singleSteps;
    s32 menuMode;
    struct SingleStep *singleStep;
    s32 count;
    s32 pages;
    s32 remainder;

    unlockedCount = GetUnlockedSingleStepCount();
    GetRecipe(0);
    GetSaveData();
    singleSteps = GetSingleStep(0);
    menuMode = gInfoMenuMode;
    if (menuMode != 0) {
        return menuMode;
    }
    MemsetWrapper(gSingleStepTable, 0, 0xa2);
    i = 0;
    gSingleStepTableCount = i;
    if (unlockedCount > 0) {
        do {
            singleStep = &singleSteps[GetSingleStepIndexByOrder(i + 1)];
            gSingleStepTable[gSingleStepTableCount] = singleStep->mStepId;
            gSingleStepTableCount++;
            i++;
        } while (i < unlockedCount);
    }
    count = gSingleStepTableCount;
    pages = count / 4;
    remainder = count % 4;
    gSingleStepPageCount = pages;
    if (remainder != 0) {
        remainder = pages + 1;
        gSingleStepPageCount = remainder;
    }
    return remainder;
}

void *GetLevelIconFiles(void) {
    return &gInfoMenuFiles[5];
}
