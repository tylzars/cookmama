#include "main/code_0204f49c.h"
#include "code_02003d08.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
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
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02043afc.h"
#include "main/code_0204d404.h"
#include "main/code_0204de70.h"
#include "main/code_0204ec4c.h"
#include "main/code_0204f2b8.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles gWashRiceFontFiles;

char gWashRiceBgCharsFormat[16] = "%d_a00a.NCGR";
char gWashRiceBgPaletteFormat[16] = "%d_a00a.NCLR";
char gWashRiceBgScreenMapFormat[16] = "%d_a00a.NSCR";
u8 gWashRiceBgPaletteName[32] = "data/com/bg/MG_bg02_a00b.NCLR";
struct PictureFiles gWashRiceMainFontFiles;

static inline u16 SteamRandom(u16 bound) {
    struct RandomState *random;

    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    if (bound == 0) {
        return random->mValue >> 0x10;
    }
    return ((random->mValue >> 0x10) * bound) >> 0x10;
}

BOOL SteamDragPicture(s32 index, s32 needed, s32 doneFlag, s32 radius, s32 sound) {
    struct SteamDragWork *work;
    struct TouchState *touch;
    BOOL isOverlapping;
    s32 tries;
    s32 radiusSquared;
    s16 offsetY;
    s16 offsetX;
    s32 i;
    s32 range;
    BOOL isClear;
    s32 j;

    work = GetCurrentTask();
    touch = GetTouch();
    isOverlapping = FALSE;
    if (work->mHeldIndex == -1 && IsPicturePressed(gSteamPictures.mPictures[index], isOverlapping) != 0) {
        work->mHeldIndex = index;
        work->mHeldStartX = gSteamPictures.mPictures[index]->mX;
        work->mHeldStartY = gSteamPictures.mPictures[index]->mY;
        work->mHeldStartPriority = gSteamPictures.mPictures[index]->mPriority;
        PlaySoundEffect(0xb);
    }
    if (work->mHeldIndex == index) {
        if (touch->mTouch == 1) {
            gSteamPictures.mPictures[index]->mX = touch->mX;
            gSteamPictures.mPictures[index]->mY = touch->mY;
            gSteamPictures.mPictures[index]->mPriority = 0;
            gSteamPictures.mPictures[0x12]->mX = -0x32;
            gSteamPictures.mPictures[0x13]->mX = -0x32;
            return TRUE;
        }
        radiusSquared = radius * radius;
        offsetY = gSteamPictures.mPictures[index]->mY - gSteamPictures.mPictures[0xe]->mY;
        offsetX = gSteamPictures.mPictures[index]->mX - gSteamPictures.mPictures[0xe]->mX;
        if (offsetX * offsetX + offsetY * offsetY < radiusSquared) {
            if ((work->mFlags & STEAM_ITEMS_IN) == 0) {
                for (i = 0; i < work->mItemCount; i++) {
                    if (SteamDoPicturesOverlap(gSteamPictures.mPictures[index], gSteamPictures.mPictures[i + 5], 0) !=
                            0 &&
                        index != i + 5) {
                        isOverlapping = TRUE;
                        break;
                    }
                }
            }
            if (isOverlapping == TRUE) {
                range = radius * 2;
                for (tries = 0; tries < 0x2710; tries++) {
                    isClear = TRUE;
                    gSteamPictures.mPictures[index]->mX =
                        gSteamPictures.mPictures[0xe]->mX - radius + SteamRandom(range);
                    gSteamPictures.mPictures[index]->mY =
                        gSteamPictures.mPictures[0xe]->mY - radius + SteamRandom(range);
                    for (j = 0; j < work->mItemCount; j++) {
                        if (SteamDoPicturesOverlap(gSteamPictures.mPictures[index], gSteamPictures.mPictures[j + 5],
                                                   0) != 0 &&
                            index != j + 5) {
                            isClear = FALSE;
                            break;
                        }
                    }
                    offsetY = gSteamPictures.mPictures[index]->mY - gSteamPictures.mPictures[0xe]->mY;
                    offsetX = gSteamPictures.mPictures[index]->mX - gSteamPictures.mPictures[0xe]->mX;
                    if (offsetX * offsetX + offsetY * offsetY < radiusSquared && isClear == TRUE) {
                        break;
                    }
                }
                if (tries == 0x2710) {
                    work->mHeldIndex = -1;
                    SteamPlaceGuides();
                    gSteamPictures.mPictures[index]->mX = work->mHeldStartX;
                    gSteamPictures.mPictures[index]->mY = work->mHeldStartY;
                    gSteamPictures.mPictures[index]->mPriority = work->mHeldStartPriority;
                    return FALSE;
                }
            }
            if (work->mIsPlaced[index] == FALSE) {
                work->mStagePlacedCount++;
                work->mPlacedCount++;
            }
            if (work->mStagePlacedCount >= needed) {
                work->mFlags |= doneFlag;
                work->mStagePlacedCount = 0;
            }
            if (sound != 0) {
                PlaySoundEffect(sound);
            }
            if (index == 0) {
                gSteamPictures.mPictures[index]->mPriority = 3;
            } else {
                gSteamPictures.mPictures[index]->mPriority = 0x10;
            }
            work->mIsPlaced[index] = TRUE;
        } else {
            gSteamPictures.mPictures[index]->mX = work->mHeldStartX;
            gSteamPictures.mPictures[index]->mY = work->mHeldStartY;
            gSteamPictures.mPictures[index]->mPriority = work->mHeldStartPriority;
        }
        work->mHeldIndex = -1;
        SteamPlaceGuides();
    }
    return FALSE;
}

