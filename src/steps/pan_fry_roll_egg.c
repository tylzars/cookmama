#include "steps/pan_fry_roll_egg.h"
#include "system/keys.h"
#include "steps/tenderize.h"
#include "steps/stew.h"
#include "file_path_and_open_close_commands.h"
#include "system/task_and_memory_block.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "cooking/cooking_state_and_save_data.h"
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
#include "steps/pan_fry.h"
#include "widgets/caption_and_heat_knob.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "system/touch.h"
#include "registers.h"
#include "wireless/wireless_session.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "steps/melt_butter.h"
#include "widgets/piece_counter.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "widgets/yaji.h"
#include "widgets/button.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "system/microphone.h"
#include "cooking/stage_message.h"

s16 gPanFryRollEggNoteCells[6] = {0xb, 0xc, 0xd, 0x10, 0x11, 0};
struct PanFryRollEggGrabRect gPanFryRollEggGrabRect = {0x60, -1, 0xa0, 0x27};
s16 gPanFryRollEggGrabOffsets[4] = {0x24, 0x1c, 0x10, 8};

struct PanFryRollEggNote gPanFryRollEggNotes[20] = {
    {PAN_FRY_ROLL_EGG_NOTE_ADD_EGG, 200, 0x1000},
    {PAN_FRY_ROLL_EGG_NOTE_ROLL, 200, 0x2000},
    {PAN_FRY_ROLL_EGG_NOTE_ROLL, 200, 0x2000},
    {PAN_FRY_ROLL_EGG_NOTE_HEAT_ONE, 200, 0x1000},
    {PAN_FRY_ROLL_EGG_NOTE_ROLL, 200, 0x2000},
    {PAN_FRY_ROLL_EGG_NOTE_HEAT_TWO, 200, 0x1000},
    {PAN_FRY_ROLL_EGG_NOTE_ROLL, 200, 0x2000},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
};

// 0: Ksp
// 1: Sp10
// 2: Sp00
// 3: Up
// 4: MainFont
// 5: Font
struct PictureFiles gPanFryRollEggFiles[6];

s16 gPanFryRollEggNoteStates[20];
struct PanFryRollEggPictures gPanFryRollEggPictures;

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s32 gPanFryRollEggUnused[8];

s32 gPanFryRollEggDragFrames;

void PanFryRollEggInit(void) {
    struct SceneTask *task;

    task = GetCurrentTask();
    PanFryRollEggLoadScreen();
    PanFryRollEggLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    RequestNextScene(NULL);
    AddTask(PanFryRollEggStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = PanFryRollEggExit;
    SetDisplaysOn(1);
}

void PanFryRollEggExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x43; i++) {
        gPanFryRollEggPictures.mPictures[i] = NULL;
    }
    ReleaseCaption();
    PanFryRollEggRelease();
}

s32 PanFryRollEggLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_b00b.NCGR", 0, "data/com/bg/MG_bg02_b00b.NSCR"}, 0, 1, 5},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 8, "data/com/bg/MG_bg02_b00b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                     (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void PanFryRollEggLoad(void) {
    struct PictureFileNames names[6] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG023_sp10.NCBR", "data/tonaki/obj/MG023_sp10.NCER", "data/tonaki/obj/MG023_sp10.NANR",
          "data/tonaki/obj/MG023_sp10.NCLR", 0, 20992, 512}},
        {{0, 0, "data/tonaki/obj/MG021_sp00.NCBR", "data/tonaki/obj/MG021_sp00.NCER", "data/tonaki/obj/MG021_sp00.NANR",
          "data/tonaki/obj/MG021_sp00.NCLR", 0, 20992, 512}},
        {{2, "data/tonaki/obj/MG001_up00*.NCGR", 0, "data/tonaki/obj/MG001_up00.NCER",
          "data/tonaki/obj/MG001_up00.NANR", "data/tonaki/obj/MG001_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    LoadPictureFiles(&names[0], &gPanFryRollEggFiles[0]);
    LoadPictureFiles(&names[1], &gPanFryRollEggFiles[1]);
    LoadPictureFiles(&names[2], &gPanFryRollEggFiles[2]);
    LoadPictureFiles(&names[4], &gPanFryRollEggFiles[4]);
    LoadPictureFiles(&names[5], &gPanFryRollEggFiles[5]);
    LoadPictureFiles(&names[3], &gPanFryRollEggFiles[3]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void PanFryRollEggRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gPanFryRollEggFiles[0];
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 6);
}

void PanFryRollEggStart(void) {
    struct PanFryRollEggStartWork *work;
    s32 zero;
    s32 i;

    work = GetCurrentTask();
    PanFryRollEggPrintTitleAndPictures();
    PanFryRollEggCreatePictures();
    CreateCaption(&gPanFryRollEggFiles[0], &gPanFryRollEggFiles[5]);
    zero = 0;
    work->mFlags = zero;
    work->mNoteFrames = zero;
    work->mHeatLevel = HEAT_KNOB_LEFT;
    work->mTargetHeatLevel = work->mHeatLevel;
    work->mSpawnedCount = zero;
    work->mNoteCount = 7;
    work->mFirstNoteIndex = zero;
    work->mSpeed = 1;
    for (i = 0; i < 0x14; i++) {
        gPanFryRollEggNoteStates[i] = 0;
    }
    work->mUpdateCallback = PanFryRollEggWaitStart;
}

void PanFryRollEggWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    PlaySoundEffect(0x35);
    *updateCallback = PanFryRollEggPlay;
}

