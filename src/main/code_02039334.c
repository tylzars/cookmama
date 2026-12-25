#include "main/code_02039334.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_02039f88.h"
#include "main/code_02027e0c.h"
#include "main/code_0201c9a8.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02038748.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"
#include "registers.h"

#define SLICE_UP_TOP_OR_LEFT_REACHED 4
#define SLICE_UP_BOTTOM_OR_RIGHT_REACHED 8
#define SLICE_UP_DRAGGING 0x80

struct SliceUpPattern gSliceUpPatterns[21] = {
    {2,
     {1},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, -20}},
     {0, 0, 0x19, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {1,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, 0}},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {1,
     {1},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, 0}},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {3,
     {1},
     {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, -12}},
     {0, 0, 0xc, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {4,
     {1},
     {1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, -24}},
     {0, 0, 0, 0, 0, 0, 0x18, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {2,
     {0},
     {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, 0}},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {3,
     {2},
     {3, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, 0}},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {8,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0x28, 0}},
     {0x18, 0, 0, 0, 8,    0,    0, 0, 0xf8, 0xff, 0, 0, 0xe8, 0xff, 0, 0, 0xd8, 0xff,
      0,    0, 0, 0, 0xf0, 0xff, 0, 0, 0,    0,    0, 0, 0,    0,    0, 0, 0,    0}},
    {2,
     {0},
     {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, 0}},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {1,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, 0}},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {2,
     {1},
     {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, 0}},
     {0, 0, 0x18, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {2,
     {1},
     {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, 0}},
     {0, 0, 0xc, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {1,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{-64, 0}},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {6,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0x48, 0}},
     {0x30, 0, 0, 0, 0x18, 0, 0, 0, 0, 0, 0, 0, 0xe8, 0xff, 0, 0, 0xd0, 0xff,
      0,    0, 0, 0, 0,    0, 0, 0, 0, 0, 0, 0, 0,    0,    0, 0, 0,    0}},
    {7,
     {2},
     {2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0x30, 0}},
     {0x20, 0, 0,    0,    0x10, 0, 0, 0, 0, 0, 0, 0, 0xf0, 0xff, 0, 0, 0xe0, 0xff,
      0,    0, 0xd0, 0xff, 0,    0, 0, 0, 0, 0, 0, 0, 0,    0,    0, 0, 0,    0}},
    {9,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0x42, 0}},
     {0x32, 0, 0,    0,    0x23, 0, 0,    0,    0x14, 0, 0,    0,    3, 0, 0, 0, 0xf6, 0xff,
      0,    0, 0xe4, 0xff, 0,    0, 0xd4, 0xff, 0,    0, 0xc4, 0xff, 0, 0, 0, 0, 0,    0}},
    {2,
     {1},
     {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0, -24}},
     {0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0xa,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{-16, -16}},
     {0x10, 0, 0xf8, 0xff, 0xec, 0xff, 0,    0, 0x14, 0, 0,    0,    0xe7, 0xff, 0xf8, 0xff, 0x17, 0,
      8,    0, 0xec, 0xff, 0x14, 0,    0x14, 0, 0x14, 0, 0xf0, 0xff, 0x18, 0,    0xc,  0,    0x18, 0}},
    {4,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0x28, 0}},
     {0, 0, 0, 0, 0xd8, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
      0, 0, 0, 0, 0,    0,    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {4,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0x20, 0}},
     {8, 0, 0, 0, 0xf0, 0xff, 0, 0, 0xd8, 0xff, 0, 0, 0, 0, 0, 0, 0, 0,
      0, 0, 0, 0, 0,    0,    0, 0, 0,    0,    0, 0, 0, 0, 0, 0, 0, 0}},
    {5,
     {0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {{0x30, 0}},
     {0x10, 0, 0, 0, 0xf0, 0xff, 0, 0, 0xd0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0,
      0,    0, 0, 0, 0,    0,    0, 0, 0,    0,    0, 0, 0, 0, 0, 0, 0, 0}}};

struct PictureFiles gSliceUpSp00Files;

void SliceUpLoadItem(void) {
    struct PictureFileNames *names;
    struct SliceUpWork *work;

    work = GetCurrentTask();
    {
        struct PictureFileNames pictureNames = {{1, "data/tonaki/obj/MG014_sp12.NCGR", 0,
                                                 "data/tonaki/obj/MG014_sp12.NCER", "data/tonaki/obj/MG014_sp12.NANR",
                                                 "data/tonaki/obj/MG014_sp12.NCLR"}};

        names = &pictureNames;
        SetPictureFileNumber(names, 0x18, gSliceUpChoices.mItemIndices[work->mChoiceIndex] + 0xc);
        LoadPictureFiles(&pictureNames, &gSliceUpSp12Files);
        LoadPaletteRange(1, 1, 0, 5, pictureNames.mSource.mPaletteName);
        LoadFontPalette(3);
    }
}

