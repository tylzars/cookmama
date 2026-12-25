#include "main/code_02036f34.h"
#include "cell_data_unpack.h"
#include "code_02003d08.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_0201803c.h"
#include "main/code_02018efc.h"
#include "main/code_02018d50.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_0201e130.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02031cc4.h"
#include "main/code_020365a4.h"
#include "main/code_02037b8c.h"
#include "main/code_02053788.h"
#include "main/code_0206da04.h"
#include "main/code_0206e510.h"
#include "main/code_0206e37c.h"
#include "main/code_0206df94.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"
#include "registers.h"

struct MeltButterFileNumbers gMeltButterFileNumbers[3] = {{0, 0}, {0, 1}, {4, 0}};
struct MeltButterSprites gMeltButterSprites;
struct Picture *gMeltButterMarkSprites[0x12];
s16 gMeltButterCells[0x50];
struct Picture *gMeltButterTrailSprites[0x168];

s32 gMeltButterVariant;
struct PictureFiles gMeltButterFiles[4];

void SetPictureFileNumber(struct PictureFileNames *names, s32 numberPos, s32 number) {
    s32 pos;
    char *bitmapName;
    char *charsName;
    char *cellsName;
    char *cellAnimsName;
    char *paletteName;

    pos = numberPos;
    if (number < 0) {
        return;
    }
    bitmapName = names->mSource.mNcbrName;
    if (number < 0xa) {
        pos++;
    }
    if (bitmapName != NULL) {
        if (!StrstrWrapper(bitmapName, "*")) {
            OS_SPrintf(names->mSource.mNcbrName + pos, "%d.NCBR", number);
        } else {
            OS_SPrintf(names->mSource.mNcbrName + pos, "%d*.NCBR", number);
        }
    }
    charsName = names->mSource.mCharsName;
    if (charsName != NULL) {
        if (!StrstrWrapper(charsName, "*")) {
            OS_SPrintf(names->mSource.mCharsName + pos, "%d.NCGR", number);
        } else {
            OS_SPrintf(names->mSource.mCharsName + pos, "%d*.NCGR", number);
        }
    }
    cellsName = names->mSource.mCellsName;
    if (cellsName != NULL) {
        if (!StrstrWrapper(cellsName, "*")) {
            OS_SPrintf(names->mSource.mCellsName + pos, "%d.NCER", number);
        } else {
            OS_SPrintf(names->mSource.mCellsName + pos, "%d*.NCER", number);
        }
    }
    cellAnimsName = names->mSource.mCellAnimsName;
    if (cellAnimsName != NULL) {
        if (!StrstrWrapper(cellAnimsName, "*")) {
            OS_SPrintf(names->mSource.mCellAnimsName + pos, "%d.NANR", number);
        } else {
            OS_SPrintf(names->mSource.mCellAnimsName + pos, "%d*.NANR", number);
        }
    }
    paletteName = names->mSource.mPaletteName;
    if (paletteName == NULL) {
        return;
    }
    if (!StrstrWrapper(paletteName, "*")) {
        OS_SPrintf(names->mSource.mPaletteName + pos, "%d.NCLR", number);
        return;
    }
    OS_SPrintf(names->mSource.mPaletteName + pos, "%d*.NCLR", number);
}

BOOL IsNearPictureDown(struct Picture *picture, s32 halfWidth, s32 halfHeight) {
    struct TouchState *touch;
    s16 x;
    s16 y;
    s16 *bounds;
    s32 width;
    s32 height;
    s32 left;
    s32 top;

    touch = GetTouch();
    if ((picture->mFlags & PICTURE_CELL_BOUNDS) != 0) {
        bounds = &NNS_G2dGetCellDataByIdx(picture->mFiles->mCells, picture->mImageIndex)->mMaxX;
        width = bounds[0] - bounds[2];
        if (width < 0) {
            width = -width;
        }
        height = bounds[1] - bounds[3];
        left = picture->mX + bounds[2];
        x = left + width;
        if (height < 0) {
            height = -height;
        }
        top = picture->mY + bounds[3];
        y = top + height;
    } else {
        x = picture->mX;
        y = picture->mY;
    }
    if (x - halfWidth <= touch->mX && touch->mX <= x + halfWidth && y - halfHeight <= touch->mY &&
        touch->mY <= y + halfHeight && touch->mTouch == 1) {
        return TRUE;
    }
    return FALSE;
}

BOOL IsNearPicturePressed(struct Picture *picture, s32 halfWidth, s32 halfHeight) {
    struct TouchPoint *touch;
    s16 x;
    s16 y;
    s16 *bounds;

    touch = GetPressedTouch();
    if ((picture->mFlags & PICTURE_CELL_BOUNDS) != 0) {
        bounds = &NNS_G2dGetCellDataByIdx(picture->mFiles->mCells, picture->mImageIndex)->mMaxX;
        x = picture->mX + bounds[0];
        y = picture->mY + bounds[1];
    } else {
        x = picture->mX;
        y = picture->mY;
    }
    if (x - halfWidth <= touch->mX && touch->mX <= x + halfWidth && y - halfHeight <= touch->mY &&
        touch->mY <= y + halfHeight && touch->mPressed == 1) {
        return TRUE;
    }
    return FALSE;
}

