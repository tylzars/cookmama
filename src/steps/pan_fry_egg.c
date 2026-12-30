#include "steps/pan_fry_egg.h"
#include "cooking/cooking_state_and_save_data.h"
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
#include "cooking/recipes_and_cooking_progress.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "widgets/yaji.h"
#include "widgets/button.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "steps/tenderize.h"
#include "steps/stew.h"
#include "steps/melt_butter.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/pan_fry.h"
#include "widgets/caption_and_heat_knob.h"
#include "steps/slice.h"
#include "registers.h"

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s16 gPanFryEggUnused[6] = {0};

struct PanFryEggNoteList gPanFryEggNotes[2] = {
    {{{3, 0xc8, 0x1000}, {1, 0xc8, 0x1000}, {0, 0xc8, 0x1000}, {1, 0xc8, 0x1000}, {2, 0xc8, 0x1000},
      {5, 0xc8, 0x2000}, {0, 0xc8, 0x2000}, {6, 0xc8, 0x2000}, {7, 0xc8, 0x800},  {1, 0xc8, 0x1000},
      {7, 0xc8, 0x800},  {0, 0, 0},         {0, 0, 0},         {0, 0, 0},         {0, 0, 0},
      {0, 0, 0},         {0, 0, 0},         {0, 0, 0},         {0, 0, 0},         {0, 0, 0}}},
    {{{3, 0xc8, 0x1000}, {1, 0xc8, 0x1000}, {0, 0xc8, 0x1000}, {4, 0xc8, 0x1000}, {1, 0xc8, 0x1000},
      {5, 0xc8, 0x2000}, {2, 0xc8, 0x1000}, {6, 0xc8, 0x2000}, {7, 0xc8, 0x800},  {1, 0xc8, 0x1000},
      {7, 0xc8, 0x800},  {0, 0, 0},         {0, 0, 0},         {0, 0, 0},         {0, 0, 0},
      {0, 0, 0},         {0, 0, 0},         {0, 0, 0},         {0, 0, 0},         {0, 0, 0}}}};

s16 gPanFryEggNoteCells[8] = {0xb, 0xc, 0xd, 0x10, 0x10, 0x13, 0xf, 0xe};

// [0] ksp00
// [1] sp10
// [2] mg001 sp00
// [3] sp00
// [4] up00
// [5] main font
// [6] font
struct PictureFiles gPanFryEggFiles[7];

s16 gPanFryEggVariant;
struct PanFryEggNoteList *gPanFryEggNoteList;
struct PanFryEggPictures gPanFryEggPictures;
s16 gPanFryEggNoteStates[20];
s32 gPanFryEggTossFrames;
s32 gPanFryEggTossGrabY;

void PanFryEggInit(void) {
    struct SceneTask *task;
    s32 variant;

    task = GetCurrentTask();
    variant = GetCooking()->mStepVariant;
    if (variant >= 2) {
        variant = 1;
    }
    gPanFryEggVariant = variant;
    gPanFryEggNoteList = &gPanFryEggNotes[(s16) variant];
    PanFryEggLoadScreen();
    PanFryEggLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    LoadYaji();
    RequestNextScene(NULL);
    AddTask(PanFryEggStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = PanFryEggExit;
    SetDisplaysOn(1);
}

void PanFryEggExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x44; i++) {
        gPanFryEggPictures.mPictures[i] = NULL;
    }
    ReleaseCaption();
    PanFryEggRelease();
}

s32 PanFryEggLoadScreen(void) {
    s32 powerControl;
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
    powerControl = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = powerControl;
    return powerControl;
}

