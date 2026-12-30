#include "menu/opening.h"
#include "file_path_and_open_close_commands.h"
#include "graphics/picture.h"
#include "graphics/text.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "system/touch.h"
#include "menu/title_menu_and_step_intro.h"
#include "graphics/text_table.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "cooking/cooking_state_and_save_data.h"
#include "menu/error_screen.h"
#include "menu/step_select.h"
#include "menu/result.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "registers.h"

s32 gOpeningOutcome;
s32 gOpeningState;
s32 gOpeningScrollY;
s32 gCompletionFlags;
void (*gOpeningNextScene)();

// The files of each element:
// 0: top_D01_oj00*
// 1: the completion marks (top_D01_oj01)
// 2: info_anim00
// 3: the font of the main screen
// 4: top_U01_oj00
// 5: the font of the sub screen
struct PictureFiles gOpeningFiles[6];

// gOpeningState: how far the opening has got.
#define OPENING_PHASE_LOADING 1
#define OPENING_PHASE_SHOWN 2
#define OPENING_PHASE_PICTURES_READY 3
#define OPENING_PHASE_SCROLLING 4
#define OPENING_PHASE_SCROLL_DONE 5
#define OPENING_PHASE_LOGO_ANIM 6
#define OPENING_PHASE_LOGO_SHOWN 7
#define OPENING_PHASE_BUTTON 8
#define OPENING_PHASE_ENDING 9

// How the opening button left.
#define OPENING_OUTCOME_TIMED_OUT (-1)
#define OPENING_OUTCOME_NONE 0
#define OPENING_OUTCOME_PRESSED 1

// gCompletionFlags
#define COMPLETION_ALL_RECIPES 1
#define COMPLETION_ALL_SINGLE_STEPS 2

void OpeningInit(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    gOpeningNextScene = NULL;
    gCompletionFlags = 0;
    StopMusic();
    OpeningInitDisplay();
    OpeningLoad();
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(0);
    AddTask(AdvanceOpening, 0x10);
    task->mUpdateCallback = OpeningUpdate;
    task->mExitCallback = OpeningExit;
    SetDisplaysOn(TRUE);
    gCompletionFlags = GetCompletionFlags();
}

void OpeningUpdate(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    if (gOpeningNextScene == NULL) {
        return;
    }
    StopMusic();
    task->mNextSceneFunc = gOpeningNextScene;
    task->mUpdateCallback = FadeOutToNextScene;
}

void OpeningExit(void) {
    s32 fileIndex;
    struct PictureFiles *files;

    DeleteAllTexts();
    FreeAllPictures();
    FreeAllShapes();
    files = gOpeningFiles;
    fileIndex = 0;
    do {
        ReleasePictureFiles(files);
        fileIndex++;
        files++;
    } while (fileIndex < 6);
}

s32 OpeningInitDisplay(void) {
    s32 power;

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    reg_GX_DISPCNT = reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 7, 0xa);
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & ~DISPLAY_PLANES_MASK;
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void OpeningLoadBg(s32 backgroundIndex) {
    struct BackgroundFileNames backgrounds[8] = {
        {{3, "data/is/title/bg/sig_office.NCGR", "data/is/title/bg/sig_office.NCLR",
          "data/is/title/bg/sig_office.NSCR"},
         0,
         0,
         1},
        {{3, "data/is/title/bg/tai_lgw01.NCGR", "data/is/title/bg/tai_lgw01.NCLR", "data/is/title/bg/tai_lgw01.NSCR"},
         0,
         0,
         1},
        {{7, "data/is/title/bg/maj_lgw01.NCGR", "data/is/title/bg/maj_lgw01.NCLR", "data/is/title/bg/maj_lgw01.NSCR"},
         0,
         0,
         1},
        {{3, "data/is/title/bg/top_D01_bg01.NCGR", "data/is/title/bg/top_D01_bg01.NCLR",
          "data/is/title/bg/top_D01_bg01.NSCR"},
         0,
         0,
         1},
        {{1, "data/is/title/bg/top_D01_bg00.NCGR", 0, "data/is/title/bg/top_D01_bg00.NSCR"}, 0, 4, 3},
        {{1, "data/is/title/bg/top_D01_bg02.NCGR", 0, "data/is/title/bg/top_D01_bg02.NSCR"}, 0, 4, 3},
        {{7, "data/is/title/bg/top_U01_bg01.NCGR", "data/is/title/bg/top_U01_bg01.NCLR",
          "data/is/title/bg/top_U01_bg01.NSCR"},
         0,
         0,
         1},
        {{6, "data/is/title/bg/top_U01_bg000.NCGR", 0, "data/is/title/bg/top_U01_bg000.NSCR"}, 0, 2, 3},
    };

    LoadBackground(&backgrounds[backgroundIndex], NULL);
    if (backgroundIndex == 7) {
        LoadPaletteRange(0, 2, 4, 8, "data/is/title/bg/top_U01_bg000.NCLR");
        return;
    }
    if (backgroundIndex == 4) {
        LoadPaletteRange(0, 1, 1, 8, "data/is/title/bg/top_D01_bg00.NCLR");
        return;
    }
    if (backgroundIndex != 5) {
        return;
    }
    LoadPaletteRange(0, 1, 1, 8, "data/is/title/bg/top_D01_bg02.NCLR");
}

