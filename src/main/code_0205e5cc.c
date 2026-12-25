#include "main/code_0205e5cc.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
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
#include "main/code_0205d8ec.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"
#include "main/code_0205febc.h"

struct PeelVariantInfo gPeelVariants[2] = {
    {{{-24, -32}, {-16, -32}, {-16, -32}, {0, -32}, {0, -32}},
     {{8, 0, 0x18, 0x40}, {0x20, 0, 0x10, 0x40}, {0x30, 0, 0x20, 0x40}, {0x50, 0, 0x10, 0x40}, {0x60, 0, 0x18, 0x40}}},
    {{{-16, -48}, {-8, -48}, {-8, -48}, {0, -48}, {0, -48}},
     {{0, 0, 0x10, 0x5e}, {0x10, 0, 8, 0}, {0x18, 0, 0x10, 0x5e}, {0x28, 0, 8, 0}, {0x30, 0, 0x10, 0x5e}}}};
void (*gPeelNextScene)();
void (*gCharcoalGrillNextScene)();

u8 gPeelBgPaletteName[32] = "data/com/bg/MG_bg01_a00b.NCLR";
struct PeelVariantInfo *gPeelVariant;
struct PictureFiles gPeelSp00Files;
struct PictureFiles gPeelSp10Files;
struct PictureFiles gPeelFontFiles;

void CharcoalGrillWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    PlaySoundEffect(0x6a);
    SetClockState(CLOCK_RUNNING);
    *updateCallback = CharcoalGrillPlay;
}

void CharcoalGrillPlay(void) {
    struct CharcoalGrillWork *work;
    BOOL isOver;

    work = GetCurrentTask();
    GetTouch();
    isOver = FALSE;
    if (GetCooking()->mCookMode != 4 && work->mFinishedCount == work->mFoodCount) {
        isOver = TRUE;
    }
    if (GetClockState() != CLOCK_TIME_UP && isOver != TRUE) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = CharcoalGrillWaitEnd;
}

void CharcoalGrillWaitEnd(void) {
    struct Unk0205f0e4Z *work;
    struct CookingState *cooking;
    s32 target;
    s32 grilled;
    s32 scaled;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mStateFrames == 0) {
        if (cooking->mCookMode == 4) {
            cooking->mStage.mPoints = work->mGrilledCount;
            cooking->mStage.mOutcome = 2;
            RecordStepResult(0);
        } else {
            target = work->mFoodCount;
            grilled = work->mGrilledCount;
            if (grilled == target) {
                RecordStepResult(0);
            } else {
                scaled = target << 3;
                if (grilled >= scaled / 0xa) {
                    RecordStepResult(1);
                } else {
                    RecordStepResult(2);
                }
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == 3) {
        gCharcoalGrillNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void PeelInit(void) {
    struct Unk0202f834Z *task;
    struct CookingState *cooking;
    s32 variant;

    task = GetCurrentTask();
    cooking = GetCooking();
    variant = 0;
    *(s32 *) ((u8 *) &gPeelNextScene) = variant;
    if (cooking->mCookMode == 4) {
        cooking->mStage.mStageCount = 3;
        gPeelVariant = &gPeelVariants[0];
    } else {
        if (cooking->mUnk_14 != 0) {
            variant = 1;
        }
        gPeelVariant = &gPeelVariants[variant];
    }
    PeelLoadScreen();
    PeelLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(PeelStart, 0x10);
    task->mUpdateCallback = PeelUpdate;
    task->mExitCallback = PeelExit;
    SetDisplaysOn(1);
}

void PeelUpdate(void) {
    struct Unk0202f834Z *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gPeelNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gPeelNextScene = NULL;
    }
}

void PeelExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    PeelRelease();
}

s32 PeelLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_a00b.NCGR", NULL, "data/com/bg/MG_bg01_a00b.NSCR"}, 0, 2, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 2, gPeelBgPaletteName);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void PeelLoad(void) {
    struct PictureFileNames names[2] = {
        {{0, 0, "data/yama/sp/MG026_sp00.NCBR", "data/yama/sp/MG026_sp00.NCER", "data/yama/sp/MG026_sp00.NANR",
          "data/yama/sp/MG026_sp00.NCLR"}},
        {{0,
          0,
          "data/yama/sp/MG026_sp10.NCBR",
          "data/yama/sp/MG026_sp10.NCER",
          "data/yama/sp/MG026_sp10.NANR",
          "data/yama/sp/MG026_sp10.NCLR",
          {0},
          97280}},
    };
    s8 fileDigit;

    fileDigit = (GetCooking()->mUnk_14 == 0 ? 0 : 2) + 0x30;
    ((s8 *) names[1].mSource.mNcbrName)[0x16] = fileDigit;
    ((s8 *) names[1].mSource.mCellsName)[0x16] = fileDigit;
    ((s8 *) names[1].mSource.mCellAnimsName)[0x16] = fileDigit;
    ((s8 *) names[1].mSource.mPaletteName)[0x16] = fileDigit;
    LoadPictureFiles(&names[0], &gPeelSp00Files);
    LoadPictureFiles(&names[1], &gPeelSp10Files);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gPeelFontFiles);
}

void PeelRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gPeelSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 3);
}

void PeelStart(void) {
    struct Unk0205edb0Z *work;
    s32 foodCount;

    work = GetCurrentTask();
    PrintStepTitle(&gPeelFontFiles);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0xe10);
    CreateFirstYaji(&gPeelSp00Files);
    foodCount = GetCooking()->mUnk_14 == 0 ? 3 : 5;
    work->mFoodCount = foodCount;
    ShowPieceCounter(0x1a, work->mFoodCount);
    PeelCreatePictures();
    work->mUpdateCallback = PeelWaitStart;
}

void PeelCreatePictures(void) {
    struct PeelWork *work;
    s32 i;

    work = GetCurrentTask();
    work->mPictures[0] = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelSp10Files, 0, -1, 0);
    work->mPictures[0]->mX = 0x80;
    work->mPictures[0]->mY = 0x60;
    work->mPictures[0]->mPriority = 0x14;
    for (i = 0; i < 5; i++) {
        work->mPictures[i + 1] = CreatePicture(PICTURE_KIND_3D_IMAGE, &gPeelSp10Files, 0, -1, 0);
        work->mPictures[i + 1]->mX = gPeelVariant->mOffsets[i].mX + 0x80;
        work->mPictures[i + 1]->mY = gPeelVariant->mOffsets[i].mY + 0x60;
        work->mPictures[i + 1]->mPriority = 0xf;
        SetImagePictureRect(work->mPictures[i + 1], gPeelVariant->mRects[i].mLeft, gPeelVariant->mRects[i].mTop,
                            gPeelVariant->mRects[i].mWidth, gPeelVariant->mRects[i].mHeight);
        work->mPictures[i + 1]->mQuad->mPaletteNumber = 1;
        work->mPictures[i + 1]->mAlpha = 0;
        work->mPeelRemaining[i] = gPeelVariant->mRects[i].mHeight;
    }
    work->mPeelerPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelSp00Files, 0, -1, 0);
    work->mPeelerPicture->mX = 0x80;
    work->mPeelerPicture->mY = 0x60;
    work->mPeelerPicture->mPriority = 0xa;
    work->mPeelerPicture->mAlpha = 0;
}

void PeelWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    ShowYaji(0x80, 0x60, 0, 0);
    *updateCallback = PeelPlay;
}

