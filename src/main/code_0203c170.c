#include "main/code_0203c170.h"
#include "code_020015b0.h"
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
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0203b950.h"
#include "main/code_0203d760.h"
#include "main/code_0206ba5c.h"
#include "main/code_0206cb6c.h"
#include "main/code_0206da04.h"
#include "main/code_0206e510.h"
#include "main/code_0206e37c.h"
#include "main/code_0206df94.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"
#include "registers.h"
#include "main/code_0203cd94.h"

struct PlaceOnStickPiece gPlaceOnStickPieces[36];

s16 gSeparateYolkClockFrameCounts[6] = {0x5dc, 0x3e8, 0x2bc, 0x1c2, 0x168, 0};
struct PictureFiles gSeparateYolkSp00Files;
struct PictureFiles gSeparateYolkUp00Files;
struct PictureFiles gSeparateYolkMainFontFiles;
struct PictureFiles gSeparateYolkFontFiles;

void PlaceOnStickShowAnswer(void) {
    struct PlaceOnStickWork *work;
    struct TouchPoint *press;
    s32 i;

    work = GetCurrentTask();
    press = GetPressedTouch();
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStateFrames <= 0x1e) {
        for (i = 0; i < work->mStickCount * 4; i++) {
            gPlaceOnStickPictures.mPictures[i]->mX -= 1;
            gPlaceOnStickPictures.mPictures[i]->mAlpha = work->mStateFrames * 0x1f / 0x1e;
        }
    }
    if (press->mPressed != 1 && work->mStateFrames < 0x190) {
        return;
    }
    work->mStateFrames = 0;
    if (work->mCorrectCount >= work->mCorrectLimit) {
        work->mUpdateCallback = PlaceOnStickSetResult;
        return;
    }
    if ((work->mFlags & PLACE_ON_STICK_FAILED) != 0) {
        work->mUpdateCallback = PlaceOnStickSetResult;
        return;
    }
    for (i = 0; i < 0x44; i++) {
        if (i < 0xc || i >= 0x30) {
            FreePictureAndClearPointer(&gPlaceOnStickPictures.mPictures[i]);
        }
    }
    for (i = 0; i < 0xc; i++) {
        PlacePicture(gPlaceOnStickPictures.mPictures[i + 0xc], (s16) (i / 6 * 0x16 + 0xdc), (s16) (i % 6 * 0x14 + 0x28),
                     2);
        gPlaceOnStickPieces[i].mTraySpot = i;
        gPlaceOnStickTraySpotTaken[i] = 1;
    }
    for (i = 0xc; i < 0x24; i++) {
        PlacePicture(gPlaceOnStickPictures.mPictures[i + 0xc], (s16) (i / 6 * 0x16 + 0xdc), -0x14, 2);
    }
    SetClockFrames(0);
    work->mUpdateCallback = PlaceOnStickStart;
}

void PlaceOnStickSetResult(void) {
    struct PlaceOnStickWork *work;
    s32 correct;
    s32 result;
    struct CookingState *cooking;
    s32 stage;
    s32 lastStage;

    work = GetCurrentTask();
    correct = work->mCorrectCount;
    if (correct >= work->mCorrectLimit) {
        cooking = gPlaceOnStickCooking;
        stage = cooking->mStage.mStageIndex;
        lastStage = cooking->mStage.mStageCount - 1;
        if (lastStage <= stage) {
            cooking->mStage.mOutcome = 2;
        }
        result = 0;
    } else if (correct >= 2) {
        result = 1;
        gPlaceOnStickCooking->mStage.mOutcome = result;
    } else {
        result = 2;
        gPlaceOnStickCooking->mStage.mOutcome = 1;
    }
    RecordStepResultWrapper(result);
    work->mUpdateCallback = PlaceOnStickWaitEnd;
}

void PlaceOnStickWaitEnd(void) {
    struct Unk02031a8cZ *task;

    task = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    task->mRemoveRequested = TRUE;
}

BOOL PlaceOnStickDoPicturesOverlap(struct Picture *first, struct Picture *second) {
    u8 firstRect[8];
    u8 secondRect[8];

    GetPictureRect(first, (struct Rect *) firstRect);
    GetPictureRect(second, (struct Rect *) secondRect);
    return DoRectsOverlap((struct Rect *) firstRect, (struct Rect *) secondRect);
}

