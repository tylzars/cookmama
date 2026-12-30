#include "steps/slice_onion.h"
#include "animation_controller_frame_playback.h"
#include "fixed_arctangent.h"
#include "system/main.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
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
#include "menu/clamp_press_helpers_and_info_menu.h"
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
#include "widgets/button.h"
#include "steps/tenderize.h"
#include "steps/stew.h"
#include "steps/pan_fry.h"
#include "widgets/caption_and_heat_knob.h"
#include "steps/melt_butter.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "steps/slice_up.h"
#include "registers.h"

// [0] sp00
// [1] sp11
// [2] main font
// [3] font
struct PictureFiles gSliceOnionFiles[4];

struct SliceOnionLayout *gSliceOnionLayout;
struct SliceOnionCutBox gSliceOnionCutBox;
struct Picture *gSliceOnionPictures[22];

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s32 gSliceOnionUnused2;

// No code reads it and the link drops it: only the order of this file's data shows it. Name and type are a guess.
static s32 gSliceOnionUnused1;

s32 gSliceOnionTextIndex;

void SliceOnionInit(void) {
    struct SliceOnionInitWork *work;

    work = GetCurrentTask();
    SliceOnionLoadScreen();
    SliceOnionLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(TRUE);
    PrintStepTitle(&gSliceOnionFiles[3]);
    work->mUnk_30 = 0;
    work->mUnk_3c = 0;
    work->mUnk_3a = 0;
    gSliceOnionLayout = gSliceOnionLayoutData;
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(0x190);
    RequestNextScene(NULL);
    AddTask(SliceOnionStart, 0x10);
    work->mUpdateCallback = UpdateSceneRequest;
    work->mExitCallback = SliceOnionExit;
    SetDisplaysOn(1);
}

void SliceOnionExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x16; i++) {
        gSliceOnionPictures[i] = NULL;
    }
    SliceOnionRelease();
}

s32 SliceOnionLoadScreen(void) {
    s32 powerControl;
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
    powerControl = reg_GX_POWCNT & ~POWER_MAIN_ENGINE_ON_TOP;
    reg_GX_POWCNT = powerControl;
    return powerControl;
}

struct SliceOnionLayout gSliceOnionLayoutData[21] = {
    {2, {1}, {{0, -20}, {0, 25}}},
    {1, {0}, {0}},
    {1, {1}, {0}},
    {3, {1, 1}, {{0, -12}, {0, 12}}},
    {4, {1, 1, 1}, {{0, -24}, {0}, {0, 24}}},
    {2, {0, 1}, {0}},
    {3, {2, 3, 1}, {0}},
    {8, {0, 0, 0, 0, 0, 0, 4, 4}, {{40}, {24}, {8}, {-8}, {-24}, {-40}, {0, -16}}},
    {2, {0, 1}, {0}},
    {1, {0}, {0}},
    {2, {1, 1}, {{0}, {0, 24}}},
    {2, {1, 1}, {{0}, {0, 12}}},
    {1, {0}, {{-64}}},
    {6, {0}, {{72}, {48}, {24}, {0}, {-24}, {-48}}},
    {7, {2, 2, 2, 2, 2, 2, 2}, {{48}, {32}, {16}, {0}, {-16}, {-32}, {-48}}},
    {9, {0}, {{66}, {50}, {35}, {20}, {3}, {-10}, {-28}, {-44}, {-60}}},
    {2, {1, 1}, {{0, -24}, {0, 8}}},
    {10, {0}, {{-16, -16}, {16, -8}, {-20}, {20}, {-25, -8}, {23, 8}, {-20, 20}, {20, 20}, {-16, 24}, {12, 24}}},
    {4, {0, 0, 0, 4}, {{40}, {0}, {-40}}},
    {4, {0}, {{32}, {8}, {-16}, {-40}}},
    {5, {0, 0, 0, 0, 4}, {{48}, {16}, {-16}, {-48}}},
};

