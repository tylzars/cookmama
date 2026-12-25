#include "main/code_02047844.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02043afc.h"
#include "main/code_02046bdc.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles gRiceBallSp00Files;
struct PictureFiles gRiceBallAKsp01Files;
struct PictureFiles gRiceBallUp00Files;
struct PictureFiles gRiceBallMainFontFiles;
struct PictureFiles gRiceBallFontFiles;

struct PictureFiles gRiceBallSp10Files;
struct Picture *gFryDumplingPictures[0x40];

void FryDumplingCheckTurn(void) {
    struct Unk020481f0Z *work;
    struct TouchState *touch;
    struct TouchPoint *pressed;
    s32 flags;
    s32 i;
    struct Picture *hole;
    s32 touchX;
    s32 holeX;
    s32 holeY;
    s32 touchY;
    s32 raiseEdge;
    s32 raiseY;
    s32 lowerEdge;
    s32 lowerY;
    struct RandomState *random;
    s32 *flagsPtr;

    work = GetCurrentTask();
    touch = GetTouch();
    pressed = GetPressedTouch();
    flags = work->mFlags;
    if ((flags & FRY_DUMPLING_FLAG_HELD) == 0) {
        for (i = 0; i < 0xe; i++) {
            hole = gFryDumplingPictures[i + 0x2b];
            holeX = hole->mX;
            touchX = touch->mX;
            if (holeX - 0xe <= touchX && touchX <= holeX + 0xe) {
                holeY = hole->mY;
                touchY = touch->mY;
                if (holeY - 0x10 <= touchY && touchY <= holeY + 0x10 && pressed->mPressed == 1 &&
                    work->mDumplingStates[i] == FRY_DUMPLING_READY) {
                    work->mTurnY = touchY;
                    work->mHeldIndex = i;
                    work->mFlags |= FRY_DUMPLING_FLAG_HELD;
                }
            }
        }
        return;
    }
    if (touch->mTouch != 1 || touch->mX < gFryDumplingPictures[work->mHeldIndex + 0x2b]->mX - 0x14 ||
        gFryDumplingPictures[work->mHeldIndex + 0x2b]->mX + 0x14 < touch->mX) {
        flagsPtr = &work->mFlags;
        work->mFlags = work->mFlags & 0xfffe;
        if ((work->mFlags & FRY_DUMPLING_FLAG_RAISED) != 0) {
            *flagsPtr = *flagsPtr & 0xfffd;
        }
        return;
    }
    if ((flags & FRY_DUMPLING_FLAG_RAISED) == 0) {
        raiseEdge = work->mTurnY - 1;
        raiseY = touch->mY;
        if (raiseY < raiseEdge) {
            work->mFlags = flags | FRY_DUMPLING_FLAG_RAISED;
            work->mTurnY = touch->mY;
        }
    }
    if ((work->mFlags & FRY_DUMPLING_FLAG_RAISED) == 0) {
        return;
    }
    lowerEdge = work->mTurnY + 1;
    lowerY = touch->mY;
    if (lowerY <= lowerEdge) {
        return;
    }
    PlaySoundEffect(0x1a);
    work->mFlags = work->mFlags & 0xfffe;
    work->mFlags = work->mFlags & 0xfffd;
    work->mDumplingStates[work->mHeldIndex] = FRY_DUMPLING_TURNED;
    FreePictureAndClearPointer(&(gFryDumplingPictures)[work->mHeldIndex + 0xf]);
    FreePictureAndClearPointer(&(gFryDumplingPictures)[work->mHeldIndex + 1]);
    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    SetPictureAnim(gFryDumplingPictures[work->mHeldIndex + 0x1d],
                   (u16) ((u32) ((random->mValue >> 0x10) * 2) >> 0x10) + 1);
    IncrementPieceCounter();
    work->mTurnedCount = work->mTurnedCount + 1;
}

