#include "steps/roll_dough.h"
#include "file_path_and_open_close_commands.h"
#include "animation_controller_frame_playback.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "system/touch.h"
#include "system/task_and_memory_block.h"
#include "menu/step_select.h"
#include "steps/separate_sprouts.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "graphics/picture.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "graphics/text.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "steps/tenderize.h"
#include "steps/stew.h"
#include "steps/melt_butter.h"
#include "steps/slice.h"
#include "steps/coat_foods.h"
#include "registers.h"
#include "steps/cook_amount.h"
#include "widgets/piece_counter.h"
#include "steps/pour_pot.h"
#include "cooking/cooking_state_and_save_data.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "widgets/yaji.h"
#include "widgets/button.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"

void RollDoughInit(void) {
    struct SceneTask *task;
    s32 variant;

    task = GetCurrentTask();
    variant = GetCooking()->mStepVariant;
    if (variant >= 3) {
        variant = 2;
    }
    gRollDoughVariant = variant;
    RollDoughLoadScreen();
    RollDoughLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    RequestNextScene(NULL);
    AddTask(RollDoughStart, 0x10);
    task->mUpdateCallback = UpdateSceneRequest;
    task->mExitCallback = RollDoughExit;
    SetDisplaysOn(1);
}

// 0: Sp10
// 1: MainFont
// 2: Font
struct PictureFiles gRollDoughFiles[3];

void RollDoughExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 4; i++) {
        (&gRollDoughPictures.mDoughPicture)[i] = NULL;
    }
    RollDoughRelease();
}

struct RollDoughLayout gRollDoughLayouts[3] = {{80, 40, 818, 2048, 5, 3, 80, 40, 104, 56},
                                               {80, 40, 818, 2048, 5, 3, 80, 40, 104, 56},
                                               {56, 56, 2048, 2048, 3, 5, 56, 56, 80, 80}};

s32 RollDoughLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/tonaki/bg/MG_bg54_a00b.NCGR", 0, "data/tonaki/bg/MG_bg54_a00b.NSCR"}, 0, 1, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 8, "data/tonaki/bg/MG_bg54_a00b.NCLR");
    if (gRollDoughVariant != 2) {
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) |
                         (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG2 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    } else {
        reg_GX_DISPCNT =
            (reg_GX_DISPCNT & ~DISPLAY_PLANES_MASK) | (DISPLAY_PLANE_BG0 | DISPLAY_PLANE_BG3 | DISPLAY_PLANE_OBJ);
    }
    power = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = power;
    return power;
}

void RollDoughLoad(void) {
    struct PictureFileNames pictureNames[3] = {
        {{0, 0, "data/tonaki/obj/MG052_sp10.NCBR", "data/tonaki/obj/MG052_sp10.NCER", "data/tonaki/obj/MG052_sp10.NANR",
          "data/tonaki/obj/MG052_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    SetPictureFileNumber(&pictureNames[0], 0x18, gRollDoughVariant + 0xa);
    LoadPictureFiles(&pictureNames[0], &gRollDoughFiles[0]);
    LoadPictureFiles(&pictureNames[1], &gRollDoughFiles[1]);
    LoadPictureFiles(&pictureNames[2], &gRollDoughFiles[2]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void RollDoughRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gRollDoughFiles[0];
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 3);
}

void RollDoughStart(void) {
    struct RollDoughWork *work;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mUnk_28 = 0;
    work->mWidthLevel = 0;
    work->mHeightLevel = 0;
    work->mSidewaysCellToggle = 0;
    work->mUpDownCellToggle = 0;
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(0x2ee);
    RollDoughPrintTitle();
    RollDoughCreatePictures();
    work->mUpdateCallback = RollDoughWaitStart;
}

void RollDoughWaitStart(void) {
    void (**work)();

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *work = RollDoughPlay;
}

s32 RollDoughPrintTitle(void) {
    return PrintStepTitle(&gRollDoughFiles[2]);
}

void RollDoughCreatePictures(void) {
    gRollDoughPictures.mDoughPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRollDoughFiles[0], 2, -1, PICTURE_SCALED);
    PlacePicture(gRollDoughPictures.mDoughPicture, 0x80, 0x60, 5);
    gRollDoughPictures.mDoughPicture->mScaleX = gRollDoughLayouts[gRollDoughVariant].mStartScaleX;
    gRollDoughPictures.mDoughPicture->mScaleY = gRollDoughLayouts[gRollDoughVariant].mStartScaleY;
    gRollDoughPictures.mArrowPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRollDoughFiles[0], 5, -1, 0);
    PlacePicture(gRollDoughPictures.mArrowPicture, 0x80, 0x60, 4);
    gRollDoughPictures.mOutlinePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRollDoughFiles[0], 0, -1, 0);
    PlacePicture(gRollDoughPictures.mOutlinePicture, 0x80, 0x60, 4);
    gRollDoughPictures.mPinPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRollDoughFiles[0], 0x14, -1, 0);
    PlacePicture(gRollDoughPictures.mPinPicture, -0xc8, 0x60, 3);
}