void SliceUpStartPattern(void) {
    struct SliceUpWork *work;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mCutCount = 0;
    work->mPieceIndex = 0;
    work->mStateFrames = 0;
    gSliceUpPattern = &gSliceUpPatterns[(s16) gSliceUpItem->mPatterns[work->mPatternIndex]];
    NopSliceUpPattern();
    SliceUpCreatePieces();
    work->mUpdateCallback = SliceUpCreateGuides;
}

void SliceUpCreateGuides(void) {
    struct SliceUpWork *work;
    s32 i;
    s32 slot;
    struct Picture *sprite;
    u32 windows;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetClockState() == CLOCK_TIME_UP) {
        SliceUpTimeUp();
        return;
    }
    for (i = 0; i < gSliceUpPattern->mCutCount; i++) {
        slot = i + 2;
        gSliceUpSprites[slot] = CreatePicture(PICTURE_KIND_3D_CELL, &gSliceUpSp00Files, -1, 0, PICTURE_SUB_OBJ_MODE);
        SetPictureAnim(gSliceUpSprites[slot], gSliceUpPattern->mGuideKinds[i]);
        PlacePicture(gSliceUpSprites[slot],
                     gSliceUpSprites[work->mPieceIndex]->mX + gSliceUpPattern->mGuideOffsets[i].mX,
                     gSliceUpSprites[work->mPieceIndex]->mY + gSliceUpPattern->mGuideOffsets[i].mY, 1);
        gSliceUpSprites[slot]->mAlpha = 0;
    }
    if (gSliceUpVariant != 0xe) {
        *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0xe000) | 0x8000;
        windows = (reg_G2_WINOUT & ~0x3f00) | 0x1700;
        reg_G2_WINOUT = windows | 0x2000;
        windows = (reg_G2_WINOUT & ~0x3f) | 0xd;
        reg_G2_WINOUT = windows | 0x20;
    }
    SliceUpShowGuideAndSetBox(gSliceUpPattern->mGuideKinds[0]);
    work->mStateFrames = 0;
    work->mUpdateCallback = SliceUpPlay;
}

s32 NopSliceUpPattern(s32 value) {
    return value;
}

void SliceUpCreatePieces(void) {
    struct SliceUpWork *work;
    s32 i;
    s32 spacing;
    s32 slot;
    u32 windows;

    work = GetCurrentTask();
    spacing = gSliceUpItem->mPieceCounts[work->mPatternIndex] == 1 ? 0 : gSliceUpItem->mHalfSpacing;
    for (i = 0; i < gSliceUpItem->mPieceCounts[work->mPatternIndex]; i++) {
        if (gSliceUpVariant != 0xe) {
            slot = i + 0xc;
            gSliceUpSprites[slot] = CreatePicture(PICTURE_KIND_MAIN, &gSliceUpSp12Files,
                                                  gSliceUpItem->mCells[work->mPatternIndex] + 1, -1, 0);
            PlacePicture(gSliceUpSprites[slot], 0x80 - spacing + i * spacing * 2, 0x5a, 1);
            SetPictureWindowMode(gSliceUpSprites[slot]);
        }
        gSliceUpSprites[i] =
            CreatePicture(PICTURE_KIND_MAIN, &gSliceUpSp12Files, gSliceUpItem->mCells[work->mPatternIndex], -1, 0);
        PlacePicture(gSliceUpSprites[i], 0x80 - spacing + i * spacing * 2, 0x5a, 2);
    }
    if (gSliceUpVariant != 0xe) {
        *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0xe000) | 0x8000;
        windows = (reg_G2_WINOUT & ~0x3f00) | 0x1700;
        reg_G2_WINOUT = windows | 0x2000;
        windows = (reg_G2_WINOUT & ~0x3f) | 0xd;
        reg_G2_WINOUT = windows | 0x20;
        return;
    }
    for (i = 0; i < 0xa; i++) {
        slot = i + 0xe;
        gSliceUpSprites[slot] = CreatePicture(PICTURE_KIND_MAIN, &gSliceUpSp12Files, i + 6, -1, 0);
        PlacePicture(gSliceUpSprites[slot], 0x80, 0x5a, 2);
    }
}

