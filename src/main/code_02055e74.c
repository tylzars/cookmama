#include "main/code_02055e74.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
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
#include "main/code_020552c0.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles gGrateFontFiles;

void (*gMakeShapeNextScene)();

void MakeShapeWaitStart(void) {
    void (**update)();

    update = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(1);
    ShowYaji(0xc0, 0x60, 2, -1);
    *update = MakeShapePlay;
}

// Tosses the food from one hand to the other; thirteen tosses make one shape.
void MakeShapePlay(void) {
    struct MakeShapeWork *work;
    struct TouchState *touch;
    s32 state;
    BOOL done;
    s32 shown;

    work = GetCurrentTask();
    touch = GetTouch();
    state = work->mState;
    done = FALSE;
    if (state == 0) {
        if ((work->mTossCount & 1) == 1) {
            if (IsPictureDown(work->mLeftHandPicture, 0) != 0) {
                SetYajiState(2);
                work->mState++;
                work->mTouchStartX = touch->mX;
            }
        } else {
            if (IsPictureDown(work->mRightHandPicture, 0) != 0) {
                SetYajiState(2);
                work->mState++;
                work->mTouchStartX = touch->mX;
            }
        }
    } else if (state == 1) {
        if (touch->mTouch == 0) {
            SetYajiState(-1);
            work->mState = 0;
        } else if ((work->mTossCount & 1) == 1) {
            if (touch->mX > work->mTouchStartX) {
                work->mState = state + 1;
            }
        } else {
            if (touch->mX < work->mTouchStartX) {
                work->mState = state + 1;
            }
        }
    } else if (state == 2) {
        if ((work->mTossCount & 1) == 1) {
            SetPictureAnim(work->mLeftHandPicture, 0);
            SetPictureAnim(work->mRightHandPicture, 3);
        } else {
            SetPictureAnim(work->mLeftHandPicture, 1);
            SetPictureAnim(work->mRightHandPicture, 2);
        }
        work->mState++;
    } else if (state == 3) {
        work->mStateFrames++;
        if (work->mStateFrames == 5) {
            shown = work->mTossCount < 9 ? work->mTossCount : 9;
            if ((work->mTossCount & 1) == 1) {
                SetPictureCell(work->mFoodPicture, shown / 3 * 3 + 1);
            } else {
                SetPictureCell(work->mFoodPicture, shown / 3 * 3 + 2);
            }
            work->mFoodPicture->mX = 0x80;
            work->mStateFrames = 0;
            work->mState++;
        }
    } else if (state == 4) {
        work->mStateFrames++;
        if (work->mStateFrames == 2) {
            shown = work->mTossCount < 9 ? work->mTossCount : 9;
            SetPictureCell(work->mFoodPicture, shown / 3 * 3);
            work->mFoodPicture->mX = (work->mTossCount & 1) == 1 ? 0xe0 : 0x20;
            work->mStateFrames = 0;
            PlaySoundEffect(0x4f);
            work->mTossCount++;
            if (work->mTossCount == 0xd) {
                work->mTossCount = 0;
                work->mState++;
            } else {
                if ((work->mTossCount & 1) == 1) {
                    ShowYaji(0x40, 0x60, -3, -1);
                } else {
                    ShowYaji(0xc0, 0x60, -2, -1);
                }
                work->mState = 0;
            }
        }
    } else if (state == 5) {
        if (work->mStateFrames == 0) {
            if (GetCooking()->mCookMode == 4) {
                SetPictureAnim(work->mRightHandPicture, 4);
                work->mTossCount = 1;
            } else if (work->mShapeCount < 4) {
                SetPictureAnim(work->mRightHandPicture, 4);
                work->mTossCount = 1;
            }
        }
        work->mStateFrames++;
        if (work->mStateFrames <= 0x18 && work->mTossCount != 0) {
            work->mRightHandPicture->mX =
                0xc8 - data_0207c53c[(work->mStateFrames << 0xf) / 0x18 >> 4].mUnk_00[0] * 0x30 / 0x1000;
        }
        work->mLeftHandPicture->mX =
            0x38 - data_0207c53c[(work->mStateFrames << 0xf) / 0x1e >> 4].mUnk_00[0] * 0x40 / 0x1000;
        if (work->mStateFrames <= 0x10) {
            if (work->mStateFrames == 0x10) {
                SetPictureAnim(work->mLeftHandPicture, 0);
                work->mShapeCount++;
                IncrementPieceCounter();
            }
            work->mFoodPicture->mX =
                0x20 - data_0207c53c[(work->mStateFrames << 0xf) / 0x1e >> 4].mUnk_00[0] * 0x40 / 0x1000;
        } else if (work->mStateFrames == 0x19) {
            SetPictureCell(work->mFoodPicture, 0);
            work->mFoodPicture->mX = 0xe0;
        } else if (work->mStateFrames == 0x1e) {
            work->mTossCount = 0;
            work->mStateFrames = 0;
            work->mState = 0;
            ShowYaji(0xc0, 0x60, -2, -1);
        }
    }
    if (GetCooking()->mCookMode == 4) {
        if (GetClockState() == 2 && work->mState < 2) {
            done = TRUE;
        }
    } else if ((GetClockState() == 2 && work->mState < 2) || work->mShapeCount == 5) {
        done = TRUE;
    }
    if (done != TRUE) {
        return;
    }
    work->mStateFrames = 0;
    if (IsPictureAnimFinished(work->mLeftHandPicture) == 0) {
        work->mLeftHandPicture->mCellAnim->mUnk_08 = 0;
    }
    if (IsPictureAnimFinished(work->mRightHandPicture) == 0) {
        work->mRightHandPicture->mCellAnim->mUnk_08 = 0;
    }
    SetClockState(0);
    work->mUpdateCallback = MakeShapeWaitEnd;
}

