#include "main/code_02056b40.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020552c0.h"
#include "main/code_02055e74.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

#define DRAW_SAUCE_MAX_DOTS 0xb4

#pragma opt_strength_reduction off

struct PictureFiles gMakeShapeSp00Files;
struct PictureFiles gMakeShapeSp10Files;
struct PictureFiles gMakeShapeKsp01Files;
struct PictureFiles gMakeShapeFontFiles;
void (*gDrawSauceNextScene)();
struct DrawSaucePoint *gDrawSauceDots;
struct PictureFiles gDrawSauceSp00Files;

void DrawSauceCreatePictures(void) {
    struct DrawSauceWork *work;
    s32 variant;
    s32 anim;

    work = GetCurrentTask();
    variant = GetCooking()->mUnk_14;
    switch (variant) {
        case 0:
            anim = 2;
            break;
        case 1:
        case 2:
            anim = 0x12;
            break;
        default:
            anim = 0x1c;
            break;
    }
    work->mSaucePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gDrawSauceSp00Files, anim, -1, 0);
    work->mSaucePicture->mPriority = 0xa;
    work->mSaucePicture->mAlpha = 0;
    work->mFinishPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gDrawSauceSp00Files, 9, -1, 0);
    work->mFinishPicture->mX = 0x28;
    work->mFinishPicture->mY = 0xa8;
    work->mFinishPicture->mPriority = 0xb;
}

void DrawSauceWaitStart(void) {
    void (**update)();

    update = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *update = DrawSaucePlay;
}

static inline void RefreshSaucePictureCell(struct DrawSauceWork *work) {
    s32 base;

    if (work->mDotCount % 30 == 0) {
        switch (GetCooking()->mUnk_14) {
            case 0:
                base = 2;
                break;
            case 1:
            case 2:
                base = 0x12;
                break;
            default:
                base = 0x1c;
                break;
        }
        SetPictureCell(work->mSaucePicture, base + work->mDotCount / 30);
    }
}

void DrawSaucePlay(void) {
    struct DrawSauceWork *work;
    struct TouchState *touch;
    BOOL finished;

    work = GetCurrentTask();
    touch = GetTouch();
    finished = FALSE;
    if (IsPicturePressed(work->mFinishPicture, finished) != 0) {
        PlaySoundEffect(1);
        SetPictureCell(work->mFinishPicture, 0xa);
        finished = TRUE;
    } else if (touch->mTouch == 1) {
        work->mSaucePicture->mX = touch->mX;
        work->mSaucePicture->mY = touch->mY;
        if (work->mDrawing == FALSE) {
            work->mSaucePicture->mAlpha = 0x1f;
            work->mPrevTouchX = touch->mX;
            work->mPrevTouchY = touch->mY;
            if (DrawSauceIsSpotBlocked(work->mPrevTouchX, work->mPrevTouchY) == 0) {
                work->mDrawing = TRUE;
                DrawSauceAddDot(work->mPrevTouchX, work->mPrevTouchY);
                gDrawSauceDots[work->mDotCount].mX = work->mPrevTouchX;
                gDrawSauceDots[work->mDotCount].mY = work->mPrevTouchY;
                work->mDotCount++;
                RefreshSaucePictureCell(work);
                if (work->mDotCount >= DRAW_SAUCE_MAX_DOTS) {
                    finished = TRUE;
                }
                PlaySoundEffect(0x50);
                work->mSoundFrames = 1;
            }
        } else {
            if (!(work->mPrevTouchY < touch->mY + 4 && work->mPrevTouchY > touch->mY - 4 &&
                  work->mPrevTouchX < touch->mX + 4 && work->mPrevTouchX > touch->mX - 4)) {
                s32 t;
                s32 stepY = touch->mY - work->mPrevTouchY;
                s32 stepX = touch->mX - work->mPrevTouchX;
                s32 lengthSquared = stepX * stepX + stepY * stepY;
                s32 angle = FX_Atan2Idx(stepY, stepX);
                u16 x;
                u16 y;

                t = 0;
                if (lengthSquared > 0) {
                    s16 cosine = data_0207c53c->mUnk_00[(angle >> 4) * 2 + 1];
                    s16 sine = data_0207c53c->mUnk_00[(angle >> 4) * 2];

                    do {
                        x = work->mPrevTouchX + t * cosine / 0x1000;
                        y = work->mPrevTouchY + t * sine / 0x1000;
                        if (DrawSauceIsSpotBlocked(x, y) == 1) {
                            StopSound(0x50);
                            work->mSoundFrames = 0;
                        } else {
                            if (work->mSoundFrames == 0) {
                                PlaySoundEffect(0x50);
                                work->mSoundFrames = 1;
                            }
                            DrawSauceAddDot(x, y);
                            gDrawSauceDots[work->mDotCount].mX = x;
                            gDrawSauceDots[work->mDotCount].mY = y;
                            work->mDotCount++;
                            RefreshSaucePictureCell(work);
                            if (work->mDotCount >= DRAW_SAUCE_MAX_DOTS) {
                                finished = TRUE;
                                break;
                            }
                        }
                        t += 4;
                    } while (lengthSquared > t * t);
                }
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
            } else {
                work->mSoundFrames++;
                if (work->mSoundFrames > 0x10) {
                    StopSound(0x50);
                    work->mSoundFrames = 0;
                }
            }
        }
    } else {
        StopSound(0x50);
        work->mSaucePicture->mAlpha = 0;
        work->mDrawing = FALSE;
    }
    if (GetClockState() != CLOCK_TIME_UP && finished != TRUE) {
        return;
    }
    if (work->mDotCount >= DRAW_SAUCE_MAX_DOTS) {
        work->mSaucePicture->mFlags |= PICTURE_FREE_AT_END;
        SetPictureAnim(work->mSaucePicture, 0);
    }
    SetClockState(CLOCK_STOPPED);
    StopSound(0x50);
    work->mUpdateCallback = DrawSauceWaitEnd;
}