void PanFryRollEggPrintTitleAndPictures(void) {
    void *cookFiles;
    struct Picture *backPicture;
    struct Picture *frontPicture;
    struct Picture *markPicture;
    struct Picture *judgePicture;

    cookFiles = GetCookUFiles();
    PrintStepTitle(&gPanFryRollEggFiles[5]);
    backPicture = CreatePicture(PICTURE_KIND_SUB, &gPanFryRollEggFiles[3], 0, -1, 0);
    gPanFryRollEggPictures.mPictures[0x2c] = backPicture;
    PlacePicture(backPicture, 0x80, 0x60, 2);
    frontPicture = CreatePicture(PICTURE_KIND_SUB, &gPanFryRollEggFiles[3], 1, -1, 0);
    gPanFryRollEggPictures.mPictures[0x2d] = frontPicture;
    PlacePicture(frontPicture, 0x80, 0x60, 0);
    markPicture = CreatePicture(PICTURE_KIND_SUB, &gPanFryRollEggFiles[3], -1, 0, 0);
    gPanFryRollEggPictures.mPictures[3] = markPicture;
    PlacePicture(markPicture, 0x28, 0x91, 0);
    judgePicture = CreatePicture(PICTURE_KIND_SUB, cookFiles, 0x11, -1, 0);
    gPanFryRollEggPictures.mPictures[2] = judgePicture;
    PlacePicture(judgePicture, 0x14, 0xa8, 0);
}

