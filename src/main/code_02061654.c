#include "main/code_02061654.h"
#include "code_020015b0.h"
#include "code_02003d08.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201c078.h"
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
#include "main/code_02053080.h"
#include "main/code_020552c0.h"
#include "main/code_02055e74.h"
#include "main/code_02060ab8.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void (*gWeighMeatNextScene)();
struct PictureFiles gWeighMeatSp00Files;

char gWeighMeatText[64];
struct PictureFiles gWeighMeatSp10Files[1];
struct PictureFiles gWeighMeatKsp02Files[1];
struct PictureFiles gWeighMeatFontFiles[1];

void WeighMeatInit(void) {
    struct Unk0202f834Z *task;
    struct CookingState *cooking;

    task = GetCurrentTask();
    cooking = GetCooking();
    gWeighMeatNextScene = NULL;
    if (cooking->mCookMode == 4) {
        cooking->mStage.mStageCount = 3;
    }
    WeighMeatLoadScreen();
    WeighMeatLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(WeighMeatStart, 0x10);
    task->mUpdateCallback = WeighMeatUpdate;
    task->mExitCallback = WeighMeatExit;
    SetDisplaysOn(1);
}

void WeighMeatUpdate(void) {
    struct Unk0202f834Z *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gWeighMeatNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gWeighMeatNextScene = NULL;
    }
}

void WeighMeatExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    WeighMeatRelease();
}

s32 WeighMeatLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b01a.NSCR"},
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

void WeighMeatLoad(void) {
    struct PictureFileNames names[3] = {
        {{0, 0, "data/yama/sp/MG035_sp00.NCBR", "data/yama/sp/MG035_sp00.NCER", NULL, "data/yama/sp/MG035_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG035_sp10.NCBR", "data/yama/sp/MG035_sp10.NCER", NULL, "data/yama/sp/MG035_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_b_ksp02.NCBR", "data/com/obj/MG_b_ksp02.NCER", NULL, "data/com/obj/MG_b_ksp02.NCLR"}},
    };

    LoadPictureFiles(&names[0], &gWeighMeatSp00Files);
    LoadPictureFiles(&names[1], gWeighMeatSp10Files);
    LoadPictureFiles(&names[2], gWeighMeatKsp02Files);
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(FONT_SCREEN_SUB, gWeighMeatFontFiles);
    InitBubble(gWeighMeatFontFiles);
}

void WeighMeatRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gWeighMeatSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void WeighMeatStart(void) {
    struct WeighMeatWork *work;
    struct CookingState *cooking;
    struct RandomState *state;
    struct RandomState *lowState;
    struct RandomState *highState;
    s32 i;
    struct WeighMeatPieceWork *piece;

    work = GetCurrentTask();
    cooking = GetCooking();
    PrintStepTitle(gWeighMeatFontFiles);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0x708);
    work->mTargetWeight = 0x12c;
    state = GetRandomState();
    state->mValue = state->mMultiplier * state->mValue + state->mIncrement;
    if ((u16) (((state->mValue >> 0x10) * 2) >> 0x10) == 0) {
        lowState = GetRandomState();
        lowState->mValue = lowState->mMultiplier * lowState->mValue + lowState->mIncrement;
        work->mTargetWeight -= (u16) (((lowState->mValue >> 0x10) * 5) >> 0x10) * 0xa;
    } else {
        highState = GetRandomState();
        highState->mValue = highState->mMultiplier * highState->mValue + highState->mIncrement;
        work->mTargetWeight = (u16) (((highState->mValue >> 0x10) * 5) >> 0x10) * 0xa + work->mTargetWeight;
    }
    work->mWeight = 0x258;
    if (cooking->mCookMode == 4) {
        work->mTriesRemaining = 5 - (cooking->mStage.mStageIndex << 1);
    } else {
        work->mTriesRemaining = 5;
    }
    WeighMeatCreatePictures();
    for (i = 0; i < 0x3c; i++) {
        piece = (struct WeighMeatPieceWork *) AddTask(WeighMeatPieceInit, 0x11);
        piece->mWork = work;
        piece->mPieceIndex = i;
    }
    AddTask(WeighMeatDigitInit, 0x12)->mUnk_28 = (s32) work;
    work->mUpdateCallback = WeighMeatWaitStart;
}

void WeighMeatCreatePictures(void) {
    struct WeighMeatWork *work;
    struct Picture *picture;

    work = GetCurrentTask();
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gWeighMeatSp00Files, 2, -1, 0);
    picture->mX = 0x80;
    picture->mY = 0x60;
    picture->mPriority = 0x1e;
    work->mScalePicture = CreatePicture(PICTURE_KIND_3D_CELL, gWeighMeatKsp02Files, 0, -1, 0);
    work->mScalePicture->mX = 0x80;
    work->mScalePicture->mY = 0x48;
    work->mScalePicture->mPriority = 0x1d;
    work->mButtonPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gWeighMeatSp00Files, 0x22, -1, 0);
    work->mButtonPicture->mX = 0x5a;
    work->mButtonPicture->mY = 0x95;
    work->mButtonPicture->mPriority = 0x1d;
}