void SteamWaitEnd(void) {
    struct SteamDragWork *work;
    s32 flags;
    s32 i;
    s32 index;
    struct RandomState *random;
    struct RandomState *randomX;

    work = GetCurrentTask();
    GetPressedTouch();
    flags = work->mFlags;
    if ((flags & STEAM_SWITCHED_ON) != 0 && (flags & STEAM_LID_ON) != 0) {
        for (i = 0; i < 3; i++) {
            index = i + 0xf;
            if (IsPictureAnimFinished(gSteamPictures.mPictures[index]) != 0) {
                random = GetRandomState();
                random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                if ((u16) ((u32) ((random->mValue >> 0x10) * 0xa) >> 0x10) == 0) {
                    SetPictureAnim(gSteamPictures.mPictures[index], 6);
                    randomX = GetRandomState();
                    randomX->mValue = randomX->mMultiplier * randomX->mValue + randomX->mIncrement;
                    gSteamPictures.mPictures[index]->mX =
                        (u16) ((u32) ((randomX->mValue >> 0x10) * 0x50) >> 0x10) + 0x58;
                }
            }
        }
    }
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

BOOL SteamDoPicturesOverlap(void *picture, void *other, s32 inset) {
    struct Rect rect;
    struct Rect otherRect;

    GetPictureRect(picture, &rect);
    GetPictureRect(other, &otherRect);
    rect.mLeft = rect.mLeft + inset;
    rect.mRight = rect.mRight - inset;
    rect.mTop = rect.mTop + inset;
    rect.mBottom = rect.mBottom - inset;
    return DoRectsOverlap(&rect, &otherRect);
}

void SteamPlaceGuides(void) {
    s32 flags;
    s32 i;
    s32 index;

    flags = ((struct SteamDragWork *) GetCurrentTask())->mFlags;
    if ((flags & STEAM_ITEMS_IN) == 0) {
        PlacePicture(gSteamPictures.mPictures[0x12], 0xe6, 0x1e, 1);
        return;
    }
    if ((flags & STEAM_CLOTH_CLOSED) == 0) {
        SetPictureAnim(gSteamPictures.mPictures[0x12], 8);
        SetPictureAnim(gSteamPictures.mPictures[0x13], 8);
        PlacePicture(gSteamPictures.mPictures[0x12], 0xa0, 0x5f, 1);
        PlacePicture(gSteamPictures.mPictures[0x13], 0x5c, 0x91, 1);
        PlacePicture(gSteamPictures.mPictures[0x14], 0x20, 0x5f, 1);
        PlacePicture(gSteamPictures.mPictures[0x15], 0x5c, 0x13, 1);
        return;
    }
    if ((flags & STEAM_LID_ON) == 0) {
        i = 2;
        do {
            index = i + 0x12;
            i++;
            gSteamPictures.mPictures[index]->mX = -0x32;
        } while (i < 4);
        SetPictureAnim(gSteamPictures.mPictures[0x12], 2);
        SetPictureAnim(gSteamPictures.mPictures[0x13], 0xa);
        PlacePicture(gSteamPictures.mPictures[0x12], 0xb4, 0, 1);
        PlacePicture(gSteamPictures.mPictures[0x13], 0x82, 0x3c, 1);
        return;
    }
    gSteamPictures.mPictures[0x13]->mX = -0x32;
    SetPictureAnim(gSteamPictures.mPictures[0x12], 8);
    PlacePicture(gSteamPictures.mPictures[0x12], 0x14, 0xa2, 1);
}

void WashRiceInit(void) {
    struct WashRiceInitWork *work;
    struct CookingState *cooking;
    s32 variant;

    work = GetCurrentTask();
    cooking = GetCooking();
    work->mMode = 1;
    variant = cooking->mUnk_14;
    if (variant >= 0xd) {
        variant = 0xc;
    }
    gWashRiceVariant = variant;
    if (variant == 2) {
        gWashRiceVariant = 1;
    }
    WashRiceLoadScreen();
    WashRiceLoad();
    LoadYaji();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(NULL);
    AddTask(WashRiceStart, 0x10)->mUnk_30 = work->mMode;
    work->mUpdateCallback = UpdateSceneRequest;
    work->mExitCallback = WashRiceExit;
    SetDisplaysOn(1);
}

void WashRiceExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x31; i++) {
        gWashRicePictures.mLayerPictures[i] = NULL;
    }
    WashRiceRelease();
}