void PanFryRollEggCreatePictures(void) {
    struct Picture *eggPicture;
    struct Picture *panBackPicture;
    struct Picture *panFrontPicture;
    s32 i;
    s32 slot;
    struct Picture *dropPicture;
    struct Picture *eggForPriority;
    struct Picture *trackPicture;
    struct Picture *knobPicture;
    struct Picture *wrongHeatPicture;
    struct Picture *heatLowerLeft;
    struct Picture *heatLowerRight;
    struct Picture *heatOuterLeft;
    struct Picture *heatOuterRight;
    struct Picture *heatUpperLeft;
    struct Picture *heatUpperRight;
    struct Picture *heatMiddleLeft;
    struct Picture *heatMiddleRight;

    eggPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggFiles[1], 1, -1, PICTURE_SCALED);
    gPanFryRollEggPictures.mPictures[0] = eggPicture;
    PlacePicture(eggPicture, 0x80, -0x32, 3);
    gPanFryRollEggPictures.mPictures[0]->mScaleX = 0x800;
    panBackPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggFiles[2], 6, -1, 0);
    gPanFryRollEggPictures.mPictures[0x34] = panBackPicture;
    PlacePicture(panBackPicture, 0x81, 0x47, 0xa);
    panFrontPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggFiles[2], 7, -1, 0);
    gPanFryRollEggPictures.mPictures[1] = panFrontPicture;
    PlacePicture(panFrontPicture, 0x81, 0x47, 9);
    for (i = 0; i < 6; i++) {
        slot = i + 0x2e;
        gPanFryRollEggPictures.mPictures[slot] = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggFiles[0], -1, 6, 0);
        PlacePicture(gPanFryRollEggPictures.mPictures[slot], -0x32, 0x47, 1);
    }
    dropPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggFiles[2], 3, -1, 0);
    eggForPriority = gPanFryRollEggPictures.mPictures[0];
    gPanFryRollEggPictures.mPictures[0x40] = dropPicture;
    PlacePicture(dropPicture, 0x80, -0x32, (s16) (eggForPriority->mPriority - 1));
    trackPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggFiles[0], 1, -1, 0);
    gPanFryRollEggPictures.mPictures[0x3e] = trackPicture;
    PlacePicture(trackPicture, 0xb4, 0xb3, 3);
    knobPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggFiles[0], 0, -1, 0);
    gPanFryRollEggPictures.mPictures[0x3f] = knobPicture;
    PlacePicture(knobPicture, 0x98, 0xb4, 2);
    wrongHeatPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggFiles[0], 9, -1, 0);
    gPanFryRollEggPictures.mPictures[0x42] = wrongHeatPicture;
    PlacePicture(wrongHeatPicture, -0x32, 0x9f, 1);
    heatLowerLeft = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggFiles[0], -1, 8, PICTURE_FLIP_X);
    gPanFryRollEggPictures.mPictures[0x35] = heatLowerLeft;
    PlacePicture(heatLowerLeft, 0x74, 0x77, 2);
    heatLowerRight = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggFiles[0], -1, 8, 0);
    gPanFryRollEggPictures.mPictures[0x36] = heatLowerRight;
    PlacePicture(heatLowerRight, 0x8e, 0x77, 2);
    heatOuterLeft = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggFiles[0], -1, 0xb, PICTURE_FLIP_X);
    gPanFryRollEggPictures.mPictures[0x37] = heatOuterLeft;
    PlacePicture(heatOuterLeft, 0x60, 0x63, 0xc);
    heatOuterRight = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggFiles[0], -1, 0xb, 0);
    gPanFryRollEggPictures.mPictures[0x38] = heatOuterRight;
    PlacePicture(heatOuterRight, 0xa2, 0x63, 0xc);
    heatUpperLeft = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggFiles[0], -1, 8, PICTURE_FLIP_X);
    gPanFryRollEggPictures.mPictures[0x39] = heatUpperLeft;
    PlacePicture(heatUpperLeft, 0x74, 0x54, 0xc);
    heatUpperRight = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggFiles[0], -1, 0xb, 0);
    gPanFryRollEggPictures.mPictures[0x3a] = heatUpperRight;
    PlacePicture(heatUpperRight, 0x8e, 0x54, 0xc);
    heatMiddleLeft = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggFiles[0], -1, 0xd, PICTURE_FLIP_X);
    gPanFryRollEggPictures.mPictures[0x3b] = heatMiddleLeft;
    PlacePicture(heatMiddleLeft, 0x74, 0x6c, 0xc);
    heatMiddleRight = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggFiles[0], -1, 0xd, 0);
    gPanFryRollEggPictures.mPictures[0x3c] = heatMiddleRight;
    PlacePicture(heatMiddleRight, 0x8e, 0x6c, 0xc);
}

