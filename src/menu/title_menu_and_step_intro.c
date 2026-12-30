#include "menu/title_menu_and_step_intro.h"
#include "graphics/text_table.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "file_path_and_open_close_commands.h"
#include "system/task_and_memory_block.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/step_select.h"
#include "menu/result.h"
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
#include "steps/deep_fry.h"
#include "cooking/stage_message.h"
#include "system/touch.h"
#include "registers.h"
#include "menu/opening.h"
#include "wireless/wireless_session.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "menu/recipe_select_and_pause.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "system/memory_and_string_wrappers.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"

void TitleMenuInit(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    gTitleMenuNextScene = NULL;
    MemsetWrapper(GetCooking(), 0, 0x180);
    TitleMenuInitDisplay();
    TitleMenuLoadBg();
    TitleMenuLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(0);
    AddTask(AdvanceTitleMenu, 0x10);
    task->mUpdateCallback = TitleMenuUpdate;
    task->mExitCallback = TitleMenuExit;
    SetDisplaysOn(TRUE);
    PlayMusic(1);
}

void TitleMenuUpdate(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gTitleMenuNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
    }
}

void TitleMenuExit(void) {
    s32 fileIndex;
    struct PictureFiles *files;

    DeleteAllTexts();
    FreeAllPictures();
    FreeAllShapes();
    files = gTitleFiles;
    fileIndex = 0;
    do {
        ReleasePictureFiles(files);
        fileIndex++;
        files++;
    } while (fileIndex < 0xa);
}

s32 TitleMenuInitDisplay(void) {
    s32 power;

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 8, 0x20, 0xa, 7);
    reg_GXS_DB_DISPCNT =
        (reg_GXS_DB_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG1 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0, 8, 0xa, 7);
    G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0, 8, 0xd, 4);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}
struct TitleButton gTitleButtons[2][4] = {
    {{1, {0}, COOK_MODE_RECIPE, RecipeSelectInit},
     {1, {0}, COOK_MODE_MIX, RecipeSelectInit},
     {1, {0}, COOK_MODE_SINGLE_STEP, InitSingleStepMenu},
     {1, {0}, COOK_MODE_RECIPE, InitOptionsMenu}},
    {{1, {0}, COOK_MODE_RECIPE, RecipeSelectInit},
     {1, {0}, COOK_MODE_RECIPE, RecipeSelectInit},
     {1, {0}, COOK_MODE_RECIPE, RecipeSelectInit},
     {1, {0}, COOK_MODE_RECIPE, RecipeSelectInit}},
};

s32 TitleMenuLoadBg(void) {
    struct BackgroundFileNames backgrounds[3] = {
        {{3, "data/is/menu/bg/info_D03_bg00.NCGR", "data/is/menu/bg/info_D03_bg00.NCLR",
          "data/is/menu/bg/info_D03_bg00.NSCR"},
         0,
         0,
         1},
        {{7, "data/is/menu/bg/info_D03_bg00.NCGR", "data/is/menu/bg/info_D03_bg00.NCLR",
          "data/is/menu/bg/info_D03_bg00.NSCR"},
         0,
         0,
         1},
        {{5, "data/is/title/bg/top_U01_bg000.NCGR", "data/is/title/bg/top_U01_bg000.NCLR",
          "data/is/title/bg/top_U01_bg000.NSCR"},
         0,
         2,
         3},
    };

    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadBackground(&backgrounds[2], NULL);
    LoadPaletteRange(0, 2, 0, 1, "data/is/menu/bg/info_D03_bg00.NCLR");
    reg_G2S_DB_BG1OFS = 0x40000;
    ((vu16 *) HW_BG_PLTT)[0] = 0x7fff;
    ((vu16 *) HW_DB_BG_PLTT)[0] = 0x7fff;
    return HW_DB_BG_PLTT;
}

