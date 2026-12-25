#include "main/code_02038748.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_0201803c.h"
#include "main/code_02018efc.h"
#include "main/code_02018d50.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_0201e130.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02039334.h"
#include "main/code_02039f88.h"
#include "main/code_0206da04.h"
#include "main/code_0206e510.h"
#include "main/code_0206e37c.h"
#include "main/code_0206df94.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"
#include "registers.h"
#include "main/code_02027e0c.h"

#define SLICE_TOP_REACHED 4
#define SLICE_BOTTOM_REACHED 8
#define SLICE_COLUMN_TOUCHED 0x40

struct SliceUpChoiceSet gSliceUpChoices;

struct Picture *gSliceSprites[9];
struct PictureFiles gSliceSp10Files;
struct SliceUpItem *gSliceUpItem;
struct SliceUpPattern *gSliceUpPattern;
s32 gSliceUpVariant;
struct Rect gSliceUpBox;
struct Picture *gSliceUpSprites[0x1b];
struct PictureFiles gSliceUpSp12Files;

u8 gSliceBgPaletteName[32] = "data/com/bg/MG_bg01_a00b.NCLR";
struct SliceLayout gSliceLayouts[3] = {{160, 126, 10, 7}, {145, 126, 8, 5}, {158, 116, 9, 7}};
s32 gSliceVariant;
struct Rect gSliceBox;
struct PictureFiles gSliceSp00Files;
struct PictureFiles gSliceMainFontFiles;
struct PictureFiles gSliceFontFiles;

void SliceUpWaitTouch(void) {
    struct SliceUpWork *work;
    struct TouchPoint *touch;
    s32 pattern;
    struct SliceUpItem *item;

    work = GetCurrentTask();
    touch = GetPressedTouch();
    pattern = work->mPatternIndex;
    item = gSliceUpItem;
    if (work->mCutCount < gSliceUpPattern->mCutCount * item->mPieceCounts[pattern] ||
        item->mPatternCount - 1 <= pattern) {
        work->mStateFrames = work->mStateFrames + 1;
        if (work->mStateFrames != 0x64 && touch->mPressed != 1) {
            return;
        }
        work->mStateFrames = 0;
        SetClockState(CLOCK_RUNNING);
        work->mUpdateCallback = SliceUpAdvancePiece;
        return;
    }
    SetClockState(CLOCK_RUNNING);
    work->mUpdateCallback = SliceUpAdvancePiece;
}

void SliceUpAdvancePiece(void) {
    struct SliceUpWork *work;
    s32 piece;
    BOOL done;
    s32 pattern;
    struct SliceUpItem *item;
    u32 windows;

    work = GetCurrentTask();
    GetPressedTouch();
    piece = (work->mCutCount - 1) / gSliceUpPattern->mCutCount;
    done = FALSE;
    if (gSliceUpVariant != 0xe) {
        if (IsPictureAnimFinished(gSliceUpSprites[piece]) != 0) {
            done = TRUE;
        }
    } else {
        done = TRUE;
    }
    if (done != TRUE) {
        return;
    }
    pattern = work->mPatternIndex;
    item = gSliceUpItem;
    if (work->mCutCount >= gSliceUpPattern->mCutCount * item->mPieceCounts[pattern]) {
        if (item->mPatternCount - 1 <= pattern) {
            work->mCutCount = 0;
            work->mPatternIndex = 0;
            work->mDoneCount = work->mDoneCount + 1;
            if (work->mDoneCount < gSliceUpChoices.mCount) {
                FreePictureAndClearPointer((&gSliceUpSprites[piece]));
                SliceUpFreeSprites();
                ReleasePictureFiles(&gSliceUpSp12Files);
                work->mFlags = 0;
                work->mChoiceIndex = -1;
                work->mUpdateCallback = SliceUpWaitChoice;
                return;
            }
            RecordStepResultWrapper(0);
            SetClockState(CLOCK_STOPPED);
            work->mUpdateCallback = SliceUpWaitEnd;
            return;
        }
        work->mPatternIndex = pattern + 1;
        FreePictureAndClearPointer((&gSliceUpSprites[piece]));
        SliceUpFreeSprites();
        work->mUpdateCallback = SliceUpStartPattern;
        return;
    }
    FreePictureAndClearPointer((&gSliceUpSprites[piece]));
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0xe000) | 0x8000;
    windows = (reg_G2_WINOUT & ~0x3f00) | 0x1700;
    reg_G2_WINOUT = windows | 0x2000;
    windows = (reg_G2_WINOUT & ~0x3f) | 0xd;
    reg_G2_WINOUT = windows | 0x20;
    work->mPieceIndex = work->mPieceIndex + 1;
    work->mStateFrames = 0;
    work->mUpdateCallback = SliceUpCreateGuides;
}

