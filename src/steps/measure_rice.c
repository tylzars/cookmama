#include "steps/measure_rice.h"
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
#include "system/touch.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "steps/tenderize.h"
#include "steps/melt_butter.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "steps/stew.h"
#include "registers.h"

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s32 gMeasureRiceUnused = 0;

struct MeasureRiceSp00Entry gMeasureRiceSp00Numbers[4] = {
    {0, 10, 4, 41}, {1, 11, 4, 41}, {2, 11, 0, 54}, {3, 11, 6, 46}};

// [0] sp00
// [1] sp10
// [2] ksp00
// [3] main font
// [4] font
struct PictureFiles gMeasureRiceFiles[5];

struct MeasureRicePictures gMeasureRicePictures;
s16 gMeasureRiceVariant;
s16 gMeasureRiceHintX;
s16 gMeasureRiceHintY;

void MeasureRiceInit(void) {
    struct SceneTask *task;
    s32 variant;

    task = GetCurrentTask();
    variant = GetCooking()->mStepVariant;
    if (variant >= 4) {
        variant = 3;
    }
    gMeasureRiceVariant = variant;
    gMeasureRiceHintX = variant == 0 ? 0xc9 : 0xd3;
    variant = variant == 0 ? 0x52 : 0x50;
    gMeasureRiceHintY = variant;
    MeasureRiceLoadScreen();
    MeasureRiceLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    RequestNextScene(NULL);
    AddTask(MeasureRiceStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = MeasureRiceExit;
    SetDisplaysOn(1);
}

void MeasureRiceExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0xe; i++) {
        ((s32 *) &gMeasureRicePictures)[i] = 0;
    }
    MeasureRiceRelease();
}