void TitleMenuLoad(void) {
    s32 fileIndex;
    struct PictureFileNames fileNames[10] = {
        {{0, 0, "data/is/title/obj/top_D00_oj00*.NCBR", "data/is/title/obj/top_D00_oj000.NCER",
          "data/is/title/obj/top_D00_oj000.NANR", "data/is/title/obj/top_D00_oj000.NCLR"}},
        {{0, 0, "data/is/title/obj/top_D01_oj00*.NCBR", "data/is/title/obj/top_D01_oj000.NCER",
          "data/is/title/obj/top_D01_oj000.NANR", "data/is/title/obj/top_D01_oj000.NCLR"}},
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
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/is/title/obj/top_U01_oj00.NCGR", 0, "data/is/title/obj/top_U01_oj00.NCER",
          "data/is/title/obj/top_U01_oj00.NANR", "data/is/title/obj/top_U01_oj00.NCLR"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    for (fileIndex = 0; fileIndex < 0xa; fileIndex++) {
        LoadPictureFiles(&fileNames[fileIndex], &gTitleFiles[fileIndex]);
    }
    LoadFontPalette(3);
}

// Which picture of a title menu row a task moves.
#define TITLE_SIDE_BUTTON 0
#define TITLE_SIDE_LEFT 1
#define TITLE_SIDE_RIGHT 2

// 0: top D00
// 1: top D01
// 2: info D03 oj01
// 3: info D03 oj02
// 4: info D03 oj03
// 5: info D03 oj04
// 6: info D03 oj05
// 7: main font
// 8: top U01
// 9: sub font
struct PictureFiles gTitleFiles[10];
s32 gIntroPlaying;

void (*gTitleMenuNextScene)();
s32 data_020d3ae8;

#define TITLE_MENU_SETUP 0
#define TITLE_MENU_WAIT_FADE 1
#define TITLE_MENU_SHOWN 0xa

void AdvanceTitleMenu(void) {
    struct TitleMenuWork *work;
    struct CookingState *cooking;
    s32 state;

    GetPressedTouch();
    work = GetCurrentTask();
    cooking = GetCooking();
    state = work->mState;
    switch (state) {
        case TITLE_MENU_SETUP:
            cooking->mStepStatus = STEP_STATUS_IDLE;
            data_020d3ae8 = 1;
            AddTask(AdvanceTitleTopPictures, 0x10);
            StartTitleButtons(gTitleButtonSet);
            work->mState = work->mState + 1;
            break;
        case TITLE_MENU_WAIT_FADE:
            if (IsFadingIn() == 0) {
                work->mState = TITLE_MENU_SHOWN;
            }
            break;
        case TITLE_MENU_SHOWN:
            break;
    }
}

#define TITLE_TOP_SETUP 0
#define TITLE_TOP_POP_IN 1
#define TITLE_TOP_SHOWN 3

void AdvanceTitleTopPictures(void) {
    struct TitleTopWork *work;
    s32 state;
    struct Picture *flat;
    s32 frames;
    struct Picture *growX;
    struct Picture *growY;
    struct Picture *settleX;
    struct Picture *settleY;
    struct Picture *full;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case TITLE_TOP_SETUP:
            work->mTopD00Picture = CreatePicture(PICTURE_KIND_3D_CELL, gTitleFiles, -1, 0, PICTURE_SCALED);
            PlacePicture(work->mTopD00Picture, 0x80, 0x14, 0x3c);
            work->mTopD00Picture->mScaleY = 0;
            flat = work->mTopD00Picture;
            flat->mScaleX = flat->mScaleY;
            work->mTopU01Picture = CreatePicture(PICTURE_KIND_SUB, &gTitleFiles[8], -1, 0, PICTURE_SUB_OBJ_MODE);
            PlacePicture(work->mTopU01Picture, 0x80, 0x6c, 3);
            RandomizePictureAnimTime(work->mTopU01Picture);
            work->mState = work->mState + 1;
            break;
        case TITLE_TOP_POP_IN:
            work->mStateFrames = work->mStateFrames + 1;
            frames = work->mStateFrames;
            if (frames <= 9) {
                growX = work->mTopD00Picture;
                growX->mScaleX = growX->mScaleX + 0x200;
                growY = work->mTopD00Picture;
                growY->mScaleY = growY->mScaleX;
                return;
            }
            if (frames <= 0xb) {
                settleX = work->mTopD00Picture;
                settleX->mScaleX = settleX->mScaleX - 0x100;
                settleY = work->mTopD00Picture;
                settleY->mScaleY = settleY->mScaleX;
                return;
            }
            work->mTopD00Picture->mScaleY = 0x1000;
            full = work->mTopD00Picture;
            full->mScaleX = full->mScaleY;
            work->mStateFrames = 0;
            work->mState = TITLE_TOP_SHOWN;
            break;
    }
}

