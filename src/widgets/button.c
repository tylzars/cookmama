#include "widgets/button.h"
#include "fixed_arctangent.h"
#include "widgets/piece_counter.h"
#include "widgets/yaji.h"
#include "formatted_print_and_word_locking.h"
#include "terminate_by_endless_halt.h"
#include "system/task_and_memory_block.h"
#include "menu/title_menu_and_step_intro.h"
#include "menu/step_select.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "graphics/picture.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "widgets/clock_bubble_and_picture_helpers.h"

// ButtonWork.mStatus while the picture shrinks away
#define BUTTON_CLOSING 1

#define BUTTON_KEPT 2

#define PIECE_COUNTER_VANISH 0
#define PIECE_COUNTER_APPEAR 1
#define PIECE_COUNTER_HIDDEN 2

struct ButtonWork *gButtonTasks[0x10];

void ShowButton(s32 slot, void *files, s32 x, s32 y, s32 cell) {
    if (slot >= 0x10) {
        return;
    }
    if (gButtonTasks[slot]) {
        return;
    }
    gButtonTasks[slot] = (struct ButtonWork *) AddTask(AdvanceButtonDelay, 0x12);
    gButtonTasks[slot]->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, files, cell, -1, PICTURE_SCALED);
    gButtonTasks[slot]->mPicture->mX = x;
    gButtonTasks[slot]->mPicture->mY = y;
    gButtonTasks[slot]->mPicture->mPriority = 0xa;
    gButtonTasks[slot]->mPicture->mScaleY = 0;
    gButtonTasks[slot]->mPicture->mScaleX = gButtonTasks[slot]->mPicture->mScaleY;
    gButtonTasks[slot]->mSlot = slot;
    gButtonTasks[slot]->mStateFrames = slot * 3;
    gButtonTasks[slot]->mExitCallback = ButtonExit;
}

struct ButtonWork *ShowKeptButton(s32 slot, void *files, s32 x, s32 y, s32 cell) {
    struct ButtonWork *work;

    ShowButton(slot, files, x, y, cell);
    work = gButtonTasks[slot];
    work->mStatus = BUTTON_KEPT;
    return work;
}

void ShowDisabledButton(s32 slot, void *files, s32 x, s32 y, s32 cell) {
    ShowButton(slot, files, x, y, cell);
    gButtonTasks[slot]->mDisabled = TRUE;
}

// The first empty button slot; the argument when all are taken, -1 when that argument is 16.
s32 FindFreeButtonSlot(s32 slot) {
    s32 i;

    for (i = 0; i < 0x10; i++) {
        if (!gButtonTasks[i]) {
            slot = i;
            break;
        }
    }
    if (slot == 0x10) {
        slot = -1;
    }
    return slot;
}

s32 GetAndClosePressedButton(void) {
    s32 pressedSlot;
    s32 i;

    pressedSlot = -1;
    for (i = 0; i < 0x10; i++) {
        if (gButtonTasks[i] && gButtonTasks[i]->mStatus != BUTTON_CLOSING && gButtonTasks[i]->mDisabled != TRUE &&
            IsPicturePressed(gButtonTasks[i]->mPicture, 0) != 0) {
            if (gButtonTasks[i]->mStatus != BUTTON_KEPT) {
                gButtonTasks[i]->mStateFrames = 0;
                gButtonTasks[i]->mUpdateCallback = AdvanceButtonShrink;
                gButtonTasks[i]->mStatus = BUTTON_CLOSING;
            }
            pressedSlot = i;
            break;
        }
    }
    return pressedSlot;
}

void CloseButton(s32 slot) {
    struct ButtonWork *work;

    work = gButtonTasks[slot];
    if (!work) {
        return;
    }
    work->mStateFrames = 0;
    gButtonTasks[slot]->mUpdateCallback = AdvanceButtonShrink;
    gButtonTasks[slot]->mStatus = BUTTON_CLOSING;
}

void EnableButton(s32 slot) {
    struct ButtonWork *work;

    work = gButtonTasks[slot];
    if (work) {
        work->mDisabled = FALSE;
    }
}

void AdvanceButtonDelay(void) {
    struct ButtonWork *work;
    s32 delay;

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    delay = work->mStateFrames;
    if (delay > 0) {
        work->mStateFrames = delay - 1;
    } else {
        work->mUpdateCallback = AdvanceButtonGrow;
    }
}

void AdvanceButtonGrow(void) {
    struct ButtonWork *work;

    work = GetCurrentTask();
    if (work->mDisabled == TRUE && work->mStateFrames == 8) {
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    work->mPicture->mScaleY = FX_SinIdx((work->mStateFrames << 0xe) / 16);
    work->mPicture->mScaleX = work->mPicture->mScaleY;
    if (work->mStateFrames == 0x10) {
        work->mStateFrames = 0;
        work->mUpdateCallback = AdvanceButtonPulse;
    }
}

void AdvanceButtonPulse(void) {
    struct ButtonWork *work;
    s32 frames;
    s32 scale;
    struct Picture *picture;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStateFrames == 0x1e) {
        work->mStateFrames = 0;
    }
    frames = work->mStateFrames;
    scale = FX_CosIdx((frames << 0x10) / 0x1e) << 0xa;
    work->mPicture->mScaleY = scale / 0x1000 + 0xc00;
    picture = work->mPicture;
    picture->mScaleX = picture->mScaleY;
}

void AdvanceButtonShrink(void) {
    struct ButtonWork *work;
    s32 frames;
    struct Picture *picture;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    work->mPicture->mScaleY = 0x1000 - (frames << 0xc) / 0x1e;
    picture = work->mPicture;
    picture->mScaleX = picture->mScaleY;
    if (work->mStateFrames != 0x1e) {
        return;
    }
    FreePictureAndClearPointer(&work->mPicture);
    work->mRemoveRequested = 1;
}

void ButtonExit(struct ButtonWork *work) {
    gButtonTasks[work->mSlot] = NULL;
}