void OpeningLoad(void) {
    s32 fileIndex;
    struct PictureFiles *files;
    struct PictureFileNames *fileName;
    struct PictureFileNames fileNames[6] = {
        {{0, 0, "data/is/title/obj/top_D01_oj00*.NCBR", "data/is/title/obj/top_D01_oj000.NCER",
          "data/is/title/obj/top_D01_oj000.NANR", "data/is/title/obj/top_D01_oj000.NCLR"}},
        {{1, "data/is/title/obj/top_D01_oj01.NCGR", 0, "data/is/title/obj/top_D01_oj01.NCER",
          "data/is/title/obj/top_D01_oj01.NANR", "data/is/title/obj/top_D01_oj01.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_anim00.NCBR", "data/is/menu/obj/info_anim00.NCER",
          "data/is/menu/obj/info_anim00.NANR", "data/is/menu/obj/info_anim00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/is/title/obj/top_U01_oj00.NCGR", 0, "data/is/title/obj/top_U01_oj00.NCER",
          "data/is/title/obj/top_U01_oj00.NANR", "data/is/title/obj/top_U01_oj00.NCLR"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    files = gOpeningFiles;
    fileName = fileNames;
    for (fileIndex = 0; fileIndex < 6; fileIndex++) {
        LoadPictureFiles(fileName, files);
        files++;
        fileName++;
    }
    LoadFontPalette(3);
}

#define OPENING_STATE_SETUP 0
#define OPENING_STATE_FIRST_FADE_IN 1
#define OPENING_STATE_SKIPPED_STEP 2
#define OPENING_STATE_SKIPPED_FADE_IN 3
#define OPENING_STATE_FIRST_HOLD (-3)
#define OPENING_STATE_FIRST_FADE_OUT (-2)
#define OPENING_STATE_SECOND_FADE_IN (-1)
#define OPENING_STATE_SECOND_HOLD 4
#define OPENING_STATE_LOAD_TITLE 5
#define OPENING_STATE_TITLE_FADE_IN 6
#define OPENING_STATE_WAIT_PICTURES 7
#define OPENING_STATE_SCROLL 8
#define OPENING_STATE_WAIT_LOGO 9
#define OPENING_STATE_BUTTON_DELAY 0xa
#define OPENING_STATE_WAIT_BUTTON 0xb
#define OPENING_STATE_TIMEOUT_FADE_OUT 0xc
#define OPENING_STATE_REPLAY_DELAY 0xd
#define OPENING_STATE_LEAVE_SCENE 0x63

void AdvanceOpening(void) {
    struct OpeningWork *work;
    s32 state;
    s32 caseNumber;
    s32 fadeFrames;
    s32 fadeOutFrames;
    s32 fadeInFrames;
    s32 logoFrames;
    s32 halfScroll;
    s32 subScroll;
    s32 revealFrames;
    s32 scroll;
    s32 nextHalf;
    s32 nextSub;
    s32 outcome;

    GetPressedTouch();
    work = GetCurrentTask();
    GetCooking();
    state = work->mState;
    caseNumber = state + 3;
    switch (caseNumber) {
        case OPENING_STATE_SETUP + 3:
            gOpeningState = OPENING_PHASE_LOADING;
            OpeningLoadBg(2);
            OpeningLoadBg(1);
            reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~DISPLAY_PLANES_MASK) | DISPLAY_PLANE_BG3;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | DISPLAY_PLANE_BG3;
            reg_G2S_DB_BG3OFS = 0;
            work->mState = work->mState + 1;
            break;
        case OPENING_STATE_FIRST_FADE_IN + 3:
            work->mStateFrames = work->mStateFrames + 1;
            fadeFrames = work->mStateFrames;
            if (fadeFrames % 3 != 0) {
                return;
            }
            if (AdvanceScreenFadeIn(3) == 0) {
                work->mStateFrames = 0;
                work->mState = OPENING_STATE_FIRST_HOLD;
            }
            break;
        case OPENING_STATE_FIRST_HOLD + 3:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > 0x3c) {
                work->mStateFrames = 0;
                work->mState = OPENING_STATE_FIRST_FADE_OUT;
            }
            break;
        case OPENING_STATE_FIRST_FADE_OUT + 3:
            work->mStateFrames = work->mStateFrames + 1;
            fadeOutFrames = work->mStateFrames;
            if (fadeOutFrames % 4 != 0) {
                return;
            }
            if (AdvanceFadeOut() != 0x10) {
                return;
            }
            work->mStateFrames = 0;
            OpeningLoadBg(0);
            reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | DISPLAY_PLANE_BG3;
            reg_G2_BG3OFS = 0;
            work->mState = OPENING_STATE_SECOND_FADE_IN;
            break;
        case OPENING_STATE_SECOND_FADE_IN + 3:
            work->mStateFrames = work->mStateFrames + 1;
            fadeInFrames = work->mStateFrames;
            if (fadeInFrames % 4 != 0) {
                return;
            }
            if (AdvanceScreenFadeIn(FADE_SCREEN_MAIN) == 0) {
                work->mStateFrames = 0;
                work->mState = OPENING_STATE_SECOND_HOLD;
            }
            break;
        case OPENING_STATE_SKIPPED_STEP + 3:
            work->mState = state + 1;
            break;
        case OPENING_STATE_SKIPPED_FADE_IN + 3:
            work->mStateFrames = work->mStateFrames + 1;
            logoFrames = work->mStateFrames;
            if (logoFrames % 3 != 0) {
                return;
            }
            if (AdvanceScreenFadeIn(FADE_SCREEN_MAIN) != 0) {
                return;
            }
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            break;
        case OPENING_STATE_SECOND_HOLD + 3:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= 0x3c) {
                return;
            }
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            break;
        case OPENING_STATE_LOAD_TITLE + 3:
            if (AdvanceFadeOut() != 0x10) {
                return;
            }
            gOpeningScrollY = 0x24;
            OpeningLoadBg(3);
            if (gCompletionFlags != 0) {
                OpeningLoadBg(5);
            } else {
                OpeningLoadBg(4);
            }
            OpeningLoadBg(6);
            OpeningLoadBg(7);
            reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                             (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG1 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
            reg_G2_BG1OFS = 0x1ff0000 & (gOpeningScrollY << 0x10);
            halfScroll = gOpeningScrollY;
            reg_G2_BG3OFS = 0x1ff0000 & (halfScroll / 2 << 0x10);
            reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
            subScroll = gOpeningScrollY;
            reg_G2S_DB_BG3OFS = 0x1ff0000 & (subScroll / 2 << 0x10);
            work->mStateFrames = 0;
            work->mState = OPENING_STATE_TITLE_FADE_IN;
            AddTask(AdvanceOpeningPictures, 0x10);
            AddTask(AdvanceCompletionPictures, 0x10);
            PlayMusic(0);
            break;
        case OPENING_STATE_TITLE_FADE_IN + 3:
            work->mStateFrames = work->mStateFrames + 1;
            revealFrames = work->mStateFrames;
            if (revealFrames % 3 != 0) {
                return;
            }
            if (AdvanceScreenFadeIn(3) != 0) {
                return;
            }
            work->mStateFrames = 0;
            gOpeningState = OPENING_PHASE_SHOWN;
            work->mState = work->mState + 1;
            break;
        case OPENING_STATE_WAIT_PICTURES + 3:
            if (gOpeningState != OPENING_PHASE_PICTURES_READY) {
                return;
            }
            work->mStateFrames = 0;
            gOpeningState = OPENING_PHASE_SCROLLING;
            work->mState = work->mState + 1;
            break;
        case OPENING_STATE_SCROLL + 3:
            scroll = gOpeningScrollY - 1;
            gOpeningScrollY = scroll;
            reg_G2_BG1OFS = 0x1ff0000 & (scroll << 0x10);
            nextHalf = gOpeningScrollY;
            reg_G2_BG3OFS = 0x1ff0000 & (nextHalf / 2 << 0x10);
            nextSub = gOpeningScrollY;
            reg_G2S_DB_BG3OFS = 0x1ff0000 & (nextSub / 2 << 0x10);
            if (gOpeningScrollY > 0) {
                return;
            }
            work->mStateFrames = 0;
            gOpeningState = OPENING_PHASE_SCROLL_DONE;
            work->mState = work->mState + 1;
            break;
        case OPENING_STATE_WAIT_LOGO + 3:
            if (gOpeningState != OPENING_PHASE_LOGO_SHOWN) {
                return;
            }
            PlaySoundEffect(9);
            reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~DISPLAY_PLANES_MASK) |
                                 (DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
            reg_G2S_DB_BG2OFS = 0x40000;
            gOpeningState = OPENING_PHASE_BUTTON;
            work->mStateFrames = 0;
            work->mState = OPENING_STATE_BUTTON_DELAY;
            break;
        case OPENING_STATE_BUTTON_DELAY + 3:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= 0x3c) {
                return;
            }
            AddTask(AdvanceOpeningButton, 0xff01);
            AddTask(AdvanceOpeningFade, 0xff01);
            work->mStateFrames = 0;
            work->mState = OPENING_STATE_WAIT_BUTTON;
            break;
        case OPENING_STATE_WAIT_BUTTON + 3:
            outcome = gOpeningOutcome;
            if (outcome == OPENING_OUTCOME_NONE) {
                return;
            }
            if (outcome == OPENING_OUTCOME_PRESSED) {
                gOpeningOutcome = OPENING_OUTCOME_NONE;
                gOpeningNextScene = TitleMenuInit;
                work->mState = OPENING_STATE_LEAVE_SCENE;
                return;
            }
            gOpeningOutcome = OPENING_OUTCOME_NONE;
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            StopMusicEx(0x78);
            break;
        case OPENING_STATE_TIMEOUT_FADE_OUT + 3:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= 0x3c) {
                return;
            }
            if (AdvanceFadeOut() != 0x10) {
                return;
            }
            FreeAllPictures();
            gOpeningState = OPENING_PHASE_ENDING;
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            break;
        case OPENING_STATE_REPLAY_DELAY + 3:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > 0xb4) {
                gOpeningState = OPENING_PHASE_ENDING;
                work->mState = OPENING_STATE_SETUP;
            }
            break;
    }
}