void WeighMeatWaitStart(void) {
    struct WeighMeatWork *work;

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    if (work->mStateFrames == 0) {
        PlaySoundEffect(0x19);
        work->mStateFrames = 1;
    }
    if (work->mPictureCount < 0x3c) {
        return;
    }
    work->mFlags = WEIGH_MEAT_FLAG_WEIGHING;
    work->mStateFrames = 0;
    work->mPictureCount = work->mStateFrames;
    work->mUpdateCallback = AdvanceWeighMeatShowTarget;
}

void AdvanceWeighMeatShowTarget(void) {
    struct WeighMeatWork *work = GetCurrentTask();
    char *onceTexts[5] = {"Measure$%s grams$", "Measure$%s grams$", "Measure$%s grams$", "Measure$%s grams$",
                          "Measure$%s grams$"};
    char *manyTexts[5] = {"Measure$%s grams$by ", "Measure$%s grams$by ", "Measure$%s grams$by ",
                          "Measure$%s grams$by ", "Measure$%s grams$by "};
    char *timesTexts[5] = {" times.", " times.", " times.", " times.", " times."};

    work->mStateFrames++;
    work->mScalePicture->mY = (data_0207c53c[(work->mStateFrames << 15) / 8 >> 4].mUnk_00[0] << 2) / 0x1000 + 0x48;
    if (work->mStateFrames != 8) {
        return;
    }
    work->mStateFrames = 0;
    SetClockState(CLOCK_RUNNING);
    if (work->mTriesRemaining == 1) {
        OS_SPrintf((char *) gWeighMeatText, onceTexts[GetLanguage()], FormatPaddedNumber(work->mTargetWeight, NUMBER_PAD_NONE));
    } else {
        OS_SPrintf((char *) gWeighMeatText, manyTexts[GetLanguage()], FormatPaddedNumber(work->mTargetWeight, NUMBER_PAD_NONE));
    }
    StrcatWrapper(gWeighMeatText, FormatPaddedNumber(work->mTriesRemaining, NUMBER_PAD_NONE));
    StrcatWrapper(gWeighMeatText, timesTexts[GetLanguage()]);
    ShowBubble(gWeighMeatText);
    work->mUpdateCallback = WeighMeatPlay;
}

void WeighMeatPlay(void) {
    struct WeighMeatWork *work;
    struct TouchPoint *pressed;
    struct TouchState *touch;
    s32 touchY;
    s32 trailY;
    s32 touchX;
    s32 trailX;
    s32 deltaY;
    s32 deltaX;
    s32 distance;
    s32 distanceSquared;
    s32 touchAngle;
    s32 cosine;
    s32 sine;
    s32 sineIndex;
    s32 startX;
    s32 startY;
    s32 stepX;
    s32 stepY;
    s32 yajiCount;

    work = GetCurrentTask();
    pressed = GetPressedTouch();
    if (work->mStroking == FALSE) {
        if (IsPicturePressed(work->mButtonPicture, 0) != 0) {
            PlaySoundEffect(0x60);
            work->mFlags = work->mFlags ^ WEIGH_MEAT_FLAG_WEIGHT_HIDDEN;
        } else if (GetPressedTouch()->mPressed == 1) {
            work->mStateFrames = 0;
            if (work->mPictureCount != 0) {
                work->mPictureCount = 0;
                FreePicturesWithFlags(0x1000);
            }
            work->mTrailX = pressed->mX;
            work->mTrailY = pressed->mY;
            WeighMeatAddTrailPicture();
            PlaySoundEffect(0x1c);
            SetYajiState(YAJI_STATE_HIDE6);
            work->mStroking = TRUE;
            work->mYajiFrames = 2;
        } else if (work->mPictureCount != 0) {
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames == 0x1e) {
                FreePicturesWithFlags(0x1000);
                work->mPictureCount = 0;
                work->mStateFrames = 0;
            }
        } else {
            yajiCount = work->mYajiFrames;
            if (yajiCount == 0) {
                ShowYajiAnim8(0x80, 0x48);
                work->mYajiFrames = 1;
            } else if (yajiCount >= 2 && (work->mYajiFrames = yajiCount + 1) == 0xb4) {
                work->mYajiFrames = 0;
            }
        }
    } else if (work->mStroking == TRUE) {
        touch = GetTouch();
        if (touch->mTouch == 1) {
            touchY = touch->mY;
            trailY = work->mTrailY;
            if (trailY < touchY + 2 && trailY > touchY - 2) {
                touchX = touch->mX;
                trailX = work->mTrailX;
                if (trailX >= touchX + 2 || trailX <= touchX - 2) {
                    goto l103;
                }
            } else {
            l103:;
                deltaY = touchY - trailY;
                deltaX = touch->mX - work->mTrailX;
                distanceSquared = deltaX * deltaX + deltaY * deltaY;
                touchAngle = FX_Atan2Idx(deltaY, deltaX);
                startX = work->mTrailX;
                startY = work->mTrailY;
                distance = 0;
                if (distanceSquared > 0) {
                    sineIndex = touchAngle >> 4 << 1;
                    cosine = ((s16 *) data_0207c53c)[sineIndex + 1];
                    sine = ((s16 *) data_0207c53c)[sineIndex];
                    do {
                        stepX = (s32) (u32) distance * cosine;
                        stepY = (s32) (u32) distance * sine;
                        work->mTrailX = startX + stepX / 0x1000;
                        work->mTrailY = startY + stepY / 0x1000;
                        WeighMeatAddTrailPicture();
                        if (work->mPictureCount > 0x100) {
                            work->mStroking = FALSE;
                            break;
                        }
                        distance += 2;
                    } while (distanceSquared > distance * distance);
                }
                work->mTrailX = touch->mX;
                work->mTrailY = touch->mY;
            }
        } else {
            work->mStroking = FALSE;
        }
        if (work->mStroking == FALSE) {
            StopSound(0x1c);
        }
    }
    if (GetClockState() != CLOCK_TIME_UP && work->mWeight > work->mTargetWeight && work->mTriesRemaining != 0) {
        return;
    }
    FreePicturesWithFlags(0x1000);
    work->mFlags = WEIGH_MEAT_FLAG_WEIGHING;
    work->mStateFrames = 0;
    SetClockState(CLOCK_STOPPED);
    StopSound(0x1c);
    work->mUpdateCallback = WeighMeatWaitEnd;
}

