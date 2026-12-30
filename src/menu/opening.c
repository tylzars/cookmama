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
#include "wireless/multiboot.h"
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
    *(volatile s32 *) 0x4000000 = *(volatile s32 *) 0x4000000 & ~0x1f00;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 7, 0xa);
    *(volatile s32 *) 0x4001000 = *(volatile s32 *) 0x4001000 & ~0x1f00;
    power = reg_GX_POWCNT & ~0x8000;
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
        case 3:
            gOpeningState = 1;
            OpeningLoadBg(2);
            OpeningLoadBg(1);
            *(volatile s32 *) 0x4001000 = (*(volatile s32 *) 0x4001000 & ~0x1f00) | 0x800;
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x800;
            *(volatile s32 *) 0x400101c = 0;
            work->mState = work->mState + 1;
            break;
        case 4:
            work->mStateFrames = work->mStateFrames + 1;
            fadeFrames = work->mStateFrames;
            if (fadeFrames % 3 != 0) {
                return;
            }
            if (AdvanceScreenFadeIn(3) == 0) {
                work->mStateFrames = 0;
                work->mState = -3;
            }
            break;
        case 0:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > 0x3c) {
                work->mStateFrames = 0;
                work->mState = -2;
            }
            break;
        case 1:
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
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x800;
            *(volatile s32 *) 0x400001c = 0;
            work->mState = -1;
            break;
        case 2:
            work->mStateFrames = work->mStateFrames + 1;
            fadeInFrames = work->mStateFrames;
            if (fadeInFrames % 4 != 0) {
                return;
            }
            if (AdvanceScreenFadeIn(FADE_SCREEN_MAIN) == 0) {
                work->mStateFrames = 0;
                work->mState = 4;
            }
            break;
        case 5:
            work->mState = state + 1;
            break;
        case 6:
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
        case 7:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= 0x3c) {
                return;
            }
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            break;
        case 8:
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
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1b00;
            *(volatile s32 *) 0x4000014 = 0x1ff0000 & (gOpeningScrollY << 0x10);
            halfScroll = gOpeningScrollY;
            *(volatile s32 *) 0x400001c = 0x1ff0000 & (halfScroll / 2 << 0x10);
            *(volatile s32 *) 0x4001000 = (*(volatile s32 *) 0x4001000 & ~0x1f00) | 0x1800;
            subScroll = gOpeningScrollY;
            *(volatile s32 *) 0x400101c = 0x1ff0000 & (subScroll / 2 << 0x10);
            work->mStateFrames = 0;
            work->mState = 6;
            AddTask(AdvanceOpeningPictures, 0x10);
            AddTask(AdvanceCompletionPictures, 0x10);
            PlayMusic(0);
            break;
        case 9:
            work->mStateFrames = work->mStateFrames + 1;
            revealFrames = work->mStateFrames;
            if (revealFrames % 3 != 0) {
                return;
            }
            if (AdvanceScreenFadeIn(3) != 0) {
                return;
            }
            work->mStateFrames = 0;
            gOpeningState = 2;
            work->mState = work->mState + 1;
            break;
        case 0xa:
            if (gOpeningState != 3) {
                return;
            }
            work->mStateFrames = 0;
            gOpeningState = 4;
            work->mState = work->mState + 1;
            break;
        case 0xb:
            scroll = gOpeningScrollY - 1;
            gOpeningScrollY = scroll;
            *(volatile s32 *) 0x4000014 = 0x1ff0000 & (scroll << 0x10);
            nextHalf = gOpeningScrollY;
            *(volatile s32 *) 0x400001c = 0x1ff0000 & (nextHalf / 2 << 0x10);
            nextSub = gOpeningScrollY;
            *(volatile s32 *) 0x400101c = 0x1ff0000 & (nextSub / 2 << 0x10);
            if (gOpeningScrollY > 0) {
                return;
            }
            work->mStateFrames = 0;
            gOpeningState = 5;
            work->mState = work->mState + 1;
            break;
        case 0xc:
            if (gOpeningState != 7) {
                return;
            }
            PlaySoundEffect(9);
            *(volatile s32 *) 0x4001000 = (*(volatile s32 *) 0x4001000 & ~0x1f00) | 0x1c00;
            *(volatile s32 *) 0x4001018 = 0x40000;
            gOpeningState = 8;
            work->mStateFrames = 0;
            work->mState = 0xa;
            break;
        case 0xd:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= 0x3c) {
                return;
            }
            AddTask(AdvanceOpeningButton, 0xff01);
            AddTask(AdvanceOpeningFade, 0xff01);
            work->mStateFrames = 0;
            work->mState = 0xb;
            break;
        case 0xe:
            outcome = gOpeningOutcome;
            if (outcome == 0) {
                return;
            }
            if (outcome == 1) {
                gOpeningOutcome = 0;
                gOpeningNextScene = TitleMenuInit;
                work->mState = 0x63;
                return;
            }
            gOpeningOutcome = 0;
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            StopMusicEx(0x78);
            break;
        case 0xf:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= 0x3c) {
                return;
            }
            if (AdvanceFadeOut() != 0x10) {
                return;
            }
            FreeAllPictures();
            gOpeningState = 9;
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            break;
        case 0x10:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > 0xb4) {
                gOpeningState = 9;
                work->mState = 0;
            }
            break;
    }
}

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
        case 0:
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
        case 1:
            if (gOpeningState != 2) {
                return;
            }
            SetPictureAnimSpeed(work->mPictures[0], 0x1000);
            SetPictureAnimSpeed(work->mPictures[1], 0x1000);
            work->mState = work->mState + 1;
            break;
        case 2:
            if (IsPictureAnimFinished(work->mPictures[1]) != TRUE) {
                return;
            }
            PlaySoundEffect(0x38);
            SetPictureAlpha(work->mPictures[2], 0x1f);
            SetPictureAnimSpeed(work->mPictures[2], 0x1000);
            work->mState = work->mState + 1;
            break;
        case 3:
            if (IsPictureAnimFinished(work->mPictures[2]) != TRUE) {
                return;
            }
            SetPictureAlpha(work->mPictures[2], 0);
            gOpeningState = 3;
            SetPictureAlpha(work->mPictures[3], 0x1f);
            SetPictureAnimSpeed(work->mPictures[3], 0x1000);
            work->mState = work->mState + 1;
            break;
        case 4:
            PlacePicture(work->mPictures[1], 0x80, (s16) (0x85 - gOpeningScrollY), 0x3c);
            PlacePicture(work->mPictures[3], 0x80, (s16) (0x85 - gOpeningScrollY), 0x3c);
            PlacePicture(work->mPictures[4], 0x80, (s16) (0x61 - gOpeningScrollY), 0x3c);
            for (i = 0; i < 4; i++) {
                work->mPictures[i + 7]->mY = 0x89 - gOpeningScrollY;
            }
            if (gOpeningState != 5) {
                return;
            }
            PlacePicture(work->mPictures[1], 0x80, (s16) (0x84 - gOpeningScrollY), 0x3c);
            PlacePicture(work->mPictures[3], 0x80, (s16) (0x84 - gOpeningScrollY), 0x3c);
            PlacePicture(work->mPictures[4], 0x80, (s16) (0x60 - gOpeningScrollY), 0x3c);
            for (i = 0; i < 4; i++) {
                work->mPictures[i + 7]->mY = 0x88 - gOpeningScrollY;
            }
            gOpeningState = 6;
            SetPictureAnimSpeed(work->mPictures[4], 0x1000);
            SetPictureAnimSpeed(work->mPictures[5], 0x1000);
            SetPictureAnimSpeed(work->mPictures[6], 0x1000);
            PlaySoundEffect(0x2e);
            SetPictureAnimSpeed(work->mPictures[16], 0x1000);
            work->mState = work->mState + 1;
            break;
        case 5:
            if (GetPictureAnimFrame(work->mPictures[16]) != 4) {
                return;
            }
            weight = work->mBlendWeight;
            G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0x10, 8, weight, 0xf - weight);
            SetPictureAnimSpeed(work->mPictures[15], 0x1000);
            SetPictureAlpha(work->mPictures[15], 0x1f);
            work->mState = work->mState + 1;
            break;
        case 6:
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
            gOpeningState = 7;
            work->mState = work->mState + 1;
            break;
        case 7:
            for (i = 0; i < 4; i++) {
                if (IsPicturePressed(work->mPictures[i + 7], 0) != 0) {
                    PlaySoundEffect(0x73);
                }
            }
            openingState = gOpeningState;
            if (openingState != 9 && openingState != 1) {
                return;
            }
            StopSound(0x2e);
            for (i = 0; i < 0x14; i++) {
                FreePictureAndClearPointer(&work->mPictures[i]);
            }
            work->mState = 0x63;
            break;
        case 0x63:
            work->mRemoveRequested = TRUE;
            break;
    }
}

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
        case 0:
            flags = gCompletionFlags;
            if (flags == 1 || flags == 3) {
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
            if ((u32) (gCompletionFlags - 2) <= 1) {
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
        case 1:
            work->mState = state + 1;
            break;
        case 2:
            work->mState = state + 1;
            break;
        case 3:
            work->mState = state + 1;
            break;
        case 4:
            for (i = 0; i < 9; i++) {
                picture = work->mPictures[i];
                if (picture) {
                    scroll = gOpeningScrollY;
                    PlacePicture(picture, 0x80, (s16) (0x61 - scroll / 2), picture->mPriority);
                }
            }
            if (gOpeningState != 5) {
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
        case 5:
            work->mState = state + 1;
            break;
        case 6:
            work->mState = state + 1;
            break;
        case 7:
            openingState = gOpeningState;
            if (openingState != 9 && openingState != 1) {
                return;
            }
            slot = work->mPictures;
            count = 0;
            do {
                FreePictureAndClearPointer(slot);
                count++;
                slot++;
            } while (count < 0x14);
            work->mState = 0x63;
            break;
        case 0x63:
            work->mRemoveRequested = TRUE;
            break;
    }
}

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
        case 0:
            work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gOpeningFiles, -1, 0, PICTURE_SCALED);
            PlacePicture(work->mPicture, 0x80, 0x60, 0x1f);
            work->mPicture->mScaleY = 0;
            flatPicture = work->mPicture;
            flatPicture->mScaleX = flatPicture->mScaleY;
            SetPictureAlpha(work->mPicture, 0x1a);
            work->mState = work->mState + 1;
            break;
        case 1:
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
            work->mState = 3;
            break;
        case 2:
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
            work->mState = 0x63;
            break;
        case 3:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > 0x708) {
                work->mStateFrames = 0;
                work->mState = 2;
                work->mOutcome = -1;
            }
            if (IsPicturePressed(work->mPicture, 0) != 0) {
                FreePictureAnim(work->mPicture);
                SetPictureCell(work->mPicture, 0x2b);
                PlaySoundEffect(2);
                work->mStateFrames = 0;
                work->mState = 2;
                work->mOutcome = 1;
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
        case 0x63:
            FreePictureAndClearPointer(&work->mPicture);
            gOpeningOutcome = work->mOutcome;
            work->mRemoveRequested = TRUE;
            break;
    }
}