s32 WashRiceLoadScreen(void) {
    struct WashRiceInitWork *work = GetCurrentTask();
    s32 bgNumber;
    s32 powerControl;
    struct BackgroundFileNames backgrounds[3] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_a00b.NCGR", 0, "data/com/bg/MG_bg02_a00b.NSCR"}, 0, 1, 5},
        {{3, "data/com/bg/MG_bg02_a00a.NCGR", "data/com/bg/MG_bg02_a00a.NCLR", "data/com/bg/MG_bg02_a00a.NSCR"},
         0,
         0,
         1},
    };

    if (work->mMode == 0) {
        bgNumber = 2;
    } else {
        bgNumber = 0;
    }
    OS_SPrintf((char *) (backgrounds[0].mSource.mCharsName + 0x12), gWashRiceBgCharsFormat, bgNumber);
    OS_SPrintf((char *) (backgrounds[0].mSource.mPaletteName + 0x12), gWashRiceBgPaletteFormat, bgNumber);
    OS_SPrintf((char *) (backgrounds[0].mSource.mScreenMapName + 0x12), gWashRiceBgScreenMapFormat, bgNumber);
    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    if (gWashRiceVariant != 0xb) {
        LoadBackground(&backgrounds[0], 0);
    } else {
        LoadBackground(&backgrounds[2], 0);
    }
    if (work->mMode == 0 || gWashRiceVariant == 0xb) {
        LoadBackground(&backgrounds[1], 0);
    }
    LoadCookUBackgrounds();
    LoadPaletteRange(0, 1, 5, 8, gWashRiceBgPaletteName);
    if (work->mMode == 0 || gWashRiceVariant == 0xb) {
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    } else {
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    }
    powerControl = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = powerControl;
    return powerControl;
}

void WashRiceLoad(void) {
    void *work = GetCurrentTask();
    struct PictureFileNames pictureNames[5] = {
        {{0, 0, "data/tonaki/obj/MG005_sp11.NCBR", "data/tonaki/obj/MG005_sp11.NCER", "data/tonaki/obj/MG005_sp11.NANR",
          "data/tonaki/obj/MG005_sp11.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", 0, "data/com/obj/MG_a_ksp01.NCLR"}},
        {{2, "data/com/obj/MG012_up00.NCGR", 0, "data/com/obj/MG012_up00.NCER", "data/com/obj/MG012_up00.NANR",
          "data/com/obj/MG012_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 20992, 1024}},
    };

    SetPictureFileNumber(&pictureNames[0], 0x18, gWashRiceVariant + 0xa);
    if (gWashRiceVariant == 0xb) {
        SetPictureFileNumber(&pictureNames[1], 0x15, 0);
    } else {
        SetPictureFileNumber(&pictureNames[1], 0x15, 1);
    }
    LoadPictureFiles(&pictureNames[0], &gWashRiceSp11Files);
    LoadPictureFiles(&pictureNames[1], &gWashRiceKsp01Files);
    LoadPictureFiles(&pictureNames[3], &gWashRiceMainFontFiles);
    LoadPictureFiles(&pictureNames[4], &gWashRiceFontFiles);
    LoadPictureFiles(&pictureNames[2], &gWashRiceUp00Files);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}