void WeighMeatWaitEnd(void) {
    struct WeighMeatWork *work;
    struct CookingState *cooking;
    s32 miss;
    s32 difference;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mStateFrames == 0) {
        if (cooking->mCookMode == 4) {
            cooking->mStage.mPoints = cooking->mStage.mStageIndex;
            miss = work->mTargetWeight - work->mWeight;
            if (miss < 0) {
                miss = -miss;
            }
            if (miss <= 0x14) {
                if (cooking->mStage.mStageIndex == cooking->mStage.mStageCount - 1) {
                    cooking->mStage.mOutcome = 2;
                }
                if (miss == 0) {
                    RecordStepResult(0);
                } else {
                    RecordStepResult(1);
                }
            } else {
                cooking->mStage.mOutcome = 1;
                RecordStepResult(2);
            }
        } else {
            difference = work->mTargetWeight - work->mWeight;
            if (difference < 0) {
                difference = -difference;
            }
            if (difference == 0) {
                RecordStepResult(0);
            } else if (difference <= 0x14) {
                RecordStepResult(1);
            } else {
                RecordStepResult(2);
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == 3) {
        gWeighMeatNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void WeighMeatPieceInit(void) {
    struct WeighMeatPieceWork *work;
    struct RandomState *state;
    u16 kind;
    s32 firstCell;
    s32 ringIndex;
    s32 ringCount;
    s32 radius;
    s32 scaledX;
    s32 scaledY;

    work = GetCurrentTask();
    state = GetRandomState();
    state->mValue = state->mMultiplier * state->mValue + state->mIncrement;
    kind = ((state->mValue >> 0x10) * 6) >> 0x10;
    firstCell = GetCooking()->mUnk_14 == 0 ? 0 : 0xc;
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gWeighMeatSp10Files, firstCell + kind, -1, 0);
    work->mShadowPicture = CreatePicture(PICTURE_KIND_3D_CELL, gWeighMeatSp10Files, firstCell + 6 + kind, -1, 0);
    ringIndex = work->mPieceIndex;
    if (ringIndex >= 0x28) {
        ringIndex -= 0x28;
        ringCount = 0x14;
        radius = 0x32;
    } else if (ringIndex >= 0x18) {
        ringIndex -= 0x18;
        ringCount = 0x10;
        radius = 0x28;
    } else if (ringIndex >= 0xc) {
        ringIndex -= 0xc;
        ringCount = 0xc;
        radius = 0x1e;
    } else if (ringIndex >= 4) {
        ringCount = 8;
        radius = 0x14;
        ringIndex -= 4;
    } else {
        ringCount = 4;
        radius = 0xa;
    }
    scaledX = radius * ((s16 *) data_0207c53c)[(u16) ((ringIndex << 0x10) / ringCount) >> 4 << 1];
    work->mPicture->mX = scaledX / 0x1000 + 0x80;
    scaledY = radius / 2 * ((s16 *) data_0207c53c)[((u16) ((ringIndex << 0x10) / ringCount) >> 4 << 1) + 1];
    work->mOffsetY = scaledY / 0x1000;
    work->mPicture->mY = work->mOffsetY - 0x3c;
    work->mPicture->mPriority = 0x17;
    work->mShadowPicture->mX = work->mPicture->mX;
    work->mShadowPicture->mY = work->mPicture->mY;
    work->mShadowPicture->mPriority = 0x18;
    work->mUpdateCallback = AdvanceWeighMeatPieceDrop;
}
