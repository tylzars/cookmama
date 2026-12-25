#include "main/code_02066cf4.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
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
#include "main/code_02055e74.h"
#include "main/code_02056b40.h"
#include "main/code_02066014.h"
#include "main/code_02067940.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles gSauteTossSp00Files[1];

void (*gRollMeatballStateFuncs[2])() = {AdvanceRollMeatballRoll, AdvanceRollMeatballSlideOut};
void (*gRollMeatballNextScene)();
struct PictureFiles gRollMeatballSp00Files;
struct PictureFiles gRollMeatballSp10Files[1];
struct PictureFiles gRollMeatballKsp01Files[1];
struct PictureFiles gRollMeatballFontFiles[1];

void SauteTossCreateFadePicture(void) {
    struct SauteTossAddWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gSauteTossSp00Files, 0, 1, 0);
    work->mPicture->mX = 0x80;
    work->mPicture->mY = 0x48;
    work->mPicture->mPriority = 0x14;
    work->mPicture->mAlpha = 0x10;
}

void AdvanceSauteTossFadeOut(void) {
    struct SauteTossAddWork *work;
    s32 frames;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mIndex == 0) {
        if (work->mStateFrames == 0x1e) {
            work->mStateFrames = 0;
            work->mIndex = 1;
        }
        return;
    }
    frames = work->mStateFrames;
    work->mPicture->mAlpha = 0x10 - (frames << 4) / 0x1e;
    if (work->mStateFrames != 0x1e) {
        return;
    }
    FreePictureAndClearPointer(&work->mPicture);
    work->mRemoveRequested = TRUE;
}

void RollMeatballInit(void) {
    struct Unk0202f834Z *task;
    struct CookingState *cooking;

    task = GetCurrentTask();
    cooking = GetCooking();
    gRollMeatballNextScene = NULL;
    if (cooking->mCookMode == 4) {
        cooking->mStage.mStageCount = 0x14;
    }
    RollMeatballLoadScreen();
    RollMeatballLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(RollMeatballStart, 0x10);
    task->mUpdateCallback = RollMeatballUpdate;
    task->mExitCallback = RollMeatballExit;
    SetDisplaysOn(1);
}

void RollMeatballUpdate(void) {
    struct Unk0202f834Z *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gRollMeatballNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gRollMeatballNextScene = NULL;
    }
}

void RollMeatballExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    RollMeatballRelease();
}

s32 RollMeatballLoadScreen(void) {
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
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 9, 0, 0);
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void RollMeatballLoad(void) {
    struct PictureFileNames names[3] = {
        {{0, 0, "data/yama/sp/MG048_sp00.NCBR", "data/yama/sp/MG048_sp00.NCER", 0, "data/yama/sp/MG048_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG048_sp10.NCBR", "data/yama/sp/MG048_sp10.NCER", 0, "data/yama/sp/MG048_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", 0, "data/com/obj/MG_a_ksp01.NCLR"}},
    };

    LoadPictureFiles(&names[0], &gRollMeatballSp00Files);
    LoadPictureFiles(&names[1], gRollMeatballSp10Files);
    LoadPictureFiles(&names[2], gRollMeatballKsp01Files);
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(FONT_SCREEN_SUB, gRollMeatballFontFiles);
}

void RollMeatballRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gRollMeatballSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 4);
}

void RollMeatballStart(void) {
    struct RollMeatballWork *work;
    s32 i;
    struct RollMeatballPieceWork *piece;

    work = GetCurrentTask();
    PrintStepTitle(gRollMeatballFontFiles);
    AddTask(InitClock, 0x15);
    if (GetCooking()->mCookMode == 4) {
        SetClockFrameCount(0xe10);
    } else {
        SetClockFrameCount(0x708);
    }
    ShowPieceCounter(0x30, 0xa);
    RollMeatballCreatePictures();
    for (i = 0; i < 0xa; i++) {
        piece = (struct RollMeatballPieceWork *) AddTask(RollMeatballPieceInit, 0x11);
        piece->mWork = work;
        piece->mIndex = i;
    }
    work->mUpdateCallback = RollMeatballWaitStart;
}

