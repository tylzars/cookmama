#include "steps/slice.h"
#include "steps/slice_up.h"
#include "file_path_and_open_close_commands.h"
#include "system/task_and_memory_block.h"
#include "menu/step_select.h"
#include "steps/separate_sprouts.h"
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
#include "steps/tenderize.h"
#include "steps/stew.h"
#include "steps/melt_butter.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/peel_egg.h"
#include "system/touch.h"
#include "registers.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "steps/pour_pot.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"

struct SliceLayout gSliceLayouts[3] = {{160, 126, 10, 7}, {145, 126, 8, 5}, {158, 116, 9, 7}};
struct Picture *gSliceSprites[9];

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s32 gSliceUnused;

// 0: Sp10
// 1: Sp00
// 2: MainFont
// 3: Font
struct PictureFiles gSliceFiles[4];

s32 gSliceVariant;
struct Rect gSliceBox;

#define SLICE_TOP_REACHED 4
#define SLICE_BOTTOM_REACHED 8
#define SLICE_COLUMN_TOUCHED 0x40

void SliceInit(void) {
    struct SceneTask *task;
    s32 variant;

    task = GetCurrentTask();
    variant = GetCooking()->mStepVariant;
    if (variant >= 3) {
        variant = 2;
    }
    gSliceVariant = variant;
    SliceLoadScreen();
    SliceLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    RequestNextScene(NULL);
    AddTask(SliceStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = SliceExit;
    SetDisplaysOn(TRUE);
}

void SliceExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 9; i++) {
        gSliceSprites[i] = NULL;
    }
    SliceRelease();
}

