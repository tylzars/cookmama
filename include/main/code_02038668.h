#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "main/code_02031a8c.h"
#include "main/code_020323fc.h"

struct PictureFiles;
struct Picture;

struct SliceGuideWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mStateFrames;
    /* 24 */ s32 mGuideIndex;
};

struct SliceWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mFlags;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mCutCount;
};

struct SliceLayout {
    /* 0 */ s16 mX;
    /* 2 */ s16 mY;
    /* 4 */ s16 mSpacing;
    /* 6 */ s16 mCutCount;
};

extern struct Picture *gSliceSprites[9];
extern struct PictureFiles gSliceFiles[4];
extern struct SliceLayout gSliceLayouts[];
extern s32 gSliceVariant;
extern struct Rect gSliceBox;

void SliceRecreateGuide(void);
void SliceWaitEnd(void);
void SlicePlay(void);
void SliceCreatePictures(void);
s32 SlicePrintTitle(void);
void SliceWaitStart(void);
void SliceStart(void);
void SliceRelease(void);
void SliceLoad(void);
s32 SliceLoadScreen(void);
void SliceExit(void);
void SliceInit(void);