void StartTitleButtons(s32 buttonSet) {
    s32 row;
    struct TitlePictureWork *buttonWork;
    struct RandomState *buttonRandom;
    struct TitlePictureWork *leftWork;
    struct RandomState *leftRandom;
    struct TitlePictureWork *rightWork;
    struct RandomState *rightRandom;

    GetCooking();
    PlaySoundEffect(8);
    for (row = 0; row < 4; row++) {
        buttonWork = (struct TitlePictureWork *) AddTask(AdvanceTitleButton, 0x20);
        buttonWork->mRow = row;
        buttonWork->mSide = TITLE_SIDE_BUTTON;
        buttonRandom = GetRandomState();
        buttonRandom->mValue = buttonRandom->mMultiplier * buttonRandom->mValue + buttonRandom->mIncrement;
        buttonWork->mDelayFrameCount = (u16) ((u32) ((buttonRandom->mValue >> 0x10) * 6) >> 0x10);
        leftWork = (struct TitlePictureWork *) AddTask(AdvanceTitleSidePicture, 0x20);
        leftWork->mRow = row;
        leftWork->mSide = TITLE_SIDE_LEFT;
        leftRandom = GetRandomState();
        leftRandom->mValue = leftRandom->mMultiplier * leftRandom->mValue + leftRandom->mIncrement;
        leftWork->mDelayFrameCount = (u16) ((u32) ((leftRandom->mValue >> 0x10) * 6) >> 0x10);
        rightWork = (struct TitlePictureWork *) AddTask(AdvanceTitleSidePicture, 0x20);
        rightWork->mRow = row;
        rightWork->mSide = TITLE_SIDE_RIGHT;
        rightRandom = GetRandomState();
        rightRandom->mValue = rightRandom->mMultiplier * rightRandom->mValue + rightRandom->mIncrement;
        rightWork->mDelayFrameCount = (u16) ((u32) ((rightRandom->mValue >> 0x10) * 6) >> 0x10);
    }
}

#define TITLE_BUTTON_DELAY 0
#define TITLE_BUTTON_POP_IN (-1)
#define TITLE_BUTTON_SHOWN 1
#define TITLE_BUTTON_PICKED 0x63

void AdvanceTitleButton(void) {
    struct CookingState *cooking;
    struct TitlePictureWork *work;
    s32 frames;
    struct Picture *growX;
    struct Picture *growY;
    struct Picture *settleX;
    struct Picture *settleY;
    struct Picture *full;

    GetPressedTouch();
    cooking = GetCooking();
    work = GetCurrentTask();
    switch (work->mState) {
        case TITLE_BUTTON_DELAY:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames < 0xa) {
                return;
            }
            work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gTitleFiles, work->mRow + 4, -1, PICTURE_SCALED);
            PlaceTitlePicture(work, TITLE_SIDE_BUTTON);
            work->mPicture->mScaleX = 0;
            work->mPicture->mScaleY = 0;
            work->mStateFrames = 0;
            work->mState = TITLE_BUTTON_POP_IN;
            break;
        case TITLE_BUTTON_POP_IN:
            work->mStateFrames = work->mStateFrames + 1;
            frames = work->mStateFrames - work->mDelayFrameCount;
            if (frames < 0) {
                return;
            }
            if (frames <= 9) {
                growX = work->mPicture;
                growX->mScaleX = growX->mScaleX + 0x200;
                growY = work->mPicture;
                growY->mScaleY = growY->mScaleX;
                if (work->mRow != 0) {
                    return;
                }
                if (work->mStateFrames - work->mDelayFrameCount != 6) {
                    return;
                }
                PlaySoundEffect(0x15);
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
            work->mState = TITLE_BUTTON_SHOWN;
            break;
        case TITLE_BUTTON_SHOWN:
            if (IsPicturePressed(work->mPicture, cooking->mCookMode) != 0) {
                FreePictureAnim(work->mPicture);
                SetPictureCell(work->mPicture, work->mRow + 8);
                PlaySoundEffect(2);
                if (gTitleButtons[gTitleButtonSet][work->mRow].mEnabled == TRUE) {
                    work->mState = TITLE_BUTTON_PICKED;
                    gTitleMenuNextScene = gTitleButtons[gTitleButtonSet][work->mRow].mNextSceneFunc;
                    MemsetWrapper(cooking, 0, 0x180);
                    cooking->mCookMode = gTitleButtons[gTitleButtonSet][work->mRow].mCookMode;
                }
            }
            UpdateTitleWobble(work);
            break;
        case TITLE_BUTTON_PICKED:
            break;
    }
}