void RollDoughPlay(void) {
    struct RollDoughWork *work;
    struct Picture *dough;
    s32 scaledWidth;
    struct TouchState *touch;
    u16 halfWidth;
    s32 scaledHeight;
    u16 halfHeight;
    s32 widthLevelCount;
    s32 heightLevelCount;
    s32 maxHalfWidth;
    s32 maxHalfHeight;
    s32 flags;
    s32 grabY;
    s32 touchY;
    s32 heightLevel;
    s32 grabX;
    s32 touchX;
    s32 widthLevel;

    work = GetCurrentTask();
    touch = GetTouch();
    dough = gRollDoughPictures.mDoughPicture;
    scaledWidth = dough->mScaleX * gRollDoughLayouts[gRollDoughVariant].mHalfWidth;
    halfWidth = scaledWidth / 0x1000;
    scaledHeight = dough->mScaleY * gRollDoughLayouts[gRollDoughVariant].mHalfHeight;
    halfHeight = scaledHeight / 0x1000;
    widthLevelCount = gRollDoughLayouts[gRollDoughVariant].mWidthLevelCount;
    heightLevelCount = gRollDoughLayouts[gRollDoughVariant].mHeightLevelCount;
    maxHalfWidth = gRollDoughLayouts[gRollDoughVariant].mMaxHalfWidth;
    maxHalfHeight = gRollDoughLayouts[gRollDoughVariant].mMaxHalfHeight;
    if (GetClockState() == CLOCK_TIME_UP || halfWidth + halfHeight >= maxHalfWidth + maxHalfHeight) {
        RollDoughSetResult();
        return;
    }
    if (IsPicturePressed(gRollDoughPictures.mDoughPicture, FALSE) != FALSE) {
        work->mLastX = touch->mX;
        work->mLastY = touch->mY;
        work->mFlags = work->mFlags | ROLL_DOUGH_FLAG_GRABBED;
    }
    if (touch->mTouch != 1 || (work->mFlags & ROLL_DOUGH_FLAG_GRABBED) == 0) {
        flags = work->mFlags;
        if ((flags & ROLL_DOUGH_FLAG_GRABBED) != 0) {
            work->mFlags = flags & (0xffff & ~ROLL_DOUGH_FLAG_GRABBED);
        }
        return;
    }
    grabY = work->mLastY;
    touchY = touch->mY;
    if (touchY <= grabY - 8 || grabY + 8 <= touchY) {
        heightLevel = work->mHeightLevel;
        if (heightLevel >= heightLevelCount) {
            gRollDoughPictures.mArrowPicture->mX = -0xc8;
        } else {
            SetPictureCell(gRollDoughPictures.mArrowPicture, heightLevel + 6);
        }
        SetPictureCell(gRollDoughPictures.mPinPicture, work->mUpDownCellToggle + 0x14);
        gRollDoughPictures.mPinPicture->mX = 0x80;
        gRollDoughPictures.mPinPicture->mY = touch->mY;
        work->mUpdateCallback = RollDoughRollUpDown;
        return;
    }
    grabX = work->mLastX;
    touchX = touch->mX;
    if (touchX > grabX - 5 && grabX + 5 > touchX) {
        return;
    }
    widthLevel = work->mWidthLevel;
    if (widthLevel >= widthLevelCount) {
        gRollDoughPictures.mArrowPicture->mX = -0xc8;
    } else {
        SetPictureCell(gRollDoughPictures.mArrowPicture, widthLevel + 0xb);
    }
    SetPictureCell(gRollDoughPictures.mPinPicture, work->mSidewaysCellToggle + 0x12);
    gRollDoughPictures.mPinPicture->mX = touch->mX;
    gRollDoughPictures.mPinPicture->mY = 0x60;
    work->mUpdateCallback = RollDoughRollSideways;
}

