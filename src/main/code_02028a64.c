#include "main/code_0202f8e4.h"
#include "main/code_02028a64.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201e4c8.h"
#include "main/code_0201f1a4.h"
#include "main/code_02023e84.h"
#include "main/code_02027b44.h"
#include "main/code_02027fac.h"
#include "main/code_02028818.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"
#include "main/code_0206e6a4.h"

s32 gSingleStepPageTurning;
struct PictureFiles gInfoMenuEntryFiles;
struct PictureFiles gInfoMenuFontFiles;
struct PictureFiles gInfoMenuBubbleFiles;

void (*gInfoMenuSceneFuncs[4])() = {OpeningInit, 0, 0, InitInfoPages};

void AdvanceNoSingleStepsMessage(void) {
    struct NoSingleStepsWork *work;
    s32 state;

    GetCooking();
    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case 0:
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
            *(volatile s32 *) 0x4000018 = 0x1f00000;
            SetupTextParams(0x2d);
            CreateTextFromTable(0x2d, &gInfoMenuFontFiles);
            work->mState = work->mState + 1;
            break;
        case 1:
            if (gInfoMenuState == 4) {
                work->mState = 0x63;
            }
            break;
        case 0x63:
            DeleteTextsOfKind(PICTURE_KIND_MAIN);
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
            *(volatile s32 *) 0x4000018 = 0;
            work->mRemoveRequested = TRUE;
            break;
    }
}

void AdvanceInfoMenuEntry(void) {
    struct CookingState *cooking;
    struct Unk0202907cY *records;
    struct TitlePictureWork *work;
    s32 state;
    s32 stepIndex;
    struct SingleStep *singleStep;
    s32 record;
    s32 goal;
    s32 percent;
    void (*sceneFunc)();
    s32 row;
    struct Picture *anchor;
    struct Picture *anchorCopy;
    s32 waited;

    GetPressedTouch();
    cooking = GetCooking();
    records = &((struct Unk0202907cU *) GetSaveData())->mUnk_ae;
    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case 0:
            if (gInfoMenuMode == 0) {
                work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuEntryFiles, 0x1e, -1, 0);
                stepIndex = GetEntrySingleStepIndex(work);
                work->mUnk_5c = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuEntryFiles, stepIndex + 2, -1, 0);
                if (records[stepIndex].mUnk_01 == 0) {
                    work->mUnk_60 = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuEntryFiles, -1, 0, 0);
                    RandomizePictureAnimTime(work->mUnk_60);
                } else {
                    singleStep = GetSingleStep(stepIndex);
                    record = records[stepIndex].mUnk_02;
                    goal = singleStep->mPointGoal;
                    if ((record >= goal && singleStep->mRecordKind == 0) ||
                        (record >= goal && singleStep->mRecordKind == 1)) {
                        work->mUnk_60 = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuEntryFiles, 0x22, -1, PICTURE_SCALED);
                    } else if (record == 0) {
                        work->mUnk_60 = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuEntryFiles, 0, -1, PICTURE_SCALED);
                        SetPictureAlpha(work->mUnk_60, 0);
                    } else {
                        percent = record * 0x64 / goal;
                        if (percent <= 0x21) {
                            work->mUnk_60 = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuEntryFiles, 0x1f, -1, PICTURE_SCALED);
                        } else if (percent <= 0x42) {
                            work->mUnk_60 = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuEntryFiles, 0x20, -1, PICTURE_SCALED);
                        } else {
                            work->mUnk_60 = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuEntryFiles, 0x21, -1, PICTURE_SCALED);
                        }
                    }
                }
            } else {
                work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuEntryFiles, 7, -1, 0);
                work->mUnk_5c = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuEntryFiles, work->mRow + 1, -1, 0);
                work->mUnk_60 = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuEntryFiles, 0x1f, -1, 0);
                SetPictureAlpha(work->mUnk_60, 0);
            }
            RandomizePictureAnimTime(work->mPicture);
            PlaceInfoMenuEntry(work, 0);
            work->mState = work->mState + 1;
            break;
        case 1:
            if (IsPicturePressed(work->mPicture, gSingleStepPageTurning | (gInfoMenuCloseRequested | gInfoMenuState)) !=
                0) {
                FreePictureAnim(work->mPicture);
                SetPictureCell(work->mPicture, 0);
                if (gInfoMenuMode == 0) {
                    if (gSingleStepTable[work->mRow + (gSingleStepPage << 2)] == 0) {
                        PlaySoundEffect(4);
                        work->mState = 0x58;
                    } else {
                        PlaySoundEffect(2);
                        MemsetWrapper(cooking, 0, 0x180);
                        cooking->mCookMode = 4;
                        cooking->mStepId = gSingleStepTable[work->mRow + (gSingleStepPage << 2)];
                        gInfoMenuPick = INFO_MENU_PICK_SINGLE_STEP;
                        gInfoMenuCloseRequested = TRUE;
                        work->mState = 0xc7;
                        work->mState = 0x62;
                    }
                } else {
                    PlaySoundEffect(2);
                    sceneFunc = gInfoMenuSceneFuncs[work->mRow];
                    if (sceneFunc != NULL) {
                        work->mUnk_80 = sceneFunc;
                        gInfoMenuCloseRequested = TRUE;
                        work->mState = 0xc7;
                    } else {
                        gInfoMenuCloseRequested = TRUE;
                        row = work->mRow;
                        if (row == 2) {
                            gInfoMenuPick = INFO_MENU_PICK_SEND_DEMO;
                        } else if (row == 1) {
                            gInfoMenuPick = INFO_MENU_PICK_INITIALIZE;
                        }
                        work->mState = 0x62;
                    }
                }
            }
            UpdateTitleWobble(work);
            anchor = work->mPicture;
            PlacePicture(work->mUnk_5c, anchor->mX, anchor->mY, 0x26);
            anchorCopy = work->mPicture;
            PlacePicture(work->mUnk_60, anchorCopy->mX, anchorCopy->mY, 0x24);
            if (gInfoMenuState == 4) {
                work->mState = 0x63;
            }
            break;
        case 0x58:
            waited = work->mStateFrames;
            work->mStateFrames = waited + 1;
            if (waited <= 8) {
                return;
            }
            SetPictureAnim(work->mPicture, 0);
            work->mStateFrames = 0;
            break;
        case 0x62:
            if (gInfoMenuState == 4) {
                work->mState = 0x63;
            }
            break;
        case 0x63:
            FreePictureAndClearPointer((&work->mPicture));
            FreePictureAndClearPointer((&work->mUnk_5c));
            FreePictureAndClearPointer((&work->mUnk_60));
            work->mRemoveRequested = TRUE;
            break;
        case 0xc7:
            if (work->mUnk_80 == NULL) {
                return;
            }
            gInfoMenuState = 6;
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > 0x1e) {
                gInfoMenuNextScene = work->mUnk_80;
                work->mUnk_80 = NULL;
            }
            break;
    }
}