void SetPicturePrioritiesByY(struct Picture **pictures, s32 count, s32 first, s32 priority) {
    s32 i;
    s32 j;
    s32 swap;
    s32 order[50];

    for (i = 0; i < count; i++) {
        order[i] = i;
    }
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (pictures[first + order[i]]->mY < pictures[first + order[j]]->mY) {
                swap = order[i];
                order[i] = order[j];
                order[j] = swap;
            }
        }
    }
    for (i = 0; i < count; i++) {
        pictures[first + order[i]]->mPriority = priority++;
    }
}

void RecordStepResultWrapper(s32 result) {
    RecordStepResult(result);
}

void MeltButterInit(void) {
    struct Unk02008cf8B *task;
    s32 variant;

    task = GetCurrentTask();
    variant = GetCooking()->mUnk_14;
    if (variant >= 3) {
        variant = 2;
    }
    gMeltButterVariant = variant;
    MeltButterLoadScreen();
    MeltButterLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(NULL);
    AddTask(MeltButterStart, 0x10);
    task->mUnk_00 = UpdateSceneRequest;
    task->mUnk_14 = MeltButterExit;
    SetDisplaysOn(TRUE);
}

void MeltButterExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 3; i++) {
        (&gMeltButterSprites.mButterSprite)[i] = NULL;
    }
    for (i = 0; i < 0x168; i++) {
        gMeltButterTrailSprites[i] = NULL;
    }
    for (i = 0; i < 0x12; i++) {
        gMeltButterMarkSprites[i] = NULL;
    }
    MeltButterRelease();
}

