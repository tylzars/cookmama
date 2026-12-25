#include "main/code_02049618.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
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
#include "main/code_0203058c.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02043afc.h"
#include "main/code_02048c94.h"
#include "main/code_0204a7e4.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles gSandwichKsp02Files;
struct PictureFiles gSandwichMainFontFiles;
struct PictureFiles gSandwichFontFiles;

struct PictureFiles gSandwichSp10Files;

void PanFryEggThrowPan(void) {
    void (**updateSlot)();
    struct Picture *handle;
    s32 handleY;
    struct Picture *pan;
    struct Picture *food;
    s32 foodY;

    updateSlot = GetCurrentTask();
    GetPressedTouch();
    handle = gPanFryEggPictures.mHandlePicture;
    handleY = handle->mY;
    if (handleY > 0x29) {
        handle->mY = handleY - 5;
        pan = gPanFryEggPictures.mPanPicture;
        pan->mY = pan->mY - 5;
    }
    food = gPanFryEggPictures.mPictures[0];
    foodY = food->mY;
    if (foodY > -0x1e) {
        food->mY = foodY - 0xa;
        if (gPanFryEggPictures.mPictures[0]->mY > -0x1e) {
            return;
        }
        PlaySoundEffect(0x24);
        return;
    }
    food->mY = -0x64;
    gPanFryEggPictures.mPictures[0]->mPriority = 0;
    *updateSlot = PanFryEggWaitEnd;
}

void AdvancePanFryEggDrop(void) {
    struct PanFryEggDropWork *drop;
    struct Picture *piece;
    struct Picture *source;
    struct Picture *fallingPiece;
    struct Picture *food;
    s32 *flags;
    s32 heatLevel;
    struct Picture *landingFood;

    drop = GetCurrentTask();
    if (drop->mLandAnimStarted == FALSE) {
        if (IsPictureAnimFinished(gPanFryEggPictures.mDropSourcePicture) == 0) {
            return;
        }
        piece = gPanFryEggPictures.mDropPicture;
        if (piece->mY < 0) {
            source = gPanFryEggPictures.mDropSourcePicture;
            PlacePicture(piece, (s16) (source->mX - 0x14), source->mY,
                         (s16) (gPanFryEggPictures.mPictures[0]->mPriority - 1));
        }
        fallingPiece = gPanFryEggPictures.mDropPicture;
        fallingPiece->mY = fallingPiece->mY + 4;
        if ((*drop->mFlags & PANFRYEGG_FLAG_THROWN) != 0) {
            food = gPanFryEggPictures.mPictures[0];
            if (gPanFryEggPictures.mDropPicture->mY < food->mY) {
                return;
            }
            SetPictureCell(food, 4);
            gPanFryEggPictures.mDropPicture->mY = -0x32;
            drop->mRemoveRequested = TRUE;
            return;
        }
        if (gPanFryEggPictures.mDropPicture->mY < 0x47) {
            return;
        }
        FreePictureAndClearPointer(&gPanFryEggPictures.mDropSourcePicture);
        if (drop->mHasLandAnim == FALSE) {
            gPanFryEggPictures.mPictures[0]->mY = 0x47;
            flags = drop->mFlags;
            *flags = *flags | PANFRYEGG_FLAG_HAS_FOOD;
            gPanFryEggPictures.mDropPicture->mY = -0x32;
            heatLevel = *drop->mHeatLevel;
            if (heatLevel == 0) {
                PlaySoundEffect(0x26);
            } else if (heatLevel == 1) {
                PlaySoundEffect(0x27);
            } else {
                PlaySoundEffect(0x28);
            }
            PlaySoundEffect(0x29);
            drop->mRemoveRequested = TRUE;
            return;
        }
        SetPictureAnim(gPanFryEggPictures.mDropPicture, 0);
        drop->mLandAnimStarted = TRUE;
        return;
    }
    if ((*drop->mFlags & PANFRYEGG_FLAG_THROWN) != 0) {
        landingFood = gPanFryEggPictures.mPictures[0];
        if (gPanFryEggPictures.mDropPicture->mY < landingFood->mY) {
            return;
        }
        SetPictureCell(landingFood, 4);
        gPanFryEggPictures.mDropPicture->mY = -0x32;
        drop->mRemoveRequested = TRUE;
        return;
    }
    if (IsPictureAnimFinished(gPanFryEggPictures.mDropPicture) == 0) {
        return;
    }
    SetPictureCell(gPanFryEggPictures.mPictures[0], 4);
    gPanFryEggPictures.mDropPicture->mY = -0x32;
    drop->mRemoveRequested = TRUE;
}