void PanFryEggLoad(void) {
    struct PictureFileNames fileNames[7] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG021_sp10.NCBR", "data/tonaki/obj/MG021_sp10.NCER", "data/tonaki/obj/MG021_sp10.NANR",
          "data/tonaki/obj/MG021_sp10.NCLR", 0, 20992, 512}},
        {{0, 0, "data/tonaki/obj/MG001_sp00.NCBR", "data/tonaki/obj/MG001_sp00.NCER", "data/tonaki/obj/MG001_sp00.NANR",
          "data/tonaki/obj/MG001_sp00.NCLR", 0, 20992, 512}},
        {{0, 0, "data/tonaki/obj/MG021_sp00.NCBR", "data/tonaki/obj/MG021_sp00.NCER", "data/tonaki/obj/MG021_sp00.NANR",
          "data/tonaki/obj/MG021_sp00.NCLR", 0, 20992, 512}},
        {{2, "data/tonaki/obj/MG001_up00*.NCGR", 0, "data/tonaki/obj/MG001_up00.NCER",
          "data/tonaki/obj/MG001_up00.NANR", "data/tonaki/obj/MG001_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    SetPictureFileNumber(&fileNames[1], 0x18, gPanFryEggVariant + 0xa);
    SetPictureFileNumber(&fileNames[3], 0x18, gPanFryEggVariant);
    LoadPictureFiles(&fileNames[0], &gPanFryEggFiles[0]);
    LoadPictureFiles(&fileNames[1], &gPanFryEggFiles[1]);
    LoadPictureFiles(&fileNames[2], &gPanFryEggFiles[2]);
    LoadPictureFiles(&fileNames[3], &gPanFryEggFiles[3]);
    LoadPictureFiles(&fileNames[5], &gPanFryEggFiles[5]);
    LoadPictureFiles(&fileNames[6], &gPanFryEggFiles[6]);
    LoadPictureFiles(&fileNames[4], &gPanFryEggFiles[4]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void PanFryEggRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gPanFryEggFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 7);
}

void PanFryEggStart(void) {
    struct PanFryEggWork *work;
    s32 i;

    work = GetCurrentTask();
    PanFryEggPrintTitleAndPictures();
    PanFryEggCreatePictures();
    CreateCaption(&gPanFryEggFiles[0], &gPanFryEggFiles[6]);
    work->mFlags = 0;
    work->mNoteFrames = 0;
    work->mPressTimer = 0;
    work->mHeatLevel = HEAT_KNOB_LEFT;
    work->mTargetHeatLevel = work->mHeatLevel;
    work->mSpawnedCount = 0;
    work->mNoteCount = 0xb;
    work->mFirstNoteIndex = 0;
    work->mSpeed = 1;
    for (i = 0; i < 0x14; i++) {
        gPanFryEggNoteStates[i] = 0;
    }
    work->mUpdateCallback = PanFryEggWaitStart;
}

void PanFryEggWaitStart(void) {
    void (**updateSlot)();

    updateSlot = GetCurrentTask();
    if (IsIntroPlaying() == 0) {
        *updateSlot = PanFryEggPlay;
    }
}

void PanFryEggPrintTitleAndPictures(void) {
    void *cookUFiles;
    struct Picture *upper;
    struct Picture *upperFront;
    struct Picture *target;
    struct Picture *judge;

    cookUFiles = GetCookUFiles();
    PrintStepTitle(&gPanFryEggFiles[6]);
    upper = CreatePicture(PICTURE_KIND_SUB, &gPanFryEggFiles[4], 0, -1, 0);
    gPanFryEggPictures.mGaugePicture = upper;
    PlacePicture(upper, 0x80, 0x60, 2);
    upperFront = CreatePicture(PICTURE_KIND_SUB, &gPanFryEggFiles[4], 1, -1, 0);
    gPanFryEggPictures.mGaugeFramePicture = upperFront;
    PlacePicture(upperFront, 0x80, 0x60, 0);
    target = CreatePicture(PICTURE_KIND_SUB, &gPanFryEggFiles[4], -1, 0, 0);
    gPanFryEggPictures.mTargetPicture = target;
    PlacePicture(target, 0x28, 0x91, 0);
    judge = CreatePicture(PICTURE_KIND_SUB, cookUFiles, 0x11, -1, 0);
    gPanFryEggPictures.mJudgePicture = judge;
    PlacePicture(judge, 0x14, 0xa8, 0);
}

void PanFryEggCreatePictures(void) {
    struct Picture *food;
    struct Picture *handle;
    struct Picture *pan;
    struct Picture *dragPicture;
    s32 i;
    s32 priority;
    s32 slot;
    struct Picture *piece;
    struct Picture *foodPicture;
    struct Picture *track;
    struct Picture *knob;
    struct Picture *warning;
    struct Picture *lowerLeft;
    struct Picture *lowerRight;
    struct Picture *outerLeft;
    struct Picture *outerRight;
    struct Picture *upperLeft;
    struct Picture *upperRight;
    struct Picture *middleLeft;
    struct Picture *middleRight;
    struct Picture *tossGuide;

    food = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryEggFiles[1], 1, -1, PICTURE_SCALED);
    gPanFryEggPictures.mPictures[0] = food;
    PlacePicture(food, 0x80, -0x32, 0xd);
    gPanFryEggPictures.mPictures[0]->mScaleX = 0x800;
    handle = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryEggFiles[0], 2, -1, 0);
    gPanFryEggPictures.mHandlePicture = handle;
    PlacePicture(handle, 0x81, 0x47, 0x14);
    pan = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryEggFiles[0], 5, -1, 0);
    gPanFryEggPictures.mPanPicture = pan;
    PlacePicture(pan, 0x80, 0x47, 0x13);
    dragPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryEggFiles[3], -1, 2, PICTURE_ROTATED);
    i = 0;
    gPanFryEggPictures.mDragPicture = dragPicture;
    dragPicture->mX = -0x32;
    priority = 0xb;
    do {
        slot = i + 0x2e;
        gPanFryEggPictures.mPictures[slot] = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryEggFiles[0], -1, 6, 0);
        PlacePicture(gPanFryEggPictures.mPictures[slot], -0x32, 0x47, 0xb);
        i++;
    } while (i < 6);
    piece = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryEggFiles[3], 3, -1, 0);
    foodPicture = gPanFryEggPictures.mPictures[0];
    gPanFryEggPictures.mDropPicture = piece;
    PlacePicture(piece, 0x80, -0x32, (s16) (foodPicture->mPriority - 1));
    track = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryEggFiles[0], 1, -1, 0);
    gPanFryEggPictures.mHeatTrackPicture = track;
    PlacePicture(track, 0xb4, 0xb3, 0xd);
    knob = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryEggFiles[0], 0, -1, 0);
    gPanFryEggPictures.mHeatKnobPicture = knob;
    PlacePicture(knob, 0x98, 0xb4, 0xc);
    warning = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryEggFiles[0], 9, -1, 0);
    gPanFryEggPictures.mWrongHeatPicture = warning;
    PlacePicture(warning, -0x32, 0x9f, 9);
    lowerLeft = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryEggFiles[0], -1, 8, PICTURE_FLIP_X);
    gPanFryEggPictures.mHeatLowerLeft = lowerLeft;
    PlacePicture(lowerLeft, 0x74, 0x77, 2);
    lowerRight = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryEggFiles[0], -1, 8, 0);
    gPanFryEggPictures.mHeatLowerRight = lowerRight;
    PlacePicture(lowerRight, 0x8e, 0x77, 2);
    outerLeft = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryEggFiles[0], -1, 0xb, PICTURE_FLIP_X);
    gPanFryEggPictures.mHeatOuterLeft = outerLeft;
    PlacePicture(outerLeft, 0x60, 0x63, 0x16);
    outerRight = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryEggFiles[0], -1, 0xb, 0);
    gPanFryEggPictures.mHeatOuterRight = outerRight;
    PlacePicture(outerRight, 0xa2, 0x63, 0x16);
    upperLeft = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryEggFiles[0], -1, 8, PICTURE_FLIP_X);
    gPanFryEggPictures.mHeatUpperLeft = upperLeft;
    PlacePicture(upperLeft, 0x74, 0x54, 0x16);
    upperRight = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryEggFiles[0], -1, 0xb, 0);
    gPanFryEggPictures.mHeatUpperRight = upperRight;
    PlacePicture(upperRight, 0x8e, 0x54, 0x16);
    middleLeft = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryEggFiles[0], -1, 0xd, PICTURE_FLIP_X);
    gPanFryEggPictures.mHeatMiddleLeft = middleLeft;
    PlacePicture(middleLeft, 0x74, 0x6c, 0x16);
    middleRight = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryEggFiles[0], -1, 0xd, 0);
    gPanFryEggPictures.mHeatMiddleRight = middleRight;
    PlacePicture(middleRight, 0x8e, 0x6c, 0x16);
    tossGuide = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryEggFiles[2], 0, 0, 0);
    gPanFryEggPictures.mTossGuidePicture = tossGuide;
    tossGuide->mX = -0x32;
}