void MakeShapeWaitEnd(void) {
    struct Unk020564bcZ *work;
    struct CookingState *cooking;
    s32 shapes;

    work = GetCurrentTask();
    cooking = GetCooking();
    if (work->mStateFrames == 0) {
        if (cooking->mCookMode == 4) {
            cooking->mStage.mPoints = work->mShapeCount;
            cooking->mStage.mOutcome = 2;
            RecordStepResult(0);
        } else {
            shapes = work->mShapeCount;
            if (shapes == 5) {
                RecordStepResult(0);
            } else if (shapes >= 4) {
                RecordStepResult(1);
            } else {
                RecordStepResult(2);
            }
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == 3) {
        gMakeShapeNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

static inline u16 MakeShapeRandom(u16 limit) {
    struct RandomState *random;

    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    return ((random->mValue >> 0x10) * limit) >> 0x10;
}

void MakeShapePieceInit(void) {
    struct MakeShapePieceWork *work;
    s32 angle;
    s32 radius;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(1, &gMakeShapeSp10Files, 0xd, -1, 0);
    work->mBackPicture = CreatePicture(1, &gMakeShapeSp10Files, 0xe, -1, 0);
    angle = (u16) ((work->mIndex << 0x10) / 5);
    radius = MakeShapeRandom(8) + 0x10;
    work->mPicture->mX = radius * ((s16 *) data_0207c53c)[(angle >> 4) * 2] / 0x1000 + 0x80;
    radius = MakeShapeRandom(8) + 8;
    work->mPicture->mY = radius * ((s16 *) data_0207c53c)[(angle >> 4) * 2 + 1] / 0x1000 + 0x60;
    work->mPicture->mPriority = 0x1e;
    work->mBackPicture->mX = work->mPicture->mX;
    work->mBackPicture->mY = work->mPicture->mY;
    work->mBackPicture->mPriority = 0x28;
    work->mUpdateCallback = AdvanceMakeShapePiece;
}

void AdvanceMakeShapePiece(void) {
    struct Unk020562d8Y *work;

    work = GetCurrentTask();
    if (GetCooking()->mCookMode == 4) {
        return;
    }
    if (work->mWork->mShapeCount != work->mIndex) {
        return;
    }
    PlaySoundEffect(0xb);
    FreePictureAndClearPointer(&work->mPicture);
    FreePictureAndClearPointer(&work->mBackPicture);
    work->mRemoveRequested = TRUE;
}

void GrateInit(void) {
    struct Unk02008cf8B *task;
    struct CookingState *cooking;

    task = GetCurrentTask();
    cooking = GetCooking();
    gGrateNextScene = NULL;
    if (cooking->mCookMode == 4) {
        cooking->mStage.mStageCount = 3;
        gGrateVariant = 1;
    } else {
        gGrateVariant = cooking->mUnk_14;
    }
    GrateLoadScreen();
    GrateLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(GrateStart, 0x10);
    task->mUnk_00 = GrateUpdate;
    task->mUnk_14 = GrateExit;
    SetDisplaysOn(1);
}

void GrateUpdate(void) {
    struct Unk0202f834Z *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gGrateNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gGrateNextScene = NULL;
    }
}

void GrateExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    GrateRelease();
}

s32 GrateLoadScreen(void) {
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
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 9, 0, 0);
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void GrateLoad(void) {
    struct PictureFileNames *fileNamesPointer;
    struct PictureFileNames fileNames = {{0,
                                          0,
                                          "data/yama/sp/MG008_sp00.NCBR",
                                          "data/yama/sp/MG008_sp00.NCER",
                                          "data/yama/sp/MG008_sp00.NANR",
                                          "data/yama/sp/MG008_sp00.NCLR",
                                          {0},
                                          97280}};

    fileNamesPointer = &fileNames;
    LoadPictureFiles(fileNamesPointer, &gGrateSp00Files);
    CreateCookUPictures(0);
    LoadYaji();
    CreateSharedYaji(1);
    LoadFontFiles(2, &gGrateFontFiles);
}

void GrateRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gGrateSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 2);
}

