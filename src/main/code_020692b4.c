#include "main/code_020692b4.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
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
#include "main/code_02037b8c.h"
#include "main/code_020552c0.h"
#include "main/code_02056b40.h"
#include "main/code_020685ec.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

s32 gStuffVariant;
struct PictureFiles gStuffSp10Files;

void (*gStuffPlayFuncs[6])() = {AdvanceStuffCircle,   AdvanceStuffShowFilling, AdvanceStuffSlideOut,
                                AdvanceStuffPushDown, AdvanceStuffShapeWrap,   AdvanceStuffAddGarnish};
u8 gStuffSp12CellAnimsName[32] = "data/yama/sp/MG057_sp12.NANR";
void (*gStuffNextScene)();
struct PictureFiles gStuffSp00Files;
struct PictureFiles gStuffPieceBackFiles;
struct PictureFiles gStuffFontFiles[1];

void PoundRiceCreateImpact(BOOL handHit) {
    struct Picture *riceImpact;
    struct Picture *mirroredRiceImpact;
    struct Picture *handImpact;

    GetCurrentTask();
    if (handHit == FALSE) {
        riceImpact = CreatePicture(PICTURE_KIND_3D_CELL, &gPoundRiceSp00Files, 0, 2, PICTURE_FREE_AT_END);
        riceImpact->mX = 0x80;
        riceImpact->mY = 0x60;
        mirroredRiceImpact = CreatePicture(PICTURE_KIND_3D_CELL, &gPoundRiceSp00Files, 0, 2, 0x50);
        mirroredRiceImpact->mX = 0x80;
        mirroredRiceImpact->mY = 0x60;
        return;
    }
    handImpact = CreatePicture(PICTURE_KIND_3D_CELL, &gPoundRiceSp00Files, 0, 3, PICTURE_FREE_AT_END);
    handImpact->mX = 0x80;
    handImpact->mY = 0x60;
    handImpact->mPriority = 0x21;
}

void StuffInit(void) {
    struct Unk0202f834Z *work;
    s32 variant;

    work = GetCurrentTask();
    gStuffNextScene = NULL;
    variant = GetCooking()->mUnk_14;
    gStuffVariant = variant;
    if (variant >= 3) {
        gStuffVariant = STUFF_VARIANT_PLAIN;
    }
    StuffLoadScreen();
    StuffLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(StuffStart, 0x10);
    work->mUpdateCallback = StuffUpdate;
    work->mExitCallback = StuffExit;
    SetDisplaysOn(1);
}

void StuffUpdate(void) {
    struct Unk0202f834Z *work;
    void (*nextScene)();

    work = GetCurrentTask();
    nextScene = gStuffNextScene;
    if (nextScene != NULL) {
        work->mNextSceneFunc = nextScene;
        work->mUpdateCallback = FadeOutToNextScene;
        gStuffNextScene = NULL;
    }
}

void StuffExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    StuffRelease();
}

s32 StuffLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&background, NULL);
    LoadCookUBackgrounds();
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0xc, 0, 0);
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void StuffLoad(void) {
    s32 cellAnimsName;
    struct PictureFileNames names[4] = {
        {{0, 0, "data/yama/sp/MG048_sp00.NCBR", "data/yama/sp/MG048_sp00.NCER", 0, "data/yama/sp/MG048_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG057_sp10.NCBR", "data/yama/sp/MG057_sp10.NCER", 0, "data/yama/sp/MG057_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", 0, "data/com/obj/MG_a_ksp01.NCLR"}},
        {{0, 0, "data/yama/sp/MG057_sp01.NCBR", "data/yama/sp/MG057_sp01.NCER", 0, "data/yama/sp/MG057_sp01.NCLR"}},
    };

    cellAnimsName = (s32) gStuffSp12CellAnimsName;
    names[1].mSource.mNcbrName[0x16] = gStuffVariant + 0x30;
    names[1].mSource.mCellsName[0x16] = gStuffVariant + 0x30;
    names[1].mSource.mPaletteName[0x16] = gStuffVariant + 0x30;
    if (gStuffVariant == STUFF_VARIANT_GARNISH) {
        names[1].mSource.mCellAnimsName = (char *) cellAnimsName;
    } else {
        names[1].mSource.mCellAnimsName = NULL;
    }
    LoadPictureFiles(&names[0], &gStuffSp00Files);
    LoadPictureFiles(&names[1], &gStuffSp10Files);
    if (gStuffVariant != STUFF_VARIANT_PUSH_DOWN) {
        LoadPictureFiles(&names[2], &gStuffPieceBackFiles);
    } else {
        LoadPictureFiles(&names[3], &gStuffPieceBackFiles);
    }
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(FONT_SCREEN_SUB, gStuffFontFiles);
}

void StuffRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gStuffSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void StuffStart(void) {
    struct StuffWork *work;
    s32 i;
    struct StuffPieceWork *piece;

    work = GetCurrentTask();
    PrintStepTitle(gStuffFontFiles);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0xe10);
    ShowPieceCounter(0x39, 5);
    StuffCreatePictures();
    for (i = 0; i < 0x3c; i++) {
        piece = (struct StuffPieceWork *) AddTask(StuffPieceInit, 0x11);
        piece->mWork = work;
        piece->mIndex = i;
    }
    work->mUpdateCallback = StuffWaitStart;
}

void StuffCreatePictures(void) {
    struct StuffWork *work;
    struct Picture *sourceFrontPicture;
    struct Picture *pieceBackPicture;

    work = GetCurrentTask();
    work->mBasePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffSp00Files, gStuffVariant == STUFF_VARIANT_GARNISH, -1, 0);
    work->mBasePicture->mX = 0x40;
    work->mBasePicture->mY = 0x68;
    work->mBasePicture->mPriority = 0x32;
    work->mWrapPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffSp10Files, 1, -1, 0);
    work->mWrapPicture->mX = 0x40;
    work->mWrapPicture->mY = 0x68;
    work->mWrapPicture->mPriority = 0x28;
    work->mFillingPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffSp10Files, 0xf, -1, 0);
    work->mFillingPicture->mX = 0x40;
    work->mFillingPicture->mY = 0x68;
    work->mFillingPicture->mPriority = 0x1e;
    work->mFillingPicture->mAlpha = 0;
    if (gStuffVariant == STUFF_VARIANT_GARNISH) {
        work->mGarnishSourcePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffSp10Files, 0x15, -1, 0);
        work->mGarnishSourcePicture->mX = 0x40;
        work->mGarnishSourcePicture->mY = 0x40;
        work->mGarnishSourcePicture->mPriority = 0x3c;
        sourceFrontPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffSp10Files, 0x14, -1, 0);
        sourceFrontPicture->mX = 0x40;
        sourceFrontPicture->mY = 0x40;
        sourceFrontPicture->mPriority = 0x37;
        work->mTapGuidePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffSp10Files, 0, 0, 0);
        work->mTapGuidePicture->mX = 0x40;
        work->mTapGuidePicture->mY = 0x68;
        work->mTapGuidePicture->mPriority = 0x14;
        work->mTapGuidePicture->mAlpha = 0;
        work->mGarnishPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffSp10Files, 0x13, -1, 0);
        work->mGarnishPicture->mX = 0x40;
        work->mGarnishPicture->mY = 0x70;
        work->mGarnishPicture->mPriority = 0x14;
        work->mGarnishPicture->mAlpha = 0;
    }
    pieceBackPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffPieceBackFiles, 0, -1, 0);
    pieceBackPicture->mX = 0xb8;
    pieceBackPicture->mY = 0x60;
    pieceBackPicture->mPriority = 0x3c;
}

void StuffWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateCallback = StuffPlay;
}

void StuffPlay(void) {
    struct StuffWork *work;
    BOOL ended;

    work = GetCurrentTask();
    ended = FALSE;
    gStuffPlayFuncs[work->mState]();
    if (work->mState == STUFF_STATE_CIRCLE && (GetClockState() == CLOCK_TIME_UP || work->mStuffedCount == 5 || work->mTakenCount == 0x3c)) {
        ended = TRUE;
    }
    if ((u32) (work->mState - STUFF_STATE_PUSH_DOWN) <= 2 && GetClockState() == CLOCK_TIME_UP && work->mStep != 2) {
        ended = TRUE;
    }
    if (ended != TRUE) {
        return;
    }
    work->mStateFrames = 0;
    FreePicturesWithFlags(0x1000);
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = StuffWaitEnd;
}

void StuffWaitEnd(void) {
    struct StuffWork *work;
    s32 score;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        score = work->mScore;
        if (score == 0xa) {
            RecordStepResult(0);
        } else if (score >= 5) {
            RecordStepResult(1);
        } else {
            RecordStepResult(2);
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == 3) {
        gStuffNextScene = AdvanceCooking;
        work->mRemoveRequested = 1;
    }
}