void SeparateYolkInit(void) {
    struct Unk02008cf8B *task;
    struct StageProgress *stage;

    task = GetCurrentTask();
    GetCooking();
    stage = &GetCooking()->mStage;
    gSeparateYolkStage = stage;
    stage->mStageCount = 5;
    SeparateYolkLoadScreen();
    SeparateYolkLoad();
    LoadYaji();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(NULL);
    AddTask(SeparateYolkStart, 0x10);
    task->mUnk_00 = UpdateSceneRequest;
    task->mUnk_14 = SeparateYolkExit;
    SetDisplaysOn(TRUE);
}

void SeparateYolkExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 4; i++) {
        ((s32 *) gSeparateYolkSprites)[i] = 0;
    }
    SeparateYolkRelease();
}

s32 SeparateYolkLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg00_c00a.NCGR", "data/com/bg/MG_bg00_c00a.NCLR", "data/com/bg/MG_bg00_c00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&background, NULL);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0x18, 0, 0);
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void SeparateYolkLoad(void) {
    struct PictureFileNames names[4] = {
        {{0, 0, "data/tonaki/obj/MG037_sp00.NCBR", "data/tonaki/obj/MG037_sp00.NCER", "data/tonaki/obj/MG037_sp00.NANR",
          "data/tonaki/obj/MG037_sp00.NCLR"}},
        {{2, "data/tonaki/obj/MG037_up00.NCGR", 0, "data/tonaki/obj/MG037_up00.NCER", "data/tonaki/obj/MG037_up00.NANR",
          "data/tonaki/obj/MG037_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    LoadPictureFiles(&names[0], &gSeparateYolkSp00Files);
    LoadPictureFiles(&names[1], &gSeparateYolkUp00Files);
    LoadPictureFiles(&names[2], &gSeparateYolkMainFontFiles);
    LoadPictureFiles(&names[3], &gSeparateYolkFontFiles);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void SeparateYolkRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gSeparateYolkSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void SeparateYolkStart(void) {
    struct SeparateYolkWork *work;
    struct CookingState *cooking;

    work = GetCurrentTask();
    cooking = GetCooking();
    work->mStateFrames = 0;
    work->mFlags = 0;
    work->mAmount = 0;
    work->mGoal = 0x40;
    SeparateYolkPrintTitle();
    SeparateYolkCreatePictures();
    ShowMeter(&work->mAmount, work->mGoal);
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    if (cooking->mCookMode != 4) {
        SetClockFrameCount(0x5dc);
    } else {
        SetClockFrameCount(gSeparateYolkClockFrameCounts[gSeparateYolkStage->mStageIndex]);
    }
    work->mUpdateCallback = SeparateYolkWaitStart;
}

void SeparateYolkWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateCallback = SeparateYolkPlay;
}

s32 SeparateYolkPrintTitle(void) {
    return PrintStepTitle(&gSeparateYolkFontFiles);
}

void SeparateYolkCreatePictures(void) {
    s32 i;
    s32 xPos;

    i = 0;
    xPos = 0x5a;
    do {
        gSeparateYolkSprites[i] = CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateYolkSp00Files, i, -1, PICTURE_ROTATED);
        PlacePicture(gSeparateYolkSprites[i], (s16) xPos, 0x60, 0xc);
        i++;
        xPos += 0x3c;
    } while (i < 2);
    ShowYaji((s16) (gSeparateYolkSprites[0]->mX - 0x32), 0x7d, 0, 5);
}

void SeparateYolkPlay(void) {
    struct SeparateYolkWork *work;
    struct TouchState *touch;
    struct TouchPoint *press;
    s32 side;
    s16 shellX;
    s16 shellY;
    s16 newX;

    work = GetCurrentTask();
    touch = GetTouch();
    press = GetPressedTouch();
    side = work->mSide;
    if (GetClockState() == CLOCK_TIME_UP || work->mAmount >= work->mGoal) {
        if (work->mAmount >= work->mGoal) {
            SetYajiState(YAJI_STATE_HIDE2);
        }
        SeparateYolkSetResult();
        return;
    }
    if (work->mSide == 0) {
        shellX = gSeparateYolkSprites[side]->mX - 0x30;
    } else {
        shellX = gSeparateYolkSprites[side]->mX + 0x30;
    }
    shellY = gSeparateYolkSprites[side]->mY + 0x20;
    if (press->mPressed == 1 && shellX - 0x30 <= touch->mX && touch->mX <= shellX + 0x30 &&
        shellY - 0x20 <= touch->mY && touch->mY <= shellY + 0x20) {
        work->mFlags = work->mFlags | SEPARATE_YOLK_DRAGGING;
        SetYajiState(YAJI_STATE_HIDE2);
    }
    if (touch->mTouch != 1 && (work->mFlags & SEPARATE_YOLK_DRAGGING) != 0) {
        work->mStateFrames = 0;
        work->mFlags = work->mFlags & 0xfffe;
        work->mUpdateCallback = SeparateYolkPour;
        PlaySoundEffect(0x1a);
        return;
    }
    if ((work->mFlags & SEPARATE_YOLK_DRAGGING) == 0) {
        return;
    }
    if ((work->mSide == 0 && touch->mX + 0x30 < gSeparateYolkSprites[1]->mX) ||
        (work->mSide == 1 && touch->mX - 0x30 > gSeparateYolkSprites[0]->mX)) {
        if (work->mSide == 0) {
            newX = touch->mX + 0x30;
        } else {
            newX = touch->mX - 0x30;
        }
        gSeparateYolkSprites[side]->mX = newX;
    } else {
        gSeparateYolkSprites[side]->mX = gSeparateYolkSprites[work->mSide ^ 1]->mX;
    }
}

void SeparateYolkPour(void) {
    s32 side;
    u16 flags;
    struct SeparateYolkWork *work;
    s32 distance;
    s16 gap;
    s16 xPos;
    s16 midX;

    work = GetCurrentTask();
    side = work->mSide;
    if (work->mStateFrames <= 0x10) {
        if (work->mStateFrames % 4 == 0) {
            gSeparateYolkSprites[side]->mAngle += side == 0 ? 0xccc : -0xccc;
            gSeparateYolkSprites[side]->mY -= 4;
        }
    } else {
        work->mStateFrames = 0;
        gSeparateYolkSprites[side]->mY = 0x50;
        flags = 0;
        if (work->mSide != 0) {
            flags = PICTURE_FLIP_X;
        }
        distance = gSeparateYolkSprites[1]->mX - gSeparateYolkSprites[0]->mX;
        if (distance <= 0xa) {
            if (work->mSide == 0) {
                xPos = gSeparateYolkSprites[side]->mX + 0x10;
            } else {
                xPos = gSeparateYolkSprites[side]->mX - 0x10;
            }
            gSeparateYolkSprites[2] = CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateYolkSp00Files, -1, 3, flags);
            PlacePicture(gSeparateYolkSprites[2], xPos, 0x5d, 0xd);
            gSeparateYolkSprites[3] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateYolkSp00Files, -1, work->mSide, flags);
            PlacePicture(gSeparateYolkSprites[3], xPos, 0x60, 0xe);
            PlaySoundEffect(0x32);
        } else if (distance <= 0x20) {
            gap = distance;
            if (work->mSide == 0) {
                midX = gSeparateYolkSprites[side]->mX + gap / 2;
            } else {
                midX = gSeparateYolkSprites[side]->mX - gap / 2;
            }
            gSeparateYolkSprites[2] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateYolkSp00Files, -1, 2, (u16) (flags | PICTURE_SCALED));
            PlacePicture(gSeparateYolkSprites[2], midX, 0x5d, 0xd);
            gSeparateYolkSprites[2]->mScaleX = (gap << 0xc) / 0x20;
            gSeparateYolkSprites[3] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateYolkSp00Files, -1, work->mSide, flags);
            PlacePicture(gSeparateYolkSprites[3], midX, 0x60, 0xe);
            work->mAmount += gSeparateYolkSprites[1]->mX - gSeparateYolkSprites[0]->mX;
            if (work->mAmount >= work->mGoal) {
                work->mAmount = work->mGoal;
                SetClockState(CLOCK_STOPPED);
            }
            PlaySoundEffect(0x32);
        } else {
            if (work->mSide == 0) {
                xPos = gSeparateYolkSprites[side]->mX + 0x10;
            } else {
                xPos = gSeparateYolkSprites[side]->mX - 0x10;
            }
            gSeparateYolkSprites[2] = CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateYolkSp00Files, -1, 6, flags);
            PlacePicture(gSeparateYolkSprites[2], xPos, 0x5d, 0xc);
            gSeparateYolkSprites[3] =
                CreatePicture(PICTURE_KIND_3D_CELL, &gSeparateYolkSp00Files, -1, work->mSide + 4, flags);
            PlacePicture(gSeparateYolkSprites[3], xPos, 0x60, 0xd);
            work->mFlags = work->mFlags | SEPARATE_YOLK_DROPPED;
            PlaySoundEffect(0x19);
        }
        work->mUpdateCallback = SeparateYolkWaitPour;
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
}
