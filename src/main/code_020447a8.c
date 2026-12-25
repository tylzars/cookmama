#include "main/code_020447a8.h"
#include "code_02003d08.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_02027e0c.h"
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
#include "main/code_02043afc.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct AddToppingsPalettePath gAddToppingsBgPalettePath = {{0x64, 0x61, 0x74, 0x61, 0x2f, 0x74, 0x6f, 0x6e, 0x61,
                                                            0x6b, 0x69, 0x2f, 0x62, 0x67, 0x2f, 0x4d, 0x47, 0x5f,
                                                            0x62, 0x67, 0x35, 0x33, 0x5f, 0x61, 0x30},
                                                           {0x30, 0x2e, 0x4e, 0x43}};
struct PictureFiles gAddToppingsFontFiles;

u8 gAddToppingsNcgrFormat[8] = "%d.NCGR";
u8 gAddToppingsNscrFormat[8] = "%d.NSCR";
u8 gAddToppingsNclrFormat[8] = "%d.NCLR";
u8 gAddToppingsBgPaletteName[36] = "data/tonaki/bg/MG_bg53_a00a.NCLR";
u8 gCutShapeBgPaletteName[36] = "data/tonaki/bg/MG_bg54_a00b.NCLR";
struct PictureFiles gAddToppingsMainFontFiles;
struct PictureFiles gCutShapeSp10Files;
struct PictureFiles gCutShapeOj00Files;
struct PictureFiles gCutShapeFontFiles;
struct CutShapePictures gCutShapePictures;

void ArrangePlateReleaseFood(void) {
    FreePicturesWithFlags(0x2000);
    ReleasePictureFiles(&gArrangePlateSp10Files);
}

void CutShapeInit(void) {
    struct Unk02008cf8B *task;

    task = GetCurrentTask();
    CutShapeLoadScreen();
    CutShapeLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(NULL);
    AddTask(CutShapeStart, 0x10);
    task->mUnk_00 = UpdateSceneRequest;
    task->mUnk_14 = CutShapeExit;
    SetDisplaysOn(1);
}

void CutShapeExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0xcb; i++) {
        ((s32 *) &gCutShapePictures)[i] = 0;
    }
    CutShapeRelease();
}

s32 CutShapeLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/tonaki/bg/MG_bg54_a00b.NCGR", 0, "data/tonaki/bg/MG_bg54_a00b.NSCR"}, 0, 1, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], 0);
    LoadBackground(&backgrounds[1], 0);
    LoadPaletteRange(0, 1, 5, 8, gCutShapeBgPaletteName);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void CutShapeLoad(void) {
    struct PictureFileNames pictureNames[3] = {
        {{0, 0, "data/tonaki/obj/MG054_sp10.NCBR", "data/tonaki/obj/MG054_sp10.NCER", 0,
          "data/tonaki/obj/MG054_sp10.NCLR"}},
        {{1, "data/tonaki/obj/MG054_oj00.NCGR", 0, "data/tonaki/obj/MG054_oj00.NCER", 0,
          "data/tonaki/obj/MG054_oj00.NCLR"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    LoadPictureFiles(&pictureNames[0], &gCutShapeSp10Files);
    LoadPictureFiles(&pictureNames[1], &gCutShapeOj00Files);
    LoadPictureFiles(&pictureNames[2], &gCutShapeFontFiles);
    CreateCookUPictures(0);
    InitBubble(&gCutShapeFontFiles);
    LoadFontPalette(3);
}

void CutShapeRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gCutShapeSp10Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 3);
}

void CutShapeStart(void) {
    struct CutShapeWork *work;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mUnk_28 = 0;
    work->mCutCount = 0;
    work->mCleanCount = 0;
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(0x258);
    ShowPieceCounter(0x36, 0xf);
    CutShapePrintTitle();
    CutShapeCreatePictures();
    work->mUpdateCallback = CutShapeWaitStart;
}

void CutShapeWaitStart(void) {
    struct CutShapeWork *work;
    char *bubbleTexts[5] = {"How many $can you take?", "How many $can you take?", "How many $can you take?",
                            "How many $can you take?", "How many $can you take?"};

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    work->mUpdateCallback = CutShapePlay;
    ShowBubble(bubbleTexts[GetLanguage()]);
}

s32 CutShapePrintTitle(void) {
    return PrintStepTitle(&gCutShapeFontFiles);
}

void CutShapeCreatePictures(void) {
    u32 windowBits;

    gCutShapePictures.mPictures[0] = CreatePicture(PICTURE_KIND_MAIN, &gCutShapeOj00Files, 0, -1, PICTURE_CELL_BOUNDS);
    PlacePicture(gCutShapePictures.mPictures[0], 0x80, 0x60, 2);
    gCutShapePictures.mPictures[1] = CreatePicture(PICTURE_KIND_MAIN, &gCutShapeOj00Files, 1, -1, 0);
    PlacePicture(gCutShapePictures.mPictures[1], 0x80, 0x60, 0);
    SetPictureWindowMode(gCutShapePictures.mPictures[1]);
    gCutShapePictures.mCutterPicture = CreatePicture(PICTURE_KIND_MAIN, &gCutShapeOj00Files, 3, -1, 0);
    PlacePicture(gCutShapePictures.mCutterPicture, -0x32, 0x60, 0);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0xe000) | 0x8000;
    windowBits = (reg_G2_WINOUT & ~0x3f00) | 0x1f00;
    reg_G2_WINOUT = windowBits | 0x2000;
    windowBits = (reg_G2_WINOUT & ~0x3f) | 0x1e;
    reg_G2_WINOUT = windowBits | 0x20;
}