void PanFryEggPlay(void) {
    struct PanFryEggWork *work;
    s32 step;
    s32 scrollCount;
    s32 note;
    s32 oldHeatLevel;
    s32 isHit;
    s32 sawHeatNote;
    s32 isMissed;
    s32 pressTimer;
    s32 effectCount;
    struct RandomState *random;
    struct RandomState *randomX;
    s32 j;
    s32 effectSlot;
    struct Picture *eggPicture;
    s32 heatLevel;
    s32 flags;
    s32 cookFrames;
    s32 noteIndex;
    s32 spawned;
    s32 iconSlot;
    u32 shiftedScale;
    s32 barSlot;
    s32 scale;
    struct Picture *ingredientPicture;
    struct PanFryEggDropWork *drop;
    s32 halfWidth;

    work = GetCurrentTask();
    GetTouch();
    GetPressedTouch();
    oldHeatLevel = work->mHeatLevel;
    isHit = FALSE;
    sawHeatNote = FALSE;
    isMissed = FALSE;
    {
        char *eggNames[5] = {"Egg", "Egg", "Egg", "Egg", "Egg"};
        char *ingredientNames[5] = {"Ingredients", "Ingredients", "Ingredients", "Ingredients", "Ingredients"};
        char *chickenRiceNames[5] = {"Chicken Rice", "Chicken Rice", "Chicken Rice", "Chicken Rice", "Chicken Rice"};
        pressTimer = work->mPressTimer;
        if (pressTimer > 0) {
            if (pressTimer == 0xf) {
                StopSound(0x29);
            }
            work->mPressTimer = work->mPressTimer - 1;
        }
        if (work->mPressTimer == 0 && IsPicturePressed(gPanFryEggPictures.mPictures[0], 0) != 0) {
            StopSound(0x29);
            PlaySoundEffect(0x29);
            work->mPressTimer = 0x28;
        }
        if ((work->mFlags & PANFRYEGG_FLAG_HAS_FOOD) != 0) {
            effectCount = IsPictureDown(gPanFryEggPictures.mPictures[0], 0) != 0 ? 6 : 2;
            for (j = 0; j < effectCount; j++) {
                effectSlot = j + 0x2e;
                if (IsPictureAnimFinished(gPanFryEggPictures.mPictures[effectSlot]) != 0) {
                    random = GetRandomState();
                    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                    if ((u16) ((u32) ((random->mValue >> 0x10) * 0xa) >> 0x10) == 0) {
                        SetPictureAnim(gPanFryEggPictures.mPictures[effectSlot], 6);
                        randomX = GetRandomState();
                        randomX->mValue = randomX->mMultiplier * randomX->mValue + randomX->mIncrement;
                        gPanFryEggPictures.mPictures[effectSlot]->mX =
                            (u16) ((u32) ((randomX->mValue >> 0x10) * 0x50) >> 0x10) + 0x58;
                    }
                }
            }
        }
        if (UpdateHeatKnob(gPanFryEggPictures.mPictures, &work->mHeatLevel, oldHeatLevel, 0x35, 0x3e, 0x3f) == TRUE &&
            (work->mFlags & PANFRYEGG_FLAG_HAS_FOOD) != 0) {
            if (oldHeatLevel == HEAT_KNOB_RIGHT) {
                StopSound(0x26);
            } else if (oldHeatLevel == HEAT_KNOB_MIDDLE) {
                StopSound(0x27);
            } else {
                StopSound(0x28);
            }
            heatLevel = work->mHeatLevel;
            if (heatLevel == HEAT_KNOB_RIGHT) {
                PlaySoundEffect(0x26);
            } else if (heatLevel == HEAT_KNOB_MIDDLE) {
                PlaySoundEffect(0x27);
            } else {
                PlaySoundEffect(0x28);
            }
        }
        if ((work->mFlags & PANFRYEGG_FLAG_TOSSING) == 0 && gPanFryEggPictures.mPictures[0]->mScaleX == 0x1000) {
            PanFryEggCheckToss();
        }
        if ((work->mFlags & PANFRYEGG_FLAG_DRAGS_ON) != 0) {
            PanFryEggCheckTwoDrags();
        }
        if ((work->mFlags & PANFRYEGG_FLAG_TOSSING) == 0 && IsPicturePressed(gPanFryEggPictures.mPictures[0], 0) != 0) {
            work->mPressFlags |= PANFRYEGG_PRESS_FOOD;
        }
        if ((work->mFlags & PANFRYEGG_FLAG_ADD_DUE) != 0 && GetAndClosePressedButton() == 0) {
            work->mPressFlags |= PANFRYEGG_PRESS_ADD;
        }
        flags = work->mFlags;
        if ((flags & PANFRYEGG_FLAG_HAS_FOOD) != 0 && (flags & PANFRYEGG_FLAG_TOSSING) == 0) {
            if (gPanFryEggPictures.mPictures[0]->mScaleX < 0x1000) {
                gPanFryEggPictures.mPictures[0]->mScaleX += 0xc8;
            }
            if (gPanFryEggPictures.mPictures[0]->mScaleX > 0x1000) {
                gPanFryEggPictures.mPictures[0]->mScaleX = 0x1000;
            }
            cookFrames = work->mCookFrames;
            if (cookFrames < 0xc8) {
                work->mCookFrames = cookFrames + 1;
                if (work->mCookFrames == 0x64) {
                    SetPictureCell(gPanFryEggPictures.mPictures[0], 2);
                }
                if (work->mCookFrames == 0xc8) {
                    SetPictureCell(gPanFryEggPictures.mPictures[0], 3);
                }
            }
        }
        work->mNoteFrames = work->mNoteFrames + 1;
        noteIndex = work->mSpawnedCount;
        if (noteIndex < work->mNoteCount && work->mNoteFrames >= gPanFryEggNoteList->mNotes[(s16) noteIndex].mDelay) {
            gPanFryEggPictures.mPictures[work->mSpawnedCount + 4] =
                CreatePicture(PICTURE_KIND_SUB, &gPanFryEggFiles[4],
                              gPanFryEggNoteCells[gPanFryEggNoteList->mNotes[(s16) noteIndex].mKind], -1, 0);
            PlacePicture(gPanFryEggPictures.mPictures[work->mSpawnedCount + 4], 0xfa, 0xb4, 1);
            gPanFryEggPictures.mPictures[work->mSpawnedCount + 0x18] =
                CreatePicture(PICTURE_KIND_SUB, &gPanFryEggFiles[4], 9, -1, PICTURE_SCALED);
            PlacePicture(gPanFryEggPictures.mPictures[work->mSpawnedCount + 0x18], 0xfa, 0xb4, 1);
            spawned = work->mSpawnedCount;
            gPanFryEggPictures.mPictures[spawned + 0x18]->mScaleX = gPanFryEggNoteList->mNotes[(s16) spawned].mLength;
            if (gPanFryEggNoteList->mNotes[work->mSpawnedCount].mKind == PANFRYEGG_NOTE_ADD_EGG) {
                ShowDisabledButton(0, &gPanFryEggFiles[3], 0xdc, 0x14, 0);
            }
            if (gPanFryEggNoteList->mNotes[work->mSpawnedCount].mKind == PANFRYEGG_NOTE_ADD_INGREDIENT) {
                ShowDisabledButton(0, &gPanFryEggFiles[3], 0xdc, 0x14, 1);
            }
            work->mSpawnedCount = work->mSpawnedCount + 1;
            work->mNoteFrames = 0;
        }
        scrollCount = GetNoteScrollCount(work->mSpeed, work->mNoteFrames);
        for (step = 0; step < scrollCount; step++) {
            for (note = work->mFirstNoteIndex; note < work->mSpawnedCount; note++) {
                iconSlot = note + 4;
                barSlot = note + 0x18;
                scale = gPanFryEggPictures.mPictures[barSlot]->mScaleX;
                gPanFryEggPictures.mPictures[iconSlot]->mX--;
                shiftedScale = scale << 8;
                halfWidth = shiftedScale >> 0x10;
                gPanFryEggPictures.mPictures[barSlot]->mX--;
                if (gPanFryEggPictures.mPictures[barSlot]->mX - (shiftedScale >> 0x10) - 2 == 0x28) {
                    SetPictureCell(gPanFryEggPictures.mPictures[barSlot], 0xa);
                    if ((u16) (s16) (gPanFryEggNoteList->mNotes[note].mKind - PANFRYEGG_NOTE_ADD_EGG) <=
                        PANFRYEGG_NOTE_ADD_INGREDIENT - PANFRYEGG_NOTE_ADD_EGG) {
                        EnableButton(0);
                        work->mFlags |= PANFRYEGG_FLAG_ADD_DUE;
                    }
                    if (gPanFryEggNoteList->mNotes[note].mKind == PANFRYEGG_NOTE_TOSS) {
                        PlacePicture(gPanFryEggPictures.mTossGuidePicture, 0x94, 0x8f, 1);
                    }
                    if (gPanFryEggNoteList->mNotes[note].mKind == PANFRYEGG_NOTE_PRESS_FOOD) {
                        ShowYajiAnim0(0x80, 0x47);
                    }
                }
                if (gPanFryEggNoteStates[note] == 0) {
                    if (gPanFryEggPictures.mPictures[barSlot]->mX - halfWidth - 2 <= 0x28 &&
                        halfWidth + gPanFryEggPictures.mPictures[barSlot]->mX >= 0x28) {
                        switch (gPanFryEggNoteList->mNotes[note].mKind) {
                            case PANFRYEGG_NOTE_PRESS_FOOD:
                                if ((work->mPressFlags & PANFRYEGG_PRESS_FOOD) != 0) {
                                    SetYajiState(YAJI_STATE_HIDE2);
                                    isHit = TRUE;
                                }
                                break;
                            case PANFRYEGG_NOTE_TOSS:
                                if ((work->mFlags & PANFRYEGG_FLAG_TOSSING) != 0) {
                                    SetPictureAnim(gPanFryEggPictures.mPictures[0], 2);
                                    isHit = TRUE;
                                    work->mFlags ^= PANFRYEGG_FLAG_SHORT_TOSS;
                                    gPanFryEggPictures.mTossGuidePicture->mX = -0x32;
                                }
                                break;
                            case PANFRYEGG_NOTE_ADD_EGG:
                                if ((work->mPressFlags & PANFRYEGG_PRESS_ADD) != 0) {
                                    SetPictureCell(gPanFryEggPictures.mDropPicture, 3);
                                    eggPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryEggFiles[3], -1, 1, 0);
                                    gPanFryEggPictures.mDropSourcePicture = eggPicture;
                                    PlacePicture(eggPicture, 0x94, 0, 0xb);
                                    drop = (struct PanFryEggDropWork *) AddTask(AdvancePanFryEggDrop, 0x15);
                                    drop->mFlags = &work->mFlags;
                                    drop->mLandAnimStarted = FALSE;
                                    drop->mHasLandAnim = FALSE;
                                    drop->mHeatLevel = &work->mHeatLevel;
                                    ShowCaption((u8 *) eggNames[GetLanguage()]);
                                    isHit = TRUE;
                                }
                                break;
                            case PANFRYEGG_NOTE_ADD_INGREDIENT:
                                if ((work->mPressFlags & PANFRYEGG_PRESS_ADD) != 0) {
                                    SetPictureCell(gPanFryEggPictures.mDropPicture, 0xd);
                                    ingredientPicture =
                                        CreatePicture(PICTURE_KIND_3D_CELL, &gPanFryEggFiles[3], -1, 1, 0);
                                    gPanFryEggPictures.mDropSourcePicture = ingredientPicture;
                                    PlacePicture(ingredientPicture, 0x94, 0, 0xb);
                                    drop = (struct PanFryEggDropWork *) AddTask(AdvancePanFryEggDrop, 0x15);
                                    drop->mFlags = &work->mFlags;
                                    drop->mLandAnimStarted = FALSE;
                                    drop->mHasLandAnim = TRUE;
                                    if (gPanFryEggVariant == 0) {
                                        ShowCaption((u8 *) ingredientNames[GetLanguage()]);
                                    } else {
                                        ShowCaption((u8 *) chickenRiceNames[GetLanguage()]);
                                    }
                                    isHit = TRUE;
                                }
                                break;
                            case PANFRYEGG_NOTE_DRAG_UP:
                                if ((work->mFlags & PANFRYEGG_FLAG_DRAGS_ON) == 0) {
                                    PlacePicture(gPanFryEggPictures.mDragPicture, gPanFryEggPictures.mPictures[0]->mX,
                                                 (s16) (gPanFryEggPictures.mPictures[0]->mY - 0x1e),
                                                 (s16) (gPanFryEggPictures.mPictures[0]->mPriority - 1));
                                    work->mFlags |= PANFRYEGG_FLAG_DRAGS_ON;
                                }
                                if ((work->mFlags & PANFRYEGG_FLAG_DRAGGED_UP) != 0) {
                                    isHit = TRUE;
                                }
                                break;
                            case PANFRYEGG_NOTE_HEAT_ZERO:
                                if (work->mHeatLevel == HEAT_KNOB_RIGHT) {
                                    isHit = TRUE;
                                }
                                work->mTargetHeatLevel = HEAT_KNOB_RIGHT;
                                break;
                            case PANFRYEGG_NOTE_HEAT_ONE:
                                if (work->mHeatLevel == HEAT_KNOB_MIDDLE) {
                                    isHit = TRUE;
                                }
                                work->mTargetHeatLevel = HEAT_KNOB_MIDDLE;
                                break;
                            case PANFRYEGG_NOTE_HEAT_TWO:
                                if (work->mHeatLevel == HEAT_KNOB_LEFT) {
                                    isHit = TRUE;
                                }
                                work->mTargetHeatLevel = HEAT_KNOB_LEFT;
                                break;
                        }
                        if (isHit == TRUE) {
                            gPanFryEggNoteStates[note] = PANFRYEGG_NOTE_HIT;
                            SetPictureAnim(gPanFryEggPictures.mJudgePicture, 1);
                            PlaySoundEffect(8);
                        }
                        if ((u16) gPanFryEggNoteList->mNotes[note].mKind <= PANFRYEGG_NOTE_HEAT_ZERO) {
                            sawHeatNote = TRUE;
                        }
                    }
                }
                if (halfWidth + gPanFryEggPictures.mPictures[barSlot]->mX == 0x28) {
                    SetPictureCell(gPanFryEggPictures.mPictures[barSlot], 9);
                    if (gPanFryEggNoteList->mNotes[note].mKind == PANFRYEGG_NOTE_PRESS_FOOD) {
                        SetYajiState(YAJI_STATE_HIDE2);
                    }
                    if ((work->mFlags & PANFRYEGG_FLAG_ADD_DUE) != 0) {
                        work->mFlags &= (0xffff & ~PANFRYEGG_FLAG_ADD_DUE);
                    }
                }
                if (gPanFryEggNoteStates[note] == 0 && halfWidth + gPanFryEggPictures.mPictures[barSlot]->mX < 0x28) {
                    isMissed = TRUE;
                    gPanFryEggNoteStates[note] = PANFRYEGG_NOTE_PASSED;
                    work->mFlags |= PANFRYEGG_FLAG_MISTAKE;
                    SetPictureAnim(gPanFryEggPictures.mJudgePicture, 2);
                    PlaySoundEffect(0xa);
                    if ((u16) (s16) (gPanFryEggNoteList->mNotes[note].mKind - PANFRYEGG_NOTE_ADD_EGG) <=
                        PANFRYEGG_NOTE_TOSS - PANFRYEGG_NOTE_ADD_EGG) {
                        RecordStepResultWrapper(STEP_RESULT_POOR);
                        work->mUpdateCallback = PanFryEggWaitEnd;
                        return;
                    }
                }
                if (halfWidth + gPanFryEggPictures.mPictures[barSlot]->mX <= -0x50) {
                    FreePictureAndClearPointer((struct Picture **) &gPanFryEggPictures.mPictures[iconSlot]);
                    FreePictureAndClearPointer((struct Picture **) &gPanFryEggPictures.mPictures[barSlot]);
                    work->mFirstNoteIndex = work->mFirstNoteIndex + 1;
                    if (work->mFirstNoteIndex >= work->mNoteCount) {
                        RecordStepResultWrapper((work->mFlags & PANFRYEGG_FLAG_MISTAKE) != 0 ? STEP_RESULT_FAIR
                                                                                             : STEP_RESULT_GOOD);
                        work->mFlags |= PANFRYEGG_FLAG_FINISHED;
                        work->mUpdateCallback = PanFryEggWaitEnd;
                        return;
                    }
                }
            }
        }
        if (scrollCount <= 0) {
            return;
        }
        if (sawHeatNote == FALSE && work->mTargetHeatLevel != work->mHeatLevel) {
            work->mFlags |= PANFRYEGG_FLAG_MISTAKE;
            if (gPanFryEggPictures.mWrongHeatPicture->mX == -0x32 && isMissed == FALSE) {
                StopSound(0xa);
                PlaySoundEffect(0xa);
            }
            gPanFryEggPictures.mWrongHeatPicture->mX = 0xb4;
        } else {
            gPanFryEggPictures.mWrongHeatPicture->mX = -0x32;
        }
        work->mPressFlags = 0;
    }
}