void SliceOnionLoad(void) {
    struct PictureFileNames pictureNames[4] = {
        {{0, 0, "data/tonaki/obj/MG014_sp00.NCBR", "data/tonaki/obj/MG014_sp00.NCER", "data/tonaki/obj/MG014_sp00.NANR",
          "data/tonaki/obj/MG014_sp00.NCLR"}},
        {{1, "data/tonaki/obj/MG014_sp11.NCGR", 0, "data/tonaki/obj/MG014_sp11.NCER", "data/tonaki/obj/MG014_sp11.NANR",
          "data/tonaki/obj/MG014_sp11.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 20992, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 20992, 1024}},
    };

    LoadPictureFiles(&pictureNames[0], &gSliceOnionFiles[0]);
    LoadPictureFiles(&pictureNames[1], &gSliceOnionFiles[1]);
    LoadPictureFiles(&pictureNames[2], &gSliceOnionFiles[2]);
    LoadPictureFiles(&pictureNames[3], &gSliceOnionFiles[3]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void SliceOnionRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = gSliceOnionFiles;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void SliceOnionStart(void) {
    struct SliceOnionWork *work;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mCutCount = 0;
    work->mPieceIndex = 0;
    work->mStateFrames = 0;
    NopSliceOnion();
    SliceOnionCreatePictures();
    work->mUpdateCallback = SliceOnionWaitStart;
}

void SliceOnionWaitStart(void) {
    void (**updateSlot)();

    updateSlot = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateSlot = SliceOnionPlayShowLines;
}

void SliceOnionPlayShowLines(void) {
    struct SliceOnionWork *work;
    s32 i;
    s32 layer;
    s32 anim;
    s32 priority;
    s32 alpha;
    s32 cell;
    s32 slot;
    struct SliceOnionLayout *layout;
    struct Picture *onion;
    u32 windows;

    work = GetCurrentTask();
    GetPressedTouch();
    SetClockState(CLOCK_RUNNING);
    i = 0;
    if (gSliceOnionLayout->mLineCount > 0) {
        layer = PICTURE_KIND_3D_CELL;
        anim = 0;
        priority = 0;
        alpha = 0;
        cell = -1;
        do {
            DeleteText(PICTURE_KIND_MAIN, gSliceOnionTextIndex);
            slot = i + 7;
            gSliceOnionPictures[slot] = CreatePicture(layer, &gSliceOnionFiles[0], cell, anim, PICTURE_SUB_OBJ_MODE);
            layout = gSliceOnionLayout;
            SetPictureAnim(gSliceOnionPictures[slot], layout->mLineKinds[i % layout->mLineCount]);
            onion = gSliceOnionPictures[work->mPieceIndex];
            PlacePicture(gSliceOnionPictures[slot], (s16) (onion->mX + gSliceOnionLayout->mLineOffsets[i].mX),
                         (s16) (onion->mY + gSliceOnionLayout->mLineOffsets[i].mY), priority);
            i++;
            gSliceOnionPictures[slot]->mAlpha = alpha;
        } while (i < gSliceOnionLayout->mLineCount);
    }
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_WINDOWS_MASK) | DISPLAY_WINDOW_OBJ;
    windows = (reg_G2_WINOUT & ~0x3f00) | 0x1700;
    reg_G2_WINOUT = windows | 0x2000;
    windows = (reg_G2_WINOUT & ~0x3f) | 0xd;
    reg_G2_WINOUT = windows | 0x20;
    SliceOnionSetCutBox(gSliceOnionLayout->mLineKinds[0]);
    work->mStateFrames = 0;
    work->mUpdateCallback = SliceOnionPlayCut;
}

s32 NopSliceOnion(s32 value) {
    return value;
}

void SliceOnionCreatePictures(void) {
    struct SliceOnionWork *work;
    s32 offsetX;
    s32 i;
    u32 windows;

    work = GetCurrentTask();
    offsetX = work->mLastOnionIndex == 0 ? 0 : 0x10;
    for (i = 0; i < work->mLastOnionIndex + 1; i++) {
        gSliceOnionPictures[i + 0x11] = CreatePicture(PICTURE_KIND_MAIN, &gSliceOnionFiles[1], 5, -1, 0);
        PlacePicture(gSliceOnionPictures[i + 0x11], 0x82 - offsetX + i * offsetX * 2, 0x50, 1);
        SetPictureWindowMode(gSliceOnionPictures[i + 0x11]);
        gSliceOnionPictures[i] = CreatePicture(PICTURE_KIND_MAIN, &gSliceOnionFiles[1], 4, -1, 0);
        PlacePicture(gSliceOnionPictures[i], 0x82 - offsetX + i * offsetX * 2, 0x50, 2);
    }
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_WINDOWS_MASK) | DISPLAY_WINDOW_OBJ;
    windows = (reg_G2_WINOUT & ~0x3f00) | 0x1700;
    reg_G2_WINOUT = windows | 0x2000;
    windows = (reg_G2_WINOUT & ~0x3f) | 0xd;
    reg_G2_WINOUT = windows | 0x20;
}

void SliceOnionPlayCut(void) {
    struct SliceOnionWork *work;
    struct TouchState *touch;
    struct TouchPoint *pressed;
    s32 onStroke;
    s32 slot;
    s32 kind;
    s32 deltaX;
    s32 deltaY;
    s32 quadrant;
    s32 angle;
    struct SliceOnionCutMarkWork *mark;

    work = GetCurrentTask();
    touch = GetTouch();
    pressed = GetPressedTouch();
    onStroke = FALSE;
    slot = work->mCutCount % gSliceOnionLayout->mLineCount + 7;
    if (GetClockState() == CLOCK_TIME_UP) {
        SliceOnionSetResult();
        return;
    }
    work->mStateFrames++;
    if (pressed->mPressed == 1) {
        work->mPrevTouchX = pressed->mX;
        work->mPrevTouchY = pressed->mY;
    }
    kind = gSliceOnionLayout->mLineKinds[work->mCutCount % gSliceOnionLayout->mLineCount];
    if (kind == SLICE_ONION_LINE_VERTICAL) {
        if (touch->mTouch == 1 && gSliceOnionCutBox.mLeft <= touch->mX && touch->mX <= gSliceOnionCutBox.mRight) {
            if (touch->mY < gSliceOnionCutBox.mTop + 0xa) {
                work->mFlags |= SLICE_ONION_FLAG_LOW_END;
            }
            if (touch->mY > gSliceOnionCutBox.mBottom - 0xa) {
                work->mFlags |= SLICE_ONION_FLAG_HIGH_END;
            }
        } else {
            if ((work->mFlags & SLICE_ONION_FLAG_LOW_END) != 0) {
                work->mFlags &= (0xffff & ~SLICE_ONION_FLAG_LOW_END);
            }
            if ((work->mFlags & SLICE_ONION_FLAG_HIGH_END) != 0) {
                work->mFlags &= (0xffff & ~SLICE_ONION_FLAG_HIGH_END);
            }
        }
    } else if (kind == SLICE_ONION_LINE_HORIZONTAL) {
        if (touch->mTouch == 1 && gSliceOnionCutBox.mTop <= touch->mY && touch->mY <= gSliceOnionCutBox.mBottom) {
            if (touch->mX < gSliceOnionCutBox.mLeft + 0xa) {
                work->mFlags |= SLICE_ONION_FLAG_LOW_END;
            }
            if (touch->mX > gSliceOnionCutBox.mRight - 0xa) {
                work->mFlags |= SLICE_ONION_FLAG_HIGH_END;
            }
        } else {
            if ((work->mFlags & SLICE_ONION_FLAG_LOW_END) != 0) {
                work->mFlags &= (0xffff & ~SLICE_ONION_FLAG_LOW_END);
            }
            if ((work->mFlags & SLICE_ONION_FLAG_HIGH_END) != 0) {
                work->mFlags &= (0xffff & ~SLICE_ONION_FLAG_HIGH_END);
            }
        }
    } else {
        if (touch->mTouch == 1 && gSliceOnionCutBox.mTop <= touch->mY && touch->mY <= gSliceOnionCutBox.mBottom &&
            gSliceOnionCutBox.mLeft <= touch->mX && touch->mX <= gSliceOnionCutBox.mRight) {
            if (touch->mX == work->mPrevTouchX && touch->mY == work->mPrevTouchY) {
                onStroke = TRUE;
            } else {
                quadrant = (u16) (kind == SLICE_ONION_LINE_DOWN_RIGHT ? 0 : 1);
                deltaX = touch->mX - work->mPrevTouchX;
                deltaY = touch->mY - work->mPrevTouchY;
                angle = FX_Atan2Idx((s16) deltaX, (s16) deltaY);
                if (quadrant * 0xffff / 4 <= angle && angle <= (quadrant + 1) * 0xffff / 4) {
                    onStroke = TRUE;
                } else {
                    kind = gSliceOnionLayout->mLineKinds[work->mCutCount % gSliceOnionLayout->mLineCount] ==
                                   SLICE_ONION_LINE_DOWN_RIGHT
                               ? 2
                               : 3;
                    if (kind * 0xffff / 4 <= angle && angle <= (kind + 1) * 0xffff / 4) {
                        onStroke = TRUE;
                    }
                }
            }
            work->mPrevTouchX = touch->mX;
            work->mPrevTouchY = touch->mY;
        }
        if (onStroke == FALSE) {
            if ((work->mFlags & SLICE_ONION_FLAG_LOW_END) != 0) {
                work->mFlags &= (0xffff & ~SLICE_ONION_FLAG_LOW_END);
            }
            if ((work->mFlags & SLICE_ONION_FLAG_HIGH_END) != 0) {
                work->mFlags &= (0xffff & ~SLICE_ONION_FLAG_HIGH_END);
            }
        } else {
            if (touch->mY < gSliceOnionCutBox.mTop + 0xa) {
                work->mFlags |= SLICE_ONION_FLAG_LOW_END;
            }
            if (touch->mY > gSliceOnionCutBox.mBottom - 0xa) {
                work->mFlags |= SLICE_ONION_FLAG_HIGH_END;
            }
        }
    }
    if ((work->mFlags & SLICE_ONION_FLAG_LOW_END) == 0 || (work->mFlags & SLICE_ONION_FLAG_HIGH_END) == 0) {
        return;
    }
    PlaySoundEffect(0x57);
    gSliceOnionPictures[slot]->mAlpha = 0x1f;
    SetPictureAnim(gSliceOnionPictures[slot],
                   gSliceOnionLayout->mLineKinds[work->mCutCount % gSliceOnionLayout->mLineCount] + 5);
    work->mCutCount++;
    work->mFlags &= (0xffff & ~SLICE_ONION_FLAG_LOW_END);
    work->mFlags &= (0xffff & ~SLICE_ONION_FLAG_HIGH_END);
    work->mStateFrames = 0;
    if (work->mCutCount % gSliceOnionLayout->mLineCount == 0) {
        work->mFlags |= SLICE_ONION_FLAG_DONE;
        work->mUpdateCallback = SliceOnionPlayShowCut;
        return;
    }
    mark = (struct SliceOnionCutMarkWork *) AddTask(AdvanceSliceOnionCutMark, 0x15);
    mark->mWorkFlags = &work->mFlags;
    mark->mCutCount = work->mCutCount;
    mark->mStateFrames = 0;
    SliceOnionSetCutBox(gSliceOnionLayout->mLineKinds[work->mCutCount % gSliceOnionLayout->mLineCount]);
}

void AdvanceSliceOnionCutMark(void) {
    struct SliceOnionCutMarkWork *work;
    s32 slot;
    s32 frames;
    struct Picture *line;
    s32 lineX;
    s32 lineY;
    struct SliceOnionLayout *layout;

    work = GetCurrentTask();
    GetPressedTouch();
    slot = (work->mCutCount - 1) % gSliceOnionLayout->mLineCount + 7;
    if ((*work->mWorkFlags & SLICE_ONION_FLAG_DONE) != 0) {
        work->mRemoveRequested = TRUE;
        return;
    }
    frames = work->mStateFrames;
    if (frames < 0x14) {
        work->mStateFrames = frames + 1;
        if (work->mStateFrames != 0x14) {
            return;
        }
        line = gSliceOnionPictures[slot];
        lineX = line->mX;
        lineY = line->mY;
        FreePictureAndClearPointer((&gSliceOnionPictures[slot]));
        gSliceOnionPictures[slot] = CreatePicture(PICTURE_KIND_MAIN, &gSliceOnionFiles[1], 0, -1, 0);
        layout = gSliceOnionLayout;
        SetPictureCell(gSliceOnionPictures[slot], layout->mLineKinds[(work->mCutCount - 1) % layout->mLineCount]);
        PlacePicture(gSliceOnionPictures[slot], lineX, lineY, 1);
        return;
    }
    work->mRemoveRequested = TRUE;
}

void SliceOnionPlayShowCut(void) {
    void (**updateSlot)();
    struct Picture *halves;

    updateSlot = GetCurrentTask();
    reg_GX_DISPCNT = reg_GX_DISPCNT & ~DISPLAY_WINDOWS_MASK;
    FreePictureAndClearPointer(&gSliceOnionPictures[7]);
    FreePictureAndClearPointer(gSliceOnionPictures);
    halves = CreatePicture(PICTURE_KIND_MAIN, &gSliceOnionFiles[1], -1, 0, 0);
    gSliceOnionPictures[4] = halves;
    PlacePicture(halves, 0x82, 0x50, 1);
    *updateSlot = SliceOnionSetResult;
}

void SliceOnionWaitEnd(void) {
    struct SliceOnionWork *task;

    task = GetCurrentTask();
    if (GetStepStatus() != STEP_STATUS_DONE) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    task->mRemoveRequested = TRUE;
}

void SliceOnionSetResult(void) {
    struct SliceOnionWork *work;
    s32 result;

    work = GetCurrentTask();
    result = (work->mFlags & SLICE_ONION_FLAG_DONE) != 0 ? STEP_RESULT_GOOD : STEP_RESULT_POOR;
    RecordStepResultWrapper(result);
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = SliceOnionWaitEnd;
}

void SliceOnionSetCutBox(s32 kind) {
    s32 slot;
    struct SliceOnionWork *work;
    struct Picture *line;

    work = GetCurrentTask();
    slot = work->mCutCount % gSliceOnionLayout->mLineCount + 7;
    if (kind == SLICE_ONION_LINE_HORIZONTAL) {
        line = gSliceOnionPictures[slot];
        gSliceOnionCutBox.mTop = line->mY - 8;
        gSliceOnionCutBox.mBottom = line->mY + 8;
        gSliceOnionCutBox.mLeft = line->mX - 0x20;
        gSliceOnionCutBox.mRight = line->mX + 0x20;
    } else if (kind == SLICE_ONION_LINE_VERTICAL) {
        line = gSliceOnionPictures[slot];
        gSliceOnionCutBox.mTop = line->mY - 0x20;
        gSliceOnionCutBox.mBottom = line->mY + 0x20;
        gSliceOnionCutBox.mLeft = line->mX - 8;
        gSliceOnionCutBox.mRight = line->mX + 8;
    } else {
        line = gSliceOnionPictures[slot];
        gSliceOnionCutBox.mTop = line->mY - 0x28;
        gSliceOnionCutBox.mBottom = line->mY + 0x28;
        gSliceOnionCutBox.mLeft = line->mX - 0x20;
        gSliceOnionCutBox.mRight = line->mX + 0x20;
    }
    line->mAlpha = 0x1f;
}