s32 MeasureRiceLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/tonaki/bg/MG_bg13_c00a.NCGR", "data/tonaki/bg/MG_bg13_c00a.NCLR", "data/tonaki/bg/MG_bg13_c00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&background, NULL);
    LoadCookUBackgrounds();
    reg_GX_DISPCNT =
        (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void MeasureRiceLoad(void) {
    struct PictureFileNames fileNames[5] = {
        {{0, 0, "data/tonaki/obj/MG013_sp00.NCBR", "data/tonaki/obj/MG013_sp00.NCER", "data/tonaki/obj/MG013_sp00.NANR",
          "data/tonaki/obj/MG013_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG013_sp10.NCBR", "data/tonaki/obj/MG013_sp10.NCER", "data/tonaki/obj/MG013_sp10.NANR",
          "data/tonaki/obj/MG013_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_c_ksp00.NCBR", "data/com/obj/MG_c_ksp00.NCER", 0, "data/com/obj/MG_c_ksp00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 20992, 1024}},
    };

    SetPictureFileNumber(&fileNames[0], 0x18, gMeasureRiceSp00Numbers[gMeasureRiceVariant].mNumber);
    SetPictureFileNumber(&fileNames[1], 0x18, gMeasureRiceSp00Numbers[gMeasureRiceVariant].mSp10Number);
    LoadPictureFiles(&fileNames[0], &gMeasureRiceFiles[0]);
    LoadPictureFiles(&fileNames[1], &gMeasureRiceFiles[1]);
    LoadPictureFiles(&fileNames[2], &gMeasureRiceFiles[2]);
    LoadPictureFiles(&fileNames[3], &gMeasureRiceFiles[3]);
    LoadPictureFiles(&fileNames[4], &gMeasureRiceFiles[4]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void MeasureRiceRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gMeasureRiceFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 5);
}

void MeasureRiceStart(void) {
    struct MeasureRiceWork *work;
    s32 variant;
    struct RandomState *random;
    struct RandomState *otherRandom;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mCupLevel = 0;
    work->mPouredAmount = 0;
    variant = gMeasureRiceVariant;
    if (variant == 0 || variant == 3) {
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        work->mGoalAmount = (u16) ((u32) ((random->mValue >> 0x10) * 4) >> 0x10) + 7;
    } else {
        otherRandom = GetRandomState();
        otherRandom->mValue = otherRandom->mMultiplier * otherRandom->mValue + otherRandom->mIncrement;
        work->mGoalAmount = (u16) ((u32) ((otherRandom->mValue >> 0x10) * 0xe) >> 0x10) + 0xa;
    }
    MeasureRicePrintTitle();
    MeasureRiceCreatePictures();
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(0x3e8);
    work->mUpdateCallback = MeasureRiceWaitStart;
}

void MeasureRiceWaitStart(void) {
    void (**update)();

    update = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *update = MeasureRicePlay;
}

s32 MeasureRicePrintTitle(void) {
    GetCurrentTask();
    return PrintStepTitle(&gMeasureRiceFiles[4]);
}

void MeasureRiceCreatePictures(void) {
    struct MeasureRiceWork *work;
    struct Picture *container;
    struct Picture *switchBase;
    struct Picture *containerFront;
    struct Picture *containerBack;
    struct Picture *goalLine;
    void *contents;
    struct Picture *switchPicture;
    s32 variant;
    struct Picture *hint;
    s32 hintX;
    s32 hintY;
    void *cup;
    void *splash;
    void *cupTop;

    work = GetCurrentTask();
    container = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceFiles[2],
                              gMeasureRiceSp00Numbers[gMeasureRiceVariant].mContainerCell, -1, 0);
    gMeasureRicePictures.mContainerPicture = container;
    PlacePicture(container, 0x50, 0x7c, 0x14);
    if (gMeasureRiceVariant == 0) {
        switchBase = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceFiles[0], 0, -1, 0);
        gMeasureRicePictures.mSwitchBasePicture = switchBase;
        PlacePicture(switchBase, 0xe2, 0x5c, 0x14);
    }
    containerFront = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceFiles[0], 6, -1, 0);
    gMeasureRicePictures.mContainerFrontPicture = containerFront;
    PlacePicture(containerFront, 0x50, 0x7c, 0xd);
    containerBack = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceFiles[0], 9, -1, 0);
    gMeasureRicePictures.mContainerBackPicture = containerBack;
    PlacePicture(containerBack, 0x50, 0x7c, 0x11);
    goalLine = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceFiles[0], 7, -1, 0);
    gMeasureRicePictures.mGoalLinePicture = goalLine;
    PlacePicture(goalLine, 0x50, (s16) (0x9d - (work->mGoalAmount << 1)), 0xa);
    contents = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceFiles[0], 8, -1, 0);
    gMeasureRicePictures.mContentsPicture = contents;
    PlacePicture(contents, 0x50, 0x9d, 0xe);
    switchPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceFiles[0], 0xd, -1, PICTURE_CELL_BOUNDS);
    variant = gMeasureRiceVariant;
    gMeasureRicePictures.mSwitchPicture = switchPicture;
    if (variant == 0) {
        PlacePicture(switchPicture, 0xe2, 0x5c, 0x12);
    } else {
        PlacePicture(switchPicture, 0xec, 0x4c, 0x12);
    }
    hint = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceFiles[0], -1, 0, 0);
    hintX = gMeasureRiceHintX;
    hintY = gMeasureRiceHintY;
    gMeasureRicePictures.mHintPicture = hint;
    PlacePicture(hint, hintX, hintY, 0xc);
    cup = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceFiles[1], 0, -1, 0);
    gMeasureRicePictures.mCupPicture = cup;
    PlacePicture(cup, 0xe2, 0x89, 0xb);
    if (gMeasureRiceVariant != 0) {
        gMeasureRicePictures.mStreamPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceFiles[1], 7, -1, 0);
    } else {
        gMeasureRicePictures.mStreamPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceFiles[1], -1, 9, 0);
    }
    PlacePicture(gMeasureRicePictures.mStreamPicture, -0x14, 0, 0xf);
    splash = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceFiles[1], -1, 3, 0);
    gMeasureRicePictures.mSplashPicture = splash;
    PlacePicture(splash, -0x14, 0x68, 0xb);
    cupTop = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceFiles[1], -1, 4, 0);
    gMeasureRicePictures.mCupTopPicture = cupTop;
    PlacePicture(cupTop, -0x32, 0x68, 0xb);
}