void PanFryEggCheckToss(void) {
    struct PanFryEggWork *work;
    struct TouchState *touch;
    struct TouchPoint *pressed;
    s32 onHandle;
    s32 handleX;
    s32 touchX;
    s32 inColumn;
    s32 handleLeft;
    u32 grabTouchY;
    s32 held;
    s32 newFlags;
    s32 touchY;
    s32 flags;
    s32 tossFlags;
    s32 tossY;
    s32 tossTouchY;
    s32 *flagsPtr;
    s32 endFlags;

    work = GetCurrentTask();
    touch = GetTouch();
    pressed = GetPressedTouch();
    onHandle = FALSE;
    handleX = gPanFryEggPictures.mHandlePicture->mX;
    touchX = touch->mX;
    inColumn = FALSE;
    handleLeft = handleX - 0x18;
    if (handleLeft <= touchX && touchX <= handleX + 0x18 && (u32) (grabTouchY = touch->mY) >= 0x6f &&
        grabTouchY <= 0xa7) {
        onHandle = TRUE;
    }
    if (handleLeft <= touchX && touchX <= handleX + 0x18) {
        inColumn = TRUE;
    }
    held = work->mFlags & PANFRYEGG_FLAG_GRABBED;
    if (held == 0 && touch->mTouch == 1 && onHandle == TRUE) {
        work->mDragY = pressed->mY;
        gPanFryEggTossGrabY = work->mDragY;
        newFlags = work->mFlags;
        if ((newFlags & PANFRYEGG_FLAG_RAISED) != 0) {
            work->mFlags = newFlags & (0xffff & ~PANFRYEGG_FLAG_RAISED);
        }
        work->mFlags = work->mFlags | PANFRYEGG_FLAG_GRABBED;
        return;
    }
    if (held != 0 && (touch->mTouch == 0 || inColumn == FALSE) && held != 0) {
        work->mFlags = work->mFlags & (0xffff & ~PANFRYEGG_FLAG_GRABBED);
    }
    touchY = touch->mY;
    if (touchY <= gPanFryEggTossGrabY - 0x96) {
        flags = work->mFlags;
        if ((flags & PANFRYEGG_FLAG_GRABBED) != 0 && (flags & PANFRYEGG_FLAG_HAS_FOOD) != 0) {
            RecordStepResultWrapper(STEP_RESULT_POOR);
            FreePictureAndClearPointer(&gPanFryEggPictures.mTossGuidePicture);
            work->mUpdateCallback = PanFryEggThrowPan;
            work->mFlags = work->mFlags | PANFRYEGG_FLAG_THROWN;
            return;
        }
    }
    if (touchY < work->mDragY) {
        if ((work->mFlags & PANFRYEGG_FLAG_GRABBED) != 0 && inColumn == TRUE) {
            work->mFlags |= PANFRYEGG_FLAG_RAISED;
            work->mDragY = touch->mY;
        }
    }
    tossFlags = work->mFlags;
    if ((tossFlags & PANFRYEGG_FLAG_RAISED) == 0) {
        return;
    }
    tossY = work->mDragY + 3;
    tossTouchY = touch->mY;
    if (tossTouchY < tossY) {
        return;
    }
    if ((tossFlags & PANFRYEGG_FLAG_GRABBED) == 0) {
        return;
    }
    if (inColumn != TRUE) {
        return;
    }
    work->mFlags = tossFlags | PANFRYEGG_FLAG_SHORT_TOSS;
    flagsPtr = &work->mFlags;
    if ((work->mFlags & PANFRYEGG_FLAG_GRABBED) != 0) {
        *flagsPtr = *flagsPtr & (0xffff & ~PANFRYEGG_FLAG_GRABBED);
    }
    endFlags = work->mFlags;
    if ((endFlags & PANFRYEGG_FLAG_RAISED) != 0) {
        work->mFlags = endFlags & (0xffff & ~PANFRYEGG_FLAG_RAISED);
    }
    StopSound(0x2b);
    PlaySoundEffect(0x2b);
    work->mFlags = work->mFlags | PANFRYEGG_FLAG_TOSSING;
    ((struct PanFryEggTossWork *) AddTask(AdvancePanFryEggToss, 0x15))->mFlags = &work->mFlags;
}