void PlaceInfoMenuEntry(struct TitlePictureWork *work, s32 centered) {
    s16 y;

    GetCooking();
    if (centered == 0) {
        y = work->mRow * 0x24 + 0x28;
        PlacePicture(work->mPicture, 0x80, y, 0x28);
        PlacePicture(work->mUnk_5c, 0x80, y, 0x26);
    } else {
        PlacePicture(work->mPicture, 0x80, 0x68, 0x28);
    }
    work->mHomeX = work->mPicture->mX;
    work->mHomeY = work->mPicture->mY;
    SetupInfoMenuWobble(work, centered);
}

void SetupInfoMenuWobble(struct TitlePictureWork *work, s32 centered) {
    struct RandomState *scaleRandom;
    struct RandomState *shrinkRandom;
    struct RandomState *axisRandom;
    struct RandomState *backRandom;
    struct RandomState *pickRandom;
    struct RandomState *swayRandom;
    struct RandomState *centerRandom;

    scaleRandom = GetRandomState();
    scaleRandom->mValue = scaleRandom->mMultiplier * scaleRandom->mValue + scaleRandom->mIncrement;
    work->mScaleAxis = (u16) ((u32) ((scaleRandom->mValue >> 0x10) * 3) >> 0x10);
    work->mScaleAxis = 0;
    shrinkRandom = GetRandomState();
    shrinkRandom->mValue = shrinkRandom->mMultiplier * shrinkRandom->mValue + shrinkRandom->mIncrement;
    work->mShrinking = (u16) ((u32) ((shrinkRandom->mValue >> 0x10) * 2) >> 0x10);
    axisRandom = GetRandomState();
    axisRandom->mValue = axisRandom->mMultiplier * axisRandom->mValue + axisRandom->mIncrement;
    work->mSwayAxis = (u16) ((u32) ((axisRandom->mValue >> 0x10) * 2) >> 0x10);
    backRandom = GetRandomState();
    backRandom->mValue = backRandom->mMultiplier * backRandom->mValue + backRandom->mIncrement;
    work->mSwayBackward = (u16) ((u32) ((backRandom->mValue >> 0x10) * 2) >> 0x10);
    pickRandom = GetRandomState();
    pickRandom->mValue = pickRandom->mMultiplier * pickRandom->mValue + pickRandom->mIncrement;
    if ((u16) ((u32) ((pickRandom->mValue >> 0x10) * 2) >> 0x10) != 0) {
        work->mSwayAxis = -1;
    } else {
        work->mScaleAxis = -1;
    }
    work->mSwayExtent = 2;
    if (centered == 0) {
        if (work->mSide == 0) {
            work->mSwayExtent = 1;
            if (work->mScaleAxis != -1) {
                work->mScaleAxis = -1;
                swayRandom = GetRandomState();
                swayRandom->mValue = swayRandom->mMultiplier * swayRandom->mValue + swayRandom->mIncrement;
                work->mSwayAxis = (u16) ((u32) ((swayRandom->mValue >> 0x10) * 2) >> 0x10);
            }
        }
    } else {
        work->mSwayAxis = -1;
        centerRandom = GetRandomState();
        centerRandom->mValue = centerRandom->mMultiplier * centerRandom->mValue + centerRandom->mIncrement;
        work->mScaleAxis = (u16) ((u32) ((centerRandom->mValue >> 0x10) * 3) >> 0x10);
    }
    work->mUnk_38 = 0;
    work->mScaleTurnCount = work->mUnk_38;
    work->mSwayFrames = 0;
    work->mSwayTurnCount = work->mSwayFrames;
    work->mPicture->mScaleX = 0x1000;
    work->mPicture->mScaleY = 0x1000;
}