void FryDumplingSetResult(void) {
    struct Unk02048194Z *work;
    s32 i;
    s32 turnedCount;
    s32 result;

    work = GetCurrentTask();
    turnedCount = 0;
    for (i = 0; i < 0xe; i++) {
        if (work->mDumplingStates[i] == FRY_DUMPLING_TURNED) {
            turnedCount++;
        }
    }
    result = turnedCount >= 0xe ? 0 : turnedCount >= 7 ? 1 : 2;
    RecordStepResultWrapper(result);
    work->mUpdateCallback = FryDumplingWaitEnd;
}

void FryDumplingWaitEnd(void) {
    struct Unk02031a8cZ *task;

    task = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    task->mRemoveRequested = TRUE;
}

void AdvanceFryDumplingEffects(void) {
    s32 i;
    s32 slot;
    struct RandomState *random;
    struct RandomState *randomX;
    u16 offsetX;
    struct RandomState *randomY;

    GetCurrentTask();
    for (i = 0; i < 6; i++) {
        slot = i + 0x3a;
        if (IsPictureAnimFinished(gFryDumplingPictures[slot]) != 0) {
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            if ((u16) ((u32) ((random->mValue >> 0x10) * 0x1e) >> 0x10) == 0) {
                SetPictureAnim(gFryDumplingPictures[slot], 1);
                randomX = GetRandomState();
                randomX->mValue = randomX->mMultiplier * randomX->mValue + randomX->mIncrement;
                offsetX = (u32) ((randomX->mValue >> 0x10) * 0xa0) >> 0x10;
                randomY = GetRandomState();
                randomY->mValue = randomY->mMultiplier * randomY->mValue + randomY->mIncrement;
                PlacePicture(gFryDumplingPictures[slot], (s16) (offsetX + 0x30),
                             (s16) ((u16) ((u32) ((randomY->mValue >> 0x10) * 0x28) >> 0x10) + 0x4c), 0xa);
            }
        }
    }
}

void RiceBallInit(void) {
    struct Unk02008cf8B *task;
    struct CookingState *cooking;

    task = GetCurrentTask();
    RiceBallLoadScreen();
    RiceBallLoad();
    cooking = GetCooking();
    gRiceBallCooking = cooking;
    cooking->mStage.mStageCount = 5;
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(NULL);
    AddTask(RiceBallStart, 0x10);
    task->mUnk_00 = UpdateSceneRequest;
    task->mUnk_14 = RiceBallExit;
    SetDisplaysOn(1);
}

void RiceBallExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x10; i++) {
        ((s32 *) &gRiceBallPictures)[i] = 0;
    }
    RiceBallRelease();
}

s32 RiceBallLoadScreen(void) {
    s32 powerControl;
    struct BackgroundFileNames backgrounds[1] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    powerControl = *(vu16 *) 0x4000304 & ~0x8000;
    *(vu16 *) 0x4000304 = powerControl;
    return powerControl;
}

