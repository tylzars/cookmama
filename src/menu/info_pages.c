#include "menu/info_pages.h"
#include "cooking/cooking_state_and_save_data.h"
#include "vram_bank_assign_matrix_load_and_blend.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "graphics/picture.h"
#include "system/text_lines_files_and_fades.h"
#include "graphics/text.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/task_list_save_and_start_up.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/keys.h"
#include "steps/cut.h"
#include "registers.h"

s32 gInfoPagesAdvance;
void (*gInfoPagesNextScene)();
struct PictureFiles gInfoPagesPictures[7];

void InitInfoPages(void) {
    struct SceneTask *task;

    GetSingleStep(0);
    GetSaveData();
    task = GetCurrentTask();
    GetCooking();
    StopMusic();
    gInfoPagesNextScene = NULL;
    gInfoPagesAdvance = FALSE;
    InitInfoPagesDisplay();
    LoadInfoPagesBackgrounds();
    LoadInfoPagesSprites();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(FALSE);
    AddTask(UpdateInfoPagesSequence, 0x10);
    AddTask(ScrollInfoPagesBg, 0x10);
    task->mUpdateCallback = UpdateInfoPages;
    task->mExitCallback = ExitInfoPages;
    SetDisplaysOn(1);
}

void UpdateInfoPages(void) {
    struct SceneTask *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gInfoPagesNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
    }
}

void ExitInfoPages(void) {
    s32 i;
    struct PictureFiles *files;

    DeleteAllTexts();
    FreeAllPictures();
    FreeAllShapes();
    files = gInfoPagesPictures;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 7);
}

s32 InitInfoPagesDisplay(void) {
    s32 power;

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 9, 0x28, 0xc, 7);
    reg_GXS_DB_DISPCNT =
        (reg_GXS_DB_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

s32 LoadInfoPagesBackgrounds(void) {
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/is/menu/bg/info_D03_bg00.NCGR", "data/is/menu/bg/info_D03_bg00.NCLR",
          "data/is/menu/bg/info_D03_bg00.NSCR"},
         0,
         0,
         1},
        {{7, "data/com/bg/cook_U_BG00.NCGR", "data/com/bg/cook_U_BG00.NCLR", "data/com/bg/cook_U_BG00.NSCR"}, 0, 0, 1},
    };

    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    ((vu16 *) HW_BG_PLTT)[0] = 0x7fff;
    return HW_BG_PLTT;
}

