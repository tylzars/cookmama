#include "main/code_0204ba60.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201d884.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02033f08.h"
#include "main/code_02034b08.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02038748.h"
#include "main/code_02039334.h"
#include "main/code_02049618.h"
#include "main/code_0204a7e4.h"
#include "main/code_0204b3a0.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PanFryEggNoteList gPanFryEggNotes[2] = {
    {{{3, 0xc8, 0x1000}, {1, 0xc8, 0x1000}, {0, 0xc8, 0x1000}, {1, 0xc8, 0x1000}, {2, 0xc8, 0x1000},
      {5, 0xc8, 0x2000}, {0, 0xc8, 0x2000}, {6, 0xc8, 0x2000}, {7, 0xc8, 0x800},  {1, 0xc8, 0x1000},
      {7, 0xc8, 0x800},  {0, 0, 0},         {0, 0, 0},         {0, 0, 0},         {0, 0, 0},
      {0, 0, 0},         {0, 0, 0},         {0, 0, 0},         {0, 0, 0},         {0, 0, 0}}},
    {{{3, 0xc8, 0x1000}, {1, 0xc8, 0x1000}, {0, 0xc8, 0x1000}, {4, 0xc8, 0x1000}, {1, 0xc8, 0x1000},
      {5, 0xc8, 0x2000}, {2, 0xc8, 0x1000}, {6, 0xc8, 0x2000}, {7, 0xc8, 0x800},  {1, 0xc8, 0x1000},
      {7, 0xc8, 0x800},  {0, 0, 0},         {0, 0, 0},         {0, 0, 0},         {0, 0, 0},
      {0, 0, 0},         {0, 0, 0},         {0, 0, 0},         {0, 0, 0},         {0, 0, 0}}}};
#define SLICE_ONION_FLAG_LOW_END 4
#define SLICE_ONION_FLAG_HIGH_END 8
#define SLICE_ONION_FLAG_DONE 0x80
struct SliceOnionLayout *gSliceOnionLayout;
struct Picture *gSliceOnionPictures[7];
struct PictureFiles gSliceOnionSp00Files;
struct PictureFiles gSliceOnionSp11Files;

u8 gPanFryEggBgPaletteName[32] = "data/com/bg/MG_bg02_b00b.NCLR";
s32 gSliceOnionTextIndex;
struct SliceOnionCutBox gSliceOnionCutBox;
struct Picture *gSliceOnionLinePictures[15];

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
            gSliceOnionPictures[slot] = CreatePicture(layer, &gSliceOnionSp00Files, cell, anim, PICTURE_SUB_OBJ_MODE);
            layout = gSliceOnionLayout;
            SetPictureAnim(gSliceOnionPictures[slot], layout->mLineKinds[i % layout->mLineCount]);
            onion = gSliceOnionPictures[work->mPieceIndex];
            PlacePicture(gSliceOnionPictures[slot], (s16) (onion->mX + gSliceOnionLayout->mLineOffsets[i].mX),
                         (s16) (onion->mY + gSliceOnionLayout->mLineOffsets[i].mY), priority);
            i++;
            gSliceOnionPictures[slot]->mAlpha = alpha;
        } while (i < gSliceOnionLayout->mLineCount);
    }
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0xe000) | 0x8000;
    windows = (reg_G2_WINOUT & ~0x3f00) | 0x1700;
    reg_G2_WINOUT = windows | 0x2000;
    windows = (reg_G2_WINOUT & ~0x3f) | 0xd;
    reg_G2_WINOUT = windows | 0x20;
    SliceOnionSetCutBox(gSliceOnionLayout->mLineKinds[0]);
    work->mStateFrames = 0;
    work->mUpdateCallback = SliceOnionPlayCut;
}

s32 NopSliceOnion(s32 a0) {
    return a0;
}