void CutShapePlay(void) {
    struct CutShapeWork *work;
    struct TouchState *touch;
    struct Picture *cutter;
    struct Picture *cutterAgain;

    work = GetCurrentTask();
    touch = GetTouch();
    if (GetClockState() == CLOCK_TIME_UP || work->mCutCount >= 0x64 || work->mCleanCount >= 0xf) {
        CutShapeSetResult();
        return;
    }
    if (IsPicturePressed(gCutShapePictures.mPictures[0], FALSE) != FALSE) {
        if ((work->mFlags & CUT_SHAPE_FLAG_BUBBLE_HIDDEN) == 0) {
            HideBubble();
            work->mFlags = work->mFlags | CUT_SHAPE_FLAG_BUBBLE_HIDDEN;
        }
        gCutShapePictures.mCutterPicture->mX = touch->mX;
        gCutShapePictures.mCutterPicture->mY = touch->mY;
        if (CutShapeFits(8) == 0) {
            gCutShapePictures.mCutterPicture->mX = -0x32;
        } else {
            PlaySoundEffect(0x79);
            gCutShapePictures.mPictures[work->mCutCount + 2] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gCutShapeSp10Files, 0, -1, 0);
            cutter = gCutShapePictures.mCutterPicture;
            PlacePicture(gCutShapePictures.mPictures[work->mCutCount + 2], cutter->mX, cutter->mY, 9);
            gCutShapePictures.mPictures[work->mCutCount + 0x66] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gCutShapeSp10Files, 1, -1, 0);
            cutterAgain = gCutShapePictures.mCutterPicture;
            PlacePicture(gCutShapePictures.mPictures[work->mCutCount + 0x66], cutterAgain->mX, cutterAgain->mY, 0xa);
            if (CutShapeFits(0xe) != 0) {
                IncrementPieceCounter();
                work->mCleanCount = work->mCleanCount + 1;
            }
            work->mCutCount = work->mCutCount + 1;
        }
        work->mFlags = work->mFlags | CUT_SHAPE_FLAG_CUT_STARTED;
    }
    if ((work->mFlags & CUT_SHAPE_FLAG_CUT_STARTED) == 0) {
        return;
    }
    if (IsPictureDown(gCutShapePictures.mCutterPicture, FALSE) != FALSE && touch->mTouch == 1) {
        return;
    }
    gCutShapePictures.mCutterPicture->mX = -0x32;
}

void CutShapeSetResult(void) {
    struct CutShapeWork *work;
    s32 cleanCount;
    s32 result;

    work = GetCurrentTask();
    cleanCount = work->mCleanCount;
    result = cleanCount >= 6 ? 0 : cleanCount >= 3 ? 1 : 2;
    RecordStepResultWrapper(result);
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = CutShapeWaitEnd;
}

void CutShapeWaitEnd(void) {
    struct Unk02031a8cZ *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

// TRUE when a square of this radius at the cutter is on the dough and no earlier cut is within twice the radius.
BOOL CutShapeFits(s32 radius) {
    struct CutShapeWork *work;
    s32 i;

    work = GetCurrentTask();
    if (gCutShapePictures.mCutterPicture->mX - radius < gCutShapePictures.mPictures[0]->mX - 0x60 ||
        gCutShapePictures.mPictures[0]->mX + 0x60 < gCutShapePictures.mCutterPicture->mX + radius ||
        gCutShapePictures.mCutterPicture->mY - radius < gCutShapePictures.mPictures[0]->mY - 0x30 ||
        gCutShapePictures.mPictures[0]->mY + 0x30 < gCutShapePictures.mCutterPicture->mY + radius) {
        return FALSE;
    }
    for (i = 0; i < work->mCutCount; i++) {
        if (i != work->mCutCount && CutShapeIsOverlapping(gCutShapePictures.mPictures[i + 0x66],
                                                          gCutShapePictures.mCutterPicture, radius, radius) != 0) {
            return FALSE;
        }
    }
    return TRUE;
}

BOOL CutShapeIsOverlapping(struct Picture *first, struct Picture *second, s32 firstRadius, s32 secondRadius) {
    s16 offsetY;
    s16 offsetX;
    s32 reach;

    offsetY = first->mY - second->mY;
    offsetX = first->mX - second->mX;
    reach = firstRadius + secondRadius;
    return offsetX * offsetX + offsetY * offsetY <= reach * reach;
}

void AddToppingsInit(void) {
    struct Unk02008cf8B *task;
    s32 variant;

    task = GetCurrentTask();
    variant = GetCooking()->mUnk_14;
    if (variant >= 3) {
        variant = 2;
    }
    gAddToppingsVariant = variant;
    AddToppingsLoadScreen();
    AddToppingsLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(NULL);
    AddTask(AddToppingsStart, 0x10);
    task->mUnk_00 = UpdateSceneRequest;
    task->mUnk_14 = AddToppingsExit;
    SetDisplaysOn(1);
}

void AddToppingsExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x21; i++) {
        gAddToppingsPictures[i] = NULL;
    }
    for (i = 0; i < 4; i++) {
        ReleasePictureFiles(&(&gAddToppingsSp10Files)[i]);
    }
}