void LoadInfoPagesSprites(void) {
    s32 i;
    struct PictureFileNames names[7] = {
        {{0, 0, "data/is/menu/obj/info_D00_oj00*.NCBR", "data/is/menu/obj/info_D00_oj000.NCER",
          "data/is/menu/obj/info_D00_oj000.NANR", "data/is/menu/obj/info_D00_oj000.NCLR"}},
        {{0, 0, "data/is/title/obj/cld_D00_oj00*.NCBR", "data/is/title/obj/cld_D00_oj000.NCER", 0,
          "data/is/title/obj/cld_D00_oj000.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/is/menu/obj/info_U03_oj00*.NCGR", 0, "data/is/menu/obj/info_U03_oj000.NCER",
          "data/is/menu/obj/info_U03_oj000.NANR", "data/is/menu/obj/info_U03_oj000.NCLR"}},
        {{2, "data/is/menu/obj/info_U01_oj02.NCGR", 0, "data/is/menu/obj/info_U01_oj02.NCER",
          "data/is/menu/obj/info_U01_oj02.NANR"}},
        {{2, "data/is/menu/obj/info_U02_oj00.NCGR", 0, "data/is/menu/obj/info_U02_oj00.NCER",
          "data/is/menu/obj/info_U02_oj00.NANR"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    for (i = 0; i < 7; i++) {
        LoadPictureFiles(&names[i], &gInfoPagesPictures[i]);
    }
    LoadPaletteRange(1, 2, 6, 3, "data/is/menu/obj/info_U01_oj02.NCLR");
    LoadPaletteRange(1, 2, 4, 1, "data/is/menu/obj/info_U02_oj00.NCLR");
    LoadFontPalette(3);
}

void ScrollInfoPagesBg(void) {
    struct StepSelectScrollWork *work;
    s32 offset;

    work = GetCurrentTask();
    work->mScrollFrames = work->mScrollFrames + 1;
    offset = -work->mScrollFrames;
    reg_G2S_DB_BG3OFS = 0x1ff & (offset / 4);
}

#define INFO_PAGES_STATE_SETUP 0
#define INFO_PAGES_STATE_WAIT_FADE (-1)
#define INFO_PAGES_STATE_WAIT_TURN 1
#define INFO_PAGES_STATE_TURNING 2
#define INFO_PAGES_STATE_READING 0xa
#define INFO_PAGES_STATE_CLOSE 0x4d
#define INFO_PAGES_STATE_NEXT_PAGE 0x4e
#define INFO_PAGES_STATE_LEAVE_SCENE 0x63

void UpdateInfoPagesSequence(void) {
    struct TouchPoint *press;
    struct InfoPagesWork *work;
    s32 frames;

    press = GetPressedTouch();
    work = GetCurrentTask();
    GetCooking();
    switch (work->mState) {
        case INFO_PAGES_STATE_SETUP:
            PlayMusic(0);
            SetMusicTempoRatio(0xe0);
            CreateInfoPagesSprites(work);
            AddColumnSpriteTasks(0);
            work->mState = INFO_PAGES_STATE_WAIT_FADE;
            break;
        case INFO_PAGES_STATE_WAIT_FADE:
            if (IsFadingIn() != 0) {
                return;
            }
            SetPictureAnimSpeed(work->mBannerPicture, 0x1000);
            SetPictureAnimSpeed(work->mKitchenPicture, 0x1000);
            work->mStateFrames = 0;
            work->mState = INFO_PAGES_STATE_WAIT_TURN;
            break;
        case INFO_PAGES_STATE_WAIT_TURN:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames >= 0x3c) {
                SetPictureAnimSpeed(work->mTurnPicture, 0x1000);
                SetPictureAnimSpeed(work->mTurnPicture2, 0x1000);
                PlaySoundEffect(5);
                work->mState = work->mState + 1;
            }
        case INFO_PAGES_STATE_TURNING:
            if (IsPictureAnimFinished(work->mTurnPicture) == TRUE) {
                work->mStateFrames = 0;
                work->mState = INFO_PAGES_STATE_READING;
            }
            break;
        case INFO_PAGES_STATE_READING:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames >= 0x78) {
                gInfoPagesAdvance = TRUE;
            }
            if (press->mPressed == TRUE) {
                PlaySoundEffect(2);
                work->mPageIndex = INFO_PAGES_SKIPPED;
                gInfoPagesAdvance = TRUE;
            }
            if (gInfoPagesAdvance != TRUE) {
                return;
            }
            RestartPictureAnim(3, work->mTurnPicture);
            RestartPictureAnim(3, work->mTurnPicture2);
            SetPictureAnimSpeed(work->mTurnPicture, 0x1000);
            SetPictureAnimSpeed(work->mTurnPicture2, 0x1000);
            work->mStateFrames = 0;
            work->mState = INFO_PAGES_STATE_CLOSE;
            break;
        case INFO_PAGES_STATE_CLOSE:
            if (GetPictureAnimFrame(work->mTurnPicture) != 6) {
                return;
            }
            PlaySoundEffect(6);
            work->mState = work->mState + 1;
            if (work->mPageIndex <= INFO_PAGES_LAST_PAGE) {
                return;
            }
            StopMusicEx(0x3c);
            break;
        case INFO_PAGES_STATE_NEXT_PAGE:
            if (IsPictureAnimFinished(work->mTurnPicture) != TRUE) {
                return;
            }
            work->mStateFrames = work->mStateFrames + 1;
            frames = work->mStateFrames;
            if (frames <= 0x1e) {
                return;
            }
            if (work->mPageIndex < INFO_PAGES_LAST_PAGE) {
                PlaySoundEffect(5);
                work->mPageIndex = work->mPageIndex + 1;
                work->mPagePicture->mImageIndex = work->mPageIndex;
                RestartPictureAnim(1, work->mTurnPicture);
                RestartPictureAnim(1, work->mTurnPicture2);
                gInfoPagesAdvance = FALSE;
                work->mState = INFO_PAGES_STATE_TURNING;
                return;
            }
            if (frames > 0x3c) {
                work->mState = INFO_PAGES_STATE_LEAVE_SCENE;
                gInfoPagesNextScene = InitOptionsMenu;
            }
            break;
    }
}

void CreateInfoPagesSprites(struct InfoPagesWork *work) {
    work->mValancePicture = CreatePicture(PICTURE_KIND_3D_CELL, gInfoPagesPictures, 4, -1, 0);
    PlacePicture(work->mValancePicture, 0x80, 0x60, 0x1d);
    work->mTurnPicture = CreatePicture(PICTURE_KIND_3D_CELL, gInfoPagesPictures, -1, 0, 0);
    PlacePicture(work->mTurnPicture, 0x80, 0x60, 0x1e);
    SetPictureAnimSpeed(work->mTurnPicture, 0);
    work->mTurnPicture2 = CreatePicture(PICTURE_KIND_3D_CELL, gInfoPagesPictures, -1, 1, 0);
    PlacePicture(work->mTurnPicture2, 0x80, 0x60, 0x1e);
    SetPictureAnimSpeed(work->mTurnPicture2, 0);
    work->mPageIndex = 0;
    work->mPagePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoPagesPictures[1], work->mPageIndex, -1, 0);
    PlacePicture(work->mPagePicture, 0x80, 0x60, 0x28);
    work->mBannerPicture = CreatePicture(PICTURE_KIND_SUB, &gInfoPagesPictures[3], -1, 5, 0);
    PlacePicture(work->mBannerPicture, 0x80, 0x60, 2);
    work->mMamaPicture = CreatePicture(PICTURE_KIND_SUB, &gInfoPagesPictures[4], -1, 1, 0);
    PlacePicture(work->mMamaPicture, 0x40, 0x60, 0);
    work->mKitchenPicture = CreatePicture(PICTURE_KIND_SUB, &gInfoPagesPictures[3], -1, 0, 0);
    PlacePicture(work->mKitchenPicture, 0x80, 0x60, 3);
    SetPictureAnimSpeed(work->mBannerPicture, 0);
    SetPictureAnimSpeed(work->mKitchenPicture, 0);
}