// TRUE when a dot is already near or the spot is outside the drawing ellipse.
BOOL DrawSauceIsSpotBlocked(s32 spotX, s32 spotY) {
    struct DrawSauceWork *work;
    s32 x;
    s32 radiusX;
    s32 radiusY;
    s32 y;
    s32 offsetX;
    s32 offsetY;
    s32 variant;

    work = GetCurrentTask();
    {
        s32 i;
        for (i = 0; i < work->mDotCount; i++) {
            s32 matches = 0;

            if (spotX >= gDrawSauceDots[i].mX - 2 && spotX <= gDrawSauceDots[i].mX + 2) {
                matches++;
            }
            if (spotY >= gDrawSauceDots[i].mY - 2 && spotY <= gDrawSauceDots[i].mY + 2) {
                matches++;
            }
            if (matches == 2) {
                return TRUE;
            }
        }
    }
    variant = GetCooking()->mUnk_14;
    if (variant == 3) {
        radiusX = 0x4c;
        radiusY = 0x24;
    } else {
        radiusX = 0x5c;
        radiusY = 0x2c;
    }
    offsetX = spotX - 0x80;
    offsetY = spotY - 0x75;
    x = radiusX * data_0207c53c->mUnk_00[(FX_Atan2Idx(offsetY * (radiusX / radiusY), offsetX) >> 4) * 2 + 1] / 0x1000;
    offsetX = spotX - 0x80;
    offsetY = spotY - 0x75;
    y = radiusY * data_0207c53c->mUnk_00[(FX_Atan2Idx(offsetY, offsetX) >> 4) * 2] / 0x1000;
    return offsetX * offsetX + offsetY * offsetY >= x * x + y * y;
}

void DrawSauceWaitEnd(void) {
    struct DrawSauceWork *work;

    work = GetCurrentTask();
    if (work->mResultRecorded == 0) {
        if (work->mDotCount != 0) {
            RecordStepResult(0);
        } else {
            RecordStepResult(2);
        }
        work->mResultRecorded = work->mResultRecorded + 1;
    }
    if (GetStepStatus() != 3) {
        return;
    }
    gDrawSauceNextScene = AdvanceCooking;
    GetCooking()->mExitCallback = DrawSauceReleaseDrawing;
    work->mRemoveRequested = TRUE;
}

void DrawSauceAddDot(s32 x, s32 y) {
    s32 variant;
    s32 paletteNumber;
    struct Picture *firstPicture;
    struct Picture *secondPicture;

    variant = GetCooking()->mUnk_14;
    switch (variant) {
        case 0:
            paletteNumber = 2;
            break;
        case 1:
        case 2:
            paletteNumber = 4;
            break;
        default:
            paletteNumber = 6;
            break;
    }
    firstPicture = CreatePicture(PICTURE_KIND_3D_IMAGE, &gDrawSauceSp00Files, 0, -1, DRAW_SAUCE_DOT_FLAG);
    firstPicture->mX = x - 8;
    firstPicture->mY = y - 8;
    firstPicture->mPriority = 0x19;
    SetImagePictureRect(firstPicture, 0x20, 0x40, 0x10, 0x10);
    firstPicture->mQuad->mPaletteNumber = paletteNumber;
    secondPicture = CreatePicture(PICTURE_KIND_3D_IMAGE, &gDrawSauceSp00Files, 0, -1, DRAW_SAUCE_DOT_FLAG);
    secondPicture->mX = x - 8;
    secondPicture->mY = y - 8;
    secondPicture->mPriority = 0x14;
    SetImagePictureRect(secondPicture, 0x30, 0x40, 0x10, 0x10);
    secondPicture->mQuad->mPaletteNumber = paletteNumber;
}