void PanFryRollEggPlay(void) {
    struct PanFryRollEggWork *work;
    s32 step;
    s32 scrollCount;
    s32 isHit;
    s32 heatNoteAtMark;
    s32 justPassed;
    s32 prevHeatLevel;
    struct PanFryRollEggNote *note;
    long barSlot;
    s32 noteIndex;
    s32 flags;
    s32 sizzleCount;
    s32 i;
    s32 slot;
    struct RandomState *random;
    struct RandomState *xRandom;
    s32 stopLevel;
    s32 playLevel;
    struct Picture *dropPicture;
    struct Picture *sourcePicture;
    struct Picture *fallingPicture;
    s32 landedLevel;
    struct Picture *eggPicture;
    u32 eggScale;
    s32 cookFrames;
    s32 spawned;
    s32 spawnedIndex;
    s32 iconSlot;
    struct Picture *iconPicture;
    s32 freeSlot;
    s32 barScale;
    struct Picture *barPicture;
    u32 shiftedScale;
    s32 halfWidth;
    struct Picture *movedBar;
    struct Picture *guidePicture;
    s32 barX;
    s32 kind;
    s32 rollCount;
    struct Picture *newSource;
    struct Picture *passingBar;
    s32 endFlags;

    work = GetCurrentTask();
    GetTouch();
    GetPressedTouch();
    isHit = FALSE;
    prevHeatLevel = work->mHeatLevel;
    {
        char *captions[5] = {"Egg", "Egg", "Egg", "Egg", "Egg"};

        heatNoteAtMark = FALSE;
        flags = work->mFlags;
        justPassed = FALSE;
        if ((flags & PAN_FRY_ROLL_EGG_FLAG_HAS_EGG) != 0) {
            sizzleCount = IsPictureDown(gPanFryRollEggPictures.mPictures[0], isHit) != 0 ? 6 : 2;
            for (i = 0; i < sizzleCount; i++) {
                slot = i + 0x2e;
                if (IsPictureAnimFinished(gPanFryRollEggPictures.mPictures[slot]) != 0) {
                    random = GetRandomState();
                    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                    if ((u16) ((u32) ((random->mValue >> 0x10) * 0xa) >> 0x10) == 0) {
                        SetPictureAnim(gPanFryRollEggPictures.mPictures[slot], 6);
                        xRandom = GetRandomState();
                        xRandom->mValue = xRandom->mMultiplier * xRandom->mValue + xRandom->mIncrement;
                        gPanFryRollEggPictures.mPictures[slot]->mX =
                            (u16) ((u32) ((xRandom->mValue >> 0x10) * 0x50) >> 0x10) + 0x58;
                    }
                }
            }
        }
        if (UpdateHeatKnob(gPanFryRollEggPictures.mPictures, &work->mHeatLevel, prevHeatLevel, 0x35, 0x3e, 0x3f) ==
                TRUE &&
            (work->mFlags & PAN_FRY_ROLL_EGG_FLAG_HAS_EGG) != 0) {
            stopLevel = prevHeatLevel;
            if (stopLevel == HEAT_KNOB_RIGHT) {
                StopSound(0x26);
            } else if (stopLevel == HEAT_KNOB_MIDDLE) {
                StopSound(0x27);
            } else {
                StopSound(0x28);
            }
            playLevel = work->mHeatLevel;
            if (playLevel == HEAT_KNOB_RIGHT) {
                PlaySoundEffect(0x26);
            } else if (playLevel == HEAT_KNOB_MIDDLE) {
                PlaySoundEffect(0x27);
            } else {
                PlaySoundEffect(0x28);
            }
        }
        if ((work->mPressFlags & PAN_FRY_ROLL_EGG_PRESS_ROLL) == 0) {
            PanFryRollEggCheckDrag();
        }
        if ((work->mFlags & PAN_FRY_ROLL_EGG_FLAG_ADD_DUE) != 0 && GetAndClosePressedButton() == 0) {
            work->mPressFlags |= PAN_FRY_ROLL_EGG_PRESS_ADD;
        }
        if ((work->mFlags & PAN_FRY_ROLL_EGG_FLAG_DROPPING) != 0 &&
            IsPictureAnimFinished(gPanFryRollEggPictures.mPictures[0x41]) != 0) {
            dropPicture = gPanFryRollEggPictures.mPictures[0x40];
            if (dropPicture->mY < 0) {
                sourcePicture = gPanFryRollEggPictures.mPictures[0x41];
                PlacePicture(dropPicture, (s16) (sourcePicture->mX - 0x14), sourcePicture->mY,
                             (s16) (gPanFryRollEggPictures.mPictures[0]->mPriority - 1));
            }
            fallingPicture = gPanFryRollEggPictures.mPictures[0x40];
            fallingPicture->mY = fallingPicture->mY + 4;
            if (gPanFryRollEggPictures.mPictures[0x40]->mY >= 0x37) {
                FreePictureAndClearPointer(&gPanFryRollEggPictures.mPictures[0x41]);
                StopSound(0x35);
                landedLevel = work->mHeatLevel;
                if (landedLevel == HEAT_KNOB_RIGHT) {
                    PlaySoundEffect(0x26);
                } else if (landedLevel == HEAT_KNOB_MIDDLE) {
                    PlaySoundEffect(0x27);
                } else {
                    PlaySoundEffect(0x28);
                }
                gPanFryRollEggPictures.mPictures[0]->mY = 0x37;
                work->mFlags &= (0xffff & ~PAN_FRY_ROLL_EGG_FLAG_DROPPING);
                work->mFlags |= PAN_FRY_ROLL_EGG_FLAG_HAS_EGG;
                gPanFryRollEggPictures.mPictures[0x40]->mY = -0x32;
            }
        }
        if ((work->mFlags & PAN_FRY_ROLL_EGG_FLAG_HAS_EGG) != 0 &&
            (work->mPressFlags & PAN_FRY_ROLL_EGG_PRESS_ROLL) == 0) {
            eggPicture = gPanFryRollEggPictures.mPictures[0];
            eggScale = eggPicture->mScaleX;
            if (eggScale < 0x1000) {
                eggPicture->mScaleX = eggScale + 0xc8;
            } else {
                eggPicture->mScaleX = 0x1000;
            }
            cookFrames = work->mCookFrames;
            if (cookFrames < 0x64) {
                work->mCookFrames = cookFrames + 1;
                if (work->mCookFrames == 0x32) {
                    SetPictureCell(gPanFryRollEggPictures.mPictures[0], 2);
                }
                if (work->mCookFrames == 0x64) {
                    SetPictureCell(gPanFryRollEggPictures.mPictures[0], 3);
                }
            }
        }
        work->mNoteFrames = work->mNoteFrames + 1;
        spawned = work->mSpawnedCount;
        if (spawned < work->mNoteCount) {
            if (work->mNoteFrames >= gPanFryRollEggNotes[(s16) spawned].mDelay) {
                gPanFryRollEggPictures.mPictures[work->mSpawnedCount + 4] =
                    CreatePicture(PICTURE_KIND_SUB, &gPanFryRollEggFiles[3],
                                  gPanFryRollEggNoteCells[gPanFryRollEggNotes[(s16) spawned].mKind], -1, 0);
                PlacePicture(gPanFryRollEggPictures.mPictures[work->mSpawnedCount + 4], 0xfa, 0xb4, 1);
                gPanFryRollEggPictures.mPictures[work->mSpawnedCount + 0x18] =
                    CreatePicture(PICTURE_KIND_SUB, &gPanFryRollEggFiles[3], 9, -1, PICTURE_SCALED);
                PlacePicture(gPanFryRollEggPictures.mPictures[work->mSpawnedCount + 0x18], 0xfa, 0xb4, 1);
                spawnedIndex = work->mSpawnedCount;
                gPanFryRollEggPictures.mPictures[spawnedIndex + 0x18]->mScaleX =
                    gPanFryRollEggNotes[(s16) spawnedIndex].mLength;
                if (gPanFryRollEggNotes[(s16) work->mSpawnedCount].mKind == PAN_FRY_ROLL_EGG_NOTE_ADD_EGG) {
                    ShowDisabledButton(0, &gPanFryRollEggFiles[2], 0xdc, 0x14, 0);
                }
                work->mSpawnedCount = work->mSpawnedCount + 1;
                work->mNoteFrames = 0;
            }
        }
        scrollCount = GetNoteScrollCount(work->mSpeed, work->mNoteFrames);
        for (step = 0; step < scrollCount; step++) {
            noteIndex = work->mFirstNoteIndex;
            if (noteIndex < work->mSpawnedCount) {
                note = &gPanFryRollEggNotes[noteIndex];
                do {
                    iconSlot = noteIndex + 4;
                    barSlot = noteIndex + 0x18;
                    iconPicture = gPanFryRollEggPictures.mPictures[iconSlot];
                    freeSlot = iconSlot;
                    barScale = gPanFryRollEggPictures.mPictures[barSlot]->mScaleX;
                    iconPicture->mX = iconPicture->mX - 1;
                    barPicture = gPanFryRollEggPictures.mPictures[barSlot];
                    shiftedScale = barScale << 8;
                    halfWidth = shiftedScale >> 0x10;
                    barPicture->mX = barPicture->mX - 1;
                    movedBar = gPanFryRollEggPictures.mPictures[barSlot];
                    if (movedBar->mX - (shiftedScale >> 0x10) - 2 == 0x28) {
                        SetPictureCell(movedBar, 0xa);
                        if (note->mKind == PAN_FRY_ROLL_EGG_NOTE_ADD_EGG) {
                            EnableButton(0);
                            work->mFlags |= PAN_FRY_ROLL_EGG_FLAG_ADD_DUE;
                        }
                        if (note->mKind == PAN_FRY_ROLL_EGG_NOTE_ROLL) {
                            guidePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggFiles[1], 0, 8, 0);
                            gPanFryRollEggPictures.mPictures[0x3d] = guidePicture;
                            PlacePicture(guidePicture, 0x80,
                                         (s16) (gPanFryRollEggPictures.mPictures[0]->mY -
                                                gPanFryRollEggGrabOffsets[work->mRollCount]),
                                         1);
                        }
                    }
                    if (gPanFryRollEggNoteStates[noteIndex] == 0) {
                        barX = gPanFryRollEggPictures.mPictures[barSlot]->mX;
                        if (barX - halfWidth - 2 <= 0x28 && halfWidth + barX >= 0x28) {
                            kind = note->mKind;
                            switch (kind) {
                                case PAN_FRY_ROLL_EGG_NOTE_ROLL:
                                    if ((work->mPressFlags & PAN_FRY_ROLL_EGG_PRESS_ROLL) != 0) {
                                        SetPictureAnim(gPanFryRollEggPictures.mPictures[0], work->mRollCount << 1);
                                        rollCount = work->mRollCount;
                                        if (rollCount < 4) {
                                            work->mRollCount = rollCount + 1;
                                        }
                                        FreePictureAndClearPointer(&gPanFryRollEggPictures.mPictures[0x3d]);
                                        gPanFryRollEggGrabRect.mTop = gPanFryRollEggPictures.mPictures[0]->mY -
                                                                      gPanFryRollEggGrabOffsets[work->mRollCount] -
                                                                      (work->mRollCount + 1) * 0x14;
                                        gPanFryRollEggGrabRect.mBottom = gPanFryRollEggPictures.mPictures[0]->mY -
                                                                         gPanFryRollEggGrabOffsets[work->mRollCount] +
                                                                         (work->mRollCount + 1) * 0x14;
                                        isHit = TRUE;
                                    }
                                    break;
                                case PAN_FRY_ROLL_EGG_NOTE_ADD_EGG:
                                    if ((work->mPressFlags & PAN_FRY_ROLL_EGG_PRESS_ADD) != 0) {
                                        SetPictureCell(gPanFryRollEggPictures.mPictures[0x40], 3);
                                        newSource =
                                            CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryRollEggFiles[2], -1, 1, 0);
                                        gPanFryRollEggPictures.mPictures[0x41] = newSource;
                                        PlacePicture(newSource, 0x94, 0, 1);
                                        ShowCaption((u8 *) captions[GetLanguage()]);
                                        isHit = TRUE;
                                        work->mFlags |= PAN_FRY_ROLL_EGG_FLAG_DROPPING;
                                    }
                                    break;
                                case PAN_FRY_ROLL_EGG_NOTE_HEAT_ZERO:
                                    if (work->mHeatLevel == HEAT_KNOB_RIGHT) {
                                        isHit = TRUE;
                                    }
                                    work->mTargetHeatLevel = HEAT_KNOB_RIGHT;
                                    break;
                                case PAN_FRY_ROLL_EGG_NOTE_HEAT_ONE:
                                    if (work->mHeatLevel == HEAT_KNOB_MIDDLE) {
                                        isHit = TRUE;
                                    }
                                    work->mTargetHeatLevel = HEAT_KNOB_MIDDLE;
                                    break;
                                case PAN_FRY_ROLL_EGG_NOTE_HEAT_TWO:
                                    if (work->mHeatLevel == HEAT_KNOB_LEFT) {
                                        isHit = TRUE;
                                    }
                                    work->mTargetHeatLevel = HEAT_KNOB_LEFT;
                                    break;
                            }
                            if (isHit == TRUE) {
                                gPanFryRollEggNoteStates[noteIndex] = PAN_FRY_ROLL_EGG_NOTE_HIT;
                                SetPictureAnim(gPanFryRollEggPictures.mPictures[2], 1);
                                PlaySoundEffect(8);
                            }
                            if ((u16) note->mKind <= PAN_FRY_ROLL_EGG_NOTE_HEAT_ZERO) {
                                heatNoteAtMark = TRUE;
                            }
                        }
                    }
                    passingBar = gPanFryRollEggPictures.mPictures[barSlot];
                    if (halfWidth + passingBar->mX == 0x28) {
                        SetPictureCell(passingBar, 9);
                        endFlags = work->mFlags;
                        if ((endFlags & PAN_FRY_ROLL_EGG_FLAG_ADD_DUE) != 0) {
                            work->mFlags = endFlags & (0xffff & ~PAN_FRY_ROLL_EGG_FLAG_ADD_DUE);
                        }
                    }
                    if (gPanFryRollEggNoteStates[noteIndex] == 0 &&
                        halfWidth + gPanFryRollEggPictures.mPictures[barSlot]->mX < 0x28) {
                        justPassed = TRUE;
                        gPanFryRollEggNoteStates[noteIndex] = PAN_FRY_ROLL_EGG_NOTE_PASSED;
                        work->mFlags |= PAN_FRY_ROLL_EGG_FLAG_MISTAKE;
                        SetPictureAnim(gPanFryRollEggPictures.mPictures[2], 2);
                        PlaySoundEffect(0xa);
                        if ((u16) (s16) (note->mKind - PAN_FRY_ROLL_EGG_NOTE_ADD_EGG) <=
                            PAN_FRY_ROLL_EGG_NOTE_ROLL - PAN_FRY_ROLL_EGG_NOTE_ADD_EGG) {
                            RecordStepResultWrapper(STEP_RESULT_POOR);
                            work->mUpdateCallback = PanFryRollEggWaitEnd;
                            return;
                        }
                    }
                    if (halfWidth + gPanFryRollEggPictures.mPictures[barSlot]->mX <= -0x50) {
                        FreePictureAndClearPointer(&gPanFryRollEggPictures.mPictures[freeSlot]);
                        FreePictureAndClearPointer(&gPanFryRollEggPictures.mPictures[barSlot]);
                        work->mFirstNoteIndex = work->mFirstNoteIndex + 1;
                        if (work->mFirstNoteIndex >= work->mNoteCount) {
                            RecordStepResultWrapper((work->mFlags & PAN_FRY_ROLL_EGG_FLAG_MISTAKE) != 0
                                                        ? STEP_RESULT_FAIR
                                                        : STEP_RESULT_GOOD);
                            work->mFlags |= PAN_FRY_ROLL_EGG_FLAG_FINISHED;
                            work->mUpdateCallback = PanFryRollEggWaitEnd;
                            return;
                        }
                    }
                    note++;
                    noteIndex++;
                } while (noteIndex < work->mSpawnedCount);
            }
        }
        if (scrollCount <= 0) {
            return;
        }
        if (heatNoteAtMark == 0 && work->mTargetHeatLevel != work->mHeatLevel) {
            work->mFlags |= PAN_FRY_ROLL_EGG_FLAG_MISTAKE;
            if (gPanFryRollEggPictures.mPictures[0x42]->mX == -0x32 && justPassed == 0) {
                StopSound(0xa);
                PlaySoundEffect(0xa);
            }
            gPanFryRollEggPictures.mPictures[0x42]->mX = 0xb4;
        } else {
            gPanFryRollEggPictures.mPictures[0x42]->mX = -0x32;
        }
        work->mPressFlags = 0;
    }
}