void RollDoughRollSideways(void) {
    struct RollDoughWork *work;
    struct Picture *dough;
    s32 scaledWidth;
    struct TouchState *touch;
    u16 halfWidth;
    s32 scaledHeight;
    u16 halfHeight;
    s32 widthLevelCount;
    s32 heightLevelCount;
    s32 maxHalfWidth;
    s32 maxHalfHeight;
    s32 widthLevel;
    s32 flags;
    s32 rereadFlags;
    s32 endFlags;
    struct Picture *grownDough;
    s32 level;
    s32 doubledWidth;
    s32 nextLevel;
    s32 lastX;
    s32 pinX;

    work = GetCurrentTask();
    touch = GetTouch();
    dough = gRollDoughPictures.mDoughPicture;
    scaledWidth = dough->mScaleX * gRollDoughLayouts[gRollDoughVariant].mHalfWidth;
    halfWidth = scaledWidth / 0x1000;
    scaledHeight = dough->mScaleY * gRollDoughLayouts[gRollDoughVariant].mHalfHeight;
    halfHeight = scaledHeight / 0x1000;
    widthLevelCount = gRollDoughLayouts[gRollDoughVariant].mWidthLevelCount;
    heightLevelCount = gRollDoughLayouts[gRollDoughVariant].mHeightLevelCount;
    maxHalfWidth = gRollDoughLayouts[gRollDoughVariant].mMaxHalfWidth;
    maxHalfHeight = gRollDoughLayouts[gRollDoughVariant].mMaxHalfHeight;
    if (GetClockState() == CLOCK_TIME_UP || halfWidth + halfHeight >= maxHalfWidth + maxHalfHeight) {
        RollDoughSetResult();
        return;
    }
    if (touch->mTouch != 1) {
        gRollDoughPictures.mPinPicture->mX = -0xc8;
        widthLevel = work->mWidthLevel;
        if (widthLevel < widthLevelCount && work->mHeightLevel < heightLevelCount) {
            SetPictureCell(gRollDoughPictures.mArrowPicture, 5);
        } else if (work->mHeightLevel < heightLevelCount) {
            SetPictureCell(gRollDoughPictures.mArrowPicture, 6);
        } else if (widthLevel < widthLevelCount) {
            SetPictureCell(gRollDoughPictures.mArrowPicture, 0xb);
        }
        if (work->mWidthLevel < widthLevelCount || work->mHeightLevel < heightLevelCount) {
            gRollDoughPictures.mArrowPicture->mX = 0x80;
        } else {
            gRollDoughPictures.mArrowPicture->mX = -0xc8;
        }
        flags = work->mFlags;
        if ((flags & ROLL_DOUGH_FLAG_MIN_END) != 0) {
            work->mFlags = flags & (0xffff & ~ROLL_DOUGH_FLAG_MIN_END);
        }
        rereadFlags = work->mFlags;
        if ((rereadFlags & ROLL_DOUGH_FLAG_MAX_END) != 0) {
            work->mFlags = rereadFlags & (0xffff & ~ROLL_DOUGH_FLAG_MAX_END);
        }
        work->mUpdateCallback = RollDoughPlay;
        return;
    }
    gRollDoughPictures.mPinPicture->mX = touch->mX;
    if (gRollDoughPictures.mPinPicture->mX <= gRollDoughPictures.mDoughPicture->mX - halfWidth) {
        gRollDoughPictures.mPinPicture->mX = gRollDoughPictures.mDoughPicture->mX - halfWidth;
        work->mFlags |= ROLL_DOUGH_FLAG_MIN_END;
    } else if (gRollDoughPictures.mPinPicture->mX >= gRollDoughPictures.mDoughPicture->mX + halfWidth) {
        gRollDoughPictures.mPinPicture->mX = gRollDoughPictures.mDoughPicture->mX + halfWidth;
        work->mFlags |= ROLL_DOUGH_FLAG_MAX_END;
    }
    endFlags = work->mFlags;
    if ((endFlags & ROLL_DOUGH_FLAG_MIN_END) != 0 && (endFlags & ROLL_DOUGH_FLAG_MAX_END) != 0 &&
        halfWidth < maxHalfWidth) {
        work->mFlags = endFlags & (0xffff & ~ROLL_DOUGH_FLAG_MIN_END);
        work->mFlags = work->mFlags & (0xffff & ~ROLL_DOUGH_FLAG_MAX_END);
        PlaySoundEffect(0x1e);
        grownDough = gRollDoughPictures.mDoughPicture;
        grownDough->mScaleX = grownDough->mScaleX + 0x199;
        level = work->mWidthLevel;
        if (level < widthLevelCount) {
            doubledWidth =
                gRollDoughPictures.mDoughPicture->mScaleX * (gRollDoughLayouts[gRollDoughVariant].mHalfWidth << 1);
            if ((u16) (doubledWidth / 0x1000) >= gRollDoughPictures.mArrowPicture->mWidth) {
                work->mWidthLevel = level + 1;
                nextLevel = work->mWidthLevel;
                if (nextLevel >= widthLevelCount) {
                    gRollDoughPictures.mArrowPicture->mX = -0xc8;
                } else {
                    SetPictureCell(gRollDoughPictures.mArrowPicture, nextLevel + 0xb);
                }
            }
        }
    }
    lastX = work->mLastX;
    pinX = gRollDoughPictures.mPinPicture->mX;
    if (pinX > lastX - 3 && lastX + 3 > pinX) {
        return;
    }
    work->mSidewaysCellToggle = work->mSidewaysCellToggle ^ 1;
    SetPictureCell(gRollDoughPictures.mPinPicture, work->mSidewaysCellToggle + 0x12);
    work->mLastX = gRollDoughPictures.mPinPicture->mX;
}

