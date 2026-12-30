#include "widgets/yaji.h"
#include "fixed_arctangent.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "terminate_by_endless_halt.h"
#include "file_path_and_open_close_commands.h"
#include "microphone_last_sample_address.h"
#include "microphone_init_and_sampling.h"
#include "power_management_commands.h"
#include "system/task_and_memory_block.h"
#include "menu/step_select.h"
#include "graphics/picture.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "widgets/piece_counter.h"
#include "widgets/button.h"
#include "system/touch.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "registers.h"
#include "formatted_print_and_word_locking.h"
#include "wireless/multiboot.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "graphics/text_table.h"
#include "steps/slice.h"

// Yaji: the MG_yaji00 pictures, up to ten shown in numbered slots.
void LoadYaji(void) {
    struct PictureFileNames names = {{0, 0, "data/com/obj/MG_yaji00.NCBR", "data/com/obj/MG_yaji00.NCER",
                                      "data/com/obj/MG_yaji00.NANR", "data/com/obj/MG_yaji00.NCLR"}};

    LoadPictureFiles(&names, gYajiFiles);
    CreateFirstYaji(gYajiFiles);
    gYajiTasks[0]->mExitCallback = FirstYajiExit;
}

void CreateFirstYaji(void *files) {
    CreateYaji(files, 0);
}

void CreateSharedYaji(s32 slot) {
    CreateYaji(gYajiFiles, slot);
}

void CreateYaji(void *files, s32 slot) {
    if (slot >= 0xa) {
        OS_Terminate();
    }
    if (gYajiTasks[slot]) {
        return;
    }
    gYajiTasks[slot] = (struct YajiWork *) AddTask(UpdateYaji, 0x12);
    gYajiTasks[slot]->mFiles = files;
    gYajiTasks[slot]->mState = 0;
    gYajiTasks[slot]->mSlot = slot;
    gYajiTasks[slot]->mExitCallback = YajiExit;
}

void ShowYaji(s32 x, s32 y, s32 cell, s32 anim) {
    ShowYajiEx(x, y, cell, anim, 0);
}

// A negative cell shows the yaji and starts its blinking later.
void ShowYajiEx(s32 x, s32 y, s32 cell, s32 anim, s32 slot) {
    s32 delayed;

    delayed = 0;
    if (slot >= 0xa) {
        OS_Terminate();
    }
    if (!gYajiTasks[slot]) {
        return;
    }
    FreePictureAndClearPointer(&gYajiTasks[slot]->mPicture);
    if (cell < 0) {
        cell *= -1;
        delayed = 1;
    }
    gYajiTasks[slot]->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gYajiTasks[slot]->mFiles, cell, anim, 0);
    gYajiTasks[slot]->mPicture->mX = x;
    gYajiTasks[slot]->mPicture->mY = y;
    gYajiTasks[slot]->mPicture->mPriority = 0xa;
    gYajiTasks[slot]->mPicture->mAlpha = 0;
    gYajiTasks[slot]->mState = delayed == 1 ? -1 : 1;
}

void ShowYajiAnim0(s32 x, s32 y) {
    ShowYajiAnim0Ex(x, y, 0);
}

void ShowYajiAnim0Ex(s32 x, s32 y, s32 slot) {
    ShowYajiAnimEx(x, y, 0, slot);
}

void ShowYajiAnim8(s32 x, s32 y) {
    ShowYajiAnim8Ex(x, y, 0);
}

void ShowYajiAnim8Ex(s32 x, s32 y, s32 slot) {
    ShowYajiAnimEx(x, y, 8, slot);
}

void ShowYajiAnimEx(s32 x, s32 y, s32 anim, s32 slot) {
    if (slot >= 0xa) {
        OS_Terminate();
    }
    if (!gYajiTasks[slot]) {
        return;
    }
    FreePictureAndClearPointer(&gYajiTasks[slot]->mPicture);
    gYajiTasks[slot]->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gYajiTasks[slot]->mFiles, 0, anim, 0);
    gYajiTasks[slot]->mPicture->mX = x;
    gYajiTasks[slot]->mPicture->mY = y;
    gYajiTasks[slot]->mPicture->mPriority = 0xa;
    gYajiTasks[slot]->mState = YAJI_STATE_SHOWN;
}

void SetYajiState(s32 state) {
    SetYajiStateEx(state, 0);
}

void SetYajiStateEx(s32 state, s32 slot) {
    struct YajiWork *yaji;
    s32 current;
    s32 size1;
    s32 size3;
    s32 size5;
    s32 size;

    if (slot >= 0xa) {
        OS_Terminate();
    }
    yaji = gYajiTasks[slot];
    if (!yaji) {
        return;
    }
    current = yaji->mState;
    if (current == 0) {
        return;
    }
    if (current == 7 || current < 0) {
        size1 = state < 0 ? -state : state;
        if (size1 == 1) {
            return;
        }
        size3 = state < 0 ? -state : state;
        if (size3 == 3) {
            return;
        }
        size5 = state < 0 ? -state : state;
        if (size5 == 5) {
            return;
        }
    }
    size = state < 0 ? -state : state;
    if (current != size) {
        yaji->mStateFrames = 0;
        gYajiTasks[slot]->mState = state;
    }
}

void UpdateYaji(void) {
    struct YajiWork *work;

    work = GetCurrentTask();
    if (work->mState != YAJI_STATE_BLINKING) {
        if (work->mState == YAJI_STATE_HIDE2 || work->mState == YAJI_STATE_HIDE4 || work->mState == YAJI_STATE_HIDE6) {
            work->mPicture->mAlpha = 0;
            work->mState = YAJI_STATE_HIDDEN;
        } else if (work->mState == YAJI_STATE_START_BLINK) {
            work->mState = YAJI_STATE_BLINKING;
        } else if (work->mState == YAJI_STATE_SHOW) {
            work->mPicture->mAlpha = 0x1f;
            work->mState = YAJI_STATE_SHOWN;
        } else if (work->mState == YAJI_STATE_RESTART) {
            SetPictureAnim(work->mPicture, 8);
            work->mPicture->mAlpha = 0x1f;
            work->mState = YAJI_STATE_SHOWN;
        } else if (work->mState < 0) {
            if (GetClockState() != CLOCK_STOPPED) {
                work->mStateFrames++;
                if (work->mStateFrames >= 0xb4) {
                    work->mStateFrames = 0;
                    work->mState = -work->mState;
                }
                return;
            }
        }
    } else {
        work->mStateFrames++;
        if (work->mStateFrames >= 0x20) {
            work->mStateFrames = 0;
        }
        work->mPicture->mAlpha = FX_SinIdx((work->mStateFrames << 0xf) / 32) * 0x1f / 0x1000;
    }
}

// ButtonWork.mStatus while the picture shrinks away
#define BUTTON_CLOSING 1

#define BUTTON_KEPT 2

#define PIECE_COUNTER_VANISH 0
#define PIECE_COUNTER_APPEAR 1
#define PIECE_COUNTER_HIDDEN 2

struct YajiWork *gYajiTasks[0xa];
struct PictureFiles gYajiFiles[1];

void YajiExit(struct YajiWork *work) {
    FreePictureAndClearPointer(&work->mPicture);
    gYajiTasks[work->mSlot] = NULL;
}

void FirstYajiExit(struct YajiWork *work) {
    FreePictureAndClearPointer(&work->mPicture);
    if (work->mSlot == 0) {
        ReleasePictureFiles(gYajiFiles);
    }
    gYajiTasks[work->mSlot] = NULL;
}