#define TITLE_PICTURE_DELAY 0
#define TITLE_PICTURE_POP_IN (-1)
#define TITLE_PICTURE_SHOWN 1
#define TITLE_PICTURE_REMOVE 0x63

void AdvanceTitleSidePicture(void) {
    struct TitlePictureWork *work;
    struct RandomState *fileRandom;
    u16 fileIndex;
    struct RandomState *imageRandom;
    struct Picture *flat;
    s32 frames;
    struct Picture *growX;
    struct Picture *growY;
    struct Picture *settleX;
    struct Picture *settleY;
    struct Picture *full;

    GetPressedTouch();
    GetCooking();
    work = GetCurrentTask();
    switch (work->mState) {
        case TITLE_PICTURE_DELAY:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames < 0x14) {
                return;
            }
            fileRandom = GetRandomState();
            fileRandom->mValue = fileRandom->mMultiplier * fileRandom->mValue + fileRandom->mIncrement;
            fileIndex = (u32) ((fileRandom->mValue >> 0x10) * 5) >> 0x10;
            imageRandom = GetRandomState();
            imageRandom->mValue = imageRandom->mMultiplier * imageRandom->mValue + imageRandom->mIncrement;
            work->mPicture =
                CreatePicture(PICTURE_KIND_3D_CELL, &gTitleFiles[fileIndex + 2],
                              (u16) ((u32) ((imageRandom->mValue >> 0x10) * 0xf) >> 0x10), -1, PICTURE_SCALED);
            PlaceTitlePicture(work, work->mSide);
            work->mPicture->mScaleY = 0;
            flat = work->mPicture;
            flat->mScaleX = flat->mScaleY;
            work->mStateFrames = 0;
            work->mState = TITLE_PICTURE_POP_IN;
            break;
        case TITLE_PICTURE_POP_IN:
            work->mStateFrames = work->mStateFrames + 1;
            frames = work->mStateFrames - work->mDelayFrameCount;
            if (frames < 0) {
                return;
            }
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
            work->mState = TITLE_PICTURE_SHOWN;
            break;
        case TITLE_PICTURE_SHOWN:
            UpdateTitleWobble(work);
            break;
        case TITLE_PICTURE_REMOVE:
            FreePictureAndClearPointer((&work->mPicture));
            work->mRemoveRequested = TRUE;
            break;
    }
}

void PlaceTitlePicture(struct TitlePictureWork *work, s32 side) {
    GetCooking();
    if (side == TITLE_SIDE_BUTTON) {
        PlacePicture(work->mPicture, 0x80, work->mRow * 0x26 + 0x38, 0x28);
    } else {
        PlacePicture(work->mPicture, side == TITLE_SIDE_LEFT ? (s16) 0x18 : (s16) 0xe8, work->mRow * 0x26 + 0x38, 0x27);
    }
    work->mHomeX = work->mPicture->mX;
    work->mHomeY = work->mPicture->mY;
    SetupTitleWobble(work);
}

