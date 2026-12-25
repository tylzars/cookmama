#include "main/code_0205febc.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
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
#include "main/code_02037b8c.h"
#include "main/code_020590d4.h"
#include "main/code_0205e5cc.h"
#include "main/code_0205f254.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void (*gRemoveFoamNextScene)();
struct PictureFiles gRemoveFoamSp00Files;

s32 gRemoveFoamSpawnFrameCounts[5] = {0x32, 0x28, 0x1e, 0x14, 0xf};
struct PictureFiles gCharcoalGrillFontFiles;

void RemoveFoamPieceInit(void) {
    struct RemoveFoamPieceWork *work;
    struct RandomState *state;
    s32 scaledX;
    s32 scaledY;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRemoveFoamSp00Files, 0, 0, PICTURE_ROTATED);
    state = GetRandomState();
    state->mValue = state->mMultiplier * state->mValue + state->mIncrement;
    work->mAngle = (u16) ((u32) ((state->mValue >> 0x10) * 0x8000) >> 0x10) * 2;
    scaledX = -data_0207c53c[work->mAngle >> 4].mUnk_00[0] * 0x28;
    work->mPicture->mX = scaledX / 0x1000 + 0x80;
    scaledY = data_0207c53c->mUnk_00[(work->mAngle >> 4) * 2 + 1] * 0x28;
    work->mPicture->mY = scaledY / 0x1000 + 0x60;
    work->mPicture->mPriority = 6;
    work->mPicture->mAngle = work->mAngle;
    SetPictureAnimSpeed(work->mPicture, 0x400);
    work->mUpdateCallback = AdvanceRemoveFoamDrift;
}

void AdvanceRemoveFoamDrift(void) {
    struct RemoveFoamPieceWork *work;
    s32 frames;
    s32 radius;
    s32 scaledX;
    s32 scaledY;

    work = GetCurrentTask();
    work->mStateFrames++;
    frames = work->mStateFrames;
    if (frames <= 0x3c) {
        radius = frames * 0x12 / 0x3c + 0x28;
        scaledX = radius * -data_0207c53c[work->mAngle >> 4].mUnk_00[0];
        work->mPicture->mX = scaledX / 0x1000 + 0x80;
        scaledY = radius * data_0207c53c->mUnk_00[(work->mAngle >> 4) * 2 + 1];
        work->mPicture->mY = scaledY / 0x1000 + 0x60;
        return;
    }
    work->mWork->mFoamCount++;
    SetPictureAnim(work->mPicture, 1);
    SetPictureAnimSpeed(work->mPicture, 0x400);
    work->mAngle = 0;
    work->mStateFrames = work->mAngle;
    work->mUpdateCallback = AdvanceRemoveFoamCircle;
}

void AdvanceRemoveFoamCircle(void) {
    struct RemoveFoamPieceWork *work;
    struct TouchState *touch;
    struct Picture *picture;
    s32 deltaX;
    s32 deltaY;
    s32 touchAngle;
    s32 turn;
    s32 turned;
    struct RemoveFoamWork *foamWork;
    struct RemoveFoamWork *countWork;

    work = GetCurrentTask();
    touch = GetTouch();
    if (work->mWork->mStroking == 0) {
        work->mHasPrevAngle = FALSE;
        work->mAngle = 0;
        return;
    }
    picture = work->mPicture;
    deltaX = picture->mX - touch->mX;
    deltaY = picture->mY - touch->mY;
    if (deltaX * deltaX + deltaY * deltaY > 0x10) {
        touchAngle = FX_Atan2Idx(deltaY, deltaX);
        if (work->mHasPrevAngle == FALSE) {
            work->mHasPrevAngle = TRUE;
        } else {
            turn = touchAngle - work->mPrevAngle;
            if (turn > 0x8000) {
                work->mAngle = work->mAngle + (turn - 0x10000);
            } else if (turn < -0x8000) {
                work->mAngle = work->mAngle + (turn + 0x10000);
            } else {
                work->mAngle = work->mAngle + turn;
            }
        }
        turned = work->mAngle;
        if (turned < 0) {
            turned = -turned;
        }
        if (turned > 0xe000) {
            PlaySoundEffect(0x6d);
            foamWork = work->mWork;
            foamWork->mFoamCount = foamWork->mFoamCount - 1;
            countWork = work->mWork;
            countWork->mRemovedCount = countWork->mRemovedCount + 1;
            work->mUpdateCallback = AdvanceRemoveFoamFade;
        }
        work->mPrevAngle = touchAngle;
        return;
    }
    work->mHasPrevAngle = FALSE;
    work->mAngle = 0;
}

void AdvanceRemoveFoamFade(void) {
    struct RemoveFoamPieceWork *work;
    s32 frames;
    s32 faded;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    if (frames <= 0x1e) {
        faded = frames * 0x1f;
        work->mPicture->mAlpha = 0x1f - faded / 0x1e;
        return;
    }
    FreePictureAndClearPointer(&work->mPicture);
    work->mRemoveRequested = TRUE;
}

void RemoveFoamWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    PlaySoundEffect(0x2d);
    ShowYajiAnim8(0x80, 0x60);
    *updateCallback = RemoveFoamPlay;
}

void RemoveFoamPlay(void) {
    struct RemoveFoamWork *work;
    BOOL isSpawnDue;
    struct TouchPoint *pressed;
    struct TouchState *touch;
    s32 touchY;
    s32 trailY;
    s32 touchX;
    s32 trailX;
    s32 distance;
    s32 distanceSquared;
    s32 deltaY;
    s32 deltaX;
    s32 cosine;
    s32 sine;
    s32 sineIndex;
    s32 startX;
    s32 startY;
    s32 touchAngle;
    s32 stepX;
    s32 stepY;
    s32 *trailCount;

    work = GetCurrentTask();
    isSpawnDue = FALSE;
    work->mSpinPicture->mAngle += 0x24;
    if (work->mStroking == 0) {
        pressed = GetPressedTouch();
        if (GetPressedTouch()->mPressed == 1) {
            SetYajiState(YAJI_STATE_HIDE6);
            FreePicturesWithFlags(0x1000);
            work->mTrailX = pressed->mX;
            work->mTrailY = pressed->mY;
            RemoveFoamAddTrailPicture();
            work->mTrailCount = 1;
            work->mReleasedFrames = 0;
            work->mStroking++;
            PlaySoundEffect(0x1c);
        } else if (work->mTrailCount != 0) {
            work->mReleasedFrames++;
            if (work->mReleasedFrames > 0x3c) {
                FreePicturesWithFlags(0x1000);
                work->mTrailCount = 0;
                work->mReleasedFrames = 0;
            }
        }
    } else {
        touch = GetTouch();
        if (touch->mTouch == 1) {
            touchY = touch->mY;
            trailY = work->mTrailY;
            if (trailY < touchY + 2 && trailY > touchY - 2) {
                touchX = touch->mX;
                trailX = work->mTrailX;
                if (trailX >= touchX + 2 || trailX <= touchX - 2) {
                    goto l76;
                }
            } else {
            l76:;
                deltaY = touchY - trailY;
                deltaX = touch->mX - work->mTrailX;
                distanceSquared = deltaX * deltaX + deltaY * deltaY;
                touchAngle = FX_Atan2Idx(deltaY, deltaX);
                startX = work->mTrailX;
                startY = work->mTrailY;
                distance = 0;
                if (distanceSquared > 0) {
                    sineIndex = touchAngle >> 4 << 1;
                    cosine = data_0207c53c->mUnk_00[sineIndex + 1];
                    sine = data_0207c53c->mUnk_00[sineIndex];
                    trailCount = &work->mTrailCount;
                    do {
                        stepX = (s32) (u32) distance * cosine;
                        stepY = (s32) (u32) distance * sine;
                        work->mTrailX = startX + stepX / 0x1000;
                        work->mTrailY = startY + stepY / 0x1000;
                        RemoveFoamAddTrailPicture();
                        (*trailCount)++;
                        if (work->mTrailCount > 0x80) {
                            work->mStroking = 0;
                            break;
                        }
                        distance += 2;
                    } while (distanceSquared > distance * distance);
                }
                work->mTrailX = touch->mX;
                work->mTrailY = touch->mY;
            }
        } else {
            work->mStroking = 0;
        }
        if (work->mStroking == 0) {
            StopSound(0x1c);
        }
    }
    if (work->mFoamCount < 0xa && GetClockFrames() < 0x654) {
        work->mSpawnFrames++;
        if (GetCooking()->mCookMode == 4) {
            if (work->mSpawnFrames == gRemoveFoamSpawnFrameCounts[GetCooking()->mStage.mStageIndex]) {
                isSpawnDue = TRUE;
            }
        } else if (work->mSpawnFrames == 0x3c) {
            isSpawnDue = TRUE;
        }
        if (isSpawnDue == TRUE) {
            work->mSpawnFrames = 0;
            ((struct RemoveFoamPieceWork *) AddTask(RemoveFoamPieceInit, 0x11))->mWork = work;
        }
    }
    if (GetClockState() != CLOCK_TIME_UP && work->mFoamCount < 0xa) {
        return;
    }
    FreePicturesWithFlags(0x1000);
    work->mSpawnFrames = 0;
    if (work->mFoamCount >= 0xa) {
        PlaySoundEffect(0x2f);
        SetPictureAnim(work->mFrontPicture, 2);
        work->mFrontPicture->mPriority = 2;
    }
    SetClockState(CLOCK_STOPPED);
    StopSound(0x1c);
    work->mUpdateCallback = RemoveFoamWaitEnd;
}