void PanFryRollEggCheckDrag(void) {
    s32 isInsideX;
    s32 touchX;
    s32 flags;
    s32 left;
    s32 touchY;
    s32 dragging;
    s32 thresholdY;
    s32 currentY;
    struct PanFryRollEggWork *work;
    struct TouchState *touch;
    struct TouchPoint *press;

    work = GetCurrentTask();
    touch = GetTouch();
    press = GetPressedTouch();
    flags = work->mFlags;
    isInsideX = FALSE;
    if ((flags & PAN_FRY_ROLL_EGG_FLAG_HAS_EGG) == 0) {
        return;
    }
    touchX = touch->mX;
    left = gPanFryRollEggGrabRect.mLeft;
    if (left <= touchX && touchX <= gPanFryRollEggGrabRect.mRight) {
        touchY = touch->mY;
        if (gPanFryRollEggGrabRect.mTop <= touchY && touchY <= gPanFryRollEggGrabRect.mBottom &&
            press->mPressed == TRUE) {
            work->mDragY = press->mY;
            gPanFryRollEggDragFrames = isInsideX;
            work->mFlags = work->mFlags | PAN_FRY_ROLL_EGG_FLAG_DRAGGING;
            return;
        }
    }
    dragging = flags & PAN_FRY_ROLL_EGG_FLAG_DRAGGING;
    if (dragging != 0 && touch->mTouch != 1) {
        work->mFlags = work->mFlags & (0xffff & ~PAN_FRY_ROLL_EGG_FLAG_DRAGGING);
        return;
    }
    if (left <= touchX && touchX <= gPanFryRollEggGrabRect.mRight) {
        isInsideX = TRUE;
    }
    if (dragging != 0 && isInsideX == TRUE && gPanFryRollEggDragFrames == 5) {
        if (work->mRollCount < 4 && touch->mY >= work->mDragY + 0x32) {
            RecordStepResultWrapper(STEP_RESULT_POOR);
            SetPictureAnim(gPanFryRollEggPictures.mPictures[0], (work->mRollCount << 1) + 1);
            work->mUpdateCallback = PanFryRollEggWaitEnd;
            return;
        }
        thresholdY = work->mDragY + 3;
        currentY = touch->mY;
        if (currentY >= thresholdY) {
            PlaySoundEffect(0x22);
            work->mFlags = work->mFlags & (0xffff & ~PAN_FRY_ROLL_EGG_FLAG_DRAGGING);
            work->mPressFlags = work->mPressFlags | PAN_FRY_ROLL_EGG_PRESS_ROLL;
            work->mDragY = touch->mY;
            return;
        }
        gPanFryRollEggDragFrames = 0;
    }
    gPanFryRollEggDragFrames = gPanFryRollEggDragFrames + 1;
}