void AdvanceOpeningFade(void) {
    struct OpeningFadeWork *work;
    s32 state;

    GetCooking();
    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case 0:
            work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gOpeningFiles, 1, -1, 0);
            PlacePicture(work->mPicture, 0x80, 0x60, 0x1f);
            SetPictureAlpha(work->mPicture, 0);
            work->mState = work->mState + 1;
            break;
        case 1:
            work->mStateFrames = work->mStateFrames + 1;
            SetPictureAlpha(work->mPicture, work->mStateFrames);
            if (work->mStateFrames <= 0x20) {
                return;
            }
            SetPictureAlpha(work->mPicture, 0x1f);
            work->mStateFrames = 0;
            work->mState = 3;
            break;
        case 2:
            work->mStateFrames = work->mStateFrames - 1;
            SetPictureAlpha(work->mPicture, work->mStateFrames << 1);
            if (work->mStateFrames <= 0x20) {
                return;
            }
            SetPictureAlpha(work->mPicture, 0);
            work->mStateFrames = 0;
            work->mState = 0x63;
            break;
        case 3:
            if (gOpeningState == 1) {
                work->mState = 0x63;
            }
            break;
        case 0x63:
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
        flags = 1;
    }
    unlockedCount = GetUnlockedSingleStepCount();
    if (unlockedCount == GetSingleStepCount()) {
        flags += 2;
    }
    return flags;
}
