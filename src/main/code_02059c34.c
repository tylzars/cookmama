#include "main/code_02059c34.h"
#include "code_02003d08.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020546d8.h"
#include "main/code_020552c0.h"
#include "main/code_020590d4.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

s32 gChopKind;
struct ChopParams *gChopParams;

s32 gRiceTimerGoalMinutes[7] = {0x1e, 0x23, 0x28, 0x2d, 0xf, 0xc, 0xa};
char gRiceTimerText[32];
struct PictureFiles gRiceTimerSp00Files;
struct PictureFiles gRiceTimerFontFiles;

void ChopSliceInit(void) {
    struct ChopPieceWork *piece;
    s32 anim;
    s32 gapFrames;
    s32 kind;

    piece = GetCurrentTask();
    if (piece->mCutNumber == 1 && gChopKind == 0x11) {
        anim = 4;
    } else {
        gapFrames = piece->mCutGapFrames;
        anim = gapFrames < 8 ? 1 : gapFrames < 0x10 ? 2 : 3;
    }
    piece->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gChopSp10Files, anim, -1, PICTURE_SCALED);
    piece->mPicture->mX = piece->mX;
    piece->mPicture->mY = piece->mY;
    piece->mPicture->mPriority = 0x3c - piece->mCutNumber;
    kind = gChopKind;
    switch (kind) {
        case 2:
            ChopSliceScaleKind2();
            break;
        case 0xf:
            ChopSliceScaleKind15();
            break;
        case 5:
            ChopSliceScaleKind5();
            break;
        case 7:
            ChopSliceScaleKind7();
            break;
        case 0x12:
            ChopSliceScaleKind18();
            break;
    }
    piece->mUpdateCallback = AdvanceChopSlice;
}

void AdvanceChopSlice(void) {
    struct ChopPieceWork *piece;
    s32 kind;
    struct Picture *picture;

    piece = GetCurrentTask();
    piece->mStateFrames = piece->mStateFrames + 1;
    if (piece->mStateFrames > 4) {
        ChopSliceSetRestAnim();
        piece->mUpdateCallback = NopChopPiece;
        piece->mStateFrames = 0;
        return;
    }
    kind = gChopKind;
    if (kind == 1) {
        return;
    }
    if (kind == 0xc) {
        return;
    }
    if (kind != 0x11) {
        picture = piece->mPicture;
        picture->mX = picture->mX + 4;
    }
}

void ChopSliceSetRestAnim(void) {
    struct ChopPieceWork *piece;
    s32 anim;
    s32 gapFrames;

    piece = GetCurrentTask();
    anim = 0;
    if (piece->mCutNumber == 1) {
        if (gChopKind == 0x11) {
            return;
        }
        anim = 3;
    }
    gapFrames = piece->mCutGapFrames;
    if (gapFrames >= 8) {
        anim = gapFrames < 0x10 ? anim + 1 : anim + 2;
    }
    SetPictureAnim(piece->mPicture, anim);
}

void NopChopPiece(void) {
    GetCurrentTask();
}

void ChopSliceScaleKind2(void) {
    struct ChopPieceWork *piece;
    s32 distance;
    s32 scaled;
    struct Picture *picture;
    struct Picture *fullPicture;

    piece = GetCurrentTask();
    distance = gChopParams->mSliceWidth * piece->mCutNumber;
    if (distance <= 0x70) {
        scaled = distance * 0x924;
        piece->mPicture->mScaleY = scaled / 0x70 + 0x6db;
        picture = piece->mPicture;
        picture->mScaleX = picture->mScaleY;
        return;
    }
    piece->mPicture->mScaleY = 0x1000;
    fullPicture = piece->mPicture;
    fullPicture->mScaleX = fullPicture->mScaleY;
}

void ChopSliceScaleKind15(void) {
    struct ChopPieceWork *piece;
    s32 distance;
    s32 scaled;
    struct Picture *picture;
    s32 shrink;
    struct Picture *shrinkPicture;
    struct Picture *fullPicture;

    piece = GetCurrentTask();
    distance = gChopParams->mSliceWidth * piece->mCutNumber;
    if (distance <= 0x18) {
        scaled = distance << 0xb;
        piece->mPicture->mScaleY = scaled / 0x18 + 0x800;
        picture = piece->mPicture;
        picture->mScaleX = picture->mScaleY;
        return;
    }
    if (distance >= 0x28) {
        shrink = distance - 0x28 << 0xb;
        piece->mPicture->mScaleY = 0x1000 - shrink / 0x18;
        shrinkPicture = piece->mPicture;
        shrinkPicture->mScaleX = shrinkPicture->mScaleY;
        return;
    }
    piece->mPicture->mScaleY = 0x1000;
    fullPicture = piece->mPicture;
    fullPicture->mScaleX = fullPicture->mScaleY;
}