void SliceOnionCreatePictures(void) {
    struct SliceOnionWork *work;
    s32 offsetX;
    s32 i;
    u32 windows;

    work = GetCurrentTask();
    offsetX = work->mLastOnionIndex == 0 ? 0 : 0x10;
    for (i = 0; i < work->mLastOnionIndex + 1; i++) {
        gSliceOnionPictures[i + 0x11] = CreatePicture(PICTURE_KIND_MAIN, &gSliceOnionSp11Files, 5, -1, 0);
        PlacePicture(gSliceOnionPictures[i + 0x11], 0x82 - offsetX + i * offsetX * 2, 0x50, 1);
        SetPictureWindowMode(gSliceOnionPictures[i + 0x11]);
        gSliceOnionPictures[i] = CreatePicture(PICTURE_KIND_MAIN, &gSliceOnionSp11Files, 4, -1, 0);
        PlacePicture(gSliceOnionPictures[i], 0x82 - offsetX + i * offsetX * 2, 0x50, 2);
    }
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0xe000) | 0x8000;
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
    struct Task *task;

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
    if (kind == 0) {
        if (touch->mTouch == 1 && gSliceOnionCutBox.mLeft <= touch->mX && touch->mX <= gSliceOnionCutBox.mRight) {
            if (touch->mY < gSliceOnionCutBox.mTop + 0xa) {
                work->mFlags |= SLICE_ONION_FLAG_LOW_END;
            }
            if (touch->mY > gSliceOnionCutBox.mBottom - 0xa) {
                work->mFlags |= SLICE_ONION_FLAG_HIGH_END;
            }
        } else {
            if ((work->mFlags & SLICE_ONION_FLAG_LOW_END) != 0) {
                work->mFlags &= 0xfffb;
            }
            if ((work->mFlags & SLICE_ONION_FLAG_HIGH_END) != 0) {
                work->mFlags &= 0xfff7;
            }
        }
    } else if (kind == 1) {
        if (touch->mTouch == 1 && gSliceOnionCutBox.mTop <= touch->mY && touch->mY <= gSliceOnionCutBox.mBottom) {
            if (touch->mX < gSliceOnionCutBox.mLeft + 0xa) {
                work->mFlags |= SLICE_ONION_FLAG_LOW_END;
            }
            if (touch->mX > gSliceOnionCutBox.mRight - 0xa) {
                work->mFlags |= SLICE_ONION_FLAG_HIGH_END;
            }
        } else {
            if ((work->mFlags & SLICE_ONION_FLAG_LOW_END) != 0) {
                work->mFlags &= 0xfffb;
            }
            if ((work->mFlags & SLICE_ONION_FLAG_HIGH_END) != 0) {
                work->mFlags &= 0xfff7;
            }
        }
    } else {
        if (touch->mTouch == 1 && gSliceOnionCutBox.mTop <= touch->mY && touch->mY <= gSliceOnionCutBox.mBottom &&
            gSliceOnionCutBox.mLeft <= touch->mX && touch->mX <= gSliceOnionCutBox.mRight) {
            if (touch->mX == work->mPrevTouchX && touch->mY == work->mPrevTouchY) {
                onStroke = TRUE;
            } else {
                quadrant = (u16) (kind == 2 ? 0 : 1);
                deltaX = touch->mX - work->mPrevTouchX;
                deltaY = touch->mY - work->mPrevTouchY;
                angle = FX_Atan2Idx((s16) deltaX, (s16) deltaY);
                if (quadrant * 0xffff / 4 <= angle && angle <= (quadrant + 1) * 0xffff / 4) {
                    onStroke = TRUE;
                } else {
                    kind = gSliceOnionLayout->mLineKinds[work->mCutCount % gSliceOnionLayout->mLineCount] == 2 ? 2 : 3;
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
                work->mFlags &= 0xfffb;
            }
            if ((work->mFlags & SLICE_ONION_FLAG_HIGH_END) != 0) {
                work->mFlags &= 0xfff7;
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
    (*(struct SliceOnionPictures *) gSliceOnionPictures).mPictures[slot]->mAlpha = 0x1f;
    SetPictureAnim((*(struct SliceOnionPictures *) gSliceOnionPictures).mPictures[slot],
                   gSliceOnionLayout->mLineKinds[work->mCutCount % gSliceOnionLayout->mLineCount] + 5);
    work->mCutCount++;
    work->mFlags &= 0xfffb;
    work->mFlags &= 0xfff7;
    work->mStateFrames = 0;
    if (work->mCutCount % gSliceOnionLayout->mLineCount == 0) {
        work->mFlags |= SLICE_ONION_FLAG_DONE;
        work->mUpdateCallback = SliceOnionPlayShowCut;
        return;
    }
    task = AddTask(AdvanceSliceOnionCutMark, 0x15);
    task->mUnk_1c = &work->mFlags;
    task->mUnk_20 = (struct Unk0206c5e8W *) work->mCutCount;
    task->mUnk_24 = 0;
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
        gSliceOnionPictures[slot] = CreatePicture(PICTURE_KIND_MAIN, &gSliceOnionSp11Files, 0, -1, 0);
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
    reg_GX_DISPCNT = reg_GX_DISPCNT & ~0xe000;
    FreePictureAndClearPointer(gSliceOnionLinePictures);
    FreePictureAndClearPointer(gSliceOnionPictures);
    halves = CreatePicture(PICTURE_KIND_MAIN, &gSliceOnionSp11Files, -1, 0, 0);
    gSliceOnionPictures[4] = halves;
    PlacePicture(halves, 0x82, 0x50, 1);
    *updateSlot = SliceOnionSetResult;
}

void SliceOnionWaitEnd(void) {
    struct Unk02031a8cZ *task;

    task = GetCurrentTask();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    task->mRemoveRequested = TRUE;
}

void SliceOnionSetResult(void) {
    struct PanFryWork *work;
    s32 result;

    work = GetCurrentTask();
    result = (work->mFlags & SLICE_ONION_FLAG_DONE) != 0 ? 0 : 2;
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
    if (kind == 1) {
        line = gSliceOnionPictures[slot];
        gSliceOnionCutBox.mTop = line->mY - 8;
        gSliceOnionCutBox.mBottom = line->mY + 8;
        gSliceOnionCutBox.mLeft = line->mX - 0x20;
        gSliceOnionCutBox.mRight = line->mX + 0x20;
    } else if (kind == 0) {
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

void PanFryEggInit(void) {
    struct Unk02008cf8B *task;
    s32 variant;

    task = GetCurrentTask();
    variant = GetCooking()->mUnk_14;
    if (variant >= 2) {
        variant = 1;
    }
    gPanFryEggVariant = variant;
    gPanFryEggNoteList = &gPanFryEggNotes[(s16) variant];
    PanFryEggLoadScreen();
    PanFryEggLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    LoadYaji();
    RequestNextScene(NULL);
    AddTask(PanFryEggStart, 0x10);
    task->mUnk_00 = UpdateSceneRequest;
    task->mUnk_14 = PanFryEggExit;
    SetDisplaysOn(1);
}

void PanFryEggExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x44; i++) {
        gPanFryEggPictures.mPictures[i] = NULL;
    }
    ReleaseCaption();
    PanFryEggRelease();
}

s32 PanFryEggLoadScreen(void) {
    s32 powerControl;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_b00b.NCGR", 0, "data/com/bg/MG_bg02_b00b.NSCR"}, 0, 1, 5},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 8, gPanFryEggBgPaletteName);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    powerControl = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = powerControl;
    return powerControl;
}