#define OPENING_PICTURES_SETUP 0
#define OPENING_PICTURES_WAIT_FADE 1
#define OPENING_PICTURES_WAIT_BASE_ANIM 2
#define OPENING_PICTURES_WAIT_OVERLAY_ANIM 3
#define OPENING_PICTURES_SCROLLING 4
#define OPENING_PICTURES_WAIT_LOGO_FRAME 5
#define OPENING_PICTURES_BLEND_IN 6
#define OPENING_PICTURES_SHOWN 7
#define OPENING_PICTURES_REMOVE 0x63

void AdvanceOpeningPictures(void) {
    s32 i;
    s32 pictureIndex;
    s32 weight;
    s32 frames;
    s32 newWeight;
    struct Picture *topPicture;
    s32 openingState;
    struct OpeningPicturesWork *work;

    work = GetCurrentTask();
    switch (work->mState) {
        case OPENING_PICTURES_SETUP:
            work->mPictures[0] = CreatePicture(PICTURE_KIND_3D_CELL, gOpeningFiles, -1, 1, 0);
            PlacePicture(work->mPictures[0], 0x80, 0x60, 0x3a);
            SetPictureAnimSpeed(work->mPictures[0], 0);
            work->mPictures[1] = CreatePicture(PICTURE_KIND_3D_CELL, gOpeningFiles, -1, 2, 0);
            PlacePicture(work->mPictures[1], 0x80, 0x60, 0x3c);
            SetPictureAnimSpeed(work->mPictures[1], 0);
            work->mPictures[2] = CreatePicture(PICTURE_KIND_3D_CELL, gOpeningFiles, -1, 3, 0);
            PlacePicture(work->mPictures[2], 0x80, 0x60, 0x3c);
            SetPictureAnimSpeed(work->mPictures[2], 0);
            SetPictureAlpha(work->mPictures[2], 0);
            work->mPictures[3] = CreatePicture(PICTURE_KIND_3D_CELL, gOpeningFiles, -1, 4, 0);
            PlacePicture(work->mPictures[3], 0x80, 0x60, 0x3c);
            SetPictureAnimSpeed(work->mPictures[3], 0);
            SetPictureAlpha(work->mPictures[3], 0);
            work->mPictures[4] = CreatePicture(PICTURE_KIND_3D_CELL, gOpeningFiles, -1, 5, 0);
            PlacePicture(work->mPictures[4], 0x80, (s16) (0x60 - gOpeningScrollY), 0x3c);
            SetPictureAnimSpeed(work->mPictures[4], 0);
            work->mPictures[5] = CreatePicture(PICTURE_KIND_3D_CELL, gOpeningFiles, -1, 6, 0);
            PlacePicture(work->mPictures[5], 0x80, 0x60, 0x3c);
            SetPictureAnimSpeed(work->mPictures[5], 0);
            work->mPictures[6] = CreatePicture(PICTURE_KIND_3D_CELL, gOpeningFiles, -1, 7, 0);
            PlacePicture(work->mPictures[6], 0x80, 0x60, 0x3c);
            SetPictureAnimSpeed(work->mPictures[6], 0);
            for (i = 0; i < 4; i++) {
                pictureIndex = i + 7;
                work->mPictures[pictureIndex] = CreatePicture(PICTURE_KIND_3D_CELL, &gOpeningFiles[2], -1, i, 0);
                if (i < 2) {
                    PlacePicture(work->mPictures[pictureIndex], (s16) (i * 0x18 + 0x1a), 0x64, 0xa);
                } else {
                    PlacePicture(work->mPictures[pictureIndex], (s16) ((i - 2) * 0x18 + 0xce), 0x64, 0xa);
                }
                RandomizePictureAnimTime(work->mPictures[pictureIndex]);
            }
            work->mPictures[15] = CreatePicture(PICTURE_KIND_SUB, &gOpeningFiles[4], -1, 0, PICTURE_SUB_OBJ_MODE);
            PlacePicture(work->mPictures[15], 0x80, 0x6c, 3);
            SetPictureAnimSpeed(work->mPictures[15], 0);
            SetPictureAlpha(work->mPictures[15], 0);
            work->mPictures[16] = CreatePicture(PICTURE_KIND_SUB, &gOpeningFiles[4], -1, 1, PICTURE_SUB_OBJ_MODE);
            PlacePicture(work->mPictures[16], 0x80, 0x60, 2);
            SetPictureAnimSpeed(work->mPictures[16], 0);
            SetPictureAlpha(work->mPictures[16], 0xa);
            work->mState = work->mState + 1;
            break;
        case OPENING_PICTURES_WAIT_FADE:
            if (gOpeningState != OPENING_PHASE_SHOWN) {
                return;
            }
            SetPictureAnimSpeed(work->mPictures[0], 0x1000);
            SetPictureAnimSpeed(work->mPictures[1], 0x1000);
            work->mState = work->mState + 1;
            break;
        case OPENING_PICTURES_WAIT_BASE_ANIM:
            if (IsPictureAnimFinished(work->mPictures[1]) != TRUE) {
                return;
            }
            PlaySoundEffect(0x38);
            SetPictureAlpha(work->mPictures[2], 0x1f);
            SetPictureAnimSpeed(work->mPictures[2], 0x1000);
            work->mState = work->mState + 1;
            break;
        case OPENING_PICTURES_WAIT_OVERLAY_ANIM:
            if (IsPictureAnimFinished(work->mPictures[2]) != TRUE) {
                return;
            }
            SetPictureAlpha(work->mPictures[2], 0);
            gOpeningState = OPENING_PHASE_PICTURES_READY;
            SetPictureAlpha(work->mPictures[3], 0x1f);
            SetPictureAnimSpeed(work->mPictures[3], 0x1000);
            work->mState = work->mState + 1;
            break;
        case OPENING_PICTURES_SCROLLING:
            PlacePicture(work->mPictures[1], 0x80, (s16) (0x85 - gOpeningScrollY), 0x3c);
            PlacePicture(work->mPictures[3], 0x80, (s16) (0x85 - gOpeningScrollY), 0x3c);
            PlacePicture(work->mPictures[4], 0x80, (s16) (0x61 - gOpeningScrollY), 0x3c);
            for (i = 0; i < 4; i++) {
                work->mPictures[i + 7]->mY = 0x89 - gOpeningScrollY;
            }
            if (gOpeningState != OPENING_PHASE_SCROLL_DONE) {
                return;
            }
            PlacePicture(work->mPictures[1], 0x80, (s16) (0x84 - gOpeningScrollY), 0x3c);
            PlacePicture(work->mPictures[3], 0x80, (s16) (0x84 - gOpeningScrollY), 0x3c);
            PlacePicture(work->mPictures[4], 0x80, (s16) (0x60 - gOpeningScrollY), 0x3c);
            for (i = 0; i < 4; i++) {
                work->mPictures[i + 7]->mY = 0x88 - gOpeningScrollY;
            }
            gOpeningState = OPENING_PHASE_LOGO_ANIM;
            SetPictureAnimSpeed(work->mPictures[4], 0x1000);
            SetPictureAnimSpeed(work->mPictures[5], 0x1000);
            SetPictureAnimSpeed(work->mPictures[6], 0x1000);
            PlaySoundEffect(0x2e);
            SetPictureAnimSpeed(work->mPictures[16], 0x1000);
            work->mState = work->mState + 1;
            break;
        case OPENING_PICTURES_WAIT_LOGO_FRAME:
            if (GetPictureAnimFrame(work->mPictures[16]) != 4) {
                return;
            }
            weight = work->mBlendWeight;
            G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0x10, 8, weight, 0xf - weight);
            SetPictureAnimSpeed(work->mPictures[15], 0x1000);
            SetPictureAlpha(work->mPictures[15], 0x1f);
            work->mState = work->mState + 1;
            break;
        case OPENING_PICTURES_BLEND_IN:
            work->mStateFrames = work->mStateFrames + 1;
            frames = work->mStateFrames;
            if (frames % 6 != 0) {
                return;
            }
            work->mBlendWeight = work->mBlendWeight + 1;
            work->mBlendWeight = work->mBlendWeight + 1;
            newWeight = work->mBlendWeight;
            if (newWeight < 0x10) {
                G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0x10, 0xc, newWeight, 0xf - newWeight);
                return;
            }
            work->mPictures[15]->mFlags = 0;
            FreePictureAnim(work->mPictures[15]);
            topPicture = work->mPictures[15];
            SetPictureAnim(topPicture, topPicture->mImageIndex);
            gOpeningState = OPENING_PHASE_LOGO_SHOWN;
            work->mState = work->mState + 1;
            break;
        case OPENING_PICTURES_SHOWN:
            for (i = 0; i < 4; i++) {
                if (IsPicturePressed(work->mPictures[i + 7], 0) != 0) {
                    PlaySoundEffect(0x73);
                }
            }
            openingState = gOpeningState;
            if (openingState != OPENING_PHASE_ENDING && openingState != OPENING_PHASE_LOADING) {
                return;
            }
            StopSound(0x2e);
            for (i = 0; i < 0x14; i++) {
                FreePictureAndClearPointer(&work->mPictures[i]);
            }
            work->mState = OPENING_PICTURES_REMOVE;
            break;
        case OPENING_PICTURES_REMOVE:
            work->mRemoveRequested = TRUE;
            break;
    }
}