void SliceUpPlay(void) {
    struct SliceUpWork *work;
    struct TouchState *touch;
    struct TouchPoint *pressed;
    BOOL followsGuide;
    s32 slot;
    s32 kind;
    s32 angle;
    struct Task *task;

    work = GetCurrentTask();
    touch = GetTouch();
    pressed = GetPressedTouch();
    followsGuide = FALSE;
    slot = work->mCutCount % gSliceUpPattern->mCutCount + 2;
    if (GetClockState() == CLOCK_TIME_UP) {
        SliceUpTimeUp();
        return;
    }
    if ((work->mFlags & SLICE_UP_DRAGGING) == 0 && touch->mTouch == 1 && gSliceUpBox.mTop <= touch->mY &&
        touch->mY <= gSliceUpBox.mBottom && gSliceUpBox.mLeft <= touch->mX && touch->mX <= gSliceUpBox.mRight) {
        work->mFlags |= SLICE_UP_DRAGGING;
        work->mPrevTouchX = pressed->mX;
        work->mPrevTouchY = pressed->mY;
    }
    if (touch->mTouch != 1) {
        if ((work->mFlags & SLICE_UP_DRAGGING) != 0) {
            work->mFlags &= 0xff7f;
        }
        if ((work->mFlags & SLICE_UP_TOP_OR_LEFT_REACHED) != 0) {
            work->mFlags &= 0xfffb;
        }
        if ((work->mFlags & SLICE_UP_BOTTOM_OR_RIGHT_REACHED) != 0) {
            work->mFlags &= 0xfff7;
        }
    } else {
        kind = gSliceUpPattern->mGuideKinds[work->mCutCount % gSliceUpPattern->mCutCount];
        if (kind == 0) {
            if (touch->mTouch == 1 && gSliceUpBox.mLeft <= touch->mX && touch->mX <= gSliceUpBox.mRight) {
                if (touch->mY < gSliceUpBox.mTop + 0xa) {
                    work->mFlags |= SLICE_UP_TOP_OR_LEFT_REACHED;
                }
                if (touch->mY > gSliceUpBox.mBottom - 0xa) {
                    work->mFlags |= SLICE_UP_BOTTOM_OR_RIGHT_REACHED;
                }
            } else {
                if ((work->mFlags & SLICE_UP_TOP_OR_LEFT_REACHED) != 0) {
                    work->mFlags &= 0xfffb;
                }
                if ((work->mFlags & SLICE_UP_BOTTOM_OR_RIGHT_REACHED) != 0) {
                    work->mFlags &= 0xfff7;
                }
            }
        } else if (kind == 1 || kind == 4) {
            if (touch->mTouch == 1 && gSliceUpBox.mTop <= touch->mY && touch->mY <= gSliceUpBox.mBottom) {
                if (touch->mX < gSliceUpBox.mLeft + 0xa) {
                    work->mFlags |= SLICE_UP_TOP_OR_LEFT_REACHED;
                }
                if (touch->mX > gSliceUpBox.mRight - 0xa) {
                    work->mFlags |= SLICE_UP_BOTTOM_OR_RIGHT_REACHED;
                }
            } else {
                if ((work->mFlags & SLICE_UP_TOP_OR_LEFT_REACHED) != 0) {
                    work->mFlags &= 0xfffb;
                }
                if ((work->mFlags & SLICE_UP_BOTTOM_OR_RIGHT_REACHED) != 0) {
                    work->mFlags &= 0xfff7;
                }
            }
        } else {
            if (touch->mTouch == 1 && gSliceUpBox.mLeft <= touch->mX && touch->mX <= gSliceUpBox.mRight) {
                if (touch->mX == work->mPrevTouchX && touch->mY == work->mPrevTouchY) {
                    followsGuide = TRUE;
                } else {
                    kind = kind == 2 ? 0 : 3;
                    angle = FX_Atan2Idx((s16) (touch->mX - work->mPrevTouchX), (s16) (touch->mY - work->mPrevTouchY));
                    if ((kind - 1) * 0xffff / 8 <= angle && angle <= (kind + 1) * 0xffff / 8) {
                        followsGuide = TRUE;
                    } else {
                        kind = gSliceUpPattern->mGuideKinds[work->mCutCount % gSliceUpPattern->mCutCount] == 2 ? 4 : 7;
                        if ((kind - 1) * 0xffff / 8 <= angle && angle <= (kind + 1) * 0xffff / 8) {
                            followsGuide = TRUE;
                        }
                    }
                }
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
            }
            if (followsGuide == FALSE) {
                if ((work->mFlags & SLICE_UP_TOP_OR_LEFT_REACHED) != 0) {
                    work->mFlags &= 0xfffb;
                }
                if ((work->mFlags & SLICE_UP_BOTTOM_OR_RIGHT_REACHED) != 0) {
                    work->mFlags &= 0xfff7;
                }
            } else {
                if (touch->mY < gSliceUpBox.mTop + 0xa) {
                    work->mFlags |= SLICE_UP_TOP_OR_LEFT_REACHED;
                }
                if (touch->mY > gSliceUpBox.mBottom - 0xa) {
                    work->mFlags |= SLICE_UP_BOTTOM_OR_RIGHT_REACHED;
                }
            }
        }
    }
    if ((work->mFlags & SLICE_UP_TOP_OR_LEFT_REACHED) == 0 || (work->mFlags & SLICE_UP_BOTTOM_OR_RIGHT_REACHED) == 0) {
        return;
    }
    PlaySoundEffect(gSliceUpItem->mSoundEffect);
    gSliceUpSprites[slot]->mAlpha = 0x1f;
    kind = gSliceUpPattern->mGuideKinds[work->mCutCount % gSliceUpPattern->mCutCount];
    SetPictureAnim(gSliceUpSprites[slot], kind != 4 ? kind + 5 : 6);
    work->mCutCount++;
    work->mFlags &= 0xfffb;
    work->mFlags &= 0xfff7;
    work->mFlags &= 0xff7f;
    work->mStateFrames = 0;
    if (work->mCutCount % gSliceUpPattern->mCutCount == 0) {
        work->mUpdateCallback = SliceUpFinishPiece;
        return;
    }
    if (gSliceUpVariant != 0xe) {
        task = AddTask(SliceUpRecreateGuide, 0x15);
        task->mUnk_1c = &work->mCutCount;
        task->mUnk_20 = (struct Unk0206c5e8W *) work->mCutCount;
        task->mUnk_24 = 0;
    } else {
        SetPictureAnim(gSliceUpSprites[work->mCutCount + 0xd], work->mCutCount - 1);
    }
    SliceUpShowGuideAndSetBox(gSliceUpPattern->mGuideKinds[work->mCutCount % gSliceUpPattern->mCutCount]);
}

