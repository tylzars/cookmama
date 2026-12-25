#include "main/code_0204ff68.h"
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
#include "main/code_0203058c.h"
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0204f49c.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct SteamRect gSteamFlapRects[4] = {
    {0x88, 0x27, 0xb8, 0x97}, {0x24, 0x83, 0x94, 0xb3}, {8, 0x27, 0x38, 0x97}, {0x24, 0xf, 0x94, 0x3f}};
struct SteamPictures gSteamPictures;
struct StageProgress *gRemoveTendonStage;

u8 gSteamBgPaletteName[32] = "data/com/bg/MG_bg03_a00b.NCLR";
s32 gSteamVariant;
struct PictureFiles gSteamSp01Files;
struct PictureFiles gSteamSp02Files;
struct PictureFiles gSteamSp10Files;
struct PictureFiles gSteamKsp00Files;
struct PictureFiles gSteamMainFontFiles;
struct PictureFiles gSteamFontFiles;

void RemoveTendonCreateCutPicture(void) {
    struct RemoveTendonCutWork *work;
    s32 offset;
    struct Picture *picture;
    s16 oldX;
    s16 oldY;
    s32 anim;

    work = GetCurrentTask();
    if (IsPictureAnimFinished(gRemoveTendonTendons[work->mTendonIndex].mPicture) == 0) {
        return;
    }
    offset = work->mTendonIndex * 0x14;
    picture = *(struct Picture **) ((u8 *) gRemoveTendonTendons + offset);
    oldX = picture->mX;
    oldY = picture->mY;
    FreePictureAndClearPointer((struct Picture **) ((u8 *) gRemoveTendonTendons + offset));
    anim = gRemoveTendonTendons[work->mTendonIndex].mIsSideways == FALSE ? 5 : 1;
    gRemoveTendonTendons[work->mTendonIndex].mPicture = CreatePicture(PICTURE_KIND_MAIN, &gRemoveTendonMainSp00Files, anim, -1, 0);
    PlacePicture(gRemoveTendonTendons[work->mTendonIndex].mPicture, oldX, oldY, 1);
    work->mRemoveRequested = TRUE;
}

void RemoveTendonSetResult(void) {
    struct RemoveTendonResultWork *work;
    s32 tendonCount;
    s32 cutCount;
    s32 result;
    struct StageProgress *stage;
    s32 i;
    struct RemoveTendonTendon *tendon;

    work = GetCurrentTask();
    tendonCount = work->mTendonCount;
    cutCount = work->mCutCount;
    if (cutCount == tendonCount) {
        stage = gRemoveTendonStage;
        if (stage->mStageCount - 1 <= stage->mStageIndex) {
            stage->mOutcome = 2;
        }
        result = 0;
    } else if (cutCount >= tendonCount / 2) {
        result = 1;
        gRemoveTendonStage->mOutcome = result;
    } else {
        result = 2;
        gRemoveTendonStage->mOutcome = 1;
    }
    RecordStepResultWrapper(result);
    i = 0;
    if (work->mTendonCount > 0) {
        tendon = gRemoveTendonTendons;
        do {
            i++;
            if ((tendon->mFlags & REMOVE_TENDON_CUT) == 0) {
                tendon->mPicture->mAlpha = 0x1f;
            }
            tendon++;
        } while (i < work->mTendonCount);
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = RemoveTendonWaitEnd;
}

void RemoveTendonWaitEnd(void) {
    struct Unk02031a8cZ *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

void SteamInit(void) {
    struct Unk02008cf8B *work;
    s32 variant;

    work = GetCurrentTask();
    variant = GetCooking()->mUnk_14;
    if (variant >= 2) {
        variant = 1;
    }
    gSteamVariant = variant;
    SteamLoadScreen();
    SteamLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(NULL);
    AddTask(SteamStart, 0x10);
    work->mUnk_00 = UpdateSceneRequest;
    work->mUnk_14 = SteamExit;
    SetDisplaysOn(1);
}

void SteamExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x17; i++) {
        gSteamPictures.mPictures[i] = NULL;
    }
    SteamRelease();
}

s32 SteamLoadScreen(void) {
    s32 powerControl;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg03_a00a.NCGR", "data/com/bg/MG_bg03_a00a.NCLR", "data/com/bg/MG_bg03_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg03_a00b.NCGR", 0, "data/com/bg/MG_bg03_a00b.NSCR"}, 0, 1, 5},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], 0);
    LoadBackground(&backgrounds[1], 0);
    LoadPaletteRange(0, 1, 5, 8, (void *) ((s32) gSteamBgPaletteName));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    powerControl = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = powerControl;
    return powerControl;
}