#define COMPLETION_PICTURES_SETUP 0
#define COMPLETION_PICTURES_PASS_FADE 1
#define COMPLETION_PICTURES_PASS_BASE_ANIM 2
#define COMPLETION_PICTURES_PASS_OVERLAY_ANIM 3
#define COMPLETION_PICTURES_SCROLLING 4
#define COMPLETION_PICTURES_PASS_LOGO_FRAME 5
#define COMPLETION_PICTURES_PASS_BLEND_IN 6
#define COMPLETION_PICTURES_SHOWN 7
#define COMPLETION_PICTURES_REMOVE 0x63

void AdvanceCompletionPictures(void) {
    struct CompletionPicturesWork *work;
    s32 state;
    s32 flags;
    s32 i;
    struct Picture *picture;
    s32 scroll;
    s32 j;
    struct Picture *otherPicture;
    s32 otherScroll;
    s32 openingState;
    struct Picture **slot;
    s32 count;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case COMPLETION_PICTURES_SETUP:
            flags = gCompletionFlags;
            if (flags == COMPLETION_ALL_RECIPES || flags == (COMPLETION_ALL_RECIPES | COMPLETION_ALL_SINGLE_STEPS)) {
                work->mPictures[0] = CreatePicture(PICTURE_KIND_MAIN, &gOpeningFiles[1], -1, 0, PICTURE_KEEP_LOOK);
                PlacePicture(work->mPictures[0], 0x80, 0x60, 2);
                work->mPictures[1] = CreatePicture(PICTURE_KIND_MAIN, &gOpeningFiles[1], -1, 1, 0);
                PlacePicture(work->mPictures[1], 0x80, 0x60, 1);
                work->mPictures[2] = CreatePicture(PICTURE_KIND_MAIN, &gOpeningFiles[1], -1, 2, 0);
                PlacePicture(work->mPictures[2], 0x80, 0x60, 1);
                work->mPictures[3] = CreatePicture(PICTURE_KIND_MAIN, &gOpeningFiles[1], 2, -1, PICTURE_SUB_OBJ_MODE);
                PlacePicture(work->mPictures[3], 0x80, 0x60, 3);
                SetPictureAlpha(work->mPictures[3], 5);
                SetPictureObjMode(work->mPictures[3], 1);
            }
            if ((u32) (gCompletionFlags - COMPLETION_ALL_SINGLE_STEPS) <= COMPLETION_ALL_RECIPES) {
                work->mPictures[4] = CreatePicture(PICTURE_KIND_MAIN, &gOpeningFiles[1], -1, 3, PICTURE_KEEP_LOOK);
                PlacePicture(work->mPictures[4], 0x80, 0x60, 2);
                work->mPictures[5] = CreatePicture(PICTURE_KIND_MAIN, &gOpeningFiles[1], -1, 4, 0);
                PlacePicture(work->mPictures[5], 0x80, 0x60, 1);
                work->mPictures[6] = CreatePicture(PICTURE_KIND_MAIN, &gOpeningFiles[1], -1, 5, 0);
                PlacePicture(work->mPictures[6], 0x80, 0x60, 1);
                work->mPictures[7] = CreatePicture(PICTURE_KIND_MAIN, &gOpeningFiles[1], -1, 6, 0);
                PlacePicture(work->mPictures[7], 0x80, 0x60, 1);
                work->mPictures[8] = CreatePicture(PICTURE_KIND_MAIN, &gOpeningFiles[1], 3, -1, PICTURE_SUB_OBJ_MODE);
                PlacePicture(work->mPictures[8], 0x80, 0x60, 3);
                SetPictureAlpha(work->mPictures[8], 5);
                SetPictureObjMode(work->mPictures[8], 1);
            }
            work->mState = work->mState + 1;
            break;
        case COMPLETION_PICTURES_PASS_FADE:
            work->mState = state + 1;
            break;
        case COMPLETION_PICTURES_PASS_BASE_ANIM:
            work->mState = state + 1;
            break;
        case COMPLETION_PICTURES_PASS_OVERLAY_ANIM:
            work->mState = state + 1;
            break;
        case COMPLETION_PICTURES_SCROLLING:
            for (i = 0; i < 9; i++) {
                picture = work->mPictures[i];
                if (picture) {
                    scroll = gOpeningScrollY;
                    PlacePicture(picture, 0x80, (s16) (0x61 - scroll / 2), picture->mPriority);
                }
            }
            if (gOpeningState != OPENING_PHASE_SCROLL_DONE) {
                return;
            }
            for (j = 0; j < 9; j++) {
                otherPicture = work->mPictures[j];
                if (otherPicture) {
                    otherScroll = gOpeningScrollY;
                    PlacePicture(otherPicture, 0x80, (s16) (0x60 - otherScroll / 2), otherPicture->mPriority);
                }
            }
            work->mState = work->mState + 1;
            break;
        case COMPLETION_PICTURES_PASS_LOGO_FRAME:
            work->mState = state + 1;
            break;
        case COMPLETION_PICTURES_PASS_BLEND_IN:
            work->mState = state + 1;
            break;
        case COMPLETION_PICTURES_SHOWN:
            openingState = gOpeningState;
            if (openingState != OPENING_PHASE_ENDING && openingState != OPENING_PHASE_LOADING) {
                return;
            }
            slot = work->mPictures;
            count = 0;
            do {
                FreePictureAndClearPointer(slot);
                count++;
                slot++;
            } while (count < 0x14);
            work->mState = COMPLETION_PICTURES_REMOVE;
            break;
        case COMPLETION_PICTURES_REMOVE:
            work->mRemoveRequested = TRUE;
            break;
    }
}