void SetupTitleWobble(struct TitlePictureWork *work) {
    struct RandomState *scaleRandom;
    struct RandomState *shrinkRandom;
    struct RandomState *axisRandom;
    struct RandomState *backRandom;
    struct RandomState *pickRandom;
    struct RandomState *moveRandom;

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
    if (work->mSide == TITLE_SIDE_BUTTON) {
        work->mSwayExtent = 1;
        if (work->mScaleAxis != -1) {
            work->mScaleAxis = -1;
            moveRandom = GetRandomState();
            moveRandom->mValue = moveRandom->mMultiplier * moveRandom->mValue + moveRandom->mIncrement;
            work->mSwayAxis = (u16) ((u32) ((moveRandom->mValue >> 0x10) * 2) >> 0x10);
        }
    }
    work->mUnk_38 = 0;
    work->mScaleTurnCount = work->mUnk_38;
    work->mSwayFrames = 0;
    work->mSwayTurnCount = work->mSwayFrames;
    work->mPicture->mScaleX = 0x1000;
    work->mPicture->mScaleY = 0x1000;
}

void UpdateTitleWobble(struct TitlePictureWork *work) {
    struct Picture *picture;
    s32 scaleAxis;
    s32 scaleX;
    s32 scaleY;
    s16 posX;
    s16 posY;
    u16 nextScaleX;
    u16 nextScaleY;
    s32 shrinking;
    struct Picture *smallPicture;
    s32 nowGrowing;
    struct Picture *bigPicture;
    s32 nowShrinking;
    struct Picture *fullPicture;
    s32 frames;
    s32 backward;
    s32 nowForward;
    s32 nowBackward;
    struct Picture *homePicture;

    picture = work->mPicture;
    scaleAxis = work->mScaleAxis;
    scaleX = picture->mScaleX;
    scaleY = picture->mScaleY;
    posX = picture->mX;
    posY = picture->mY;
    if (scaleAxis != -1) {
        if (work->mShrinking != FALSE) {
            nextScaleX = scaleX - 0xc0;
            nextScaleY = scaleY - 0xc0;
        } else {
            nextScaleX = scaleX + 0xc0;
            nextScaleY = scaleY + 0xc0;
        }
        if (scaleAxis == 0) {
            picture->mScaleX = nextScaleX;
            work->mPicture->mScaleY = nextScaleY;
        } else if (scaleAxis == 1) {
            picture->mScaleX = nextScaleX;
        } else if (scaleAxis == 2) {
            picture->mScaleY = nextScaleY;
        }
        shrinking = work->mShrinking;
        if (shrinking != FALSE) {
            smallPicture = work->mPicture;
            if (smallPicture->mScaleX < 0xd00 || smallPicture->mScaleY < 0xd00) {
                nowGrowing = shrinking == FALSE;
                work->mShrinking = nowGrowing;
                work->mScaleTurnCount = work->mScaleTurnCount + 1;
            }
        } else {
            bigPicture = work->mPicture;
            if (bigPicture->mScaleX > 0x1300 || bigPicture->mScaleY > 0x1300) {
                nowShrinking = shrinking == FALSE;
                work->mShrinking = nowShrinking;
                work->mScaleTurnCount = work->mScaleTurnCount + 1;
            }
        }
        if (work->mScaleTurnCount >= 2) {
            fullPicture = work->mPicture;
            if (fullPicture->mScaleX == 0x1000 && fullPicture->mScaleY == 0x1000) {
                SetupTitleWobble(work);
            }
        }
    }
    if (work->mSwayAxis == -1) {
        return;
    }
    work->mSwayFrames = work->mSwayFrames + 1;
    frames = work->mSwayFrames;
    if (frames % 3 != 0) {
        return;
    }
    if (work->mSwayBackward != FALSE) {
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
    if (backward != FALSE) {
        if (work->mPicture->mX < work->mHomeX - work->mSwayExtent ||
            work->mPicture->mY < work->mHomeY - work->mSwayExtent) {
            nowForward = backward == FALSE;
            work->mSwayBackward = nowForward;
            work->mSwayTurnCount = work->mSwayTurnCount + 1;
        }
    } else {
        if (work->mPicture->mX > work->mHomeX + work->mSwayExtent ||
            work->mPicture->mY > work->mHomeY + work->mSwayExtent) {
            nowBackward = backward == FALSE;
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
    SetupTitleWobble(work);
}

s32 gTitleButtonSet;

void AdvanceIntroWait(void) {
    struct CookingState *cooking;
    void (**task)();

    cooking = GetCooking();
    task = GetCurrentTask();
    if (cooking->mHoldIntro != 0) {
        return;
    }
    SetIntroPlaying(TRUE);
    *task = AdvanceIntro;
}

#define INTRO_STATE_SETUP 0
#define INTRO_STATE_WAIT_FADE 1
#define INTRO_STATE_POP_IN 2
#define INTRO_STATE_HOLD 3
#define INTRO_STATE_POP_OUT 4
#define INTRO_STATE_FINISH 5
#define INTRO_STATE_DONE 0x63

void AdvanceIntro(void) {
    struct CookingState *cooking;
    struct IntroWork *work;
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
    s32 image;
    struct RandomState *random;

    GetPressedTouch();
    cooking = GetCooking();
    work = GetCurrentTask();
    switch (work->mState) {
        case INTRO_STATE_SETUP:
            StopMusic();
            SetPictureAnimsPaused(PICTURE_KIND_SUB, TRUE);
            SetPictureAnimsPaused(PICTURE_KIND_3D_CELL, TRUE);
            SetTasksPaused(TRUE);
            work->mState = work->mState + 1;
            work->mImageIndex = 0;
            break;
        case INTRO_STATE_WAIT_FADE:
            if (IsFadingIn() != 0) {
                return;
            }
            work->mPicture =
                CreatePicture(PICTURE_KIND_3D_CELL, GetMess02Files(), work->mImageIndex, -1, PICTURE_SCALED);
            PlacePicture(work->mPicture, 0x80, 0x60, 0);
            work->mPicture->mScaleY = 0;
            flat = work->mPicture;
            flat->mScaleX = flat->mScaleY;
            work->mState = work->mState + 1;
            break;
        case INTRO_STATE_POP_IN:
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
            work->mState = work->mState + 1;
            PlaySoundEffect(0xd);
            break;
        case INTRO_STATE_HOLD:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames < 9) {
                return;
            }
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            break;
        case INTRO_STATE_POP_OUT:
            work->mStateFrames = work->mStateFrames + 1;
            hideFrames = work->mStateFrames;
            if (hideFrames <= 4) {
                swellX = work->mPicture;
                swellX->mScaleX = swellX->mScaleX + 0x100;
                swellY = work->mPicture;
                swellY->mScaleY = swellY->mScaleX;
                return;
            }
            if (hideFrames <= 0xb) {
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
            work->mImageIndex = work->mImageIndex + 1;
            image = work->mImageIndex;
            if (image > 2) {
                work->mState = work->mState + 1;
            } else {
                work->mPicture->mImageIndex = image;
                work->mState = INTRO_STATE_POP_IN;
            }
            break;
        case INTRO_STATE_FINISH:
            FreePictureAndClearPointer((&work->mPicture));
            SetPictureAnimsPaused(PICTURE_KIND_SUB, FALSE);
            SetPictureAnimsPaused(PICTURE_KIND_3D_CELL, FALSE);
            SetTasksPaused(FALSE);
            if (cooking->mCookMode == COOK_MODE_SINGLE_STEP) {
                PlayMusic(2);
            } else {
                random = GetRandomState();
                random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                PlayMusic((u16) ((u16) ((u32) ((random->mValue >> 0x10) * 4) >> 0x10) + 3));
            }
            work->mRemoveRequested = TRUE;
            work->mState = INTRO_STATE_DONE;
            SetIntroPlaying(FALSE);
            break;
        case INTRO_STATE_DONE:
            break;
    }
}

BOOL IsIntroPlaying(void) {
    return gIntroPlaying;
}

void SetIntroPlaying(s32 playing) {
    gIntroPlaying = playing;
}