void AddColumnSpriteTasks(void) {
    s32 i;
    struct ResultEffectWork *task;

    i = 0;
    do {
        task = (struct ResultEffectWork *) AddTask(UpdateColumnSprite, 0x10);
        task->mIndex = i;
        i++;
        task->mCount = 0xa;
    } while (i < 0xa);
}

#define COLUMN_SPRITE_SETUP 0
#define COLUMN_SPRITE_DELAY 1
#define COLUMN_SPRITE_PLAYING 2
#define COLUMN_SPRITE_PAUSE 3

void UpdateColumnSprite(void) {
    struct ResultEffectWork *work;
    s32 state;
    u16 delayBound;
    struct RandomState *random;
    u16 delay;
    struct RandomState *secondRandom;
    struct RandomState *waitRandom;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case COLUMN_SPRITE_SETUP:
            delayBound = work->mCount * 0x1e;
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            if (delayBound == 0) {
                delay = random->mValue >> 0x10;
            } else {
                delay = (u32) ((random->mValue >> 0x10) * delayBound) >> 0x10;
            }
            work->mTimer = delay;
            secondRandom = GetRandomState();
            secondRandom->mValue = secondRandom->mMultiplier * secondRandom->mValue + secondRandom->mIncrement;
            work->mTimer = (u16) ((u32) ((secondRandom->mValue >> 0x10) * 0xf0) >> 0x10);
            work->mState = work->mState + 1;
            break;
        case COLUMN_SPRITE_DELAY:
            work->mTimer = work->mTimer - 1;
            if (work->mTimer >= 0) {
                return;
            }
            work->mPictures[work->mIndex] = CreatePicture(PICTURE_KIND_SUB, &gInfoPagesPictures[5], -1, 0xb, 0);
            PlacePicture(work->mPictures[work->mIndex], (s16) GetColumnSpriteX(work), 0x60, 1);
            RandomizePictureAnimTime(work->mPictures[work->mIndex]);
            work->mState = work->mState + 1;
            break;
        case COLUMN_SPRITE_PLAYING:
            if (IsPictureAnimFinished(work->mPictures[work->mIndex]) != TRUE) {
                return;
            }
            waitRandom = GetRandomState();
            waitRandom->mValue = waitRandom->mMultiplier * waitRandom->mValue + waitRandom->mIncrement;
            work->mTimer = (u16) ((u32) ((waitRandom->mValue >> 0x10) * 0xf0) >> 0x10);
            work->mState = work->mState + 1;
            break;
        case COLUMN_SPRITE_PAUSE:
            work->mTimer = work->mTimer - 1;
            if (work->mTimer >= 0) {
                return;
            }
            SetPictureAnim(work->mPictures[work->mIndex], 0xb);
            work->mState = work->mState - 1;
            break;
    }
}

s32 GetColumnSpriteX(struct ResultEffectWork *work) {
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
