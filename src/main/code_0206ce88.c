#include "main/code_0206ce88.h"
#include "code_02003d08.h"
#include "code_02006440.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_02043afc.h"

// ButtonWork.mStatus while the picture shrinks away
#define BUTTON_CLOSING 1

#define BUTTON_KEPT 2

#define PIECE_COUNTER_VANISH 0
#define PIECE_COUNTER_APPEAR 1
#define PIECE_COUNTER_HIDDEN 2

struct YajiWork *gYajiTasks[0xa];
struct PictureFiles gYajiFiles[1];

char *gPieceCounterPaletteName = "data/yama/obj/MG002_ic00.NCLR";
char gPieceCounterCharsFormat[20] = "%02d_ic%02d.NCGR";
char gPieceCounterCellsFormat[20] = "%02d_ic%02d.NCER";
char gPieceCounterPaletteFormat[20] = "%02d_ic%02d.NCLR";
struct PieceCounterWork *gPieceCounterWork;
struct PictureFiles gPieceCounterFiles;
struct ButtonWork *gButtonTasks[0x10];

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
    work->mPicture->mScaleY = data_0207c53c[(work->mStateFrames << 0xe) / 16 >> 4].mUnk_00[0];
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
    scale = ((s16 *) data_0207c53c)[((frames << 0x10) / 0x1e >> 4 << 1) + 1] << 0xa;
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

void ShowPieceCounter(s32 stepNumber, s32 max) {
    s32 mode;

    mode = PIECE_COUNTER_VANISH;
    if (stepNumber == 0x3e || stepNumber == 0x24) {
        mode = PIECE_COUNTER_HIDDEN;
    } else if (stepNumber == 0x36) {
        mode = PIECE_COUNTER_APPEAR;
    }
    ShowPieceCounterEx(stepNumber, max, mode);
}

void ShowPieceCounterEx(s32 stepNumber, s32 max, s32 mode) {
    struct PieceCounterWork *work;

    if (max > 0x14) {
        OS_Terminate();
    }
    LoadPieceCounter(stepNumber);
    work = (struct PieceCounterWork *) AddTask(PieceCounterStart, 0x10);
    gPieceCounterWork = work;
    work->mMax = max;
    gPieceCounterWork->mMode = mode;
    gPieceCounterWork->mExitCallback = PieceCounterExit;
}

void PieceCounterExit(void) {
    gPieceCounterWork = NULL;
    FreeAllPictures();
    ReleasePieceCounter();
}

void LoadPieceCounter(s32 stepNumber) {
    struct PictureFileNames names[2] = {{{2, "data/yama/obj/MG000_ic00.NCGR", 0, "data/yama/obj/MG000_ic00.NCER"}},
                                        {{2, "data/yama/obj/MG002_ic00.NCGR", 0, "data/yama/obj/MG002_ic00.NCER"}}};
    struct CookingState *cooking;

    cooking = GetCooking();
    if (stepNumber != 0) {
        OS_SPrintf((char *) (names[0].mSource.mCharsName + 0x11), gPieceCounterCharsFormat, stepNumber,
                   cooking->mUnk_14);
        OS_SPrintf((char *) (names[0].mSource.mCellsName + 0x11), gPieceCounterCellsFormat, stepNumber,
                   cooking->mUnk_14);
        OS_SPrintf(gPieceCounterPaletteName + 0x11, gPieceCounterPaletteFormat, stepNumber, cooking->mUnk_14);
        LoadPictureFiles(&names[0], &gPieceCounterFiles);
        LoadPaletteRange(1, 2, 8, 1, gPieceCounterPaletteName);
        return;
    }
    LoadPictureFiles(&names[1], &gPieceCounterFiles);
    LoadPaletteRange(1, 2, 8, 1, gPieceCounterPaletteName);
}

void ReleasePieceCounter(void) {
    ReleasePictureFiles(&gPieceCounterFiles);
}

void PieceCounterStart(void) {
    CreatePieceCounterPictures();
    gPieceCounterWork->mUpdateCallback = NopPieceCounterUpdate;
}

