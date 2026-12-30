#pragma once

#include "types.h"
#include "steps/stew.h"

struct Picture;

struct CaptionTask {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s16 mShownFrames;
    /* 26 */ u8 pad_26[0x2];
    /* 28 */ u8 *mFontFiles;
    /* 2c */ u8 *mText;
    /* 30 */ s16 mStatus;
    /* 32 */ s16 mY;
};

extern struct CaptionTask *gCaptionTask;
extern struct Picture *gCaptionPicture;
extern s32 gCaptionText;

// Heat level, from where the knob sits on its track.
#define HEAT_KNOB_RIGHT 0
#define HEAT_KNOB_MIDDLE 1
#define HEAT_KNOB_LEFT 2

BOOL UpdateHeatKnob(struct Picture **pictures, s16 *level, s32 prevLevel, s32 heatFirst, s32 trackIndex, s32 knobIndex);
struct CaptionTask *CreateCaption(void *files, void *fontFiles);
void ShowCaption(u8 *text);
void ShowCaptionAt(u8 *text, s16 y);
void AdvanceCaption(void);
void ReleaseCaption(void);
s32 GetNoteScrollCount(s32 speed, s32 frame);