// The switch fills the cup; once it is off the cup is carried with the touch.
void MeasureRicePlay(void) {
    struct MeasureRiceWork *work;
    struct TouchState *touch;
    s32 flags;
    s32 frames;
    struct Picture *splash;
    struct Picture *levelPicture;
    s32 level;
    struct Picture *cup;
    s32 oldX;
    s32 oldY;

    work = GetCurrentTask();
    touch = GetTouch();
    if (GetClockState() == CLOCK_TIME_UP) {
        MeasureRiceSetResult();
        return;
    }
    flags = work->mFlags;
    if ((flags & MEASURE_RICE_FILLING) == 0) {
        if (IsPicturePressed(gMeasureRicePictures.mSwitchPicture, 0) != 0) {
            SetPictureCell(gMeasureRicePictures.mSwitchPicture, 0xe);
            SetPictureCell(gMeasureRicePictures.mStreamPicture, 7);
            PlacePicture(gMeasureRicePictures.mStreamPicture, 0xe4, 0x9c, 0x14);
            if (gMeasureRiceVariant != 0) {
                if (work->mStateFrames < MEASURE_RICE_OVERFLOW_FRAMES) {
                    PlaySoundEffect(0x40);
                } else {
                    PlaySoundEffect(0x41);
                }
            } else if (work->mStateFrames < MEASURE_RICE_OVERFLOW_FRAMES) {
                PlaySoundEffect(0x51);
            } else {
                PlaySoundEffect(0x52);
            }
            if ((work->mFlags & MEASURE_RICE_CUP_FREE) == 0) {
                levelPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceFiles[1], 1, -1, 0);
                gMeasureRicePictures.mCupLevelPicture = levelPicture;
                PlacePicture(levelPicture, 0xe2, 0x89, 0xc);
            } else {
                PlacePicture(gMeasureRicePictures.mHintPicture, gMeasureRiceHintX, gMeasureRiceHintY, 0xc);
                work->mFlags = work->mFlags & (0xffff & ~MEASURE_RICE_CUP_FREE);
                if (work->mStateFrames >= MEASURE_RICE_OVERFLOW_FRAMES) {
                    PlacePicture(gMeasureRicePictures.mCupTopPicture, 0xe2, 0x89, 0xc);
                }
            }
            PlacePicture(gMeasureRicePictures.mSplashPicture, 0xe2, (s16) (0x94 - (s16) work->mCupLevel * 6), 0xe);
            work->mFlags = work->mFlags | MEASURE_RICE_FILLING;
        }
    } else if ((flags & MEASURE_RICE_CUP_FREE) == 0) {
        work->mStateFrames = work->mStateFrames + 1;
        frames = work->mStateFrames;
        if (frames % 0x1e == 0 && frames <= 0x96) {
            work->mCupLevel = work->mCupLevel + 1;
            SetPictureCell(gMeasureRicePictures.mCupLevelPicture, work->mCupLevel + 1);
            splash = gMeasureRicePictures.mSplashPicture;
            splash->mY = splash->mY - 6;
        }
        if (work->mStateFrames == MEASURE_RICE_OVERFLOW_FRAMES) {
            work->mFlags = work->mFlags | MEASURE_RICE_MISSED;
            SetPictureAnim(gMeasureRicePictures.mCupTopPicture, 4);
            PlacePicture(gMeasureRicePictures.mCupTopPicture, 0xe2, 0x89, 0xc);
            if (gMeasureRiceVariant != 0) {
                StopSound(0x40);
                PlaySoundEffect(0x41);
            } else {
                StopSound(0x51);
                PlaySoundEffect(0x52);
            }
        }
        if (IsPicturePressed(gMeasureRicePictures.mSwitchPicture, 0) != 0) {
            gMeasureRicePictures.mStreamPicture->mX = -0x32;
            SetPictureCell(gMeasureRicePictures.mSwitchPicture, 0xd);
            gMeasureRicePictures.mSplashPicture->mX = -0x14;
            gMeasureRicePictures.mCupTopPicture->mX = -0x32;
            if (gMeasureRiceVariant != 0) {
                if (work->mStateFrames < MEASURE_RICE_OVERFLOW_FRAMES) {
                    StopSound(0x40);
                } else {
                    StopSound(0x41);
                }
            } else if (work->mStateFrames < MEASURE_RICE_OVERFLOW_FRAMES) {
                StopSound(0x51);
            } else {
                StopSound(0x52);
            }
            PlacePicture(gMeasureRicePictures.mHintPicture, 0xc9, 0x89, 0xa);
            work->mFlags = work->mFlags | MEASURE_RICE_CUP_FREE;
            work->mFlags = work->mFlags & (0xffff & ~MEASURE_RICE_FILLING);
        }
    }
    if ((work->mFlags & MEASURE_RICE_CUP_FREE) == 0) {
        return;
    }
    if (IsPicturePressed(gMeasureRicePictures.mCupPicture, 0) != 0) {
        PlaySoundEffect(0xb);
        FreePictureAndClearPointer((struct Picture **) &gMeasureRicePictures.mHintPicture);
        level = work->mCupLevel;
        if (level < 3) {
            SetPictureAnim(gMeasureRicePictures.mCupTopPicture, 5);
        } else {
            SetPictureAnim(gMeasureRicePictures.mCupTopPicture, level + 3);
        }
        PlacePicture(gMeasureRicePictures.mCupTopPicture, 0xe2, (s16) (0x18 - (s16) work->mCupLevel * 6), 0xc);
        work->mFlags = work->mFlags | MEASURE_RICE_CUP_HELD;
    }
    if ((work->mFlags & MEASURE_RICE_CUP_HELD) == 0) {
        return;
    }
    if (touch->mTouch == 1) {
        cup = gMeasureRicePictures.mCupPicture;
        oldX = cup->mX;
        oldY = cup->mY;
        cup->mX = touch->mX;
        gMeasureRicePictures.mCupPicture->mY = touch->mY;
        if (MeasureRiceDoPicturesOverlap(gMeasureRicePictures.mCupPicture, gMeasureRicePictures.mContainerPicture) ==
            0) {
            gMeasureRicePictures.mCupLevelPicture->mX = touch->mX;
            gMeasureRicePictures.mCupLevelPicture->mY = touch->mY;
            gMeasureRicePictures.mCupTopPicture->mX = touch->mX;
            gMeasureRicePictures.mCupTopPicture->mY = touch->mY + 0xe - (s16) work->mCupLevel * 6;
            return;
        }
        gMeasureRicePictures.mCupPicture->mX = oldX;
        gMeasureRicePictures.mCupPicture->mY = oldY;
        return;
    }
    work->mStateFrames = 0;
    SetPictureAnim(gMeasureRicePictures.mCupPicture, 0);
    FreePictureAndClearPointer(&gMeasureRicePictures.mCupLevelPicture);
    gMeasureRicePictures.mCupTopPicture->mX = -0x14;
    work->mFlags = work->mFlags & (0xffff & ~MEASURE_RICE_CUP_HELD);
    work->mFlags = work->mFlags & (0xffff & ~MEASURE_RICE_CUP_FREE);
    gMeasureRicePictures.mCupPicture->mPriority = gMeasureRicePictures.mContentsPicture->mPriority - 2;
    work->mUpdateCallback = MeasureRicePour;
}