void CreatePieceCounterPictures(void) {
    struct Picture *picture;
    s32 i;
    s32 upperRowCount;
    s32 x;
    s32 y;

    if (gPieceCounterWork->mMode == PIECE_COUNTER_HIDDEN) {
        return;
    }
    picture = CreatePicture(PICTURE_KIND_SUB, GetCookUFiles(), 5, -1, 0);
    picture->mX = 0x80;
    picture->mY = 0x60;
    picture->mPriority = 1;
    if (GetCooking()->mCookMode == 4) {
        picture = CreatePicture(PICTURE_KIND_SUB, &gPieceCounterFiles, 0, -1, 0);
        picture->mX = 0x28;
        picture->mY = 0x8c;
        picture = CreatePicture(PICTURE_KIND_SUB, GetCookUFiles(), 0x10, -1, 0);
        picture->mX = 0x48;
        picture->mY = 0x8c;
        gPieceCounterWork->mPictures[0] = CreatePicture(PICTURE_KIND_SUB, GetCookUFiles(), 6, -1, 0);
        gPieceCounterWork->mPictures[0]->mX = 0x6c;
        gPieceCounterWork->mPictures[0]->mY = 0x8c;
        gPieceCounterWork->mPictures[1] = CreatePicture(PICTURE_KIND_SUB, GetCookUFiles(), 6, -1, 0);
        gPieceCounterWork->mPictures[1]->mX = 0x60;
        gPieceCounterWork->mPictures[1]->mY = 0x8c;
        gPieceCounterWork->mPictures[1]->mAlpha = 0;
        return;
    }
    if (gPieceCounterWork->mMode != PIECE_COUNTER_VANISH) {
        return;
    }
    for (i = 0; i < gPieceCounterWork->mMax; i++) {
        gPieceCounterWork->mPictures[i] = CreatePicture(PICTURE_KIND_SUB, &gPieceCounterFiles, 0, -1, 0);
        if (gPieceCounterWork->mMax <= 5) {
            x = 0x80 / (gPieceCounterWork->mMax + 1) * (i + 1) + 8;
            y = 0x8c;
        } else {
            upperRowCount = ((gPieceCounterWork->mMax + 1) & ~1) / 2;
            if (i < upperRowCount) {
                x = (i + 1) * 0x70 / (upperRowCount + 1) + 0x10;
                y = 0x80;
            } else {
                x = (i - upperRowCount + 1) * 0x70 / (gPieceCounterWork->mMax / 2 + 1) + 0x10;
                y = 0x94;
            }
        }
        gPieceCounterWork->mPictures[i]->mX = x;
        gPieceCounterWork->mPictures[i]->mY = y;
        gPieceCounterWork->mPictures[i]->mPriority = 0;
    }
}

void NopPieceCounterUpdate(void) {}

// Counts one more finished piece on screen; a hidden counter ignores it.
void IncrementPieceCounter(void) {
    s32 upperRowCount;
    s32 x;
    s32 y;

    if (gPieceCounterWork->mMode == PIECE_COUNTER_HIDDEN) {
        return;
    }
    if (GetCooking()->mCookMode == 4) {
        if (gPieceCounterWork->mCount < 0x63) {
            gPieceCounterWork->mCount++;
        }
        if (gPieceCounterWork->mCount == 0xa) {
            gPieceCounterWork->mPictures[1]->mAlpha = 0x1f;
        }
        SetPictureCell(gPieceCounterWork->mPictures[0], gPieceCounterWork->mCount % 0xa + 6);
        SetPictureCell(gPieceCounterWork->mPictures[1], gPieceCounterWork->mCount / 0xa + 6);
        return;
    }
    if (gPieceCounterWork->mMode == PIECE_COUNTER_VANISH) {
        gPieceCounterWork->mPictures[gPieceCounterWork->mCount]->mAlpha = 0;
        gPieceCounterWork->mCount++;
        return;
    }
    gPieceCounterWork->mPictures[gPieceCounterWork->mCount] = CreatePicture(PICTURE_KIND_SUB, &gPieceCounterFiles, 0, -1, 0);
    if (gPieceCounterWork->mMax <= 5) {
        x = 0x80 / (gPieceCounterWork->mMax + 1) * (gPieceCounterWork->mCount + 1) + 8;
        y = 0x8c;
    } else {
        upperRowCount = ((gPieceCounterWork->mMax + 1) & ~1) / 2;
        if (gPieceCounterWork->mCount < upperRowCount) {
            x = (gPieceCounterWork->mCount + 1) * 0x70 / (upperRowCount + 1) + 0x10;
            y = 0x80;
        } else {
            x = (gPieceCounterWork->mCount - upperRowCount + 1) * 0x70 / (gPieceCounterWork->mMax / 2 + 1) + 0x10;
            y = 0x94;
        }
    }
    gPieceCounterWork->mPictures[gPieceCounterWork->mCount]->mX = x;
    gPieceCounterWork->mPictures[gPieceCounterWork->mCount]->mY = y;
    gPieceCounterWork->mPictures[gPieceCounterWork->mCount]->mPriority = 0;
    gPieceCounterWork->mCount++;
}