void PanFryRollEggWaitEnd(void) {
    struct PanFryRollEggWork *work;
    s32 flags;
    s32 i;
    s32 slot;
    struct RandomState *random;
    struct RandomState *xRandom;
    struct Picture *eggPicture;
    s32 eggY;

    work = GetCurrentTask();
    GetPressedTouch();
    flags = work->mFlags;
    if ((flags & 4) == 0) {
        if ((flags & PAN_FRY_ROLL_EGG_FLAG_HAS_EGG) != 0) {
            for (i = 0; i <= 1; i++) {
                slot = i + 0x2e;
                if (IsPictureAnimFinished(gPanFryRollEggPictures.mPictures[slot]) != 0) {
                    random = GetRandomState();
                    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                    if ((u16) ((u32) ((random->mValue >> 0x10) * 0xa) >> 0x10) == 0) {
                        if ((work->mFlags & PAN_FRY_ROLL_EGG_FLAG_FINISHED) != 0) {
                            SetPictureAnim(gPanFryRollEggPictures.mPictures[slot], 6);
                        } else {
                            SetPictureAnim(gPanFryRollEggPictures.mPictures[slot], 7);
                        }
                        xRandom = GetRandomState();
                        xRandom->mValue = xRandom->mMultiplier * xRandom->mValue + xRandom->mIncrement;
                        gPanFryRollEggPictures.mPictures[slot]->mX =
                            (u16) ((u32) ((xRandom->mValue >> 0x10) * 0x50) >> 0x10) + 0x58;
                    }
                }
            }
        }
    } else {
        eggPicture = gPanFryRollEggPictures.mPictures[0];
        eggY = eggPicture->mY;
        if (eggY < 0xfa) {
            eggPicture->mY = eggY + 2;
        }
    }
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}