void AdvanceStuffCircle(void) {
    struct StuffWork *work;
    s32 step;
    struct TouchPoint *pressed;
    struct TouchState *touch;
    s32 touchY;
    s32 lastY;
    s32 touchX;
    s32 lastX;
    s32 deltaY;
    s32 deltaX;
    s32 distance;
    s32 distanceSquared;
    s32 angle;
    s32 cosine;
    s32 sine;
    s32 tableIndex;
    s32 startX;
    s32 startY;
    s32 offsetX;
    s32 offsetY;

    work = GetCurrentTask();
    if (work->mYajiShown == FALSE) {
        ShowYajiAnim8(0xb8, 0x60);
        work->mYajiShown = TRUE;
    }
    step = work->mStep;
    if (step == 0) {
        if (work->mPortionCount != 0) {
            FreePicturesWithFlags(0x1000);
            work->mYajiShown = FALSE;
            work->mState = STUFF_STATE_SHOW_FILLING;
            return;
        }
        pressed = GetPressedTouch();
        if (GetPressedTouch()->mPressed == 1) {
            work->mStateFrames = 0;
            if (work->mTrailCount != 0) {
                work->mTrailCount = 0;
                FreePicturesWithFlags(0x1000);
            }
            work->mLastTouchX = pressed->mX;
            work->mLastTouchY = pressed->mY;
            StuffCreateTrailPicture();
            PlaySoundEffect(0x1c);
            SetYajiState(YAJI_STATE_HIDE6);
            work->mStep = 1;
            return;
        }
        if (work->mTrailCount == 0) {
            return;
        }
        work->mStateFrames = work->mStateFrames + 1;
        if (work->mStateFrames != 0x1e) {
            return;
        }
        FreePicturesWithFlags(0x1000);
        SetYajiState(YAJI_STATE_RESTART_LATER);
        work->mTrailCount = 0;
        work->mStateFrames = 0;
        return;
    }
    if (step != 1) {
        return;
    }
    touch = GetTouch();
    if (touch->mTouch == 1) {
        touchY = touch->mY;
        lastY = work->mLastTouchY;
        if (lastY < touchY + 2 && lastY > touchY - 2) {
            touchX = touch->mX;
            lastX = work->mLastTouchX;
            if (lastX >= touchX + 2 || lastX <= touchX - 2) {
                goto l100;
            }
        } else {
        l100:;
            deltaY = touchY - lastY;
            deltaX = touch->mX - work->mLastTouchX;
            distanceSquared = deltaX * deltaX + deltaY * deltaY;
            angle = FX_Atan2Idx(deltaY, deltaX);
            startX = work->mLastTouchX;
            startY = work->mLastTouchY;
            distance = 0;
            if (distanceSquared > 0) {
                tableIndex = angle >> 4 << 1;
                cosine = ((s16 *) data_0207c53c)[tableIndex + 1];
                sine = ((s16 *) data_0207c53c)[tableIndex];
                do {
                    offsetX = (s32) (u32) distance * cosine;
                    offsetY = (s32) (u32) distance * sine;
                    work->mLastTouchX = startX + offsetX / 0x1000;
                    work->mLastTouchY = startY + offsetY / 0x1000;
                    StuffCreateTrailPicture();
                    if (work->mTrailCount > 0x60) {
                        work->mStep = 0;
                        break;
                    }
                    distance += 4;
                } while (distanceSquared > distance * distance);
            }
            work->mLastTouchX = touch->mX;
            work->mLastTouchY = touch->mY;
        }
    } else {
        work->mStep = 0;
    }
    if (work->mStep != 0) {
        return;
    }
    StopSound(0x1c);
}

void AdvanceStuffShowFilling(void) {
    struct StuffWork *work;
    s32 frames;
    s32 count;
    s32 variant;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    if (frames < 0x10) {
        return;
    }
    if (frames != 0x10) {
        return;
    }
    work->mStateFrames = 0;
    if (gStuffVariant == STUFF_VARIANT_GARNISH) {
        SetPictureCell(work->mWrapPicture, 2);
    }
    count = work->mPortionCount;
    if (count >= 0xf) {
        SetPictureCell(work->mFillingPicture, 0x12);
        if (gStuffVariant == STUFF_VARIANT_PUSH_DOWN) {
            SetPictureCell(work->mWrapPicture, 0x15);
        }
    } else if (count >= 0xa) {
        SetPictureCell(work->mFillingPicture, 0x11);
    } else if (count >= 5) {
        SetPictureCell(work->mFillingPicture, 0x10);
    } else {
        SetPictureCell(work->mFillingPicture, 0xf);
    }
    work->mFillingPicture->mAlpha = 0x1f;
    variant = gStuffVariant;
    if (variant == STUFF_VARIANT_PUSH_DOWN) {
        work->mState = STUFF_STATE_PUSH_DOWN;
        return;
    }
    if (variant != STUFF_VARIANT_GARNISH) {
        work->mState = STUFF_STATE_SLIDE_OUT;
        return;
    }
    work->mState = STUFF_STATE_SHAPE_WRAP;
    work->mTapGuidePicture->mX = 0x40;
    work->mTapGuidePicture->mY = 0x68;
    work->mTapGuidePicture->mAlpha = 0x1f;
}