void ChopSliceScaleKind5(void) {
    struct ChopPieceWork *piece;
    s32 distance;
    s32 scaled;
    struct Picture *picture;
    s32 shrink;
    struct Picture *shrinkPicture;
    struct RandomState *random;
    s32 jitter;
    struct Picture *jitterPicture;

    piece = GetCurrentTask();
    distance = gChopParams->mSliceWidth * piece->mCutNumber;
    if (distance <= 8) {
        scaled = distance * 0x333;
        piece->mPicture->mScaleY = scaled / 8 + 0xccc;
        picture = piece->mPicture;
        picture->mScaleX = picture->mScaleY;
        return;
    }
    if (distance >= 0x28) {
        shrink = (distance - 0x28) * 0x333;
        piece->mPicture->mScaleY = 0x1000 - shrink / 8;
        shrinkPicture = piece->mPicture;
        shrinkPicture->mScaleX = shrinkPicture->mScaleY;
        return;
    }
    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    jitter = (u16) ((u32) ((random->mValue >> 0x10) * 2) >> 0x10) << 0xc;
    piece->mPicture->mScaleY = 0x1000 - jitter / 0x14;
    jitterPicture = piece->mPicture;
    jitterPicture->mScaleX = jitterPicture->mScaleY;
}

void ChopSliceScaleKind7(void) {
    struct ChopPieceWork *piece;
    s32 distance;
    s32 scaled;
    struct Picture *picture;
    s32 shrink;
    struct Picture *shrinkPicture;
    struct Picture *fullPicture;

    piece = GetCurrentTask();
    distance = gChopParams->mSliceWidth * piece->mCutNumber;
    if (distance <= 0x20) {
        scaled = distance * 0x4cc;
        piece->mPicture->mScaleY = scaled / 0x20 + 0xb33;
        picture = piece->mPicture;
        picture->mScaleX = picture->mScaleY;
        return;
    }
    if (distance >= 0x30) {
        shrink = (distance - 0x30) * 0x333;
        piece->mPicture->mScaleY = 0x1000 - shrink / 0x10;
        shrinkPicture = piece->mPicture;
        shrinkPicture->mScaleX = shrinkPicture->mScaleY;
        return;
    }
    piece->mPicture->mScaleY = 0x1000;
    fullPicture = piece->mPicture;
    fullPicture->mScaleX = fullPicture->mScaleY;
}

void ChopSliceScaleKind18(void) {
    struct ChopPieceWork *piece;
    s32 distance;
    s32 scaled;
    s32 shrink;

    piece = GetCurrentTask();
    distance = gChopParams->mSliceWidth * piece->mCutNumber;
    if (distance <= 0x20) {
        scaled = distance * 0x555;
        piece->mPicture->mScaleX = scaled / 0x18 + 0xaaa;
        return;
    }
    if (distance < 0x38) {
        piece->mPicture->mScaleX = 0x1000;
        return;
    }
    shrink = (distance - 0x40) * 0xaaa;
    piece->mPicture->mScaleX = 0x1000 - shrink / 0x18;
}

void RiceTimerInit(void) {
    struct Unk0202f834Z *task;

    task = GetCurrentTask();
    gRiceTimerNextScene = NULL;
    RiceTimerLoadScreen();
    RiceTimerLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(RiceTimerStart, 0x10);
    task->mUpdateCallback = RiceTimerUpdate;
    task->mExitCallback = RiceTimerExit;
    SetDisplaysOn(1);
}

void RiceTimerUpdate(void) {
    struct Unk0202f834Z *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gRiceTimerNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gRiceTimerNextScene = NULL;
    }
}

void RiceTimerExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    RiceTimerRelease();
}