void PanFryEggCheckTwoDrags(void) {
    struct PanFryEggWork *work;
    struct TouchState *touch;
    s32 flags;
    struct TouchPoint *pressed;
    struct Picture *food;
    s32 heldFlags;
    s32 touchX;
    struct Picture *dragPicture;
    s32 dragPictureX;
    s32 dragPictureY;
    s32 touchY;
    s32 dragFlags;
    s32 downY;
    s32 downEdge;
    s32 upY;
    s32 upEdge;

    work = GetCurrentTask();
    touch = GetTouch();
    pressed = GetPressedTouch();
    flags = work->mFlags;
    if ((flags & PANFRYEGG_FLAG_DRAGGED_UP) != 0) {
        return;
    }
    if ((flags & PANFRYEGG_FLAG_DRAGGED_DOWN) != 0 && IsPictureAnimFinished(gPanFryEggPictures.mPictures[0]) != 0) {
        food = gPanFryEggPictures.mPictures[0];
        PlacePicture(gPanFryEggPictures.mDragPicture, 0x80, (s16) (food->mY + 0x14), (s16) (food->mPriority - 1));
    }
    if (touch->mTouch != 1) {
        heldFlags = work->mFlags;
        if ((heldFlags & PANFRYEGG_FLAG_DRAG_HELD) != 0) {
            work->mFlags = heldFlags & (0xffff & ~PANFRYEGG_FLAG_DRAG_HELD);
        }
        return;
    }
    if (pressed->mPressed == 1) {
        touchX = touch->mX;
        dragPicture = gPanFryEggPictures.mDragPicture;
        dragPictureX = dragPicture->mX;
        if (dragPictureX - 0x32 <= touchX && touchX <= dragPictureX + 0x32) {
            touchY = touch->mY;
            dragPictureY = dragPicture->mY;
            if (dragPictureY - 0x32 <= touchY && touchY <= dragPictureY + 0x32) {
                work->mDragY = pressed->mY;
                work->mFlags = work->mFlags | PANFRYEGG_FLAG_DRAG_HELD;
            }
        }
    }
    dragFlags = work->mFlags;
    if ((dragFlags & PANFRYEGG_FLAG_DRAGGED_DOWN) == 0) {
        downY = touch->mY;
        downEdge = work->mDragY + 3;
        if (downEdge >= downY) {
            return;
        }
        if ((dragFlags & PANFRYEGG_FLAG_DRAG_HELD) == 0) {
            return;
        }
        SetPictureAnim(gPanFryEggPictures.mPictures[0], 0);
        PlaySoundEffect(0x21);
        work->mFlags = work->mFlags | PANFRYEGG_FLAG_DRAGGED_DOWN;
        gPanFryEggPictures.mDragPicture->mY = -0x32;
        gPanFryEggPictures.mDragPicture->mAngle = 0x7fff;
        work->mFlags = work->mFlags & (0xffff & ~PANFRYEGG_FLAG_DRAG_HELD);
        return;
    }
    upY = touch->mY;
    upEdge = work->mDragY - 3;
    if (upEdge <= upY) {
        return;
    }
    if ((dragFlags & PANFRYEGG_FLAG_DRAG_HELD) == 0) {
        return;
    }
    SetPictureAnim(gPanFryEggPictures.mPictures[0], 1);
    PlaySoundEffect(0x22);
    work->mFlags = work->mFlags | PANFRYEGG_FLAG_DRAGGED_UP;
    gPanFryEggPictures.mDragPicture->mY = -0x32;
    work->mFlags = work->mFlags & (0xffff & ~PANFRYEGG_FLAG_DRAG_HELD);
}