s32 AddToppingsLoadScreen(void) {
    s32 palettePath = (s32) &gAddToppingsBgPalettePath;
    s32 power;
    struct BackgroundFileNames backgrounds[3] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/tonaki/bg/MG_bg53_a00a.NCGR", 0, "data/tonaki/bg/MG_bg53_a00a.NSCR"}, 0, 2, 4},
        {{1, "data/tonaki/bg/MG_bg53_a00.NCGR", 0, "data/tonaki/bg/MG_bg53_a00.NSCR"}, 0, 3, 6},
    };

    OS_SPrintf(backgrounds[2].mSource.mCharsName + 0x19, (char *) gAddToppingsNcgrFormat,
               gAddToppingsLayouts[gAddToppingsVariant].mBgNumber);
    OS_SPrintf(backgrounds[2].mSource.mScreenMapName + 0x19, (char *) gAddToppingsNscrFormat,
               gAddToppingsLayouts[gAddToppingsVariant].mBgNumber);
    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&backgrounds[0], 0);
    LoadBackground(&backgrounds[1], 0);
    LoadBackground(&backgrounds[2], 0);
    OS_SPrintf((char *) (palettePath + 0x19), (char *) gAddToppingsNclrFormat,
               gAddToppingsLayouts[gAddToppingsVariant].mBgNumber);
    LoadPaletteRange(0, 1, 5, 8, (void *) palettePath);
    if (gAddToppingsVariant == 0) {
        LoadPaletteRange(0, 1, 9, 4, gAddToppingsBgPaletteName);
    }
    LoadCookUBackgrounds();
    if (gAddToppingsVariant == 0) {
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1f00;
    } else {
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1b00;
    }
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void AddToppingsLoad(void) {
    struct PictureFileNames pictureNames[4] = {
        {{0, 0, "data/tonaki/obj/MG053_sp10*.NCBR", "data/tonaki/obj/MG053_sp10.NCER",
          "data/tonaki/obj/MG053_sp10.NANR", "data/tonaki/obj/MG053_sp10.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG053_sp13.NCBR", "data/tonaki/obj/MG053_sp13.NCER", "data/tonaki/obj/MG053_sp13.NANR",
          "data/tonaki/obj/MG053_sp13.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    SetPictureFileNumber(&pictureNames[0], 0x18, gAddToppingsLayouts[gAddToppingsVariant].mSpNumber);
    LoadPictureFiles(&pictureNames[0], &gAddToppingsSp10Files);
    LoadPictureFiles(&pictureNames[1], &gAddToppingsSp13Files);
    LoadPictureFiles(&pictureNames[2], &gAddToppingsMainFontFiles);
    LoadPictureFiles(&pictureNames[3], &gAddToppingsFontFiles);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void AddToppingsStart(void) {
    struct AddToppingsWork *work;
    s32 i;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mToggleTimer = 0;
    work->mButtonTimer = 0;
    work->mPlacedCount = 0;
    AddToppingsPrintTitle();
    AddToppingsCreatePictures();
    for (i = 0; i < 0x1e; i++) {
        gAddToppingsOrder[i] = -1;
        gAddToppingsPieceUsed[i] = FALSE;
    }
    work->mUpdateCallback = AddToppingsWaitStart;
}

void AddToppingsWaitStart(void) {
    void (**work)();
    s32 variant;
    s32 i;
    s32 buttonY;

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    variant = gAddToppingsVariant;
    if (variant != 2) {
        i = 0;
        if (gAddToppingsLayouts[variant].mKindCount > 0) {
            buttonY = 0x10;
            do {
                ShowKeptButton(i, &gAddToppingsSp10Files, 0xf0, buttonY, i + 2);
                i++;
                buttonY += 0x20;
            } while (i < gAddToppingsLayouts[gAddToppingsVariant].mKindCount);
        }
        ShowKeptButton(0xa, &gAddToppingsSp10Files, 0x10, 0x10, 0x10);
        *work = AddToppingsPlay;
        return;
    }
    ShowButton(0, &gAddToppingsSp13Files, 0xf0, 0x10, 0);
    *work = AddToppingsWaitCenterPicture;
}