void GrateStart(void) {
    struct Unk0206c5e8W *work;

    work = GetCurrentTask();
    PrintStepTitle(&gGrateFontFiles);
    AddTask(InitClock, 0x15);
    work->mUnk_40 = 0x800;
    SetClockFrameCount(0x708);
    GrateCreatePictures();
    AddTask(GratePileInit, 0x16)->mUnk_20 = work;
    work->mUnk_00 = GrateWaitStart;
}

void GrateCreatePictures(void) {
    struct Unk02055e74X *work;
    s32 value;

    work = GetCurrentTask();
    work->mFoodPicture = CreatePicture(2, &gGrateSp00Files, 0, -1, 0);
    work->mFoodPicture->mPriority = 0x18;
    if (gGrateVariant == 1) {
        work->mFoodPicture->mX = 0x60;
        work->mFoodPicture->mY = 0x22;
        SetImagePictureRect(work->mFoodPicture, 0, 0, 0x40, 0x60);
        work->mFoodPicture->mQuad->mPaletteNumber = 2;
    } else {
        work->mFoodPicture->mX = 0x6c;
        work->mFoodPicture->mY = 0x52;
        SetImagePictureRect(work->mFoodPicture, 0x40, 0, 0x28, 0x30);
        work->mFoodPicture->mQuad->mPaletteNumber = 4;
    }
    work->mBoxPicture = CreatePicture(1, &gGrateSp00Files, 0, -1, 0);
    work->mBoxPicture->mX = 0x80;
    work->mBoxPicture->mY = 0xa0;
    work->mBoxPicture->mPriority = 0x1e;
    work->mGraterPicture = CreatePicture(1, &gGrateSp00Files, 1, -1, 0);
    work->mGraterPicture->mX = 0x80;
    work->mGraterPicture->mY = 0x60;
    value = 0x16;
    work->mGraterPicture->mPriority = value;
    value = gGrateVariant == 1 ? 2 : 0xb;
    work->mGratedAmountPicture = CreatePicture(1, &gGrateSp00Files, value, -1, 0);
    work->mGratedAmountPicture->mX = 0x80;
    work->mGratedAmountPicture->mY = 0xd8;
    work->mGratedAmountPicture->mPriority = 0x18;
}