void PanFryEggWaitEnd(void) {
    struct PanFryEggWork *work;
    s32 flags;
    s32 i;
    s32 slot;
    struct RandomState *random;
    struct RandomState *randomX;
    struct Picture *food;
    s32 foodY;

    work = GetCurrentTask();
    GetPressedTouch();
    flags = work->mFlags;
    if ((flags & PANFRYEGG_FLAG_THROWN) == 0) {
        if ((flags & PANFRYEGG_FLAG_HAS_FOOD) != 0) {
            for (i = 0; i <= 1; i++) {
                slot = i + 0x2e;
                if (IsPictureAnimFinished(gPanFryEggPictures.mPictures[slot]) != 0) {
                    random = GetRandomState();
                    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                    if ((u16) ((u32) ((random->mValue >> 0x10) * 0xa) >> 0x10) == 0) {
                        if ((work->mFlags & PANFRYEGG_FLAG_FINISHED) != 0) {
                            SetPictureAnim(gPanFryEggPictures.mPictures[slot], 6);
                        } else {
                            SetPictureAnim(gPanFryEggPictures.mPictures[slot], 7);
                        }
                        randomX = GetRandomState();
                        randomX->mValue = randomX->mMultiplier * randomX->mValue + randomX->mIncrement;
                        gPanFryEggPictures.mPictures[slot]->mX =
                            (u16) ((u32) ((randomX->mValue >> 0x10) * 0x50) >> 0x10) + 0x58;
                    }
                }
            }
        }
    } else {
        food = gPanFryEggPictures.mPictures[0];
        foodY = food->mY;
        if (foodY < 0xfa) {
            food->mY = foodY + 2;
        }
    }
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

void SandwichInit(void) {
    struct Unk02008cf8B *task;
    s32 i;

    task = GetCurrentTask();
    for (i = 0; i < 0x16; i++) {
        gSandwichPictures.mLayerPictures[i] = NULL;
    }
    SandwichLoadScreen();
    SandwichLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(NULL);
    AddTask(SandwichStart, 0x10);
    task->mUnk_00 = UpdateSceneRequest;
    task->mUnk_14 = SandwichExit;
    SetDisplaysOn(1);
}

void SandwichExit(void) {
    s32 i;
    struct PictureFiles *files;
    s32 j;
    struct CookingState *cooking;
    struct PictureFiles *releasedFiles;

    cooking = GetCooking();
    DeleteAllTexts();
    if (cooking->mCookMode == 1) {
        FreePicturesOfKind(PICTURE_KIND_SUB);
        FreePicturesWithoutFlags(0x2000);
        releasedFiles = &gSandwichKsp02Files;
        i = 0;
        do {
            if (i != 1) {
                ReleasePictureFiles(releasedFiles);
            }
            i++;
            releasedFiles++;
        } while (i < 4);
        cooking->mExitCallback = SandwichReleaseFixings;
        return;
    }
    FreeAllPictures();
    files = &gSandwichKsp02Files;
    j = 0;
    do {
        ReleasePictureFiles(files);
        j++;
        files++;
    } while (j < 4);
}

s32 SandwichLoadScreen(void) {
    s32 powerControl;
    struct BackgroundFileNames backgrounds[1] = {
        {{3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
         0,
         0,
         1},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&backgrounds[0], NULL);
    LoadCookUBackgrounds();
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    powerControl = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = powerControl;
    return powerControl;
}

void SandwichLoad(void) {
    struct PictureFileNames fileNames[4] = {
        {{0, 0, "data/com/obj/MG_b_ksp02.NCBR", "data/com/obj/MG_b_ksp02.NCER", 0, "data/com/obj/MG_b_ksp02.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG067_sp10*.NCBR", "data/tonaki/obj/MG067_sp10.NCER", 0,
          "data/tonaki/obj/MG067_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    LoadPictureFiles(&fileNames[0], &gSandwichKsp02Files);
    LoadPictureFiles(&fileNames[1], &gSandwichSp10Files);
    LoadPictureFiles(&fileNames[2], &gSandwichMainFontFiles);
    LoadPictureFiles(&fileNames[3], &gSandwichFontFiles);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void SandwichStart(void) {
    struct SandwichWork *work;
    s32 i;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mLandedFrames = 0;
    work->mLayerCount = 1;
    work->mStackHeight = 0;
    work->mThickLayerCount = 0;
    work->mDroppingCount = 0;
    for (i = 0; i < SANDWICH_MAX_LAYERS; i++) {
        work->mLayerKinds[i] = -1;
    }
    SandwichPrintTitle();
    SandwichCreatePictures();
    work->mUpdateCallback = SandwichWaitStart;
}

void SandwichWaitStart(void) {
    s32 i;
    void (**updateSlot)();
    s32 y;

    updateSlot = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    i = 0;
    y = 0x10;
    do {
        ShowKeptButton(i, &gSandwichSp10Files, 0xf0, y, i);
        i++;
        y += 0x20;
    } while (i < 6);
    ShowKeptButton(6, &gSandwichSp10Files, 0x10, 0x10, 6);
    *updateSlot = SandwichPlay;
}

s32 SandwichPrintTitle(void) {
    return PrintStepTitle((u8 *) &gSandwichFontFiles);
}

void SandwichCreatePictures(void) {
    struct Picture *base;
    s32 i;
    struct Picture *firstLayer;
    struct Picture *finishButton;

    GetCurrentTask();
    base = CreatePicture(PICTURE_KIND_3D_CELL, &gSandwichKsp02Files, 0, -1, 0);
    gSandwichPictures.mUnk_50 = base;
    PlacePicture(base, 0x80, 0x60, 0x18);
    for (i = 1; i < SANDWICH_MAX_LAYERS; i++) {
        gSandwichPictures.mLayerPictures[i] = CreatePicture(PICTURE_KIND_3D_CELL, &gSandwichSp10Files, 7, -1, 0x2000);
        PlacePicture(gSandwichPictures.mLayerPictures[i], -0x64, 0x10, 0x17);
    }
    firstLayer = CreatePicture(PICTURE_KIND_3D_CELL, &gSandwichSp10Files, 0xc, -1, 0x2000);
    gSandwichPictures.mLayerPictures[0] = firstLayer;
    PlacePicture(firstLayer, 0x80, 0x60, 0x17);
    finishButton = CreatePicture(PICTURE_KIND_3D_CELL, &gSandwichSp10Files, 0xd, -1, 0);
    gSandwichPictures.mFinishPicture = finishButton;
    PlacePicture(finishButton, 0x1e, 0xa0, 0x17);
}

void SandwichPlay(void) {
    struct SandwichWork *work;
    s32 flags;
    s32 button;
    s32 layerCount;
    s32 buttonSlot;
    s32 buttonY;
    s32 kind;
    s32 unused;
    s32 thickStartY;
    s32 otherStartY;
    s32 thickButton;
    struct RandomState *random;
    s32 layer;
    s32 thickLayer;
    struct SandwichDropWork *drop;
    s32 thickness;
    s32 thickCount;
    s32 i;

    work = GetCurrentTask();
    GetTouch();
    if (IsPicturePressed(gSandwichPictures.mFinishPicture, 0) != 0) {
        PlaySoundEffect(1);
        SetPictureCell(gSandwichPictures.mFinishPicture, 0xe);
        RecordStepResultWrapper(work->mLayerCount >= 2 ? 0 : 2);
        work->mUpdateCallback = SandwichWaitEnd;
        return;
    }
    flags = work->mFlags;
    if ((flags & SANDWICH_FLAG_LANDED) != 0) {
        if (work->mLayerCount < SANDWICH_MAX_LAYERS) {
            work->mFlags = flags & 0xfffb;
        } else {
            work->mLandedFrames = work->mLandedFrames + 1;
            if (work->mLandedFrames >= 0x1e) {
                work->mFlags = work->mFlags & 0xfffb;
                work->mLandedFrames = 0;
            }
        }
    }
    button = GetAndClosePressedButton();
    if (button == SANDWICH_BUTTON_REMOVE && work->mDroppingCount == 0 && (work->mFlags & SANDWICH_FLAG_LANDED) == 0) {
        layerCount = work->mLayerCount;
        if (layerCount == 0) {
            PlaySoundEffect(4);
            return;
        }
        if (layerCount >= SANDWICH_MAX_LAYERS) {
            buttonSlot = 0;
            buttonY = 0x10;
            do {
                ShowKeptButton(buttonSlot, &gSandwichSp10Files, 0xf0, buttonY, buttonSlot);
                buttonSlot++;
                buttonY += 0x20;
            } while (buttonSlot < 5);
            if (work->mThickLayerCount < SANDWICH_MAX_THICK) {
                ShowKeptButton(5, &gSandwichSp10Files, 0xf0, 0xb0, 5);
            }
        }
        work->mLayerCount = work->mLayerCount - 1;
        gSandwichPictures.mLayerPictures[work->mLayerCount]->mX = -0x64;
        if (work->mLayerKinds[work->mLayerCount] == SANDWICH_KIND_THICK) {
            if (work->mThickLayerCount >= SANDWICH_MAX_THICK) {
                ShowKeptButton(5, &gSandwichSp10Files, 0xf0, 0xb0, 5);
            }
            work->mThickLayerCount = work->mThickLayerCount - 1;
        }
        PlaySoundEffect(0x15);
        work->mStackHeight =
            work->mStackHeight - (work->mLayerKinds[work->mLayerCount] != SANDWICH_KIND_THICK ? 3 : 0xa);
        return;
    }
    if (work->mLayerCount >= SANDWICH_MAX_LAYERS) {
        return;
    }
    kind = 0;
    unused = 0xa;
    thickStartY = 0;
    otherStartY = 0;
    thickButton = 5;
    do {
        if (button == kind) {
            PlaySoundEffect(0x19);
            SetPictureCell(gSandwichPictures.mLayerPictures[work->mLayerCount], kind + 7);
            if (kind != SANDWICH_KIND_THICK) {
                random = GetRandomState();
                random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                layer = work->mLayerCount;
                PlacePicture(gSandwichPictures.mLayerPictures[layer],
                             (s16) ((u16) ((u32) ((random->mValue >> 0x10) * 0xa) >> 0x10) + 0x7b), otherStartY,
                             (s16) (0x17 - layer));
            } else {
                thickLayer = work->mLayerCount;
                PlacePicture(gSandwichPictures.mLayerPictures[thickLayer], 0x80, thickStartY,
                             (s16) (0x17 - thickLayer));
            }
            drop = (struct SandwichDropWork *) AddTask(AdvanceSandwichDrop, 0x15);
            thickness = kind != SANDWICH_KIND_THICK ? 3 : 0xa;
            drop->mTargetY = 0x60 - work->mStackHeight - thickness;
            drop->mLayerIndex = work->mLayerCount;
            drop->mDroppingCount = &work->mDroppingCount;
            drop->mFlags = &work->mFlags;
            work->mDroppingCount = work->mDroppingCount + 1;
            work->mStackHeight = work->mStackHeight + thickness;
            work->mLayerKinds[work->mLayerCount] = kind;
            work->mLayerCount = work->mLayerCount + 1;
            if (kind == SANDWICH_KIND_THICK && (thickCount = work->mThickLayerCount) < SANDWICH_MAX_THICK) {
                work->mThickLayerCount = thickCount + 1;
                if (work->mThickLayerCount >= SANDWICH_MAX_THICK) {
                    CloseButton(thickButton);
                }
            }
        }
        kind++;
    } while (kind < 6);
    if (work->mLayerCount < SANDWICH_MAX_LAYERS) {
        return;
    }
    for (i = 0; i < 6; i++) {
        if (i != SANDWICH_KIND_THICK || work->mThickLayerCount < SANDWICH_MAX_THICK) {
            CloseButton(i);
        }
    }
}