void AdvancePanFryEggToss(void) {
    struct PanFryEggTossWork *toss;
    s32 frames;
    struct Picture *handle;
    struct Picture *pan;
    struct Picture *food;
    struct Picture *loweredHandle;
    s32 handleY;
    struct Picture *loweredPan;
    struct Picture *loweredFood;
    s32 flags;
    s32 i;
    s32 slot;
    struct RandomState *random;
    s32 *flagsPtr;
    s32 lastFlags;
    s32 *endFlags;

    toss = GetCurrentTask();
    frames = gPanFryEggTossFrames + 1;
    gPanFryEggTossFrames = frames;
    if (frames < 5) {
        handle = gPanFryEggPictures.mHandlePicture;
        handle->mY = handle->mY - 5;
        pan = gPanFryEggPictures.mPanPicture;
        pan->mY = pan->mY - 5;
        food = gPanFryEggPictures.mPictures[0];
        food->mY = food->mY - 5;
    } else {
        loweredHandle = gPanFryEggPictures.mHandlePicture;
        handleY = loweredHandle->mY;
        if (handleY < 0x47) {
            loweredHandle->mY = handleY + 5;
            loweredPan = gPanFryEggPictures.mPanPicture;
            loweredPan->mY = loweredPan->mY + 5;
            loweredFood = gPanFryEggPictures.mPictures[0];
            loweredFood->mY = loweredFood->mY + 5;
        }
    }
    flags = *toss->mFlags;
    if (((flags & PANFRYEGG_FLAG_SHORT_TOSS) == 0 || frames < 8) && frames < 0x22) {
        return;
    }
    if ((flags & PANFRYEGG_FLAG_HAS_FOOD) != 0) {
        i = 2;
        do {
            slot = i + 0x2e;
            SetPictureAnim(gPanFryEggPictures.mPictures[slot], 6);
            random = GetRandomState();
            i++;
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            gPanFryEggPictures.mPictures[slot]->mX = (u16) ((u32) ((random->mValue >> 0x10) * 0x50) >> 0x10) + 0x58;
        } while (i < 6);
    }
    gPanFryEggTossFrames = 0;
    flagsPtr = toss->mFlags;
    lastFlags = *flagsPtr;
    if ((lastFlags & PANFRYEGG_FLAG_SHORT_TOSS) != 0) {
        *flagsPtr = lastFlags & (0xffff & ~PANFRYEGG_FLAG_SHORT_TOSS);
    }
    endFlags = toss->mFlags;
    *endFlags = *endFlags & (0xffff & ~PANFRYEGG_FLAG_TOSSING);
    toss->mRemoveRequested = TRUE;
}