#define OPENING_BUTTON_SETUP 0
#define OPENING_BUTTON_POP_IN 1
#define OPENING_BUTTON_POP_OUT 2
#define OPENING_BUTTON_SHOWN 3
#define OPENING_BUTTON_REMOVE 0x63

void AdvanceOpeningButton(void) {
    struct OpeningButtonWork *work;
    s32 state;
    struct Picture *flatPicture;
    s32 elapsed;
    struct Picture *growX;
    struct Picture *growY;
    struct Picture *settleX;
    struct Picture *settleY;
    struct Picture *full;
    s32 outElapsed;
    struct Picture *swellX;
    struct Picture *swellY;
    struct Picture *shrinkX;
    struct Picture *shrinkY;
    struct Picture *gone;
    struct Picture *pulseGrowX;
    struct Picture *pulseGrowY;
    struct Picture *pulseShrinkX;
    struct Picture *pulseShrinkY;

    GetCooking();
    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case OPENING_BUTTON_SETUP:
            work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gOpeningFiles, -1, 0, PICTURE_SCALED);
            PlacePicture(work->mPicture, 0x80, 0x60, 0x1f);
            work->mPicture->mScaleY = 0;
            flatPicture = work->mPicture;
            flatPicture->mScaleX = flatPicture->mScaleY;
            SetPictureAlpha(work->mPicture, 0x1a);
            work->mState = work->mState + 1;
            break;
        case OPENING_BUTTON_POP_IN:
            work->mStateFrames = work->mStateFrames + 1;
            elapsed = work->mStateFrames - work->mDelayFrameCount;
            if (elapsed <= 9) {
                growX = work->mPicture;
                growX->mScaleX = growX->mScaleX + 0x200;
                growY = work->mPicture;
                growY->mScaleY = growY->mScaleX;
                if (work->mStateFrames - work->mDelayFrameCount != 4) {
                    return;
                }
                PlaySoundEffect(0x15);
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
            work->mState = OPENING_BUTTON_SHOWN;
            break;
        case OPENING_BUTTON_POP_OUT:
            work->mStateFrames = work->mStateFrames + 1;
            outElapsed = work->mStateFrames - work->mDelayFrameCount;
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
                if (work->mStateFrames - work->mDelayFrameCount != 4) {
                    return;
                }
                PlaySoundEffect(0x16);
                return;
            }
            work->mPicture->mScaleY = 0;
            gone = work->mPicture;
            gone->mScaleX = gone->mScaleY;
            work->mStateFrames = 0;
            work->mState = OPENING_BUTTON_REMOVE;
            break;
        case OPENING_BUTTON_SHOWN:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > 0x708) {
                work->mStateFrames = 0;
                work->mState = OPENING_BUTTON_POP_OUT;
                work->mOutcome = OPENING_OUTCOME_TIMED_OUT;
            }
            if (IsPicturePressed(work->mPicture, 0) != 0) {
                FreePictureAnim(work->mPicture);
                SetPictureCell(work->mPicture, 0x2b);
                PlaySoundEffect(2);
                work->mStateFrames = 0;
                work->mState = OPENING_BUTTON_POP_OUT;
                work->mOutcome = OPENING_OUTCOME_PRESSED;
            }
            if (work->mShrinking == 0) {
                pulseGrowX = work->mPicture;
                pulseGrowX->mScaleX = pulseGrowX->mScaleX + 0x1f;
                pulseGrowY = work->mPicture;
                pulseGrowY->mScaleY = pulseGrowY->mScaleX;
                work->mScaleFrames = work->mScaleFrames + 1;
                if (work->mScaleFrames > 0xa) {
                    work->mScaleFrames = 0;
                    work->mShrinking = 1;
                }
                return;
            }
            pulseShrinkX = work->mPicture;
            pulseShrinkX->mScaleX = pulseShrinkX->mScaleX - 0x1f;
            pulseShrinkY = work->mPicture;
            pulseShrinkY->mScaleY = pulseShrinkY->mScaleX;
            work->mScaleFrames = work->mScaleFrames + 1;
            if (work->mScaleFrames > 0xa) {
                work->mScaleFrames = 0;
                work->mShrinking = 0;
            }
            break;
        case OPENING_BUTTON_REMOVE:
            FreePictureAndClearPointer(&work->mPicture);
            gOpeningOutcome = work->mOutcome;
            work->mRemoveRequested = TRUE;
            break;
    }
}