void SteamLoad(void) {
    struct PictureFileNames pictureNames[6] = {
        {{0, 0, "data/tonaki/obj/MG027_sp01.NCBR", "data/tonaki/obj/MG027_sp01.NCER", "data/tonaki/obj/MG027_sp01.NANR",
          "data/tonaki/obj/MG027_sp01.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG027_sp02.NCBR", "data/tonaki/obj/MG027_sp02.NCER", "data/tonaki/obj/MG027_sp02.NANR",
          "data/tonaki/obj/MG027_sp02.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG027_sp10.NCBR", "data/tonaki/obj/MG027_sp10.NCER", 0,
          "data/tonaki/obj/MG027_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    SetPictureFileNumber(&pictureNames[2], 0x18, gSteamVariant + 0xa);
    LoadPictureFiles(&pictureNames[0], &gSteamSp01Files);
    LoadPictureFiles(&pictureNames[1], &gSteamSp02Files);
    LoadPictureFiles(&pictureNames[2], &gSteamSp10Files);
    LoadPictureFiles(&pictureNames[3], &gSteamKsp00Files);
    LoadPictureFiles(&pictureNames[4], &gSteamMainFontFiles);
    LoadPictureFiles(&pictureNames[5], &gSteamFontFiles);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void SteamRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gSteamSp01Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 6);
}

void SteamStart(void) {
    struct SteamStartWork *work;
    struct RandomState *random;
    struct RandomState *otherRandom;
    s32 i;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mUnk_2c = 0;
    work->mHeldIndex = -1;
    work->mPlacedCount = 0;
    if (gSteamVariant == 0) {
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        work->mItemCount = (u16) ((u32) ((random->mValue >> 0x10) * 5) >> 0x10) + 3;
    } else {
        otherRandom = GetRandomState();
        otherRandom->mValue = otherRandom->mMultiplier * otherRandom->mValue + otherRandom->mIncrement;
        work->mItemCount = (u16) ((u32) ((otherRandom->mValue >> 0x10) * 3) >> 0x10) + 2;
    }
    work->mUnk_30 = work->mItemCount + 5;
    work->mStagePlacedCount = 0;
    for (i = 0; i < 0xd; i++) {
        work->mIsPlaced[i] = FALSE;
    }
    SteamPrintTitle();
    SteamCreatePictures();
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_RUNNING);
    SetClockFrameCount(0x640);
    work->mUpdateCallback = SteamWaitStart;
}

void SteamWaitStart(void) {
    void (**work)();

    work = GetCurrentTask();
    if (IsIntroPlaying() == 0) {
        *work = SteamPlay;
    }
}

s32 SteamPrintTitle(void) {
    return PrintStepTitle(&gSteamFontFiles);
}

void SteamCreatePictures(void) {
    struct SteamPictureWork *work;
    s32 i;
    s32 itemY;
    s32 index;

    work = GetCurrentTask();
    gSteamPictures.mPictures[0xe] = CreatePicture(PICTURE_KIND_3D_CELL, &gSteamSp02Files, 0, -1, 0);
    PlacePicture(gSteamPictures.mPictures[0xe], 0x5d, 0x60, work->mItemCount + 0x13);
    for (i = 0; i < 4; i++) {
        index = i + 1;
        gSteamPictures.mPictures[index] = CreatePicture(PICTURE_KIND_3D_CELL, &gSteamSp02Files, 2, -1, PICTURE_ROTATED);
        gSteamPictures.mPictures[index]->mAngle = i * 0xffff / 4;
    }
    PlacePicture(gSteamPictures.mPictures[0x1], 0x5d, 0x61, 0x12);
    PlacePicture(gSteamPictures.mPictures[0x2], 0x5c, 0x60, 0x11);
    PlacePicture(gSteamPictures.mPictures[0x3], 0x5d, 0x5f, 0x10);
    PlacePicture(gSteamPictures.mPictures[0x4], 0x5e, 0x60, 0xf);
    gSteamPictures.mPictures[0xd] = CreatePicture(PICTURE_KIND_3D_CELL, &gSteamSp01Files, 2, -1, 0);
    PlacePicture(gSteamPictures.mPictures[0xd], 0x14, 0xb6, 0x10);
    for (i = 0; i < work->mItemCount; i++) {
        itemY = i * 0xf + 0x32;
        index = i + 5;
        gSteamPictures.mPictures[index] = CreatePicture(PICTURE_KIND_3D_CELL, &gSteamSp10Files, 1, -1, 0);
        PlacePicture(gSteamPictures.mPictures[index], 0xe6, itemY, work->mItemCount + 0x10 - i);
    }
    gSteamPictures.mPictures[0x16] = CreatePicture(PICTURE_KIND_3D_CELL, &gSteamSp01Files, 1, -1, 0);
    PlacePicture(gSteamPictures.mPictures[0x16], 0xe6, 0x64, work->mItemCount + 0x17);
    gSteamPictures.mPictures[0] = CreatePicture(PICTURE_KIND_3D_CELL, &gSteamSp01Files, 0, -1, 0);
    PlacePicture(gSteamPictures.mPictures[0], 0xb4, 0xa, work->mItemCount + 0x16);
    for (i = 0; i < 4; i++) {
        index = i + 0x12;
        gSteamPictures.mPictures[index] = CreatePicture(PICTURE_KIND_3D_CELL, &gSteamSp01Files, -1, 8, 0);
        gSteamPictures.mPictures[index]->mX = -0x32;
    }
    for (i = 0; i < 3; i++) {
        index = i + 0xf;
        gSteamPictures.mPictures[index] = CreatePicture(PICTURE_KIND_3D_CELL, &gSteamKsp00Files, -1, 6, 0);
        PlacePicture(gSteamPictures.mPictures[index], -0x32, 0x60, 1);
    }
    SteamPlaceGuides();
}

void SteamPlay(void) {
    struct SteamPlayWork *work;
    struct TouchState *touch;
    struct TouchPoint *press;
    s32 i;
    s32 index;

    work = GetCurrentTask();
    touch = GetTouch();
    press = GetPressedTouch();
    if (GetClockState() == CLOCK_TIME_UP) {
        RecordStepResultWrapper(2);
        SetClockState(CLOCK_STOPPED);
        work->mUpdateCallback = SteamWaitEnd;
        return;
    }
    if ((work->mFlags & STEAM_CLOTH_CLOSED) != 0 && SteamDragPicture(0, 0, STEAM_LID_ON, 8, 0x36) != 0) {
        return;
    }
    if ((work->mFlags & STEAM_ITEMS_IN) == 0) {
        for (i = 0; i < work->mItemCount; i++) {
            if (SteamDragPicture(i + 5, work->mItemCount, STEAM_ITEMS_IN, 0x24, 0) != 0) {
                return;
            }
        }
    }
    if ((work->mFlags & STEAM_ITEMS_IN) != 0) {
        for (i = 0; i < 4; i++) {
            index = i + 1;
            if (work->mIsPlaced[index] == FALSE && press->mPressed == 1 && gSteamFlapRects[i].mLeft <= touch->mX &&
                touch->mX <= gSteamFlapRects[i].mRight && gSteamFlapRects[i].mTop <= touch->mY &&
                touch->mY <= gSteamFlapRects[i].mBottom) {
                SetPictureAnim(gSteamPictures.mPictures[index], 0);
                work->mPlacedCount++;
                work->mStagePlacedCount++;
                gSteamPictures.mPictures[index]->mPriority = 0x10 - work->mPlacedCount;
                PlaySoundEffect(0x21);
                gSteamPictures.mPictures[i + 0x12]->mX = -0x32;
                if (work->mStagePlacedCount == 4) {
                    work->mFlags |= STEAM_CLOTH_CLOSED;
                    work->mStagePlacedCount = 0;
                    SteamPlaceGuides();
                }
                work->mIsPlaced[index] = TRUE;
            }
        }
    }
    if (press->mPressed != 1) {
        return;
    }
    if (gSteamPictures.mPictures[0xd]->mX - 0x19 > press->mX) {
        return;
    }
    if (press->mX > gSteamPictures.mPictures[0xd]->mX + 0x19) {
        return;
    }
    if (gSteamPictures.mPictures[0xd]->mY - 0xf > press->mY) {
        return;
    }
    if (press->mY > gSteamPictures.mPictures[0xd]->mY + 0xf) {
        return;
    }
    SetPictureCell(gSteamPictures.mPictures[0xd], 3);
    if ((work->mFlags & STEAM_LID_ON) != 0) {
        gSteamPictures.mPictures[0x12]->mX = -0x32;
    }
    PlaySoundEffect(0x38);
    RecordStepResultWrapper((work->mFlags & STEAM_LID_ON) != 0 ? 0 : 2);
    SetClockState(CLOCK_STOPPED);
    work->mFlags |= STEAM_SWITCHED_ON;
    work->mUpdateCallback = SteamWaitEnd;
}
