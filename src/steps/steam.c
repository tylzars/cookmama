#include "steps/steam.h"
#include "file_path_and_open_close_commands.h"
#include "animation_controller_frame_playback.h"
#include "system/main.h"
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
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "steps/tenderize.h"
#include "steps/stew.h"
#include "steps/melt_butter.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "registers.h"

struct SteamRect gSteamFlapRects[4] = {
    {0x88, 0x27, 0xb8, 0x97}, {0x24, 0x83, 0x94, 0xb3}, {8, 0x27, 0x38, 0x97}, {0x24, 0xf, 0x94, 0x3f}};

struct SteamPictures gSteamPictures;
s32 gSteamVariant;

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s32 gSteamUnused;

// [0] sp01
// [1] sp02
// [2] sp10
// [3] ksp00
// [4] main font
// [5] font
struct PictureFiles gSteamFiles[6];

void SteamInit(void) {
    struct SceneTask *work;
    s32 variant;

    work = GetCurrentTask();
    variant = GetCooking()->mStepVariant;
    if (variant >= 2) {
        variant = 1;
    }
    gSteamVariant = variant;
    SteamLoadScreen();
    SteamLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    RequestNextScene(NULL);
    AddTask(SteamStart, 0x10);
    work->mUpdateCallback = UpdateSceneRequest;
    work->mExitCallback = SteamExit;
    SetDisplaysOn(1);
}

void SteamExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x17; i++) {
        gSteamPictures.mPictures[i] = NULL;
    }
    SteamRelease();
}