void RollDoughRollUpDown(void) {
    struct RollDoughWork *work;
    struct Picture *dough;
    s32 scaledWidth;
    struct TouchState *touch;
    s32 scaledHeight;
    u16 halfWidth;
    u16 halfHeight;
    s32 widthLevelCount;
    s32 heightLevelCount;
    s32 maxHalfWidth;
    s32 maxHalfHeight;
    s32 widthLevel;
    s32 flags;
    s32 rereadFlags;
    s32 endFlags;
    struct Picture *grownDough;
    s32 level;
    s32 doubledHeight;
    s32 nextLevel;
    s32 lastY;
    s32 pinY;

    work = GetCurrentTask();
    touch = GetTouch();
    dough = gRollDoughPictures.mDoughPicture;
    scaledWidth = dough->mScaleX * gRollDoughLayouts[gRollDoughVariant].mHalfWidth;
    halfWidth = scaledWidth / 0x1000;
    scaledHeight = dough->mScaleY * gRollDoughLayouts[gRollDoughVariant].mHalfHeight;
    halfHeight = scaledHeight / 0x1000;
    widthLevelCount = gRollDoughLayouts[gRollDoughVariant].mWidthLevelCount;
    heightLevelCount = gRollDoughLayouts[gRollDoughVariant].mHeightLevelCount;
    maxHalfWidth = gRollDoughLayouts[gRollDoughVariant].mMaxHalfWidth;
    maxHalfHeight = gRollDoughLayouts[gRollDoughVariant].mMaxHalfHeight;
    if (GetClockState() == CLOCK_TIME_UP || halfWidth + halfHeight >= maxHalfWidth + maxHalfHeight) {
        RollDoughSetResult();
        return;
    }
    if (touch->mTouch != 1) {
        gRollDoughPictures.mPinPicture->mX = -0xc8;
        widthLevel = work->mWidthLevel;
        if (widthLevel < widthLevelCount && work->mHeightLevel < heightLevelCount) {
            SetPictureCell(gRollDoughPictures.mArrowPicture, 5);
        } else if (work->mHeightLevel < heightLevelCount) {
            SetPictureCell(gRollDoughPictures.mArrowPicture, 6);
        } else if (widthLevel < widthLevelCount) {
            SetPictureCell(gRollDoughPictures.mArrowPicture, 0xb);
        }
        if (work->mWidthLevel < widthLevelCount || work->mHeightLevel < heightLevelCount) {
            gRollDoughPictures.mArrowPicture->mX = 0x80;
        } else {
            gRollDoughPictures.mArrowPicture->mX = -0xc8;
        }
        flags = work->mFlags;
        if ((flags & ROLL_DOUGH_FLAG_MIN_END) != 0) {
            work->mFlags = flags & (0xffff & ~ROLL_DOUGH_FLAG_MIN_END);
        }
        rereadFlags = work->mFlags;
        if ((rereadFlags & ROLL_DOUGH_FLAG_MAX_END) != 0) {
            work->mFlags = rereadFlags & (0xffff & ~ROLL_DOUGH_FLAG_MAX_END);
        }
        work->mUpdateCallback = RollDoughPlay;
        return;
    }
    gRollDoughPictures.mPinPicture->mY = touch->mY;
    if (gRollDoughPictures.mPinPicture->mY <= gRollDoughPictures.mDoughPicture->mY - halfHeight) {
        gRollDoughPictures.mPinPicture->mY = gRollDoughPictures.mDoughPicture->mY - halfHeight;
        work->mFlags |= ROLL_DOUGH_FLAG_MIN_END;
    } else if (gRollDoughPictures.mPinPicture->mY >= gRollDoughPictures.mDoughPicture->mY + halfHeight) {
        gRollDoughPictures.mPinPicture->mY = gRollDoughPictures.mDoughPicture->mY + halfHeight;
        work->mFlags |= ROLL_DOUGH_FLAG_MAX_END;
    }
    endFlags = work->mFlags;
    if ((endFlags & ROLL_DOUGH_FLAG_MIN_END) != 0 && (endFlags & ROLL_DOUGH_FLAG_MAX_END) != 0 &&
        halfHeight < maxHalfHeight) {
        work->mFlags = endFlags & (0xffff & ~ROLL_DOUGH_FLAG_MIN_END);
        work->mFlags = work->mFlags & (0xffff & ~ROLL_DOUGH_FLAG_MAX_END);
        PlaySoundEffect(0x1e);
        grownDough = gRollDoughPictures.mDoughPicture;
        grownDough->mScaleY = grownDough->mScaleY + 0x199;
        level = work->mHeightLevel;
        if (level < heightLevelCount) {
            doubledHeight =
                gRollDoughPictures.mDoughPicture->mScaleY * (gRollDoughLayouts[gRollDoughVariant].mHalfHeight << 1);
            if ((u16) (doubledHeight / 0x1000) >= gRollDoughPictures.mArrowPicture->mHeight) {
                work->mHeightLevel = level + 1;
                nextLevel = work->mHeightLevel;
                if (nextLevel >= heightLevelCount) {
                    gRollDoughPictures.mArrowPicture->mX = -0xc8;
                } else {
                    SetPictureCell(gRollDoughPictures.mArrowPicture, nextLevel + 6);
                }
            }
        }
    }
    lastY = work->mLastY;
    pinY = gRollDoughPictures.mPinPicture->mY;
    if (pinY > lastY - 3 && lastY + 3 > pinY) {
        return;
    }
    work->mUpDownCellToggle = work->mUpDownCellToggle ^ 1;
    SetPictureCell(gRollDoughPictures.mPinPicture, work->mUpDownCellToggle + 0x14);
    work->mLastY = gRollDoughPictures.mPinPicture->mY;
}