void SliceUpFreeSprites(void) {
    struct SliceUpWork *work;
    s32 i;

    work = GetCurrentTask();
    for (i = 0; i < 0xa; i++) {
        if (gSliceUpSprites[i + 2]) {
            FreePictureAndClearPointer((&gSliceUpSprites[i + 2]));
        }
    }
    for (i = 0; i < gSliceUpItem->mPieceCounts[work->mPatternIndex]; i++) {
        if (gSliceUpSprites[i]) {
            FreePictureAndClearPointer((&gSliceUpSprites[i]));
        }
        if (gSliceUpSprites[i + 0xc]) {
            FreePictureAndClearPointer((&gSliceUpSprites[i + 0xc]));
        }
    }
}

void SliceUpWaitEnd(void) {
    struct Unk02031a8cZ *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

void SliceUpTimeUp(void) {
    struct SliceUpWork *work;
    s32 result;

    work = GetCurrentTask();
    result = work->mDoneCount == 2 ? 1 : 2;
    RecordStepResultWrapper(result);
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = SliceUpWaitEnd;
}

void SliceUpShowGuideAndSetBox(s32 guideKind) {
    s32 index;
    struct Picture *guide;

    index = ((struct SliceUpWork *) GetCurrentTask())->mCutCount % gSliceUpPattern->mCutCount + 2;
    if (guideKind == 1 || guideKind == 4) {
        guide = gSliceUpSprites[index];
        gSliceUpBox.mTop = guide->mY - 0xf;
        gSliceUpBox.mBottom = guide->mY + 0xf;
        gSliceUpBox.mLeft = guide->mX - 0x20;
        gSliceUpBox.mRight = guide->mX + 0x20;
    } else if (guideKind == 0) {
        guide = gSliceUpSprites[index];
        gSliceUpBox.mTop = guide->mY - 0x20;
        gSliceUpBox.mBottom = guide->mY + 0x20;
        gSliceUpBox.mLeft = guide->mX - 0xf;
        gSliceUpBox.mRight = guide->mX + 0xf;
    } else {
        guide = gSliceUpSprites[index];
        gSliceUpBox.mTop = guide->mY - 0x28;
        gSliceUpBox.mBottom = guide->mY + 0x28;
        gSliceUpBox.mLeft = guide->mX - 0x20;
        gSliceUpBox.mRight = guide->mX + 0x20;
    }
    guide->mAlpha = 0x1f;
}

void SliceInit(void) {
    struct Unk02008cf8B *task;
    s32 variant;

    task = GetCurrentTask();
    variant = GetCooking()->mUnk_14;
    if (variant >= 3) {
        variant = 2;
    }
    gSliceVariant = variant;
    SliceLoadScreen();
    SliceLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(NULL);
    AddTask(SliceStart, 0x10);
    task->mUnk_00 = UpdateSceneRequest;
    task->mUnk_14 = SliceExit;
    SetDisplaysOn(TRUE);
}

void SliceExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 9; i++) {
        gSliceSprites[i] = NULL;
    }
    SliceRelease();
}