s32 RiceTimerLoadScreen(void) {
    s32 variant;
    s8 digit;
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/yama/bg/MG_bg17_c00.NCGR", "data/yama/bg/MG_bg17_c00.NCLR", "data/yama/bg/MG_bg17_c00.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    variant = GetCooking()->mUnk_14 >= 4;
    digit = variant + 0x30;
    background.mSource.mCharsName[0x17] = digit;
    background.mSource.mPaletteName[0x17] = digit;
    background.mSource.mScreenMapName[0x17] = digit;
    LoadBackground(&background, NULL);
    LoadCookUBackgrounds();
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void RiceTimerLoad(void) {
    struct PictureFileNames names = {
        {0, 0, "data/yama/sp/MG017_sp00*.NCBR", "data/yama/sp/MG017_sp00.NCER", NULL, "data/yama/sp/MG017_sp00.NCLR"}};

    LoadPictureFiles(&names, &gRiceTimerSp00Files);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gRiceTimerFontFiles);
    InitBubble(&gRiceTimerFontFiles);
}

void RiceTimerRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gRiceTimerSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 2);
}

void RiceTimerStart(void) {
    struct RiceTimerWork *work;
    s32 variant;

    work = GetCurrentTask();
    PrintStepTitle(&gRiceTimerFontFiles);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0x12c);
    variant = GetCooking()->mUnk_14;
    if (variant > 6) {
        variant = 0;
    }
    work->mGoalMinutes = gRiceTimerGoalMinutes[variant];
    RiceTimerCreatePictures();
    work->mUpdateCallback = RiceTimerWaitStart;
}

void RiceTimerCreatePictures(void) {
    struct RiceTimerWork *work;
    s32 i;

    work = GetCurrentTask();
    for (i = 0; i <= 1; i++) {
        work->mPictures[i] = CreatePicture(PICTURE_KIND_3D_CELL, &gRiceTimerSp00Files, 0, -1, 0);
        work->mPictures[i]->mX = i == 0 ? 0x36 : 0x66;
        work->mPictures[i]->mY = 0x50;
        work->mPictures[i]->mPriority = 0x32;
    }
    for (i = 0; i < 0xa; i++) {
        work->mPictures[i + 2] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gRiceTimerSp00Files, (i + 1) % 0xa * 2 + 0xb, -1, 0);
        work->mPictures[i + 2]->mX = i % 3 * 0x20 + 0xa0;
        work->mPictures[i + 2]->mY = i / 3 * 0x20 + 0x30;
        work->mPictures[i + 2]->mPriority = 0x32;
    }
    work->mConfirmPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRiceTimerSp00Files, 0x1f, -1, 0);
    work->mConfirmPicture->mX = 0xd0;
    work->mConfirmPicture->mY = 0x90;
    work->mConfirmPicture->mPriority = 0x32;
}

void RiceTimerWaitStart(void) {
    struct RiceTimerWork *work = GetCurrentTask();
    s32 language;
    char *formats[5] = {"It takes$ %s minutes", "It takes$ %s minutes", "It takes$ %s minutes", "It takes$ %s minutes",
                        "It takes$ %s minutes"};

    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    language = GetLanguage();
    OS_SPrintf(gRiceTimerText, formats[language], FormatPaddedNumber(work->mGoalMinutes, NUMBER_PAD_NONE));
    ShowBubble(gRiceTimerText);
    work->mUpdateCallback = RiceTimerPlay;
}

void RiceTimerPlay(void) {
    struct RiceTimerWork *work;
    s32 i;
    s32 slot;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        for (i = 0; i < 0xa; i++) {
            slot = i + 2;
            if (IsPicturePressed(work->mPictures[slot], 0) != 0) {
                PlaySoundEffect(0x60);
                SetPictureCell(work->mPictures[slot], work->mPictures[slot]->mImageIndex + 1);
                work->mMinutes = work->mMinutes % 0xa * 0xa;
                work->mMinutes += (i + 1) % 0xa;
                SetPictureCell(work->mPictures[0], work->mMinutes / 0xa);
                SetPictureCell(work->mPictures[1], work->mMinutes % 0xa);
                work->mStateFrames++;
                work->mPressedIndex = slot;
            }
        }
        if (work->mStateFrames == 0 && IsPicturePressed(work->mConfirmPicture, 0) != 0) {
            PlaySoundEffect(0x60);
            SetPictureCell(work->mConfirmPicture, work->mConfirmPicture->mImageIndex + 1);
            work->mIsConfirmed = TRUE;
        }
    } else {
        work->mStateFrames++;
        if (work->mStateFrames == 8) {
            work->mStateFrames = 0;
            SetPictureCell(work->mPictures[work->mPressedIndex], work->mPictures[work->mPressedIndex]->mImageIndex - 1);
        }
    }
    if (GetClockState() != CLOCK_TIME_UP && work->mIsConfirmed != TRUE) {
        return;
    }
    work->mStateFrames = 0;
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = RiceTimerWaitEnd;
}
