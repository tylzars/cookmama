#include "steps/sandwich.h"
#include "file_path_and_open_close_commands.h"
#include "animation_controller_frame_playback.h"
#include "system/main.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "graphics/picture.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "graphics/text.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "widgets/piece_counter.h"
#include "system/touch.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "widgets/yaji.h"
#include "widgets/button.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "steps/melt_butter.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "registers.h"

// [0] ksp02
// [1] sp10
// [2] main font
// [3] font
struct PictureFiles gSandwichFiles[4];

void SandwichInit(void) {
    struct SceneTask *task;
    s32 i;

    task = GetCurrentTask();
    for (i = 0; i < 0x16; i++) {
        gSandwichPictures.mLayerPictures[i] = NULL;
    }
    SandwichLoadScreen();
    SandwichLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    RequestNextScene(NULL);
    AddTask(SandwichStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = SandwichExit;
    SetDisplaysOn(1);
}

void SandwichExit(void) {
    s32 i;
    struct PictureFiles *files;
    s32 j;
    struct CookingState *cooking;
    struct PictureFiles *releasedFiles;

    cooking = GetCooking();
    DeleteAllTexts();
    if (cooking->mCookMode == COOK_MODE_RECIPE) {
        FreePicturesOfKind(PICTURE_KIND_SUB);
        FreePicturesWithoutFlags(0x2000);
        releasedFiles = gSandwichFiles;
        i = 0;
        do {
            if (i != 1) {
                ReleasePictureFiles(releasedFiles);
            }
            i++;
            releasedFiles++;
        } while (i < 4);
        cooking->mExitCallback = SandwichReleaseFixings;
        return;
    }
    FreeAllPictures();
    files = gSandwichFiles;
    j = 0;
    do {
        ReleasePictureFiles(files);
        j++;
        files++;
    } while (j < 4);
}

s32 SandwichLoadScreen(void) {
    s32 powerControl;
    struct BackgroundFileNames backgrounds[1] = {
        {{3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
         0,
         0,
         1},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&backgrounds[0], NULL);
    LoadCookUBackgrounds();
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    powerControl = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = powerControl;
    return powerControl;
}

void SandwichLoad(void) {
    struct PictureFileNames fileNames[4] = {
        {{0, 0, "data/com/obj/MG_b_ksp02.NCBR", "data/com/obj/MG_b_ksp02.NCER", 0, "data/com/obj/MG_b_ksp02.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG067_sp10*.NCBR", "data/tonaki/obj/MG067_sp10.NCER", 0,
          "data/tonaki/obj/MG067_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    LoadPictureFiles(&fileNames[0], &gSandwichFiles[0]);
    LoadPictureFiles(&fileNames[1], &gSandwichFiles[1]);
    LoadPictureFiles(&fileNames[2], &gSandwichFiles[2]);
    LoadPictureFiles(&fileNames[3], &gSandwichFiles[3]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void SandwichStart(void) {
    struct SandwichWork *work;
    s32 i;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mLandedFrames = 0;
    work->mLayerCount = 1;
    work->mStackHeight = 0;
    work->mThickLayerCount = 0;
    work->mDroppingCount = 0;
    for (i = 0; i < SANDWICH_MAX_LAYERS; i++) {
        work->mLayerKinds[i] = -1;
    }
    SandwichPrintTitle();
    SandwichCreatePictures();
    work->mUpdateCallback = SandwichWaitStart;
}

void SandwichWaitStart(void) {
    s32 i;
    void (**updateSlot)();
    s32 y;

    updateSlot = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    i = 0;
    y = 0x10;
    do {
        ShowKeptButton(i, &gSandwichFiles[1], 0xf0, y, i);
        i++;
        y += 0x20;
    } while (i < 6);
    ShowKeptButton(6, &gSandwichFiles[1], 0x10, 0x10, 6);
    *updateSlot = SandwichPlay;
}

s32 SandwichPrintTitle(void) {
    return PrintStepTitle((u8 *) &gSandwichFiles[3]);
}

void SandwichCreatePictures(void) {
    struct Picture *base;
    s32 i;
    struct Picture *firstLayer;
    struct Picture *finishButton;

    GetCurrentTask();
    base = CreatePicture(PICTURE_KIND_3D_CELL, &gSandwichFiles[0], 0, -1, 0);
    gSandwichPictures.mPlatePicture = base;
    PlacePicture(base, 0x80, 0x60, 0x18);
    for (i = 1; i < SANDWICH_MAX_LAYERS; i++) {
        gSandwichPictures.mLayerPictures[i] = CreatePicture(PICTURE_KIND_3D_CELL, &gSandwichFiles[1], 7, -1, 0x2000);
        PlacePicture(gSandwichPictures.mLayerPictures[i], -0x64, 0x10, 0x17);
    }
    firstLayer = CreatePicture(PICTURE_KIND_3D_CELL, &gSandwichFiles[1], 0xc, -1, 0x2000);
    gSandwichPictures.mLayerPictures[0] = firstLayer;
    PlacePicture(firstLayer, 0x80, 0x60, 0x17);
    finishButton = CreatePicture(PICTURE_KIND_3D_CELL, &gSandwichFiles[1], 0xd, -1, 0);
    gSandwichPictures.mFinishPicture = finishButton;
    PlacePicture(finishButton, 0x1e, 0xa0, 0x17);
}

void SandwichPlay(void) {
    struct SandwichWork *work;
    s32 flags;
    s32 button;
    s32 layerCount;
    s32 buttonSlot;
    s32 buttonY;
    s32 kind;
    s32 unused;
    s32 thickStartY;
    s32 otherStartY;
    s32 thickButton;
    struct RandomState *random;
    s32 layer;
    s32 thickLayer;
    struct SandwichDropWork *drop;
    s32 thickness;
    s32 thickCount;
    s32 i;

    work = GetCurrentTask();
    GetTouch();
    if (IsPicturePressed(gSandwichPictures.mFinishPicture, 0) != 0) {
        PlaySoundEffect(1);
        SetPictureCell(gSandwichPictures.mFinishPicture, 0xe);
        RecordStepResultWrapper(work->mLayerCount >= 2 ? STEP_RESULT_GOOD : STEP_RESULT_POOR);
        work->mUpdateCallback = SandwichWaitEnd;
        return;
    }
    flags = work->mFlags;
    if ((flags & SANDWICH_FLAG_LANDED) != 0) {
        if (work->mLayerCount < SANDWICH_MAX_LAYERS) {
            work->mFlags = flags & (0xffff & ~SANDWICH_FLAG_LANDED);
        } else {
            work->mLandedFrames = work->mLandedFrames + 1;
            if (work->mLandedFrames >= 0x1e) {
                work->mFlags = work->mFlags & (0xffff & ~SANDWICH_FLAG_LANDED);
                work->mLandedFrames = 0;
            }
        }
    }
    button = GetAndClosePressedButton();
    if (button == SANDWICH_BUTTON_REMOVE && work->mDroppingCount == 0 && (work->mFlags & SANDWICH_FLAG_LANDED) == 0) {
        layerCount = work->mLayerCount;
        if (layerCount == 0) {
            PlaySoundEffect(4);
            return;
        }
        if (layerCount >= SANDWICH_MAX_LAYERS) {
            buttonSlot = 0;
            buttonY = 0x10;
            do {
                ShowKeptButton(buttonSlot, &gSandwichFiles[1], 0xf0, buttonY, buttonSlot);
                buttonSlot++;
                buttonY += 0x20;
            } while (buttonSlot < 5);
            if (work->mThickLayerCount < SANDWICH_MAX_THICK) {
                ShowKeptButton(5, &gSandwichFiles[1], 0xf0, 0xb0, 5);
            }
        }
        work->mLayerCount = work->mLayerCount - 1;
        gSandwichPictures.mLayerPictures[work->mLayerCount]->mX = -0x64;
        if (work->mLayerKinds[work->mLayerCount] == SANDWICH_KIND_THICK) {
            if (work->mThickLayerCount >= SANDWICH_MAX_THICK) {
                ShowKeptButton(5, &gSandwichFiles[1], 0xf0, 0xb0, 5);
            }
            work->mThickLayerCount = work->mThickLayerCount - 1;
        }
        PlaySoundEffect(0x15);
        work->mStackHeight =
            work->mStackHeight - (work->mLayerKinds[work->mLayerCount] != SANDWICH_KIND_THICK ? 3 : 0xa);
        return;
    }
    if (work->mLayerCount >= SANDWICH_MAX_LAYERS) {
        return;
    }
    kind = 0;
    unused = 0xa;
    thickStartY = 0;
    otherStartY = 0;
    thickButton = 5;
    do {
        if (button == kind) {
            PlaySoundEffect(0x19);
            SetPictureCell(gSandwichPictures.mLayerPictures[work->mLayerCount], kind + 7);
            if (kind != SANDWICH_KIND_THICK) {
                random = GetRandomState();
                random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                layer = work->mLayerCount;
                PlacePicture(gSandwichPictures.mLayerPictures[layer],
                             (s16) ((u16) ((u32) ((random->mValue >> 0x10) * 0xa) >> 0x10) + 0x7b), otherStartY,
                             (s16) (0x17 - layer));
            } else {
                thickLayer = work->mLayerCount;
                PlacePicture(gSandwichPictures.mLayerPictures[thickLayer], 0x80, thickStartY,
                             (s16) (0x17 - thickLayer));
            }
            drop = (struct SandwichDropWork *) AddTask(AdvanceSandwichDrop, 0x15);
            thickness = kind != SANDWICH_KIND_THICK ? 3 : 0xa;
            drop->mTargetY = 0x60 - work->mStackHeight - thickness;
            drop->mLayerIndex = work->mLayerCount;
            drop->mDroppingCount = &work->mDroppingCount;
            drop->mFlags = &work->mFlags;
            work->mDroppingCount = work->mDroppingCount + 1;
            work->mStackHeight = work->mStackHeight + thickness;
            work->mLayerKinds[work->mLayerCount] = kind;
            work->mLayerCount = work->mLayerCount + 1;
            if (kind == SANDWICH_KIND_THICK && (thickCount = work->mThickLayerCount) < SANDWICH_MAX_THICK) {
                work->mThickLayerCount = thickCount + 1;
                if (work->mThickLayerCount >= SANDWICH_MAX_THICK) {
                    CloseButton(thickButton);
                }
            }
        }
        kind++;
    } while (kind < 6);
    if (work->mLayerCount < SANDWICH_MAX_LAYERS) {
        return;
    }
    for (i = 0; i < 6; i++) {
        if (i != SANDWICH_KIND_THICK || work->mThickLayerCount < SANDWICH_MAX_THICK) {
            CloseButton(i);
        }
    }
}

struct SandwichPictures gSandwichPictures;

void AdvanceSandwichDrop(void) {
    struct SandwichDropWork *drop;
    struct Picture *layer;
    s16 *droppingCount;
    s32 *flags;

    drop = GetCurrentTask();
    layer = gSandwichPictures.mLayerPictures[drop->mLayerIndex];
    layer->mY = layer->mY + 3;
    if (gSandwichPictures.mLayerPictures[drop->mLayerIndex]->mY < drop->mTargetY) {
        return;
    }
    droppingCount = drop->mDroppingCount;
    *droppingCount = *droppingCount - 1;
    flags = drop->mFlags;
    *flags = *flags | SANDWICH_FLAG_LANDED;
    gSandwichPictures.mLayerPictures[drop->mLayerIndex]->mY = drop->mTargetY;
    drop->mRemoveRequested = TRUE;
}

void SandwichWaitEnd(void) {
    struct SandwichWork *task;

    task = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    task->mRemoveRequested = TRUE;
}

void SandwichReleaseFixings(void) {
    FreePicturesWithFlags(0x2000);
    ReleasePictureFiles(&gSandwichFiles[1]);
}