s32 SliceLoadScreen(void) {
    s32 power;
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
    LoadPaletteRange(0, 1, 5, 8, gSliceBgPaletteName);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void SliceLoad(void) {
    struct PictureFileNames pictureNames[4] = {
        {{1, "data/tonaki/obj/MG020_sp10.NCGR", 0, "data/tonaki/obj/MG020_sp10.NCER", "data/tonaki/obj/MG020_sp10.NANR",
          "data/tonaki/obj/MG020_sp10.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG014_sp00.NCBR", "data/tonaki/obj/MG014_sp00.NCER", "data/tonaki/obj/MG014_sp00.NANR",
          "data/tonaki/obj/MG014_sp00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    SetPictureFileNumber(&pictureNames[0], 0x18, gSliceVariant + 0xa);
    LoadPictureFiles(&pictureNames[1], &gSliceSp00Files);
    LoadPictureFiles(&pictureNames[2], &gSliceMainFontFiles);
    LoadPictureFiles(&pictureNames[3], &gSliceFontFiles);
    LoadPictureFiles(&pictureNames[0], &gSliceSp10Files);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void SliceRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gSliceSp10Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void SliceStart(void) {
    struct SliceWork *work;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mCutCount = 0;
    SlicePrintTitle();
    SliceCreatePictures();
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount((s16) (gSliceLayouts[gSliceVariant].mCutCount * 0x3c));
    work->mUpdateCallback = SliceWaitStart;
}

void SliceWaitStart(void) {
    struct SliceWork *work;

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    work->mUpdateCallback = SlicePlay;
}

s32 SlicePrintTitle(void) {
    return PrintStepTitle(&gSliceFontFiles);
}

void SliceCreatePictures(void) {
    struct Picture *firstSprite;
    struct Picture *secondSprite;
    s32 i;
    struct Picture *guide;
    u32 windows;

    firstSprite = CreatePicture(PICTURE_KIND_MAIN, &gSliceSp10Files, 7, -1, 0);
    gSliceSprites[8] = firstSprite;
    PlacePicture(firstSprite, 0x82, 0x60, 0);
    SetPictureWindowMode(gSliceSprites[8]);
    secondSprite = CreatePicture(PICTURE_KIND_MAIN, &gSliceSp10Files, 6, -1, 0);
    gSliceSprites[7] = secondSprite;
    PlacePicture(secondSprite, 0x82, 0x60, 2);
    for (i = 0; i < 7; i++) {
        gSliceSprites[i] = CreatePicture(PICTURE_KIND_3D_CELL, &gSliceSp00Files, -1, 0, 0);
        PlacePicture(gSliceSprites[i], -0x32, 0x60, 1);
    }
    PlacePicture(gSliceSprites[0], gSliceLayouts[gSliceVariant].mX, gSliceLayouts[gSliceVariant].mY, 1);
    guide = gSliceSprites[0];
    gSliceBox.mTop = guide->mY - 0x20;
    gSliceBox.mBottom = guide->mY + 0x20;
    gSliceBox.mLeft = guide->mX - 8;
    gSliceBox.mRight = guide->mX + 8;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0xe000) | 0x8000;
    windows = (reg_G2_WINOUT & ~0x3f00) | 0x1700;
    reg_G2_WINOUT = windows | 0x2000;
    windows = (reg_G2_WINOUT & ~0x3f) | 0xd;
    reg_G2_WINOUT = windows | 0x20;
}

void SlicePlay(void) {
    struct SliceWork *work;
    struct TouchState *touch;
    s32 x;
    s32 topEdge;
    s32 touchY;
    s32 bottomEdge;
    s32 lowY;
    s32 flags;
    struct Task *task;
    s32 nextIndex;
    s32 topFlags;
    s32 bottomFlags;

    work = GetCurrentTask();
    touch = GetTouch();
    if (GetClockState() == CLOCK_TIME_UP) {
        RecordStepResultWrapper(2);
        SetClockState(CLOCK_STOPPED);
        work->mUpdateCallback = SliceWaitEnd;
        return;
    }
    if (touch->mTouch == 1) {
        x = touch->mX;
        if (gSliceBox.mLeft <= x && x <= gSliceBox.mRight) {
            topEdge = gSliceBox.mTop + 0xa;
            touchY = touch->mY;
            if (touchY < topEdge) {
                work->mFlags = work->mFlags | SLICE_TOP_REACHED;
            }
            bottomEdge = gSliceBox.mBottom - 0xa;
            lowY = touch->mY;
            if (lowY > bottomEdge) {
                work->mFlags = work->mFlags | SLICE_BOTTOM_REACHED;
            }
            work->mFlags = work->mFlags | SLICE_COLUMN_TOUCHED;
            flags = work->mFlags;
            if ((flags & SLICE_TOP_REACHED) == 0) {
                return;
            }
            if ((flags & SLICE_BOTTOM_REACHED) == 0) {
                return;
            }
            PlaySoundEffect(0x57);
            SetPictureAnim(gSliceSprites[work->mCutCount], 5);
            work->mFlags = work->mFlags & 0xffb3;
            task = AddTask(SliceRecreateGuide, 0x15);
            task->mUnk_24 = work->mCutCount;
            task->mUnk_20 = 0;
            work->mCutCount = work->mCutCount + 1;
            nextIndex = work->mCutCount;
            if (nextIndex >= gSliceLayouts[gSliceVariant].mCutCount) {
                RecordStepResultWrapper(0);
                work->mUpdateCallback = SliceWaitEnd;
                return;
            }
            PlacePicture(gSliceSprites[nextIndex],
                         (s16) (gSliceLayouts[gSliceVariant].mX - nextIndex * gSliceLayouts[gSliceVariant].mSpacing),
                         gSliceLayouts[gSliceVariant].mY, 1);
            gSliceBox.mTop = gSliceSprites[work->mCutCount]->mY - 0x20;
            gSliceBox.mBottom = gSliceSprites[work->mCutCount]->mY + 0x20;
            gSliceBox.mLeft = gSliceSprites[work->mCutCount]->mX - 8;
            gSliceBox.mRight = gSliceSprites[work->mCutCount]->mX + 8;
            return;
        }
    }
    topFlags = work->mFlags;
    if ((topFlags & SLICE_TOP_REACHED) != 0) {
        work->mFlags = topFlags & 0xfffb;
    }
    bottomFlags = work->mFlags;
    if ((bottomFlags & SLICE_BOTTOM_REACHED) != 0) {
        work->mFlags = bottomFlags & 0xfff7;
    }
}