void RiceBallLoad(void) {
    struct PictureFileNames fileNames[6] = {
        {{0, 0, "data/tonaki/obj/MG061_sp00.NCBR", "data/tonaki/obj/MG061_sp00.NCER", "data/tonaki/obj/MG061_sp00.NANR",
          "data/tonaki/obj/MG061_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG061_sp10.NCBR", "data/tonaki/obj/MG061_sp10.NCER", "data/tonaki/obj/MG061_sp10.NANR",
          "data/tonaki/obj/MG061_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", 0, "data/com/obj/MG_a_ksp01.NCLR"}},
        {{2, "data/tonaki/obj/MG061_up00.NCGR", 0, "data/tonaki/obj/MG061_up00.NCER", 0,
          "data/tonaki/obj/MG061_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    LoadPictureFiles(&fileNames[0], &gRiceBallSp00Files);
    LoadPictureFiles(&fileNames[1], &gRiceBallSp10Files);
    LoadPictureFiles(&fileNames[2], &gRiceBallAKsp01Files);
    LoadPictureFiles(&fileNames[3], &gRiceBallUp00Files);
    LoadPictureFiles(&fileNames[4], &gRiceBallMainFontFiles);
    LoadPictureFiles(&fileNames[5], &gRiceBallFontFiles);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void RiceBallRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gRiceBallSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 6);
}

void RiceBallStart(void) {
    void (**updateSlot)();

    updateSlot = GetCurrentTask();
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(0x7d0);
    RiceBallPrintTitleAndPictures();
    RiceBallCreatePictures();
    ShowPieceCounter(0x3d, 3);
    *updateSlot = RiceBallWaitStart;
}

void RiceBallWaitStart(void) {
    void (**updateSlot)();

    updateSlot = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateSlot = RiceBallPlayPrepare;
}

void RiceBallPrintTitleAndPictures(void) {
    s32 i;
    s32 slot;

    PrintStepTitle(&gRiceBallFontFiles);
    for (i = 0; i < 3; i++) {
        slot = i + 0xd;
        ((s32 *) &gRiceBallPictures)[slot] = (s32) CreatePicture(PICTURE_KIND_SUB, &gRiceBallUp00Files, 0, -1, 0);
        PlacePicture((struct Picture *) ((s32 *) &gRiceBallPictures)[slot], -0x32, 0xb0, 1);
    }
}

void RiceBallCreatePictures(void) {
    s32 i;
    struct RandomState *random;
    struct RandomState *randomY;
    u16 randomX;

    ((struct Picture **) &gRiceBallPictures)[0] = CreatePicture(PICTURE_KIND_3D_CELL, &gRiceBallSp00Files, 0, -1, 0);
    PlacePicture(((struct Picture **) &gRiceBallPictures)[0], 0x78, 0x78, 0xa);
    ((struct Picture **) &gRiceBallPictures)[1] = CreatePicture(PICTURE_KIND_3D_CELL, &gRiceBallSp00Files, 2, -1, 0);
    PlacePicture(((struct Picture **) &gRiceBallPictures)[1], 0xf0, 0x78, 5);
    ((struct Picture **) &gRiceBallPictures)[2] = CreatePicture(PICTURE_KIND_3D_CELL, &gRiceBallSp10Files, 0, -1, 0);
    PlacePicture(((struct Picture **) &gRiceBallPictures)[2], -0x32, 0x78, 9);
    for (i = 0; i < 3; i++) {
        ((struct Picture **) &gRiceBallPictures)[i + 3] = CreatePicture(PICTURE_KIND_3D_CELL, &gRiceBallSp10Files, 6, -1, 0);
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        randomX = (u32) ((random->mValue >> 0x10) * 0x28) >> 0x10;
        randomY = GetRandomState();
        randomY->mValue = randomY->mMultiplier * randomY->mValue + randomY->mIncrement;
        PlacePicture(((struct Picture **) &gRiceBallPictures)[i + 3], (s16) (randomX + 0x6e),
                     (s16) ((u16) ((u32) ((randomY->mValue >> 0x10) * 0x28) >> 0x10) + 0x1e), 0xb);
        ((struct Picture **) &gRiceBallPictures)[i + 6] = CreatePicture(PICTURE_KIND_3D_CELL, &gRiceBallSp10Files, 7, -1, 0);
        PlacePicture(((struct Picture **) &gRiceBallPictures)[i + 6],
                     ((struct Picture **) &gRiceBallPictures)[i + 3]->mX,
                     ((struct Picture **) &gRiceBallPictures)[i + 3]->mY, 0xc);
    }
    ((struct Picture **) &gRiceBallPictures)[9] = CreatePicture(PICTURE_KIND_3D_CELL, &gRiceBallSp10Files, 9, -1, 0);
    PlacePicture(((struct Picture **) &gRiceBallPictures)[9], -0x32, 0x32, 8);
    ((struct Picture **) &gRiceBallPictures)[10] = CreatePicture(PICTURE_KIND_3D_CELL, &gRiceBallSp10Files, 9, -1, 0);
    PlacePicture(((struct Picture **) &gRiceBallPictures)[10], -0x32, 0x32, 3);
    ((struct Picture **) &gRiceBallPictures)[12] = CreatePicture(PICTURE_KIND_3D_CELL, &gRiceBallAKsp01Files, 0, -1, 0);
    PlacePicture(((struct Picture **) &gRiceBallPictures)[12], 0x82, 0x32, 0xd);
}

void RiceBallPlayPrepare(void) {
    void *work;
    s32 frames;
    s32 slidPicture;
    s32 i;
    s32 y;
    s32 loweredPicture;
    s32 movedPicture;
    s32 raisedPicture;

    work = GetCurrentTask();
    frames = *(s32 *) ((u8 *) work + 0x28);
    if (frames < 0x14) {
        movedPicture = *(s32 *) ((u8 *) &gRiceBallPictures + 4);
        *(u16 *) ((u8 *) movedPicture + 6) = *(s16 *) ((u8 *) movedPicture + 6) - 5;
        raisedPicture = *(s32 *) ((u8 *) &gRiceBallPictures + 4);
        *(u16 *) ((u8 *) raisedPicture + 8) = *(s16 *) ((u8 *) raisedPicture + 8) - 3;
    } else if (frames == 0x14) {
        SetPictureAnim((struct Picture *) (*(s32 *) ((u8 *) &gRiceBallPictures + 4)), 0);
    } else if (frames >= 0x34) {
        if (frames < 0x44) {
            if (frames == 0x34 && *(s16 *) ((u8 *) *(s32 *) ((u8 *) &gRiceBallCooking) + 0x16) != 4) {
                *(s16 *) ((u8 *) *(s32 *) ((u8 *) &gRiceBallPictures + (*(s16 *) ((u8 *) work + 0x34) + 3 << 2)) + 6) =
                    -0x32;
                *(s16 *) ((u8 *) *(s32 *) ((u8 *) &gRiceBallPictures + (*(s16 *) ((u8 *) work + 0x34) + 6 << 2)) + 6) =
                    -0x32;
            }
            loweredPicture = *(s32 *) ((u8 *) &gRiceBallPictures + 4);
            *(u16 *) ((u8 *) loweredPicture + 8) = *(s16 *) ((u8 *) loweredPicture + 8) + 4;
        } else if (frames == 0x44) {
            PlacePicture((struct Picture *) (*(s32 *) ((u8 *) &gRiceBallPictures + 8)), 0x78, 0x78, 9);
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) &gRiceBallPictures + 4) + 6) = 0x78;
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) &gRiceBallPictures + 4) + 8) = 0x78;
        } else if (frames >= 0x44) {
            if (frames < 0x58) {
                slidPicture = *(s32 *) ((u8 *) &gRiceBallPictures + 4);
                *(u16 *) ((u8 *) slidPicture + 6) = *(s16 *) ((u8 *) slidPicture + 6) + 6;
            } else {
                i = 0;
                y = 0x10;
                do {
                    ShowKeptButton(i, &gRiceBallSp10Files, 0xf0, y, i + 0xd);
                    i++;
                    y += 0x20;
                } while (i < 3);
                *(s32 *) ((u8 *) work + 0x28) = 0;
                *(s32 *) ((u8 *) work) = (s32) RiceBallPlayChoose;
                return;
            }
        }
    }
    (*(s32 *) ((u8 *) work + 0x28))++;
}

void RiceBallPlayChoose(void) {
    void (**updateSlot)();
    s32 i;
    s32 button;

    updateSlot = GetCurrentTask();
    GetTouch();
    if (GetClockState() == CLOCK_TIME_UP) {
        RiceBallSetResult();
        return;
    }
    button = GetAndClosePressedButton();
    for (i = 0; i < 3; i++) {
        if (button == i) {
            SetPictureCell(gRiceBallPictures.mFillingPicture, i + 9);
            PlacePicture(gRiceBallPictures.mFillingPicture, 0x78, 0, 8);
            for (i = 0; i < 3; i++) {
                CloseButton(i);
            }
            PlaySoundEffect(0x19);
            *updateSlot = RiceBallPlayAddFilling;
        }
    }
}