void PanFryEggThrowPan(void) {
    void (**updateSlot)();
    struct Picture *handle;
    s32 handleY;
    struct Picture *pan;
    struct Picture *food;
    s32 foodY;

    updateSlot = GetCurrentTask();
    GetPressedTouch();
    handle = gPanFryEggPictures.mHandlePicture;
    handleY = handle->mY;
    if (handleY > 0x29) {
        handle->mY = handleY - 5;
        pan = gPanFryEggPictures.mPanPicture;
        pan->mY = pan->mY - 5;
    }
    food = gPanFryEggPictures.mPictures[0];
    foodY = food->mY;
    if (foodY > -0x1e) {
        food->mY = foodY - 0xa;
        if (gPanFryEggPictures.mPictures[0]->mY > -0x1e) {
            return;
        }
        PlaySoundEffect(0x24);
        return;
    }
    food->mY = -0x64;
    gPanFryEggPictures.mPictures[0]->mPriority = 0;
    *updateSlot = PanFryEggWaitEnd;
}

void AdvancePanFryEggDrop(void) {
    struct PanFryEggDropWork *drop;
    struct Picture *piece;
    struct Picture *source;
    struct Picture *fallingPiece;
    struct Picture *food;
    s32 *flags;
    s32 heatLevel;
    struct Picture *landingFood;

    drop = GetCurrentTask();
    if (drop->mLandAnimStarted == FALSE) {
        if (IsPictureAnimFinished(gPanFryEggPictures.mDropSourcePicture) == 0) {
            return;
        }
        piece = gPanFryEggPictures.mDropPicture;
        if (piece->mY < 0) {
            source = gPanFryEggPictures.mDropSourcePicture;
            PlacePicture(piece, (s16) (source->mX - 0x14), source->mY,
                         (s16) (gPanFryEggPictures.mPictures[0]->mPriority - 1));
        }
        fallingPiece = gPanFryEggPictures.mDropPicture;
        fallingPiece->mY = fallingPiece->mY + 4;
        if ((*drop->mFlags & PANFRYEGG_FLAG_THROWN) != 0) {
            food = gPanFryEggPictures.mPictures[0];
            if (gPanFryEggPictures.mDropPicture->mY < food->mY) {
                return;
            }
            SetPictureCell(food, 4);
            gPanFryEggPictures.mDropPicture->mY = -0x32;
            drop->mRemoveRequested = TRUE;
            return;
        }
        if (gPanFryEggPictures.mDropPicture->mY < 0x47) {
            return;
        }
        FreePictureAndClearPointer(&gPanFryEggPictures.mDropSourcePicture);
        if (drop->mHasLandAnim == FALSE) {
            gPanFryEggPictures.mPictures[0]->mY = 0x47;
            flags = drop->mFlags;
            *flags = *flags | PANFRYEGG_FLAG_HAS_FOOD;
            gPanFryEggPictures.mDropPicture->mY = -0x32;
            heatLevel = *drop->mHeatLevel;
            if (heatLevel == HEAT_KNOB_RIGHT) {
                PlaySoundEffect(0x26);
            } else if (heatLevel == HEAT_KNOB_MIDDLE) {
                PlaySoundEffect(0x27);
            } else {
                PlaySoundEffect(0x28);
            }
            PlaySoundEffect(0x29);
            drop->mRemoveRequested = TRUE;
            return;
        }
        SetPictureAnim(gPanFryEggPictures.mDropPicture, 0);
        drop->mLandAnimStarted = TRUE;
        return;
    }
    if ((*drop->mFlags & PANFRYEGG_FLAG_THROWN) != 0) {
        landingFood = gPanFryEggPictures.mPictures[0];
        if (gPanFryEggPictures.mDropPicture->mY < landingFood->mY) {
            return;
        }
        SetPictureCell(landingFood, 4);
        gPanFryEggPictures.mDropPicture->mY = -0x32;
        drop->mRemoveRequested = TRUE;
        return;
    }
    if (IsPictureAnimFinished(gPanFryEggPictures.mDropPicture) == 0) {
        return;
    }
    SetPictureCell(gPanFryEggPictures.mPictures[0], 4);
    gPanFryEggPictures.mDropPicture->mY = -0x32;
    drop->mRemoveRequested = TRUE;
}