void RemoveFoamWaitEnd(void) {
    struct RemoveFoamWork *work;
    struct CookingState *cooking;
    s32 foamCount;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mSpawnFrames == 0) {
        if (cooking->mCookMode == 4) {
            if (work->mFoamCount == 0) {
                if (cooking->mStage.mStageIndex == cooking->mStage.mStageCount - 1) {
                    cooking->mStage.mOutcome = 2;
                }
                RecordStepResult(0);
            } else {
                cooking->mStage.mOutcome = 1;
                RecordStepResult(2);
            }
        } else {
            foamCount = work->mFoamCount;
            if (foamCount >= 0xa) {
                RecordStepResult(2);
            } else if (foamCount == 0) {
                RecordStepResult(0);
            } else if (foamCount <= 3) {
                RecordStepResult(1);
            } else {
                RecordStepResult(2);
            }
        }
    }
    work->mSpawnFrames = work->mSpawnFrames + 1;
    if (GetStepStatus() == 3) {
        gRemoveFoamNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void RemoveFoamAddTrailPicture(void) {
    struct RemoveFoamWork *work;
    struct Picture *picture;

    work = GetCurrentTask();
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gRemoveFoamSp00Files, 0, -1, 0x1000);
    picture->mX = work->mTrailX;
    picture->mY = work->mTrailY;
}

void CharcoalGrillInit(void) {
    struct Unk0202f834Z *task;
    struct CookingState *cooking;
    s32 variant;

    task = GetCurrentTask();
    cooking = GetCooking();
    gCharcoalGrillNextScene = NULL;
    if (cooking->mCookMode == 4) {
        cooking->mStage.mStageCount = 0x28;
        gCharcoalGrillVariant = 0;
    } else {
        variant = cooking->mUnk_14;
        gCharcoalGrillVariant = variant;
        if (variant >= 2) {
            gCharcoalGrillVariant = 0;
        }
    }
    CharcoalGrillLoadScreen();
    CharcoalGrillLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(CharcoalGrillStart, 0x10);
    task->mUpdateCallback = CharcoalGrillUpdate;
    task->mExitCallback = CharcoalGrillExit;
    SetDisplaysOn(1);
}

void CharcoalGrillUpdate(void) {
    struct Unk0202f834Z *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gCharcoalGrillNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gCharcoalGrillNextScene = NULL;
    }
}

void CharcoalGrillExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    CharcoalGrillRelease();
}

s32 CharcoalGrillLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/yama/bg/MG_bg30_b00.NCGR", "data/yama/bg/MG_bg30_b00.NCLR", "data/yama/bg/MG_bg30_b00.NSCR"},
        0,
        0,
        1,
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&background, NULL);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0xc, 0, 0);
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void CharcoalGrillLoad(void) {
    struct PictureFileNames names[3] = {
        {{0, 0, "data/yama/sp/MG030_sp00.NCBR", "data/yama/sp/MG030_sp00.NCER", "data/yama/sp/MG030_sp00.NANR",
          "data/yama/sp/MG030_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG030_sp01.NCBR", "data/yama/sp/MG030_sp01.NCER", "data/yama/sp/MG030_sp01.NANR",
          "data/yama/sp/MG030_sp01.NCLR"}},
        {{0, 0, "data/yama/sp/MG030_sp10.NCBR", "data/yama/sp/MG030_sp10.NCER", NULL, "data/yama/sp/MG030_sp10.NCLR"}},
    };

    names[2].mSource.mNcbrName[0x16] = gCharcoalGrillVariant + 0x30;
    names[2].mSource.mCellsName[0x16] = gCharcoalGrillVariant + 0x30;
    names[2].mSource.mPaletteName[0x16] = gCharcoalGrillVariant + 0x30;
    LoadPictureFiles(&names[0], &gCharcoalGrillSp00Files);
    LoadPictureFiles(&names[1], &gCharcoalGrillSp01Files);
    LoadPictureFiles(&names[2], &gCharcoalGrillSp10Files);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gCharcoalGrillFontFiles);
}

void CharcoalGrillRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gCharcoalGrillSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void CharcoalGrillStart(void) {
    struct CharcoalGrillWork *work;
    s32 i;
    struct RandomState *state;

    work = GetCurrentTask();
    PrintStepTitle(&gCharcoalGrillFontFiles);
    AddTask(InitClock, 0x15);
    if (GetCooking()->mCookMode == 4) {
        SetClockFrameCount(0xe10);
    } else {
        SetClockFrameCount(0x960);
    }
    if (gCharcoalGrillVariant == 1) {
        work->mFoodCount = 0xa;
    } else {
        work->mFoodCount = 0x14;
    }
    ShowPieceCounter(0x1e, work->mFoodCount);
    CharcoalGrillCreatePictures();
    for (i = 0; i < 4; i++) {
        state = GetRandomState();
        state->mValue = state->mMultiplier * state->mValue + state->mIncrement;
        work->mFireLevels[i] = (u16) ((u32) ((state->mValue >> 0x10) * 0x12c) >> 0x10);
    }
    work->mHighestFireIndex = 0;
    for (i = 1; i < 4; i++) {
        if (work->mFireLevels[work->mHighestFireIndex] < work->mFireLevels[i]) {
            work->mHighestFireIndex = i;
        }
    }
    work->mUpdateCallback = CharcoalGrillWaitStart;
}
