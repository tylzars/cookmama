#include "widgets/caption_and_heat_knob.h"
#include "steps/stew.h"
#include "steps/pan_fry.h"
#include "system/task_and_memory_block.h"
#include "wireless/wireless_session.h"
#include "menu/step_select.h"
#include "steps/separate_sprouts.h"
#include "graphics/picture.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "graphics/text.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "steps/pan_fry_roll_egg.h"
#include "steps/tenderize.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "steps/slice.h"
#include "system/touch.h"
#include "steps/pour_pot.h"
#include "wireless/multiboot.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "widgets/yaji.h"
#include "system/microphone.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"

#define CAPTION_SHOWING 1
#define CAPTION_CLOSED 2

s32 gCaptionText;
struct CaptionTask *gCaptionTask;
struct Picture *gCaptionPicture;

BOOL UpdateHeatKnob(struct Picture **pictures, s16 *level, s32 prevLevel, s32 heatFirst, s32 trackIndex,
                    s32 knobIndex) {
    struct TouchState *touch;
    s32 trackX;
    s32 knobX;

    touch = GetTouch();
    if (touch->mTouch == 1) {
        if (pictures[knobIndex]->mX - 0x14 <= touch->mX && touch->mX <= pictures[knobIndex]->mX + 0x14) {
            if (pictures[knobIndex]->mY - 0x14 <= touch->mY && touch->mY <= pictures[knobIndex]->mY + 0x14 &&
                touch->mY >= pictures[knobIndex]->mY - 0xa) {
                pictures[knobIndex]->mX = touch->mX;
                if (pictures[knobIndex]->mX < pictures[trackIndex]->mX - 0x1c) {
                    pictures[knobIndex]->mX = pictures[trackIndex]->mX - 0x1c;
                }
                if (pictures[knobIndex]->mX > pictures[trackIndex]->mX + 0x1c) {
                    pictures[knobIndex]->mX = pictures[trackIndex]->mX + 0x1c;
                }
                trackX = pictures[trackIndex]->mX;
                knobX = pictures[knobIndex]->mX;
                if (knobX < trackX - 0xa) {
                    *level = HEAT_KNOB_LEFT;
                    if (prevLevel != *level) {
                        SetPictureAnim(pictures[heatFirst], 8);
                        SetPictureAnim(pictures[heatFirst + 1], 8);
                        SetPictureAnim(pictures[heatFirst + 2], 0xb);
                        SetPictureAnim(pictures[heatFirst + 3], 0xb);
                        SetPictureAnim(pictures[heatFirst + 4], 8);
                        SetPictureAnim(pictures[heatFirst + 5], 0xb);
                        return TRUE;
                    }
                } else if (knobX < trackX + 0xc) {
                    *level = HEAT_KNOB_MIDDLE;
                    if (prevLevel != *level) {
                        SetPictureAnim(pictures[heatFirst], 9);
                        SetPictureAnim(pictures[heatFirst + 1], 9);
                        SetPictureAnim(pictures[heatFirst + 2], 0xc);
                        SetPictureAnim(pictures[heatFirst + 3], 0xc);
                        SetPictureAnim(pictures[heatFirst + 4], 9);
                        SetPictureAnim(pictures[heatFirst + 5], 0xc);
                        return TRUE;
                    }
                } else {
                    *level = HEAT_KNOB_RIGHT;
                    if (prevLevel != *level) {
                        SetPictureAnim(pictures[heatFirst], 0xa);
                        SetPictureAnim(pictures[heatFirst + 1], 0xa);
                        SetPictureAnim(pictures[heatFirst + 2], 0xd);
                        SetPictureAnim(pictures[heatFirst + 3], 0xd);
                        SetPictureAnim(pictures[heatFirst + 4], 0xa);
                        SetPictureAnim(pictures[heatFirst + 5], 0xd);
                        return TRUE;
                    }
                }
            }
        }
    }
    return FALSE;
}

struct CaptionTask *CreateCaption(void *files, void *fontFiles) {
    struct Picture *picture;
    struct Picture *popup;
    struct CaptionTask *task;
    struct CaptionTask *result;

    picture = CreatePicture(PICTURE_KIND_3D_CELL, files, 7, -1, PICTURE_SCALED);
    gCaptionPicture = picture;
    PlacePicture(picture, 0x80, 0x60, 1);
    gCaptionPicture->mScaleY = 0;
    popup = gCaptionPicture;
    popup->mScaleX = popup->mScaleY;
    gCaptionText = -1;
    task = (struct CaptionTask *) AddTask(AdvanceCaption, 0x15);
    gCaptionTask = task;
    task->mFontFiles = fontFiles;
    result = gCaptionTask;
    result->mStatus = CAPTION_CLOSED;
    return result;
}

void ShowCaption(u8 *text) {
    ShowCaptionAt(text, 0x60);
}

void ShowCaptionAt(u8 *text, s16 y) {
    s32 handle;
    struct Picture *picture;
    struct Picture *popup;

    handle = gCaptionText;
    if (handle != -1) {
        DeleteText(PICTURE_KIND_MAIN, handle);
    }
    picture = gCaptionPicture;
    gCaptionText = -1;
    picture->mScaleY = 0;
    popup = gCaptionPicture;
    popup->mScaleX = popup->mScaleY;
    gCaptionPicture->mY = y;
    gCaptionTask->mShownFrames = 0;
    gCaptionTask->mText = text;
    gCaptionTask->mStatus = CAPTION_SHOWING;
    gCaptionTask->mY = y;
}

void AdvanceCaption(void) {
    struct CaptionTask *task;
    s32 frames;
    s32 scale;
    struct Picture *picture;
    struct CaptionTask *printer;
    struct Picture *closing;

    task = gCaptionTask;
    if (task->mStatus != CAPTION_SHOWING) {
        return;
    }
    task->mShownFrames = task->mShownFrames + 1;
    frames = gCaptionTask->mShownFrames;
    if (frames <= 5) {
        scale = frames << 0xc;
        gCaptionPicture->mScaleY = scale / 5;
        picture = gCaptionPicture;
        picture->mScaleX = picture->mScaleY;
    }
    printer = gCaptionTask;
    if (printer->mShownFrames == 5) {
        gCaptionText =
            CreateText(PICTURE_KIND_MAIN, 0x80, printer->mY, 0, printer->mFontFiles, printer->mText, -1, 0x10, 1);
    }
    if (gCaptionTask->mShownFrames < 0x64) {
        return;
    }
    DeleteText(PICTURE_KIND_MAIN, gCaptionText);
    gCaptionPicture->mScaleY = 0;
    closing = gCaptionPicture;
    closing->mScaleX = closing->mScaleY;
    gCaptionTask->mStatus = CAPTION_CLOSED;
}

void ReleaseCaption(void) {
    s32 handle;

    handle = gCaptionText;
    if (handle != -1) {
        DeleteText(PICTURE_KIND_MAIN, handle);
        gCaptionText = -1;
    }
    FreePictureAndClearPointer((&gCaptionPicture));
}

s32 GetNoteScrollCount(s32 speed, s32 frame) {
    s16 count;
    s32 rest;

    if (speed > 5) {
        speed = 5;
    }
    count = 0;
    if (speed == 2) {
        return 1;
    }
    if (speed == 5) {
        return 2;
    }
    if (speed >= 2) {
        count = 1;
    }
    rest = speed % 3;
    if (rest == 0) {
        if (frame % 3 == 0) {
            count++;
        }
    }
    if (rest == 1) {
        if (frame % 3 != 0) {
            count++;
        }
    }
    return count;
}