void PanFryEggWaitEnd(void) {
    struct PanFryEggWork *work;
    s32 flags;
    s32 i;
    s32 slot;
    struct RandomState *random;
    struct RandomState *randomX;
    struct Picture *food;
    s32 foodY;

    work = GetCurrentTask();
    GetPressedTouch();
    flags = work->mFlags;
    if ((flags & PANFRYEGG_FLAG_THROWN) == 0) {
        if ((flags & PANFRYEGG_FLAG_HAS_FOOD) != 0) {
            for (i = 0; i <= 1; i++) {
                slot = i + 0x2e;
                if (IsPictureAnimFinished(gPanFryEggPictures.mPictures[slot]) != 0) {
                    random = GetRandomState();
                    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                    if ((u16) ((u32) ((random->mValue >> 0x10) * 0xa) >> 0x10) == 0) {
                        if ((work->mFlags & PANFRYEGG_FLAG_FINISHED) != 0) {
                            SetPictureAnim(gPanFryEggPictures.mPictures[slot], 6);
                        } else {
                            SetPictureAnim(gPanFryEggPictures.mPictures[slot], 7);
                        }
                        randomX = GetRandomState();
                        randomX->mValue = randomX->mMultiplier * randomX->mValue + randomX->mIncrement;
                        gPanFryEggPictures.mPictures[slot]->mX =
                            (u16) ((u32) ((randomX->mValue >> 0x10) * 0x50) >> 0x10) + 0x58;
                    }
                }
            }
        }
    } else {
        food = gPanFryEggPictures.mPictures[0];
        foodY = food->mY;
        if (foodY < 0xfa) {
            food->mY = foodY + 2;
        }
    }
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}