void RollMeatballCreatePictures(void) {
    struct RollMeatballWork *work;
    struct Picture *bowlPicture;

    work = GetCurrentTask();
    work->mHandPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRollMeatballSp00Files, 0, -1, 0);
    work->mHandPicture->mX = 0x40;
    work->mHandPicture->mY = 0x68;
    work->mHandPicture->mPriority = 0x1e;
    work->mBallPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRollMeatballSp10Files, 3, -1, PICTURE_ROTATED);
    work->mBallPicture->mX = 0x40;
    work->mBallPicture->mY = 0x62;
    work->mBallPicture->mPriority = 0x17;
    work->mBallPicture->mAlpha = 0;
    bowlPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRollMeatballKsp01Files, 0, -1, 0);
    bowlPicture->mX = 0xb8;
    bowlPicture->mY = 0x60;
    bowlPicture->mPriority = 0x28;
}

void RollMeatballWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    ShowYajiAnim0(0xb8, 0x60);
    *updateCallback = RollMeatballPlay;
}

void RollMeatballPlay(void) {
    struct RollMeatballWork *work;

    work = GetCurrentTask();
    gRollMeatballStateFuncs[work->mState]();
    if (GetClockState() != CLOCK_TIME_UP || work->mState != 0) {
        if (GetCooking()->mCookMode == 4) {
            return;
        }
        if (work->mDoneCount != 0xa) {
            return;
        }
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = RollMeatballWaitEnd;
}

void RollMeatballWaitEnd(void) {
    struct RollMeatballWork *work;
    struct CookingState *cooking;
    s32 doneCount;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mStateFrames == 0) {
        if (cooking->mCookMode == 4) {
            cooking->mStage.mPoints = work->mDoneCount;
            cooking->mStage.mOutcome = 2;
            RecordStepResult(0);
        } else {
            doneCount = work->mDoneCount;
            if (doneCount == 0xa) {
                RecordStepResult(0);
            } else if (doneCount >= 8) {
                RecordStepResult(1);
            } else {
                RecordStepResult(2);
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == 3) {
        gRollMeatballNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void AdvanceRollMeatballRoll(void) {
    struct RollMeatballWork *work;
    struct TouchState *touch;
    s32 middleDx;
    s32 middleDy;
    s32 prevAngle;
    s32 angle;
    s32 turn;
    s32 turned;
    struct Picture *ball;
    s32 ballAngle;

    work = GetCurrentTask();
    if (work->mPieceHandle == 0) {
        return;
    }
    touch = GetTouch();
    if (touch->mTouch == 1) {
        middleDx = 0x40 - touch->mX;
        middleDy = 0x68 - touch->mY;
        if (middleDx * middleDx + middleDy * middleDy <= 0x1000) {
            SetYajiState(YAJI_STATE_HIDE2);
            angle = FX_Atan2Idx(middleDy, middleDx);
            prevAngle = work->mPrevAngle;
            if (prevAngle != 0) {
                turn = angle - prevAngle;
                if (turn > 0x8000) {
                    PlaySoundEffect(0x1e);
                    work->mAngleSum = work->mAngleSum + (turn - 0x10000);
                } else if (turn >= -0x8000) {
                    work->mAngleSum = work->mAngleSum + turn;
                } else {
                    PlaySoundEffect(0x1e);
                    work->mAngleSum = work->mAngleSum + (turn + 0x10000);
                }
            }
            turned = work->mAngleSum;
            if (turned < 0) {
                turned = -turned;
            }
            if (turned > 0xe000) {
                work->mAngleSum = 0;
                work->mPrevAngle = work->mAngleSum;
                work->mBallPicture->mX = 0x40;
                work->mBallPicture->mY = 0x62;
                work->mBallPicture->mAngle = 0;
                ball = work->mBallPicture;
                SetPictureCell(ball, ball->mImageIndex + 1);
                work->mTurnCount = work->mTurnCount + 1;
                if (work->mTurnCount == 3) {
                    work->mTurnCount = 0;
                    work->mState = 1;
                }
                return;
            }
            work->mPrevAngle = angle;
            ballAngle = work->mAngleSum;
            if (ballAngle < 0) {
                ballAngle += 0x1001b;
            }
            work->mBallPicture->mX = ((s16 *) data_0207c53c)[ballAngle >> 4 << 1] * 6 / 0x1000 + 0x40;
            work->mBallPicture->mY = -((s16 *) data_0207c53c)[(ballAngle >> 4 << 1) + 1] * 6 / 0x1000 + 0x68;
            if (ballAngle < 0) {
                ballAngle += 0x1001b;
            }
            work->mBallPicture->mAngle = ballAngle;
            return;
        }
        work->mPrevAngle = 0;
        return;
    }
    SetYajiState(YAJI_STATE_BLINK_LATER);
    work->mPrevAngle = 0;
}

void AdvanceRollMeatballSlideOut(void) {
    struct RollMeatballWork *work;
    s32 frames;
    s32 slideFrames;
    struct Picture *hand;
    s32 offset;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    if (frames < 0x14) {
        return;
    }
    slideFrames = frames - 0x14;
    if (slideFrames <= 0x3c) {
        if (slideFrames == 0x1e) {
            IncrementPieceCounter();
            work->mBallPicture->mX = 0x40;
            work->mBallPicture->mY = 0x62;
            work->mBallPicture->mAlpha = 0;
            SetPictureCell(work->mBallPicture, 3);
        }
        hand = work->mHandPicture;
        offset = (hand->mWidth + 8) * data_0207c53c[(slideFrames << 0xf) / 0x3c >> 4].mUnk_00[0];
        hand->mX = 0x40 - offset / 0x1000;
        work->mBallPicture->mX = work->mHandPicture->mX;
        return;
    }
    work->mDoneCount = work->mDoneCount + 1;
    work->mState = 0;
    work->mStateFrames = work->mState;
    work->mPieceHandle = work->mStateFrames;
    if (GetCooking()->mCookMode != 4 && work->mDoneCount >= 0xa) {
        return;
    }
    ShowYajiAnim0(0xb8, 0x60);
}

void RollMeatballPieceInit(void) {
    struct RollMeatballPieceWork *work;
    s32 index;
    s32 radius;
    s32 spot;
    s32 spotCount;
    struct RandomState *random;
    s32 offsetX;
    s32 offsetY;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRollMeatballSp10Files, 0, -1, 0);
    work->mSecondPicture = CreatePicture(PICTURE_KIND_3D_CELL, gRollMeatballSp10Files, 1, -1, 0);
    index = work->mIndex;
    if (index == 0) {
        spot = 0;
        radius = 0;
        spotCount = 0x14;
    } else {
        spot = index - 1;
        spotCount = 9;
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        radius = (u16) (((random->mValue >> 0x10) * 8) >> 0x10) + 0x10;
    }
    offsetX = radius * ((s16 *) data_0207c53c)[(u16) ((spot << 0x10) / spotCount) >> 4 << 1];
    work->mPicture->mX = offsetX / 0x1000 + 0xb8;
    offsetY = radius * ((s16 *) data_0207c53c)[((u16) ((spot << 0x10) / spotCount) >> 4 << 1) + 1];
    work->mPicture->mY = offsetY / 0x1000 + 0x60;
    work->mPicture->mPriority = 0x17;
    work->mSecondPicture->mX = work->mPicture->mX;
    work->mSecondPicture->mY = work->mPicture->mY;
    work->mSecondPicture->mPriority = 0x18;
    work->mUpdateCallback = AdvanceRollMeatballPiece;
}

void AdvanceRollMeatballPiece(void) {
    struct RollMeatballPieceWork *work;

    work = GetCurrentTask();
    if (GetClockState() == CLOCK_STOPPED) {
        return;
    }
    if (work->mWork->mPieceHandle != 0) {
        return;
    }
    if (IsPicturePressed(work->mPicture, 0) == 0) {
        return;
    }
    PlaySoundEffect(0xb);
    work->mWork->mPieceHandle = work->mIndex + 1;
    ShowYaji(0x40, 0x68, 4, -1);
    work->mWork->mBallPicture->mAlpha = 0x1f;
    if (GetCooking()->mCookMode == 4) {
        return;
    }
    work->mPicture->mAlpha = 0;
    work->mSecondPicture->mAlpha = 0;
    work->mUpdateCallback = NopRollMeatballPiece;
}

void NopRollMeatballPiece(void) {
    GetCurrentTask();
}

void SpringRollInit(void) {
    struct Unk0202f834Z *task;

    task = GetCurrentTask();
    gSpringRollNextScene = NULL;
    SpringRollLoadScreen();
    SpringRollLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(SpringRollStart, 0x10);
    task->mUpdateCallback = SpringRollUpdate;
    task->mExitCallback = SpringRollExit;
    SetDisplaysOn(1);
}

void SpringRollUpdate(void) {
    struct Unk0202f834Z *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gSpringRollNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gSpringRollNextScene = NULL;
    }
}

void SpringRollExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    SpringRollRelease();
}