#define OPENING_FADE_SETUP 0
#define OPENING_FADE_FADE_IN 1
#define OPENING_FADE_FADE_OUT 2
#define OPENING_FADE_SHOWN 3
#define OPENING_FADE_REMOVE 0x63

void AdvanceOpeningFade(void) {
    struct OpeningFadeWork *work;
    s32 state;

    GetCooking();
    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case OPENING_FADE_SETUP:
            work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gOpeningFiles, 1, -1, 0);
            PlacePicture(work->mPicture, 0x80, 0x60, 0x1f);
            SetPictureAlpha(work->mPicture, 0);
            work->mState = work->mState + 1;
            break;
        case OPENING_FADE_FADE_IN:
            work->mStateFrames = work->mStateFrames + 1;
            SetPictureAlpha(work->mPicture, work->mStateFrames);
            if (work->mStateFrames <= 0x20) {
                return;
            }
            SetPictureAlpha(work->mPicture, 0x1f);
            work->mStateFrames = 0;
            work->mState = OPENING_FADE_SHOWN;
            break;
        case OPENING_FADE_FADE_OUT:
            work->mStateFrames = work->mStateFrames - 1;
            SetPictureAlpha(work->mPicture, work->mStateFrames << 1);
            if (work->mStateFrames <= 0x20) {
                return;
            }
            SetPictureAlpha(work->mPicture, 0);
            work->mStateFrames = 0;
            work->mState = OPENING_FADE_REMOVE;
            break;
        case OPENING_FADE_SHOWN:
            if (gOpeningState == OPENING_PHASE_LOADING) {
                work->mState = OPENING_FADE_REMOVE;
            }
            break;
        case OPENING_FADE_REMOVE:
            FreePictureAndClearPointer(&work->mPicture);
            FreePictureAndClearPointer(&work->mUnk_3c);
            gOpeningOutcome = work->mOutcome;
            work->mRemoveRequested = TRUE;
            break;
    }
}

s32 GetCompletionFlags(void) {
    s32 flags;
    s32 unlockedCount;

    flags = 0;
    GetSingleStepCount();
    GetRecipe(flags);
    GetSaveData();
    GetSaveData();
    GetSingleStep(flags);
    if (GetUnlockedRecipeCount() == 0x4c) {
        flags = COMPLETION_ALL_RECIPES;
    }
    unlockedCount = GetUnlockedSingleStepCount();
    if (unlockedCount == GetSingleStepCount()) {
        flags += COMPLETION_ALL_SINGLE_STEPS;
    }
    return flags;
}