s32 MeltButterLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg02_a00a.NCGR", "data/com/bg/MG_bg02_a00a.NCLR", "data/com/bg/MG_bg02_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_a00b.NCGR", 0, "data/com/bg/MG_bg02_a00b.NSCR"}, 0, 1, 5},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadCookUBackgrounds();
    LoadPaletteRange(0, 1, 5, 8, "data/com/bg/MG_bg02_a00b.NCLR");
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void MeltButterLoad(void) {
    struct PictureFileNames pictureNames[4] = {
        {{0, 0, "data/com/obj/MG_a_ksp00*.NCBR", "data/com/obj/MG_a_ksp00.NCER", "data/com/obj/MG_a_ksp00.NANR",
          "data/com/obj/MG_a_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG018_sp00.NCBR", "data/tonaki/obj/MG018_sp00.NCER", "data/tonaki/obj/MG018_sp00.NANR",
          "data/tonaki/obj/MG018_sp00.NCLR", 0, 97280}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    SetPictureFileNumber(&pictureNames[0], 0x15, gMeltButterFileNumbers[gMeltButterVariant].mKspNumber);
    SetPictureFileNumber(&pictureNames[1], 0x18, gMeltButterFileNumbers[gMeltButterVariant].mSpNumber);
    LoadPictureFiles(&pictureNames[0], &gMeltButterFiles[0]);
    LoadPictureFiles(&pictureNames[1], &gMeltButterFiles[1]);
    LoadPictureFiles(&pictureNames[2], &gMeltButterFiles[2]);
    LoadPictureFiles(&pictureNames[3], &gMeltButterFiles[3]);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void MeltButterRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gMeltButterFiles[0];
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void MeltButterStart(void) {
    struct MeltButterWork *work;
    s32 i;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mMeltCount = 0;
    work->mTrailCount = 0;
    work->mMarkCount = 0;
    for (i = 0; i < 0x50; i++) {
        gMeltButterCells[i] = FALSE;
    }
    MeltButterPrintTitle();
    MeltButterCreatePictures();
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(0x12c);
    work->mUpdateCallback = MeltButterWaitStart;
}

void MeltButterWaitStart(void) {
    struct MeltButterWork *work;

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    PlaySoundEffect(0x35);
    PlaySoundEffect(0x27);
    work->mUpdateCallback = MeltButterPlay;
}

s32 MeltButterPrintTitle(void) {
    return PrintStepTitle(&gMeltButterFiles[3]);
}

void MeltButterCreatePictures(void) {
    struct Picture *butter;
    struct Picture *base;
    struct Picture *butterAnim;

    butter = CreatePicture(PICTURE_KIND_3D_CELL, &gMeltButterFiles[1], 2, -1, PICTURE_SCALED);
    gMeltButterSprites.mButterSprite = butter;
    PlacePicture(butter, 0x80, 0x60, 2);
    base = CreatePicture(PICTURE_KIND_3D_CELL, &gMeltButterFiles[0], 2, -1, 0);
    gMeltButterSprites.mBaseSprite = base;
    PlacePicture(base, 0x80, 0x58, 0xa);
    butterAnim = CreatePicture(PICTURE_KIND_3D_CELL, &gMeltButterFiles[1], -1, 2, 0);
    gMeltButterSprites.mButterAnimSprite = butterAnim;
    PlacePicture(butterAnim, 0x80, 0x60, 3);
}

void MeltButterPlay(void) {
    struct MeltButterWork *work;
    struct TouchState *touch;
    s32 distanceSquared;
    s32 i;
    s32 coveredCount;
    s32 angle;
    s32 offsetX;
    s32 offsetStepX;
    s32 offsetStepY;
    s32 offsetY;
    s32 startX;
    s32 startY;
    s16 x;
    s16 y;
    s16 deltaX;
    s16 deltaY;

    work = GetCurrentTask();
    touch = GetTouch();
    coveredCount = 0;
    if (IsPictureDown(gMeltButterSprites.mButterSprite, 0) != 0 && (work->mFlags & MELT_BUTTER_DRAGGING) == 0) {
        work->mTrailX = touch->mX;
        work->mTrailY = touch->mY;
        work->mFlags |= MELT_BUTTER_DRAGGING;
    }
    if (touch->mTouch != 1 && (work->mFlags & MELT_BUTTER_DRAGGING) != 0) {
        work->mFlags &= 0xfffe;
    }
    if (GetClockState() == CLOCK_TIME_UP) {
        for (i = 0; i < 0x50; i++) {
            if (gMeltButterCells[i] == TRUE) {
                coveredCount++;
            }
        }
        if (coveredCount >= 0x4f) {
            RecordStepResultWrapper(0);
        } else if (coveredCount >= 0x28) {
            RecordStepResultWrapper(1);
        } else {
            RecordStepResultWrapper(2);
        }
        SetClockState(CLOCK_STOPPED);
        work->mUpdateCallback = MeltButterWaitEnd;
        return;
    }
    if ((work->mFlags & MELT_BUTTER_DRAGGING) == 0) {
        return;
    }
    deltaX = touch->mX - 0x80;
    deltaY = touch->mY - 0x58;
    if (deltaX * deltaX + deltaY * deltaY < 0xe10) {
        x = touch->mX;
        y = touch->mY;
    } else {
        angle = FX_Atan2Idx(deltaY, deltaX);
        x = FX_CosIdx(angle) * 0x3c / 0x1000 + 0x80;
        y = FX_SinIdx(angle) * 0x3c / 0x1000 + 0x58;
    }
    gMeltButterSprites.mButterSprite->mX = x;
    gMeltButterSprites.mButterSprite->mY = y;
    gMeltButterSprites.mButterAnimSprite->mX = x;
    gMeltButterSprites.mButterAnimSprite->mY = y;
    if (work->mTrailY < gMeltButterSprites.mButterSprite->mY + 6 &&
        work->mTrailY > gMeltButterSprites.mButterSprite->mY - 6 &&
        work->mTrailX < gMeltButterSprites.mButterSprite->mX + 6 &&
        work->mTrailX > gMeltButterSprites.mButterSprite->mX - 6) {
        return;
    }
    deltaX = gMeltButterSprites.mButterSprite->mX - work->mTrailX;
    deltaY = gMeltButterSprites.mButterSprite->mY - work->mTrailY;
    distanceSquared = deltaX * deltaX + deltaY * deltaY;
    angle = FX_Atan2Idx(deltaY, deltaX);
    startX = work->mTrailX;
    startY = work->mTrailY;
    i = 1;
    if (distanceSquared > 1) {
        offsetX = FX_CosIdx(angle);
        offsetY = FX_SinIdx(angle);
        if (i * i < distanceSquared) {
            offsetStepX = offsetX * 6;
            offsetStepY = offsetY * 6;
            do {
                work->mTrailX = startX + offsetX / 0x1000;
                work->mTrailY = startY + offsetY / 0x1000;
                MeltButterAddTrailSprite();
                i += 6;
                offsetX += offsetStepX;
                offsetY += offsetStepY;
            } while (i * i < distanceSquared);
        }
    }
    gMeltButterSprites.mButterSprite->mScaleY = 0x1000 - (work->mMeltCount << 0xc) / 0x168;
    gMeltButterSprites.mButterSprite->mScaleX = gMeltButterSprites.mButterSprite->mScaleY;
    if (work->mMeltCount >= 0x168) {
        for (i = 0; i < 0x50; i++) {
            if (gMeltButterCells[i] == TRUE) {
                coveredCount++;
            }
        }
        if (coveredCount >= 0x4f) {
            RecordStepResultWrapper(0);
        } else if (coveredCount >= 0x28) {
            RecordStepResultWrapper(1);
        } else {
            RecordStepResultWrapper(2);
        }
        work->mFlags |= MELT_BUTTER_USED_UP;
        SetClockState(CLOCK_STOPPED);
        work->mUpdateCallback = MeltButterWaitEnd;
    }
    work->mTrailX = gMeltButterSprites.mButterSprite->mX;
    work->mTrailY = gMeltButterSprites.mButterSprite->mY;
}