void SliceUpRecreateGuide(void) {
    struct Unk02039430Z *work;
    s16 x;
    s16 y;
    s32 slot;
    s32 kind;

    work = GetCurrentTask();
    slot = (work->mCutCount - 1) % gSliceUpPattern->mCutCount + 2;
    if (*work->mWorkCutCount % gSliceUpPattern->mCutCount == 0) {
        work->mRemoveRequested = TRUE;
        return;
    }
    if (work->mStateFrames < 0x14) {
        work->mStateFrames++;
        if (work->mStateFrames != 0x14) {
            return;
        }
        x = gSliceUpSprites[slot]->mX;
        y = gSliceUpSprites[slot]->mY;
        FreePictureAndClearPointer((&gSliceUpSprites[slot]));
        gSliceUpSprites[slot] = CreatePicture(PICTURE_KIND_MAIN, &gSliceUpSp12Files, 0, -1, 0);
        kind = gSliceUpPattern->mGuideKinds[(work->mCutCount - 1) % gSliceUpPattern->mCutCount];
        if (kind == 4) {
            kind = 1;
        }
        SetPictureCell(gSliceUpSprites[slot], kind);
        PlacePicture(gSliceUpSprites[slot], x, y, 1);
        return;
    }
    work->mRemoveRequested = TRUE;
}

void SliceUpFinishPiece(void) {
    s32 cutCount;
    struct SliceUpWork *work;
    s32 i;
    s32 doneCount;
    s32 piece;
    s32 slot;

    work = GetCurrentTask();
    if (gSliceUpVariant != 0xe) {
        *(volatile s32 *) 0x4000000 = *(volatile s32 *) 0x4000000 & ~0xe000;
        cutCount = gSliceUpPattern->mCutCount;
        piece = (work->mCutCount - 1) / cutCount;
        i = 0;
        if (cutCount - 1 > 0) {
            do {
                slot = i + 2;
                if (gSliceUpSprites[slot]) {
                    FreePictureAndClearPointer((&gSliceUpSprites[slot]));
                }
                i++;
            } while (i < gSliceUpPattern->mCutCount - 1);
        }
        SetPictureAnim(gSliceUpSprites[piece], work->mPatternIndex);
        FreePictureAndClearPointer((&gSliceUpSprites[piece + 0xc]));
    } else {
        doneCount = work->mCutCount;
        SetPictureAnim(gSliceUpSprites[doneCount + 0xd], doneCount - 1);
    }
    work->mStateFrames = 0;
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = SliceUpWaitTouch;
}
