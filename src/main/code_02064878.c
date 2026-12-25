#include "main/code_02064878.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020517bc.h"
#include "main/code_020590d4.h"
#include "main/code_0205b34c.h"
#include "main/code_02062f34.h"
#include "main/code_02063be0.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles gFoldDumplingFontFiles[1];

void (*gPeelShrimpNextScene)();
s32 gPeelShrimpVariant;
struct PictureFiles gPeelShrimpSp10Files;
struct PictureFiles gPeelShrimpSp00Files;

void PeelShrimpWaitEnd(void) {
    struct PeelShrimpWork *work;
    struct CookingState *cooking;
    s32 roundCount;
    s32 doneCount;
    s32 eightfold;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mStateFrames == 0) {
        if (cooking->mCookMode == 4) {
            cooking->mStage.mPoints = work->mDoneCount;
            cooking->mStage.mOutcome = 2;
            RecordStepResult(0);
        } else {
            roundCount = work->mRoundCount;
            doneCount = work->mDoneCount;
            if (doneCount == roundCount) {
                RecordStepResult(0);
            } else {
                eightfold = roundCount << 3;
                if (doneCount >= eightfold / 0xa) {
                    RecordStepResult(1);
                } else {
                    RecordStepResult(2);
                }
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == 3) {
        gPeelShrimpNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void AdvancePeelShrimpWiggleOff(void) {
    struct PeelShrimpWork *work;
    s32 step;
    struct TouchState *touch;
    s32 angle;
    s32 angleSum;
    s32 turned;
    struct Picture *centerPicture;
    struct Picture *offsetPicture;
    struct Picture *heldPicture;
    s32 fade;

    work = GetCurrentTask();
    touch = GetTouch();
    step = work->mStep;
    if (step == 0) {
        if (IsPictureDown(work->mPictures[1], 0) == 0) {
            return;
        }
        work->mStep = 1;
        work->mPrevAngle = PeelShrimpComputeAngle(touch->mX - 0x80, touch->mY - 0x60);
        work->mPictures[1]->mX = 0x7c;
        work->mGuideTask->mState = 1;
        return;
    }
    if (step == 1) {
        if (touch->mTouch == 1) {
            angle = PeelShrimpComputeAngle(touch->mX - 0x80, touch->mY - 0x60);
            work->mPictures[1]->mAngle = angle;
            angleSum = work->mAngleSum;
            turned = work->mPrevAngle - angle;
            if (turned < 0) {
                turned = -turned;
            }
            work->mAngleSum = angleSum + turned;
            if (turned > 0x1999) {
                PlaySoundEffect(0x71);
            }
            if (work->mAngleSum >= 0xa0000) {
                work->mAngleSum = 0;
                work->mPictures[1]->mAngle = 0;
                work->mStep = 2;
                PlaySoundEffect(0x72);
                if (gPeelShrimpVariant == 1) {
                    SetPictureCell(work->mPictures[1], 3);
                    SetPictureCell(work->mPictures[0], 2);
                    centerPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelShrimpSp10Files, 0, 0, PICTURE_FREE_AT_END);
                    centerPicture->mX = 0x80;
                    centerPicture->mY = 0x60;
                } else {
                    offsetPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelShrimpSp10Files, 0, 0, PICTURE_FREE_AT_END);
                    offsetPicture->mX = 0x78;
                    offsetPicture->mY = 0x60;
                }
            }
            work->mPrevAngle = angle;
            return;
        }
        work->mPictures[1]->mX = 0x80;
        work->mPictures[1]->mAngle = 0;
        work->mStep = 0;
        work->mGuideTask->mState = 3;
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    heldPicture = work->mPictures[1];
    heldPicture->mX = heldPicture->mX - 2;
    fade = work->mStateFrames * 0x1f;
    work->mPictures[1]->mAlpha = 0x1f - fade / 0x20;
    if (work->mStateFrames != 0x20) {
        return;
    }
    work->mStep = 0;
    work->mStateFrames = 0;
    if (gPeelShrimpVariant != 0) {
        work->mState = 5;
        return;
    }
    work->mState = work->mState + 1;
    work->mGuideTask->mState = 4;
}

s32 PeelShrimpComputeAngle(s32 x, s32 y) {
    u32 angle;
    u16 clamped;

    angle = FX_Atan2Idx(y, x);
    if (angle < 0x7800) {
        return 0xf800;
    }
    if (angle > 0x8800) {
        clamped = 0x800;
    } else {
        clamped = angle + 0x8000;
    }
    return clamped;
}

void AdvancePeelShrimpPullPiece(void) {
    struct PeelShrimpWork *work;
    s32 state;
    s32 step;
    struct TouchState *touch;
    s32 piece;
    s32 fade;
    s32 nextState;

    work = GetCurrentTask();
    touch = GetTouch();
    state = work->mState;
    step = work->mStep;
    piece = state + 1;
    if (step == 0) {
        if (IsPicturePressed(work->mPictures[piece], 0) == 0) {
            return;
        }
        work->mStep = 1;
        work->mGrabY = touch->mY;
        if ((work->mState & 1) == 1) {
            work->mPictures[piece]->mY = 0x62;
        } else {
            work->mPictures[piece]->mY = 0x5c;
        }
        work->mGuideTask->mState = 1;
        return;
    }
    if (step == 1) {
        if (touch->mTouch == 1) {
            if ((state & 1) == 1) {
                if (touch->mY - work->mGrabY <= 0x18) {
                    return;
                }
                PlaySoundEffect(0x72);
                work->mStep = 2;
                return;
            }
            if (work->mGrabY - touch->mY <= 0x18) {
                return;
            }
            PlaySoundEffect(0x72);
            work->mStep = 2;
            return;
        }
        work->mPictures[piece]->mY = 0x60;
        work->mStep = 0;
        work->mGuideTask->mState = 3;
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    if ((work->mState & 1) == 1) {
        work->mPictures[piece]->mY += 2;
    } else {
        work->mPictures[piece]->mY -= 2;
    }
    fade = work->mStateFrames * 0x1f;
    work->mPictures[piece]->mAlpha = 0x1f - fade / 0x20;
    if (work->mStateFrames != 0x20) {
        return;
    }
    work->mStep = 0;
    work->mStateFrames = 0;
    work->mState = work->mState + 1;
    nextState = work->mState;
    if (nextState != 5) {
        work->mGuideTask->mState = nextState + 3;
    }
}

// Entry 5 of the state table: not reached, play leaves the table once the state is 5.
void AdvancePeelShrimpPullRight(void) {
    struct PeelShrimpWork *work;
    struct TouchState *touch;
    s32 step;
    u16 angle;
    s32 fade;

    work = GetCurrentTask();
    touch = GetTouch();
    step = work->mStep;
    if (step == 0) {
        if (IsPicturePressed(work->mPictures[6], 0) == 0) {
            return;
        }
        work->mStep = 1;
        work->mGrabX = touch->mX;
        work->mPictures[6]->mX = 0x84;
        return;
    }
    if (step == 1) {
        if (touch->mTouch == 1) {
            angle = FX_Atan2Idx(touch->mY - 0x60, touch->mX - 0x80) + 0x4000;
            if (angle < 0x3800) {
                work->mPictures[6]->mAngle = 0xf800;
            } else if (angle > 0x4800) {
                work->mPictures[6]->mAngle = 0x800;
            } else {
                work->mPictures[6]->mAngle = angle - 0x4000;
            }
            if (touch->mX <= work->mGrabX) {
                return;
            }
            if (touch->mX - work->mGrabX <= 0x18) {
                return;
            }
            if (angle >= 0x3800 && angle <= 0x4800) {
                work->mPictures[6]->mAngle = 0;
                work->mStep = 2;
                return;
            }
            work->mPrevAngle = angle;
            work->mStep = 3;
            return;
        }
        work->mPictures[6]->mX = 0x80;
        work->mPictures[6]->mY = 0x60;
        work->mPictures[6]->mAngle = 0;
        work->mStep = 0;
        return;
    }
    if (step == 2) {
        work->mStateFrames++;
        work->mPictures[6]->mX += 2;
        fade = work->mStateFrames * 0x1f;
        work->mPictures[6]->mAlpha = 0x1f - fade / 0x20;
    } else if (step == 3) {
        work->mStateFrames++;
        work->mPictures[6]->mX =
            work->mStateFrames * ((s16 *) data_0207c53c)[(work->mPrevAngle >> 4) * 2] * 2 / 0x1000 + 0x80;
        work->mPictures[6]->mY =
            work->mStateFrames * -((s16 *) data_0207c53c)[(work->mPrevAngle >> 4) * 2 + 1] * 2 / 0x1000 + 0x60;
        fade = work->mStateFrames * 0x1f;
        work->mPictures[6]->mAlpha = 0x1f - fade / 0x20;
    }
    if (work->mStateFrames == 0x20) {
        work->mStep = 0;
        work->mStateFrames = 0;
    }
}

void PeelShrimpGuideInit(void) {
    struct GuideWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gPeelShrimpSp00Files, 0, 0, 0);
    work->mPicture->mX = 0x60;
    work->mPicture->mY = 0x60;
    work->mPicture->mAlpha = 0;
    work->mExitCallback = PeelShrimpGuideExit;
    work->mUpdateCallback = AdvancePeelShrimpGuide;
}

void AdvancePeelShrimpGuide(void) {
    struct GuideWork *work;
    s32 state;
    s32 angle;
    s32 alpha;

    work = GetCurrentTask();
    state = work->mState;
    if (state > 0) {
        if (state == 1) {
            work->mPicture->mAlpha = 0;
            work->mState = work->mState + 1;
            return;
        }
        if (state == 3) {
            work->mBlinkFrames = 0;
            work->mState = 0;
            return;
        }
        if (state < 4) {
            return;
        }
        if ((state & 1) == 0) {
            FreePictureAnim(work->mPicture);
            SetPictureCell(work->mPicture, 1);
            work->mPicture->mY = 0x80;
        } else {
            FreePictureAnim(work->mPicture);
            SetPictureCell(work->mPicture, 0);
            work->mPicture->mY = 0x48;
        }
        if (work->mState < 6) {
            work->mPicture->mX = 0x80;
        } else {
            work->mPicture->mX = 0x98;
        }
        work->mBlinkFrames = 0;
        work->mState = 0;
        return;
    }
    work->mBlinkFrames = work->mBlinkFrames + 1;
    if (work->mBlinkFrames >= 0x20) {
        work->mBlinkFrames = 0;
    }
    angle = work->mBlinkFrames << 0xf;
    alpha = data_0207c53c[angle / 32 >> 4].mUnk_00[0] * 0x1f;
    work->mPicture->mAlpha = alpha / 0x1000;
}

void PeelShrimpGuideExit(struct GuideWork *work) {
    FreePictureAndClearPointer(&work->mPicture);
}

void FoldDumplingInit(void) {
    struct Unk0202f834Z *task;
    struct CookingState *cooking;
    s32 variant;

    task = GetCurrentTask();
    cooking = GetCooking();
    gFoldDumplingNextScene = NULL;
    if (cooking->mCookMode == 4) {
        cooking->mStage.mStageCount = 0xa;
        gFoldDumplingVariant = 0;
    } else {
        variant = cooking->mUnk_14;
        gFoldDumplingVariant = variant;
        if (variant >= 4) {
            gFoldDumplingVariant = 0;
        }
    }
    FoldDumplingLoadScreen();
    FoldDumplingLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(FoldDumplingStart, 0x10);
    task->mUpdateCallback = FoldDumplingUpdate;
    task->mExitCallback = FoldDumplingExit;
    SetDisplaysOn(1);
}

void FoldDumplingUpdate(void) {
    struct Unk0202f834Z *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gFoldDumplingNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gFoldDumplingNextScene = NULL;
    }
}

void FoldDumplingExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    FoldDumplingRelease();
}