void DrawSauceReleaseDrawing(void) {
    FreePicturesWithFlags(DRAW_SAUCE_DOT_FLAG);
    ReleasePictureFiles(&gDrawSauceSp00Files);
}

void MakeShapeInit(void) {
    struct Unk0202f834Z *task;
    struct CookingState *cooking;

    task = GetCurrentTask();
    cooking = GetCooking();
    gMakeShapeNextScene = NULL;
    if (cooking->mCookMode == 4) {
        cooking->mStage.mStageCount = 0xf;
    }
    MakeShapeLoadScreen();
    MakeShapeLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(MakeShapeStart, 0x10);
    task->mUpdateCallback = MakeShapeUpdate;
    task->mExitCallback = MakeShapeExit;
    SetDisplaysOn(1);
}

void MakeShapeUpdate(void) {
    struct Unk0202f834Z *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gMakeShapeNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gMakeShapeNextScene = NULL;
    }
}

void MakeShapeExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    MakeShapeRelease();
}

s32 MakeShapeLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&background, NULL);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 9, 0, 0);
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void MakeShapeLoad(void) {
    struct PictureFileNames fileNames[3] = {
        {{0, 0, "data/yama/sp/MG010_sp00.NCBR", "data/yama/sp/MG010_sp00.NCER", "data/yama/sp/MG010_sp00.NANR",
          "data/yama/sp/MG010_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG010_sp10.NCBR", "data/yama/sp/MG010_sp10.NCER", 0, "data/yama/sp/MG010_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_b_ksp01.NCBR", "data/com/obj/MG_b_ksp01.NCER", 0, "data/com/obj/MG_b_ksp01.NCLR"}},
    };
    s32 variant;
    s8 digit;

    variant = GetCooking()->mUnk_14;
    if (variant >= 2) {
        variant = 0;
    }
    digit = variant + 0x30;
    ((s8 *) fileNames[1].mSource.mNcbrName)[0x16] = digit;
    ((s8 *) fileNames[1].mSource.mCellsName)[0x16] = digit;
    ((s8 *) fileNames[1].mSource.mPaletteName)[0x16] = digit;
    LoadPictureFiles(&fileNames[0], &gMakeShapeSp00Files);
    LoadPictureFiles(&fileNames[1], &gMakeShapeSp10Files);
    LoadPictureFiles(&fileNames[2], &gMakeShapeKsp01Files);
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(FONT_SCREEN_SUB, &gMakeShapeFontFiles);
}

void MakeShapeRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gMakeShapeSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void MakeShapeStart(void) {
    void (**work)();
    s32 i;
    struct Unk02056c6cZ *piece;

    work = GetCurrentTask();
    PrintStepTitle(&gMakeShapeFontFiles);
    AddTask(InitClock, 0x15);
    if (GetCooking()->mCookMode == 4) {
        SetClockFrameCount(0xe10);
    } else {
        SetClockFrameCount(0x5dc);
    }
    ShowPieceCounter(0xa, 5);
    MakeShapeCreatePictures();
    for (i = 1; i < 5; i++) {
        piece = (struct Unk02056c6cZ *) AddTask(MakeShapePieceInit, 0x11);
        piece->mWork = work;
        piece->mIndex = i;
    }
    *work = MakeShapeWaitStart;
}

void MakeShapeCreatePictures(void) {
    struct Unk02056b40Y *work;

    work = GetCurrentTask();
    work->mLeftHandPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMakeShapeSp00Files, 2, -1, 0);
    work->mLeftHandPicture->mX = 0x38;
    work->mLeftHandPicture->mY = 0x78;
    work->mLeftHandPicture->mPriority = 0xf;
    work->mRightHandPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMakeShapeSp00Files, 3, -1, 0);
    work->mRightHandPicture->mX = 0xc8;
    work->mRightHandPicture->mY = 0x78;
    work->mRightHandPicture->mPriority = 0xf;
    work->mFoodPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMakeShapeSp10Files, 0, -1, 0);
    work->mFoodPicture->mX = 0xe0;
    work->mFoodPicture->mY = 0x60;
    work->mFoodPicture->mPriority = 0x14;
    work->mBackPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMakeShapeKsp01Files, 0, -1, 0);
    work->mBackPicture->mX = 0x80;
    work->mBackPicture->mY = 0x60;
    work->mBackPicture->mPriority = 0x32;
}