// Drops portions from the cup; those that land in the container are added up.
void MeasureRicePour(void) {
    struct MeasureRiceWork *work;
    s32 sinkFrames;
    struct Picture *stream;
    struct Picture *cup;
    struct Picture *portion;
    s32 halfWidth;
    s32 containerX;
    s32 portionX;
    struct Picture *contents;
    struct Picture *falling;
    s32 flags;
    s32 mouthHalfWidth;
    s32 landed;
    struct Picture *newCup;
    struct Picture *hint;

    work = GetCurrentTask();
    sinkFrames = work->mCupLevel + 1 << 1;
    if ((work->mFlags & MEASURE_RICE_FALLING) == 0 && (work->mStateFrames = work->mStateFrames + 1) >= 4) {
        FreePictureAndClearPointer(&gMeasureRicePictures.mStreamPicture);
        stream = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceFiles[1], 8, -1, 0);
        cup = gMeasureRicePictures.mCupPicture;
        gMeasureRicePictures.mStreamPicture = stream;
        stream->mX = cup->mX - 0x1b;
        gMeasureRicePictures.mStreamPicture->mY = gMeasureRicePictures.mCupPicture->mY + 0x20;
        portion = gMeasureRicePictures.mStreamPicture;
        halfWidth = gMeasureRiceSp00Numbers[gMeasureRiceVariant].mMouthHalfWidth;
        containerX = gMeasureRicePictures.mContainerPicture->mX;
        portionX = portion->mX;
        if (containerX - halfWidth < portionX && portionX < containerX + halfWidth) {
            portion->mPriority = gMeasureRicePictures.mContentsPicture->mPriority + 1;
        } else {
            portion->mPriority = gMeasureRicePictures.mGoalLinePicture->mPriority + 1;
        }
        work->mFlags = work->mFlags | MEASURE_RICE_FALLING;
        work->mStateFrames = 0;
    }
    if ((work->mFlags & MEASURE_RICE_LANDED) != 0) {
        work->mStateFrames = work->mStateFrames + 1;
        if (work->mStateFrames <= sinkFrames) {
            contents = gMeasureRicePictures.mContentsPicture;
            contents->mY = contents->mY - 1;
        }
        gMeasureRicePictures.mSplashPicture->mY = gMeasureRicePictures.mContentsPicture->mY;
        if (gMeasureRicePictures.mStreamPicture->mY - 0x10 > gMeasureRicePictures.mContentsPicture->mY - 0x20) {
            gMeasureRicePictures.mSplashPicture->mX = -0x14;
        }
    }
    if ((work->mFlags & MEASURE_RICE_FALLING) == 0) {
        return;
    }
    falling = gMeasureRicePictures.mStreamPicture;
    falling->mY = falling->mY + 5;
    flags = work->mFlags;
    if ((flags & MEASURE_RICE_LANDED) == 0) {
        if (gMeasureRicePictures.mCupPicture->mY < gMeasureRicePictures.mContainerPicture->mY) {
            if (gMeasureRicePictures.mStreamPicture->mY > gMeasureRicePictures.mContentsPicture->mY - 0x20) {
                mouthHalfWidth = gMeasureRiceSp00Numbers[gMeasureRiceVariant].mMouthHalfWidth;
                if (gMeasureRicePictures.mContainerPicture->mX - mouthHalfWidth <
                        gMeasureRicePictures.mStreamPicture->mX &&
                    gMeasureRicePictures.mStreamPicture->mX <
                        gMeasureRicePictures.mContainerPicture->mX + mouthHalfWidth) {
                    work->mFlags = flags | MEASURE_RICE_LANDED;
                    gMeasureRicePictures.mSplashPicture->mX = gMeasureRicePictures.mStreamPicture->mX;
                    gMeasureRicePictures.mSplashPicture->mY = gMeasureRicePictures.mContentsPicture->mY - 4;
                    gMeasureRicePictures.mSplashPicture->mPriority =
                        gMeasureRicePictures.mContainerBackPicture->mPriority + 1;
                    if (gMeasureRiceVariant != 0) {
                        PlaySoundEffect(0x3f);
                    } else {
                        PlaySoundEffect(0x53);
                    }
                }
            }
        }
    }
    landed = work->mFlags & MEASURE_RICE_LANDED;
    if (!(landed != 0 && gMeasureRicePictures.mStreamPicture->mY >= 0x9c && work->mStateFrames > sinkFrames)) {
        if (landed != 0) {
            return;
        }
        if (gMeasureRicePictures.mStreamPicture->mY < 0xfc) {
            return;
        }
    }
    if (landed == 0) {
        work->mFlags = work->mFlags | MEASURE_RICE_MISSED;
        AddClockFrames(0x64);
    }
    if ((work->mFlags & MEASURE_RICE_LANDED) != 0) {
        work->mPouredAmount = work->mPouredAmount + (s16) (work->mCupLevel + 1);
        work->mFlags = work->mFlags & (0xffff & ~MEASURE_RICE_LANDED);
    }
    work->mFlags = work->mFlags & (0xffff & ~MEASURE_RICE_FALLING);
    work->mStateFrames = 0;
    gMeasureRicePictures.mSplashPicture->mX = -0x14;
    FreePictureAndClearPointer(&gMeasureRicePictures.mStreamPicture);
    if (gMeasureRiceVariant != 0) {
        gMeasureRicePictures.mStreamPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceFiles[1], 7, -1, 0);
    } else {
        gMeasureRicePictures.mStreamPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceFiles[1], -1, 9, 0);
    }
    PlacePicture(gMeasureRicePictures.mStreamPicture, -0x14, 0, 0xf);
    if (work->mPouredAmount >= work->mGoalAmount) {
        MeasureRiceSetResult();
        return;
    }
    work->mCupLevel = 0;
    FreePictureAndClearPointer(&gMeasureRicePictures.mCupPicture);
    newCup = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceFiles[1], 0, -1, 0);
    gMeasureRicePictures.mCupPicture = newCup;
    PlacePicture(newCup, 0xe2, 0x89, 0xb);
    hint = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceFiles[0], -1, 0, 0);
    gMeasureRicePictures.mHintPicture = hint;
    PlacePicture(hint, gMeasureRiceHintX, gMeasureRiceHintY, 0xc);
    work->mUpdateCallback = MeasureRicePlay;
}

void MeasureRiceSetResult(void) {
    struct MeasureRiceWork *work;
    s32 poured;
    s32 goal;
    s32 result;

    work = GetCurrentTask();
    poured = work->mPouredAmount;
    goal = work->mGoalAmount;
    result = (goal == poured && (work->mFlags & MEASURE_RICE_MISSED) == 0) ? STEP_RESULT_GOOD
             : (goal - 2 <= poured && poured <= goal + 5)                  ? STEP_RESULT_FAIR
                                                                           : STEP_RESULT_POOR;
    RecordStepResultWrapper(result);
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = MeasureRiceWaitEnd;
}

void MeasureRiceWaitEnd(void) {
    struct MeasureRiceWork *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

s32 MeasureRiceDoPicturesOverlap(struct Picture *first, struct Picture *second) {
    u8 firstRect[8];
    u8 secondRect[8];

    GetPictureRect(first, (struct Rect *) firstRect);
    GetPictureRect(second, (struct Rect *) secondRect);
    return DoRectsOverlap((struct Rect *) firstRect, (struct Rect *) secondRect);
}