s32 SliceLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_a00b.NCGR", 0, "data/com/bg/MG_bg01_a00b.NSCR"}, 0, 1, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 8, "data/com/bg/MG_bg01_a00b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                     (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void SliceLoad(void) {
    struct PictureFileNames pictureNames[4] = {
        {{1, "data/tonaki/obj/MG020_sp10.NCGR", 0, "data/tonaki/obj/MG020_sp10.NCER", "data/tonaki/obj/MG020_sp10.NANR",
          "data/tonaki/obj/MG020_sp10.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG014_sp00.NCBR", "data/tonaki/obj/MG014_sp00.NCER", "data/tonaki/obj/MG014_sp00.NANR",
          "data/tonaki/obj/MG014_sp00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    SetPictureFileNumber(&pictureNames[0], 0x18, gSliceVariant + 0xa);
    LoadPictureFiles(&pictureNames[1], &gSliceFiles[1]);
    LoadPictureFiles(&pictureNames[2], &gSliceFiles[2]);
    LoadPictureFiles(&pictureNames[3], &gSliceFiles[3]);
    LoadPictureFiles(&pictureNames[0], &gSliceFiles[0]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void SliceRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gSliceFiles[0];
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void SliceStart(void) {
    struct SliceWork *work;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mCutCount = 0;
    SlicePrintTitle();
    SliceCreatePictures();
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount((s16) (gSliceLayouts[gSliceVariant].mCutCount * 0x3c));
    work->mUpdateCallback = SliceWaitStart;
}

void SliceWaitStart(void) {
    struct SliceWork *work;

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    work->mUpdateCallback = SlicePlay;
}

s32 SlicePrintTitle(void) {
    return PrintStepTitle(&gSliceFiles[3]);
}

void SliceCreatePictures(void) {
    struct Picture *firstSprite;
    struct Picture *secondSprite;
    s32 i;
    struct Picture *guide;
    u32 windows;

    firstSprite = CreatePicture(PICTURE_KIND_MAIN, &gSliceFiles[0], 7, -1, 0);
    gSliceSprites[8] = firstSprite;
    PlacePicture(firstSprite, 0x82, 0x60, 0);
    SetPictureWindowMode(gSliceSprites[8]);
    secondSprite = CreatePicture(PICTURE_KIND_MAIN, &gSliceFiles[0], 6, -1, 0);
    gSliceSprites[7] = secondSprite;
    PlacePicture(secondSprite, 0x82, 0x60, 2);
    for (i = 0; i < 7; i++) {
        gSliceSprites[i] = CreatePicture(PICTURE_KIND_3D_CELL, &gSliceFiles[1], -1, 0, 0);
        PlacePicture(gSliceSprites[i], -0x32, 0x60, 1);
    }
    PlacePicture(gSliceSprites[0], gSliceLayouts[gSliceVariant].mX, gSliceLayouts[gSliceVariant].mY, 1);
    guide = gSliceSprites[0];
    gSliceBox.mTop = guide->mY - 0x20;
    gSliceBox.mBottom = guide->mY + 0x20;
    gSliceBox.mLeft = guide->mX - 8;
    gSliceBox.mRight = guide->mX + 8;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_WINDOWS_MASK) | DISPLAY_WINDOW_OBJ;
    windows = (reg_G2_WINOUT & ~0x3f00) | 0x1700;
    reg_G2_WINOUT = windows | 0x2000;
    windows = (reg_G2_WINOUT & ~0x3f) | 0xd;
    reg_G2_WINOUT = windows | 0x20;
}

void SlicePlay(void) {
    struct SliceWork *work;
    struct TouchState *touch;
    s32 x;
    s32 topEdge;
    s32 touchY;
    s32 bottomEdge;
    s32 lowY;
    s32 flags;
    struct SliceGuideWork *task;
    s32 nextIndex;
    s32 topFlags;
    s32 bottomFlags;

    work = GetCurrentTask();
    touch = GetTouch();
    if (GetClockState() == CLOCK_TIME_UP) {
        RecordStepResultWrapper(STEP_RESULT_POOR);
        SetClockState(CLOCK_STOPPED);
        work->mUpdateCallback = SliceWaitEnd;
        return;
    }
    if (touch->mTouch == 1) {
        x = touch->mX;
        if (gSliceBox.mLeft <= x && x <= gSliceBox.mRight) {
            topEdge = gSliceBox.mTop + 0xa;
            touchY = touch->mY;
            if (touchY < topEdge) {
                work->mFlags = work->mFlags | SLICE_TOP_REACHED;
            }
            bottomEdge = gSliceBox.mBottom - 0xa;
            lowY = touch->mY;
            if (lowY > bottomEdge) {
                work->mFlags = work->mFlags | SLICE_BOTTOM_REACHED;
            }
            work->mFlags = work->mFlags | SLICE_COLUMN_TOUCHED;
            flags = work->mFlags;
            if ((flags & SLICE_TOP_REACHED) == 0) {
                return;
            }
            if ((flags & SLICE_BOTTOM_REACHED) == 0) {
                return;
            }
            PlaySoundEffect(0x57);
            SetPictureAnim(gSliceSprites[work->mCutCount], 5);
            work->mFlags = work->mFlags & (0xffff & ~(SLICE_TOP_REACHED | SLICE_BOTTOM_REACHED | SLICE_COLUMN_TOUCHED));
            task = (struct SliceGuideWork *) AddTask(SliceRecreateGuide, 0x15);
            task->mGuideIndex = work->mCutCount;
            task->mStateFrames = 0;
            work->mCutCount = work->mCutCount + 1;
            nextIndex = work->mCutCount;
            if (nextIndex >= gSliceLayouts[gSliceVariant].mCutCount) {
                RecordStepResultWrapper(STEP_RESULT_GOOD);
                work->mUpdateCallback = SliceWaitEnd;
                return;
            }
            PlacePicture(gSliceSprites[nextIndex],
                         (s16) (gSliceLayouts[gSliceVariant].mX - nextIndex * gSliceLayouts[gSliceVariant].mSpacing),
                         gSliceLayouts[gSliceVariant].mY, 1);
            gSliceBox.mTop = gSliceSprites[work->mCutCount]->mY - 0x20;
            gSliceBox.mBottom = gSliceSprites[work->mCutCount]->mY + 0x20;
            gSliceBox.mLeft = gSliceSprites[work->mCutCount]->mX - 8;
            gSliceBox.mRight = gSliceSprites[work->mCutCount]->mX + 8;
            return;
        }
    }
    topFlags = work->mFlags;
    if ((topFlags & SLICE_TOP_REACHED) != 0) {
        work->mFlags = topFlags & (0xffff & ~SLICE_TOP_REACHED);
    }
    bottomFlags = work->mFlags;
    if ((bottomFlags & SLICE_BOTTOM_REACHED) != 0) {
        work->mFlags = bottomFlags & (0xffff & ~SLICE_BOTTOM_REACHED);
    }
}

#define BUBBLE_SHOWN 4
#define BUBBLE_HIDING 8
#define BUBBLE_HAS_TEXT 0x10
#define BUBBLE_CLOSED 0x40

#define COOK_U_HAS_CLOCK 1
#define COOK_U_HAS_BUBBLE 2

void SliceRecreateGuide(void) {
    struct SliceGuideWork *work;
    s32 index;
    struct Picture *sprite;
    s32 x;
    s16 y;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStateFrames < 0x19) {
        return;
    }
    work->mStateFrames = 0;
    index = work->mGuideIndex;
    sprite = gSliceSprites[index];
    x = sprite->mX;
    y = sprite->mY - 3;
    FreePictureAndClearPointer(&(gSliceSprites)[index]);
    gSliceSprites[work->mGuideIndex] = CreatePicture(PICTURE_KIND_MAIN, &gSliceFiles[0], 0, -1, 0);
    PlacePicture(gSliceSprites[work->mGuideIndex], x, y, 1);
    work->mRemoveRequested = TRUE;
}

void SliceWaitEnd(void) {
    struct SliceWork *work;

    work = GetCurrentTask();
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}