s32 SteamLoadScreen(void) {
    s32 powerControl;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg03_a00a.NCGR", "data/com/bg/MG_bg03_a00a.NCLR", "data/com/bg/MG_bg03_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg03_a00b.NCGR", 0, "data/com/bg/MG_bg03_a00b.NSCR"}, 0, 1, 5},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 8, "data/com/bg/MG_bg03_a00b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                     (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    powerControl = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = powerControl;
    return powerControl;
}

void SteamLoad(void) {
    struct PictureFileNames pictureNames[6] = {
        {{0, 0, "data/tonaki/obj/MG027_sp01.NCBR", "data/tonaki/obj/MG027_sp01.NCER", "data/tonaki/obj/MG027_sp01.NANR",
          "data/tonaki/obj/MG027_sp01.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG027_sp02.NCBR", "data/tonaki/obj/MG027_sp02.NCER", "data/tonaki/obj/MG027_sp02.NANR",
          "data/tonaki/obj/MG027_sp02.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG027_sp10.NCBR", "data/tonaki/obj/MG027_sp10.NCER", 0,
          "data/tonaki/obj/MG027_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    SetPictureFileNumber(&pictureNames[2], 0x18, gSteamVariant + 0xa);
    LoadPictureFiles(&pictureNames[0], &gSteamFiles[0]);
    LoadPictureFiles(&pictureNames[1], &gSteamFiles[1]);
    LoadPictureFiles(&pictureNames[2], &gSteamFiles[2]);
    LoadPictureFiles(&pictureNames[3], &gSteamFiles[3]);
    LoadPictureFiles(&pictureNames[4], &gSteamFiles[4]);
    LoadPictureFiles(&pictureNames[5], &gSteamFiles[5]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void SteamRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gSteamFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 6);
}

void SteamStart(void) {
    struct SteamWork *work;
    struct RandomState *random;
    struct RandomState *otherRandom;
    s32 i;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mUnk_2c = 0;
    work->mHeldIndex = -1;
    work->mPlacedCount = 0;
    if (gSteamVariant == 0) {
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        work->mItemCount = (u16) (((random->mValue >> 0x10) * 5) >> 0x10) + 3;
    } else {
        otherRandom = GetRandomState();
        otherRandom->mValue = otherRandom->mMultiplier * otherRandom->mValue + otherRandom->mIncrement;
        work->mItemCount = (u16) (((otherRandom->mValue >> 0x10) * 3) >> 0x10) + 2;
    }
    work->mUnk_30 = work->mItemCount + 5;
    work->mStagePlacedCount = 0;
    for (i = 0; i < 0xd; i++) {
        work->mIsPlaced[i] = FALSE;
    }
    SteamPrintTitle();
    SteamCreatePictures();
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_RUNNING);
    SetClockFrameCount(0x640);
    work->mUpdateCallback = SteamWaitStart;
}

void SteamWaitStart(void) {
    void (**work)();

    work = GetCurrentTask();
    if (IsIntroPlaying() == 0) {
        *work = SteamPlay;
    }
}

s32 SteamPrintTitle(void) {
    return PrintStepTitle(&gSteamFiles[5]);
}

void SteamCreatePictures(void) {
    struct SteamWork *work;
    s32 i;
    s32 itemY;
    s32 index;

    work = GetCurrentTask();
    gSteamPictures.mPictures[0xe] = CreatePicture(PICTURE_KIND_3D_CELL, &gSteamFiles[1], 0, -1, 0);
    PlacePicture(gSteamPictures.mPictures[0xe], 0x5d, 0x60, work->mItemCount + 0x13);
    for (i = 0; i < 4; i++) {
        index = i + 1;
        gSteamPictures.mPictures[index] = CreatePicture(PICTURE_KIND_3D_CELL, &gSteamFiles[1], 2, -1, PICTURE_ROTATED);
        gSteamPictures.mPictures[index]->mAngle = i * 0xffff / 4;
    }
    PlacePicture(gSteamPictures.mPictures[0x1], 0x5d, 0x61, 0x12);
    PlacePicture(gSteamPictures.mPictures[0x2], 0x5c, 0x60, 0x11);
    PlacePicture(gSteamPictures.mPictures[0x3], 0x5d, 0x5f, 0x10);
    PlacePicture(gSteamPictures.mPictures[0x4], 0x5e, 0x60, 0xf);
    gSteamPictures.mPictures[0xd] = CreatePicture(PICTURE_KIND_3D_CELL, &gSteamFiles[0], 2, -1, 0);
    PlacePicture(gSteamPictures.mPictures[0xd], 0x14, 0xb6, 0x10);
    for (i = 0; i < work->mItemCount; i++) {
        itemY = i * 0xf + 0x32;
        index = i + 5;
        gSteamPictures.mPictures[index] = CreatePicture(PICTURE_KIND_3D_CELL, &gSteamFiles[2], 1, -1, 0);
        PlacePicture(gSteamPictures.mPictures[index], 0xe6, itemY, work->mItemCount + 0x10 - i);
    }
    gSteamPictures.mPictures[0x16] = CreatePicture(PICTURE_KIND_3D_CELL, &gSteamFiles[0], 1, -1, 0);
    PlacePicture(gSteamPictures.mPictures[0x16], 0xe6, 0x64, work->mItemCount + 0x17);
    gSteamPictures.mPictures[0] = CreatePicture(PICTURE_KIND_3D_CELL, &gSteamFiles[0], 0, -1, 0);
    PlacePicture(gSteamPictures.mPictures[0], 0xb4, 0xa, work->mItemCount + 0x16);
    for (i = 0; i < 4; i++) {
        index = i + 0x12;
        gSteamPictures.mPictures[index] = CreatePicture(PICTURE_KIND_3D_CELL, &gSteamFiles[0], -1, 8, 0);
        gSteamPictures.mPictures[index]->mX = -0x32;
    }
    for (i = 0; i < 3; i++) {
        index = i + 0xf;
        gSteamPictures.mPictures[index] = CreatePicture(PICTURE_KIND_3D_CELL, &gSteamFiles[3], -1, 6, 0);
        PlacePicture(gSteamPictures.mPictures[index], -0x32, 0x60, 1);
    }
    SteamPlaceGuides();
}

void SteamPlay(void) {
    struct SteamWork *work;
    struct TouchState *touch;
    struct TouchPoint *press;
    s32 i;
    s32 index;

    work = GetCurrentTask();
    touch = GetTouch();
    press = GetPressedTouch();
    if (GetClockState() == CLOCK_TIME_UP) {
        RecordStepResultWrapper(STEP_RESULT_POOR);
        SetClockState(CLOCK_STOPPED);
        work->mUpdateCallback = SteamWaitEnd;
        return;
    }
    if ((work->mFlags & STEAM_CLOTH_CLOSED) != 0 && SteamDragPicture(0, 0, STEAM_LID_ON, 8, 0x36) != 0) {
        return;
    }
    if ((work->mFlags & STEAM_ITEMS_IN) == 0) {
        for (i = 0; i < work->mItemCount; i++) {
            if (SteamDragPicture(i + 5, work->mItemCount, STEAM_ITEMS_IN, 0x24, 0) != 0) {
                return;
            }
        }
    }
    if ((work->mFlags & STEAM_ITEMS_IN) != 0) {
        for (i = 0; i < 4; i++) {
            index = i + 1;
            if (work->mIsPlaced[index] == FALSE && press->mPressed == 1 && gSteamFlapRects[i].mLeft <= touch->mX &&
                touch->mX <= gSteamFlapRects[i].mRight && gSteamFlapRects[i].mTop <= touch->mY &&
                touch->mY <= gSteamFlapRects[i].mBottom) {
                SetPictureAnim(gSteamPictures.mPictures[index], 0);
                work->mPlacedCount++;
                work->mStagePlacedCount++;
                gSteamPictures.mPictures[index]->mPriority = 0x10 - work->mPlacedCount;
                PlaySoundEffect(0x21);
                gSteamPictures.mPictures[i + 0x12]->mX = -0x32;
                if (work->mStagePlacedCount == 4) {
                    work->mFlags |= STEAM_CLOTH_CLOSED;
                    work->mStagePlacedCount = 0;
                    SteamPlaceGuides();
                }
                work->mIsPlaced[index] = TRUE;
            }
        }
    }
    if (press->mPressed != 1) {
        return;
    }
    if (gSteamPictures.mPictures[0xd]->mX - 0x19 > press->mX) {
        return;
    }
    if (press->mX > gSteamPictures.mPictures[0xd]->mX + 0x19) {
        return;
    }
    if (gSteamPictures.mPictures[0xd]->mY - 0xf > press->mY) {
        return;
    }
    if (press->mY > gSteamPictures.mPictures[0xd]->mY + 0xf) {
        return;
    }
    SetPictureCell(gSteamPictures.mPictures[0xd], 3);
    if ((work->mFlags & STEAM_LID_ON) != 0) {
        gSteamPictures.mPictures[0x12]->mX = -0x32;
    }
    PlaySoundEffect(0x38);
    RecordStepResultWrapper((work->mFlags & STEAM_LID_ON) != 0 ? STEP_RESULT_GOOD : STEP_RESULT_POOR);
    SetClockState(CLOCK_STOPPED);
    work->mFlags |= STEAM_SWITCHED_ON;
    work->mUpdateCallback = SteamWaitEnd;
}

static inline u16 SteamRandom(u16 bound) {
    struct RandomState *random;

    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    if (bound == 0) {
        return random->mValue >> 0x10;
    }
    return ((random->mValue >> 0x10) * bound) >> 0x10;
}

BOOL SteamDragPicture(s32 index, s32 needed, s32 doneFlag, s32 radius, s32 sound) {
    struct SteamWork *work;
    struct TouchState *touch;
    BOOL isOverlapping;
    s32 tries;
    s32 radiusSquared;
    s16 offsetY;
    s16 offsetX;
    s32 i;
    s32 range;
    BOOL isClear;
    s32 j;

    work = GetCurrentTask();
    touch = GetTouch();
    isOverlapping = FALSE;
    if (work->mHeldIndex == -1 && IsPicturePressed(gSteamPictures.mPictures[index], isOverlapping) != 0) {
        work->mHeldIndex = index;
        work->mHeldStartX = gSteamPictures.mPictures[index]->mX;
        work->mHeldStartY = gSteamPictures.mPictures[index]->mY;
        work->mHeldStartPriority = gSteamPictures.mPictures[index]->mPriority;
        PlaySoundEffect(0xb);
    }
    if (work->mHeldIndex == index) {
        if (touch->mTouch == 1) {
            gSteamPictures.mPictures[index]->mX = touch->mX;
            gSteamPictures.mPictures[index]->mY = touch->mY;
            gSteamPictures.mPictures[index]->mPriority = 0;
            gSteamPictures.mPictures[0x12]->mX = -0x32;
            gSteamPictures.mPictures[0x13]->mX = -0x32;
            return TRUE;
        }
        radiusSquared = radius * radius;
        offsetY = gSteamPictures.mPictures[index]->mY - gSteamPictures.mPictures[0xe]->mY;
        offsetX = gSteamPictures.mPictures[index]->mX - gSteamPictures.mPictures[0xe]->mX;
        if (offsetX * offsetX + offsetY * offsetY < radiusSquared) {
            if ((work->mFlags & STEAM_ITEMS_IN) == 0) {
                for (i = 0; i < work->mItemCount; i++) {
                    if (SteamDoPicturesOverlap(gSteamPictures.mPictures[index], gSteamPictures.mPictures[i + 5], 0) !=
                            0 &&
                        index != i + 5) {
                        isOverlapping = TRUE;
                        break;
                    }
                }
            }
            if (isOverlapping == TRUE) {
                range = radius * 2;
                for (tries = 0; tries < 0x2710; tries++) {
                    isClear = TRUE;
                    gSteamPictures.mPictures[index]->mX =
                        gSteamPictures.mPictures[0xe]->mX - radius + SteamRandom(range);
                    gSteamPictures.mPictures[index]->mY =
                        gSteamPictures.mPictures[0xe]->mY - radius + SteamRandom(range);
                    for (j = 0; j < work->mItemCount; j++) {
                        if (SteamDoPicturesOverlap(gSteamPictures.mPictures[index], gSteamPictures.mPictures[j + 5],
                                                   0) != 0 &&
                            index != j + 5) {
                            isClear = FALSE;
                            break;
                        }
                    }
                    offsetY = gSteamPictures.mPictures[index]->mY - gSteamPictures.mPictures[0xe]->mY;
                    offsetX = gSteamPictures.mPictures[index]->mX - gSteamPictures.mPictures[0xe]->mX;
                    if (offsetX * offsetX + offsetY * offsetY < radiusSquared && isClear == TRUE) {
                        break;
                    }
                }
                if (tries == 0x2710) {
                    work->mHeldIndex = -1;
                    SteamPlaceGuides();
                    gSteamPictures.mPictures[index]->mX = work->mHeldStartX;
                    gSteamPictures.mPictures[index]->mY = work->mHeldStartY;
                    gSteamPictures.mPictures[index]->mPriority = work->mHeldStartPriority;
                    return FALSE;
                }
            }
            if (work->mIsPlaced[index] == FALSE) {
                work->mStagePlacedCount++;
                work->mPlacedCount++;
            }
            if (work->mStagePlacedCount >= needed) {
                work->mFlags |= doneFlag;
                work->mStagePlacedCount = 0;
            }
            if (sound != 0) {
                PlaySoundEffect(sound);
            }
            if (index == 0) {
                gSteamPictures.mPictures[index]->mPriority = 3;
            } else {
                gSteamPictures.mPictures[index]->mPriority = 0x10;
            }
            work->mIsPlaced[index] = TRUE;
        } else {
            gSteamPictures.mPictures[index]->mX = work->mHeldStartX;
            gSteamPictures.mPictures[index]->mY = work->mHeldStartY;
            gSteamPictures.mPictures[index]->mPriority = work->mHeldStartPriority;
        }
        work->mHeldIndex = -1;
        SteamPlaceGuides();
    }
    return FALSE;
}

void SteamWaitEnd(void) {
    struct SteamWork *work;
    s32 flags;
    s32 i;
    s32 index;
    struct RandomState *random;
    struct RandomState *randomX;

    work = GetCurrentTask();
    GetPressedTouch();
    flags = work->mFlags;
    if ((flags & STEAM_SWITCHED_ON) != 0 && (flags & STEAM_LID_ON) != 0) {
        for (i = 0; i < 3; i++) {
            index = i + 0xf;
            if (IsPictureAnimFinished(gSteamPictures.mPictures[index]) != 0) {
                random = GetRandomState();
                random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                if ((u16) ((u32) ((random->mValue >> 0x10) * 0xa) >> 0x10) == 0) {
                    SetPictureAnim(gSteamPictures.mPictures[index], 6);
                    randomX = GetRandomState();
                    randomX->mValue = randomX->mMultiplier * randomX->mValue + randomX->mIncrement;
                    gSteamPictures.mPictures[index]->mX =
                        (u16) ((u32) ((randomX->mValue >> 0x10) * 0x50) >> 0x10) + 0x58;
                }
            }
        }
    }
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

BOOL SteamDoPicturesOverlap(void *picture, void *other, s32 inset) {
    struct Rect rect;
    struct Rect otherRect;

    GetPictureRect(picture, &rect);
    GetPictureRect(other, &otherRect);
    rect.mLeft = rect.mLeft + inset;
    rect.mRight = rect.mRight - inset;
    rect.mTop = rect.mTop + inset;
    rect.mBottom = rect.mBottom - inset;
    return DoRectsOverlap(&rect, &otherRect);
}

void SteamPlaceGuides(void) {
    s32 flags;
    s32 i;
    s32 index;

    flags = ((struct SteamWork *) GetCurrentTask())->mFlags;
    if ((flags & STEAM_ITEMS_IN) == 0) {
        PlacePicture(gSteamPictures.mPictures[0x12], 0xe6, 0x1e, 1);
        return;
    }
    if ((flags & STEAM_CLOTH_CLOSED) == 0) {
        SetPictureAnim(gSteamPictures.mPictures[0x12], 8);
        SetPictureAnim(gSteamPictures.mPictures[0x13], 8);
        PlacePicture(gSteamPictures.mPictures[0x12], 0xa0, 0x5f, 1);
        PlacePicture(gSteamPictures.mPictures[0x13], 0x5c, 0x91, 1);
        PlacePicture(gSteamPictures.mPictures[0x14], 0x20, 0x5f, 1);
        PlacePicture(gSteamPictures.mPictures[0x15], 0x5c, 0x13, 1);
        return;
    }
    if ((flags & STEAM_LID_ON) == 0) {
        i = 2;
        do {
            index = i + 0x12;
            i++;
            gSteamPictures.mPictures[index]->mX = -0x32;
        } while (i < 4);
        SetPictureAnim(gSteamPictures.mPictures[0x12], 2);
        SetPictureAnim(gSteamPictures.mPictures[0x13], 0xa);
        PlacePicture(gSteamPictures.mPictures[0x12], 0xb4, 0, 1);
        PlacePicture(gSteamPictures.mPictures[0x13], 0x82, 0x3c, 1);
        return;
    }
    gSteamPictures.mPictures[0x13]->mX = -0x32;
    SetPictureAnim(gSteamPictures.mPictures[0x12], 8);
    PlacePicture(gSteamPictures.mPictures[0x12], 0x14, 0xa2, 1);
}