s16 gRollDoughVariant;
struct RollDoughPictures gRollDoughPictures;

// Rates how close the rolled dough came to its frame.
void RollDoughSetResult(void) {
    struct RollDoughWork *work;
    s16 frameHalfHeight;
    u16 halfWidth;
    u16 halfHeight;
    s32 excessWidth;
    s32 excessHeight;
    s32 levelCount;
    s32 level;
    s32 result;

    work = GetCurrentTask();
    frameHalfHeight = gRollDoughLayouts[gRollDoughVariant].mFrameHalfHeight;
    halfWidth = gRollDoughPictures.mDoughPicture->mScaleX * gRollDoughLayouts[gRollDoughVariant].mHalfWidth / 0x1000;
    halfHeight = gRollDoughPictures.mDoughPicture->mScaleY * gRollDoughLayouts[gRollDoughVariant].mHalfHeight / 0x1000;
    excessWidth = halfWidth >= gRollDoughLayouts[gRollDoughVariant].mFrameHalfWidth
                      ? (u16) (halfWidth - gRollDoughLayouts[gRollDoughVariant].mFrameHalfWidth)
                      : 0;
    excessHeight = halfHeight >= frameHalfHeight ? (u16) (halfHeight - frameHalfHeight) : 0;
    levelCount = (u16) gRollDoughLayouts[gRollDoughVariant].mWidthLevelCount +
                 (u16) gRollDoughLayouts[gRollDoughVariant].mHeightLevelCount;
    level = work->mWidthLevel + work->mHeightLevel;
    if (level >= levelCount && excessWidth + excessHeight == 0) {
        result = STEP_RESULT_GOOD;
    } else if (level >= levelCount / 2) {
        result = STEP_RESULT_FAIR;
    } else {
        result = STEP_RESULT_POOR;
    }
    RecordStepResultWrapper(result);
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = RollDoughWaitEnd;
}

void RollDoughWaitEnd(void) {
    struct RollDoughWork *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}