s32 FoldDumplingLoadScreen(void) {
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
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void FoldDumplingLoad(void) {
    struct PictureFileNames names[2] = {
        {{0, 0, "data/yama/sp/MG038_sp01.NCBR", "data/yama/sp/MG038_sp01.NCER", "data/yama/sp/MG038_sp01.NANR",
          "data/yama/sp/MG038_sp01.NCLR"}},
        {{0, 0, "data/com/obj/MG_b_ksp01.NCBR", "data/com/obj/MG_b_ksp01.NCER", 0, "data/com/obj/MG_b_ksp01.NCLR"}},
    };

    names[0].mSource.mNcbrName[0x16] = gFoldDumplingVariant + 0x30;
    names[0].mSource.mCellsName[0x16] = gFoldDumplingVariant + 0x30;
    names[0].mSource.mCellAnimsName[0x16] = gFoldDumplingVariant + 0x30;
    names[0].mSource.mPaletteName[0x16] = gFoldDumplingVariant + 0x30;
    LoadPictureFiles(&names[0], &gFoldDumplingSp01Files);
    LoadPictureFiles(&names[1], &gFoldDumplingKsp01Files);
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(FONT_SCREEN_SUB, gFoldDumplingFontFiles);
}

void FoldDumplingRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gFoldDumplingSp01Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 3);
}

void FoldDumplingStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    PrintStepTitle(gFoldDumplingFontFiles);
    AddTask(InitClock, 0x15);
    if (GetCooking()->mCookMode == 4) {
        SetClockFrameCount(0xe10);
    } else {
        SetClockFrameCount(0x708);
    }
    ShowPieceCounter(0x26, 5);
    FoldDumplingCreatePictures();
    *updateCallback = FoldDumplingWaitStart;
}