void PeelPlay(void) {
    struct PeelWork *work;
    struct TouchState *touch;
    s32 i;
    BOOL onStrip;
    s32 doneCount;
    s32 left;
    s32 peelY;
    s32 strip;

    work = GetCurrentTask();
    touch = GetTouch();
    onStrip = FALSE;
    doneCount = 0;
    if (work->mAnimPlaying == TRUE && IsPictureAnimFinished(work->mPictures[0]) == TRUE) {
        work->mAnimPlaying = FALSE;
    }
    if (touch->mTouch == 1) {
        if (work->mAnimPlaying == FALSE) {
            for (i = 0; i < 5; i++) {
                if (work->mPeelRemaining[i] == 0) {
                    doneCount++;
                    continue;
                }
                if (i == 1) {
                    if (work->mPeelRemaining[0] != 0 || work->mPeelRemaining[2] != 0) {
                        continue;
                    }
                } else if (i == 3) {
                    if (work->mPeelRemaining[2] != 0 || work->mPeelRemaining[4] != 0) {
                        continue;
                    }
                }
                left = work->mPictures[i + 1]->mX;
                if (touch->mX >= left && touch->mX <= left + gPeelVariant->mRects[i].mWidth) {
                    work->mPeelerPicture->mX = left + gPeelVariant->mRects[i].mWidth / 2;
                    work->mPeelerPicture->mY = touch->mY;
                    work->mPeelerPicture->mAlpha = 0x1f;
                    switch (i) {
                        case 0:
                            SetPictureCell(work->mPeelerPicture, 1);
                            work->mPeelerPicture->mX -= 8;
                            break;
                        case 1:
                            SetPictureCell(work->mPeelerPicture, 1);
                            work->mPeelerPicture->mX -= 4;
                            break;
                        case 2:
                            SetPictureCell(work->mPeelerPicture, 0);
                            break;
                        case 3:
                            SetPictureCell(work->mPeelerPicture, 2);
                            work->mPeelerPicture->mX += 4;
                            break;
                        case 4:
                            SetPictureCell(work->mPeelerPicture, 2);
                            work->mPeelerPicture->mX += 8;
                            break;
                    }
                    onStrip = TRUE;
                    if (work->mDragState == PEEL_DRAG_IDLE) {
                        if (touch->mY <= work->mPictures[i + 1]->mY + gPeelVariant->mRects[i].mHeight -
                                             work->mPeelRemaining[i] + 0x18) {
                            SetYajiState(YAJI_STATE_HIDE2);
                            work->mStripIndex = i;
                            work->mDragState = PEEL_DRAG_HELD;
                        }
                    } else if (work->mStripIndex == i) {
                        peelY = work->mPictures[i + 1]->mY + gPeelVariant->mRects[i].mHeight - work->mPeelRemaining[i];
                        peelY += 0x18;
                        if (touch->mY > peelY) {
                            work->mPeelRemaining[i] -= touch->mY - peelY;
                            work->mPeelRemaining[i] &= ~1;
                            if (work->mPeelRemaining[i] < 0) {
                                work->mPeelRemaining[i] = 0;
                            }
                            SetImagePictureRect(work->mPictures[i + 1], gPeelVariant->mRects[i].mLeft,
                                                gPeelVariant->mRects[i].mTop, gPeelVariant->mRects[i].mWidth,
                                                gPeelVariant->mRects[i].mHeight - work->mPeelRemaining[i]);
                            work->mPictures[i + 1]->mAlpha = 0x1f;
                            if (work->mDragState == PEEL_DRAG_HELD) {
                                PlaySoundEffect(0x69);
                                work->mDragState = PEEL_DRAG_PEELING;
                            }
                        } else {
                            StopSound(0x69);
                            work->mDragState = PEEL_DRAG_HELD;
                        }
                    } else {
                        StopSound(0x69);
                        work->mDragState = PEEL_DRAG_IDLE;
                    }
                    break;
                }
            }
        }
        if (onStrip == FALSE) {
            work->mPeelerPicture->mX = touch->mX;
            work->mPeelerPicture->mY = touch->mY;
            work->mPeelerPicture->mAlpha = 0x1f;
            SetPictureCell(work->mPeelerPicture, 0);
            if (work->mDragState != PEEL_DRAG_IDLE) {
                StopSound(0x69);
                work->mDragState = PEEL_DRAG_IDLE;
            }
        }
    } else {
        if (work->mAnimPlaying == FALSE) {
            SetYajiState(YAJI_STATE_BLINK_LATER);
        }
        work->mPeelerPicture->mAlpha = 0;
        if (work->mDragState != PEEL_DRAG_IDLE) {
            StopSound(0x69);
            work->mDragState = PEEL_DRAG_IDLE;
        }
    }
    if (doneCount == 5) {
        if (work->mPassCount < 3) {
            for (strip = 0; strip < 5; strip++) {
                work->mPeelRemaining[strip] = gPeelVariant->mRects[strip].mHeight;
                work->mPictures[strip + 1]->mAlpha = 0;
            }
            SetPictureAnim(work->mPictures[0], work->mPassCount);
            work->mPassCount++;
        } else {
            for (strip = 0; strip < 5; strip++) {
                work->mPeelRemaining[strip] = gPeelVariant->mRects[strip].mHeight;
                work->mPictures[strip + 1]->mAlpha = 0;
            }
            work->mPassCount = 0;
            work->mDragState = PEEL_DRAG_IDLE;
            work->mPeelerPicture->mAlpha = 0;
            FreePictureAnim(work->mPictures[0]);
            SetPictureCell(work->mPictures[0], 0xa);
            work->mUpdateCallback = AdvancePeelSlideOut;
        }
        work->mAnimPlaying = TRUE;
    }
    if (GetClockState() != CLOCK_TIME_UP) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mPeelerPicture->mAlpha = 0;
    work->mUpdateCallback = PeelWaitEnd;
}

void AdvancePeelSlideOut(void) {
    struct Unk0205e5ccY *work;
    s32 frames;
    const struct Unk0207c53c *sinTable;
    s32 scaledX;
    s32 yFrames;
    s32 scaledY;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    if (frames <= 0x1e) {
        sinTable = data_0207c53c;
        scaledX = sinTable->mUnk_00[((frames << 0xe) / 0x1e >> 4 << 1) + 1] << 8;
        work->mFoodPicture->mX = scaledX / 0x1000 - 0x80;
        yFrames = work->mStateFrames;
        scaledY = -sinTable[(yFrames << 0xf) / 0x1e >> 4].mUnk_00[0] << 6;
        work->mFoodPicture->mY = scaledY / 0x1000 + 0x60;
        return;
    }
    work->mStateFrames = 0;
    IncrementPieceCounter();
    work->mPeeledCount = work->mPeeledCount + 1;
    if (work->mPeeledCount < work->mFoodCount || GetCooking()->mCookMode == 4) {
        work->mUpdateCallback = AdvancePeelSlideIn;
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = PeelWaitEnd;
}