void AdvanceInfoMenuPrompt(void) {
    struct PromptWork *work;
    s32 state;
    struct Picture *flatPicture;
    s32 frames;
    struct Picture *growX;
    struct Picture *growY;
    struct Picture *settleX;
    struct Picture *settleY;
    struct Picture *full;
    s32 outFrames;
    struct Picture *swellX;
    struct Picture *swellY;
    struct Picture *shrinkX;
    struct Picture *shrinkY;
    struct Picture *gone;
    s32 menuState;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case 0:
            work->mPicture = CreatePicture(PICTURE_KIND_SUB, &gInfoMenuBubbleFiles, 1, -1, PICTURE_SCALED);
            PlacePicture(work->mPicture, 0x80, 0x60, 2);
            work->mPicture->mScaleY = 0;
            flatPicture = work->mPicture;
            flatPicture->mScaleX = flatPicture->mScaleY;
            work->mState = -1;
            break;
        case -1:
            if (gInfoMenuState != 0) {
                return;
            }
            work->mStateFrames = 0;
            work->mState = 1;
            work->mPrevScreenState = gInfoMenuState;
            work->mPrevSelected = gInfoMenuSelectedRecipe;
            work->mPrevFirstMix = gInfoMenuFirstMixRecipe;
            break;
        case 1:
            work->mStateFrames = work->mStateFrames + 1;
            frames = work->mStateFrames;
            if (frames <= 9) {
                growX = work->mPicture;
                growX->mScaleX = growX->mScaleX + 0x200;
                growY = work->mPicture;
                growY->mScaleY = growY->mScaleX;
                if (work->mStateFrames != 6) {
                    return;
                }
                PrintInfoMenuPrompt();
                return;
            }
            if (frames <= 0xb) {
                settleX = work->mPicture;
                settleX->mScaleX = settleX->mScaleX - 0x100;
                settleY = work->mPicture;
                settleY->mScaleY = settleY->mScaleX;
                return;
            }
            work->mPicture->mScaleY = 0x1000;
            full = work->mPicture;
            full->mScaleX = full->mScaleY;
            work->mStateFrames = 0;
            work->mState = 3;
            break;
        case 2:
            work->mStateFrames = work->mStateFrames + 1;
            outFrames = work->mStateFrames;
            if (outFrames <= 2) {
                swellX = work->mPicture;
                swellX->mScaleX = swellX->mScaleX + 0x100;
                swellY = work->mPicture;
                swellY->mScaleY = swellY->mScaleX;
                return;
            }
            if (outFrames <= 9) {
                shrinkX = work->mPicture;
                shrinkX->mScaleX = shrinkX->mScaleX - 0x200;
                shrinkY = work->mPicture;
                shrinkY->mScaleY = shrinkY->mScaleX;
                if (work->mStateFrames != 4) {
                    return;
                }
                DeleteTextsOfKind(PICTURE_KIND_SUB);
                return;
            }
            work->mPicture->mScaleY = 0;
            gone = work->mPicture;
            gone->mScaleX = gone->mScaleY;
            work->mStateFrames = 0;
            if (work->mPrevScreenState == 3) {
                work->mState = -1;
            } else {
                work->mState = 1;
            }
            break;
        case 3:
            menuState = gInfoMenuState;
            if (work->mPrevScreenState == menuState && work->mPrevSelected == gInfoMenuSelectedRecipe &&
                work->mPrevFirstMix == gInfoMenuFirstMixRecipe) {
                return;
            }
            if (menuState == 0) {
                work->mPrevScreenState = menuState;
                work->mPrevSelected = 0;
                work->mPrevFirstMix = gInfoMenuFirstMixRecipe;
                work->mState = 2;
                return;
            }
            if (menuState == 2) {
                if (work->mPrevSelected == gInfoMenuSelectedRecipe) {
                    return;
                }
                work->mPrevScreenState = menuState;
                work->mPrevSelected = gInfoMenuSelectedRecipe;
                work->mPrevFirstMix = gInfoMenuFirstMixRecipe;
                work->mState = 2;
                return;
            }
            if (menuState != 3) {
                return;
            }
            work->mPrevScreenState = menuState;
            work->mPrevSelected = 0;
            work->mPrevFirstMix = gInfoMenuFirstMixRecipe;
            work->mState = 2;
            break;
        case 0x63:
            FreePictureAndClearPointer((&work->mPicture));
            work->mRemoveRequested = TRUE;
            break;
    }
}
