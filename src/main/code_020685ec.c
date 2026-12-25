#include "main/code_020685ec.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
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
#include "main/code_020312f0.h"
#include "main/code_02033f08.h"
#include "main/code_02037b8c.h"
#include "main/code_020552c0.h"
#include "main/code_02055e74.h"
#include "main/code_02066cf4.h"
#include "main/code_02067940.h"
#include "main/code_020692b4.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct SauteTossRecipe gSauteTossRecipes[12] = {
    {0,
     0,
     {{0, 2}, {0, 1}},
     "\x82\xb5\x82\xa8\x81\x41\x82\xb1\x82\xb5\x82\xe5\x82\xa4",
     "\x82\xb5\x82\xe5\x82\xa4\x82\xe4"},
    {1, 1, {{0, 2}, {1, 1}}, "\x82\xb5\x82\xa8\x81\x41\x82\xb1\x82\xb5\x82\xe5\x82\xa4", "\x83J\x83\x8c\x81[\x82\xb1"},
    {2, 9, {{1, 1}, {0, 0}}, "\x83P\x83`\x83\x83\x83\x62\x83v", ""},
    {2, 3, {{1, 1}, {0, 0}}, "\x83P\x83`\x83\x83\x83\x62\x83v", ""},
    {4, 4, {{0, 2}, {0, 0}}, "\x82\xb5\x82\xa8\x81\x41\x82\xb1\x82\xb5\x82\xe5\x82\xa4", ""},
    {-1, -1, {{0, 0}, {0, 0}}, "", ""},
    {6,
     6,
     {{1, 1}, {0, 1}},
     "\x83G\x83r\x83`\x83\x8a\x82\xcc\x82\xbd\x82\xea",
     "\x82\xa9\x82\xbd\x82\xad\x82\xe8\x82\xb1"},
    {7, 7, {{0, 3}, {1, 1}}, "\x83\x8f\x83\x43\x83\x93", "\x83g\x83}\x83g\x83s\x83\x85\x81[\x83\x8c"},
    {-1, -1, {{0, 0}, {0, 0}}, "", ""},
    {-1, -1, {{0, 0}, {0, 0}}, "", ""},
    {0,
     2,
     {{0, 2}, {0, 1}},
     "\x82\xb5\x82\xa8\x81\x41\x82\xb1\x82\xb5\x82\xe5\x82\xa4",
     "\x82\xb5\x82\xe5\x82\xa4\x82\xe4"},
    {0,
     8,
     {{0, 2}, {0, 1}},
     "\x82\xb5\x82\xa8\x81\x41\x82\xb1\x82\xb5\x82\xe5\x82\xa4",
     "\x82\xb5\x82\xe5\x82\xa4\x82\xe4"},
};

u8 gSauteTossBgPaletteName[32] = "data/com/bg/MG_bg02_b00b.NCLR";
struct PictureFiles gSauteTossFontFiles[1];
struct PictureFiles gSauteTossMainFontFiles[1];

void AdvanceStuffPushDown(void) {
    struct StuffWork *work;
    struct TouchState *touch;
    s32 step;
    u32 startX;
    u32 startY;
    u32 touchY;
    u32 touchX;

    work = GetCurrentTask();
    touch = GetTouch();
    if (work->mYajiShown == FALSE) {
        ShowYaji(0x40, 0x68, 1, -1);
        work->mYajiShown = TRUE;
    }
    step = work->mStep;
    if (step == 0) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX < 0x28) {
            return;
        }
        if (startX > 0x58) {
            return;
        }
        startY = touch->mY;
        if (startY > 0x58) {
            return;
        }
        if (startY < 0x48) {
            return;
        }
        SetYajiState(YAJI_STATE_HIDE2);
        work->mStep = 1;
        work->mLastTouchY = touch->mY;
        return;
    }
    if (step != 1) {
        return;
    }
    if (touch->mTouch != 1) {
        work->mStep = 0;
        SetYajiState(YAJI_STATE_START_BLINK);
        return;
    }
    touchY = touch->mY;
    if (touchY < work->mLastTouchY) {
        work->mStep = 0;
        SetYajiState(YAJI_STATE_START_BLINK);
        return;
    }
    touchX = touch->mX;
    if (touchX >= 0x28 && touchX <= 0x58) {
        if (touchY >= 0x80) {
            PlaySoundEffect(0x22);
            if (work->mPortionCount >= 0xf) {
                SetPictureCell(work->mFillingPicture, 0x16);
            } else {
                SetPictureCell(work->mWrapPicture, 0x14);
                work->mFillingPicture->mAlpha = 0;
            }
            work->mYajiShown = FALSE;
            work->mStep = 0;
            work->mState = STUFF_STATE_SLIDE_OUT;
        }
        work->mLastTouchY = touch->mY;
        return;
    }
    work->mStep = 0;
    SetYajiState(YAJI_STATE_START_BLINK);
}

void AdvanceStuffShapeWrap(void) {
    struct StuffWork *work;
    struct Picture *fillingPicture;

    work = GetCurrentTask();
    if (IsPicturePressed(work->mWrapPicture, 0) == 0) {
        return;
    }
    PlaySoundEffect(0x1a);
    SetPictureAnim(work->mWrapPicture, 1);
    fillingPicture = work->mFillingPicture;
    SetPictureAnim(fillingPicture, fillingPicture->mImageIndex - 0xd);
    work->mTapGuidePicture->mAlpha = 0;
    work->mState = STUFF_STATE_ADD_GARNISH;
}

void AdvanceStuffAddGarnish(void) {
    struct StuffWork *work;
    s32 step;
    s32 angle;
    s32 lift;
    s32 fade;

    work = GetCurrentTask();
    step = work->mStep;
    if (step == 0) {
        if (IsPictureAnimFinished(work->mWrapPicture) == 0) {
            return;
        }
        work->mTapGuidePicture->mX = 0x40;
        work->mTapGuidePicture->mY = 0x40;
        work->mTapGuidePicture->mAlpha = 0x1f;
        work->mStep = 1;
        return;
    }
    if (step == 1) {
        if (IsPicturePressed(work->mGarnishSourcePicture, 0) == 0) {
            return;
        }
        PlaySoundEffect(0x19);
        work->mTapGuidePicture->mAlpha = 0;
        work->mStep = 2;
        return;
    }
    if (step != 2) {
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    angle = work->mStateFrames << 0xe;
    lift = ((s16 *) data_0207c53c)[(angle / 16 >> 4 << 1) + 1] << 4;
    work->mGarnishPicture->mY = 0x78 - lift / 0x1000;
    fade = work->mStateFrames * 0x1f;
    work->mGarnishPicture->mAlpha = fade / 0x10;
    if (work->mStateFrames != 0x10) {
        return;
    }
    work->mStep = 0;
    work->mStateFrames = work->mStep;
    work->mState = STUFF_STATE_SLIDE_OUT;
}

void AdvanceStuffSlideOut(void) {
    struct StuffWork *work;
    s32 frames;
    s32 slideFrames;
    s32 variant;
    s32 offset;
    s32 portionCount;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    frames = work->mStateFrames;
    if (frames < 0x3c) {
        return;
    }
    slideFrames = frames - 0x3c;
    if (slideFrames <= 0x3c) {
        if (slideFrames == 0x1e) {
            IncrementPieceCounter();
            variant = gStuffVariant;
            if (variant == STUFF_VARIANT_PUSH_DOWN) {
                SetPictureCell(work->mWrapPicture, 1);
            } else if (variant == STUFF_VARIANT_GARNISH) {
                FreePictureAnim(work->mWrapPicture);
                FreePictureAnim(work->mFillingPicture);
                SetPictureCell(work->mWrapPicture, 1);
                work->mGarnishPicture->mAlpha = 0;
            }
            work->mFillingPicture->mAlpha = 0;
            if (work->mStuffedCount == 4) {
                work->mWrapPicture->mAlpha = 0;
            }
        }
        offset = (work->mBasePicture->mWidth + 8) * data_0207c53c[(slideFrames << 0xf) / 0x3c >> 4].mUnk_00[0];
        work->mFillingPicture->mX = 0x40 - offset / 0x1000;
        work->mWrapPicture->mX = work->mFillingPicture->mX;
        work->mBasePicture->mX = work->mWrapPicture->mX;
        if (gStuffVariant == STUFF_VARIANT_GARNISH) {
            work->mGarnishPicture->mX = work->mBasePicture->mX;
        }
        return;
    }
    work->mStuffedCount = work->mStuffedCount + 1;
    portionCount = work->mPortionCount;
    if (portionCount >= 0xa && portionCount < 0xf) {
        work->mScore = work->mScore + 2;
    } else if (portionCount >= 5) {
        work->mScore = work->mScore + 1;
    }
    work->mPortionCount = 0;
    work->mStateFrames = 0;
    work->mState = STUFF_STATE_CIRCLE;
}

void StuffCreateTrailPicture(void) {
    struct StuffWork *work;
    struct Picture *mark;

    work = GetCurrentTask();
    mark = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffSp10Files, 0, -1, 0x1000);
    mark->mX = work->mLastTouchX;
    mark->mY = work->mLastTouchY;
    mark->mPriority = 0xa;
    work->mTrailCount = work->mTrailCount + 1;
}

void StuffPieceInit(void) {
    struct StuffPieceWork *work;
    struct RandomState *random;
    u16 kind;
    s32 index;
    s32 spotCount;
    s32 radius;
    s32 offsetX;
    s32 offsetY;

    work = GetCurrentTask();
    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    kind = ((random->mValue >> 0x10) * 6) >> 0x10;
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffSp10Files, kind + 3, -1, 0);
    work->mSecondPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gStuffSp10Files, kind + 9, -1, 0);
    index = work->mIndex;
    if (index >= 0x28) {
        index -= 0x28;
        spotCount = 0x14;
        radius = 0x28;
    } else if (index >= 0x18) {
        index -= 0x18;
        spotCount = 0x10;
        radius = 0x20;
    } else if (index >= 0xc) {
        index -= 0xc;
        spotCount = 0xc;
        radius = 0x18;
    } else if (index >= 4) {
        spotCount = 8;
        radius = 0x10;
        index -= 4;
    } else {
        spotCount = 4;
        radius = 8;
    }
    offsetX = radius * ((s16 *) data_0207c53c)[(u16) ((index << 0x10) / spotCount) >> 4 << 1];
    work->mPicture->mX = offsetX / 0x1000 + 0xb8;
    offsetY = radius * ((s16 *) data_0207c53c)[((u16) ((index << 0x10) / spotCount) >> 4 << 1) + 1];
    work->mPicture->mY = offsetY / 0x1000 + 0x60;
    work->mPicture->mPriority = 0x14;
    work->mSecondPicture->mX = work->mPicture->mX;
    work->mSecondPicture->mY = work->mPicture->mY;
    work->mSecondPicture->mPriority = 0x1e;
    work->mUpdateCallback = AdvanceStuffPieceWaitCircle;
}

void AdvanceStuffPieceWaitCircle(void) {
    struct StuffPieceWork *work;
    struct TouchState *touch;
    struct StuffWork *stepWork;
    struct Picture *piece;
    s32 penDy;
    s32 penDx;
    s32 angle;
    s32 turn;
    s32 turned;

    work = GetCurrentTask();
    touch = GetTouch();
    stepWork = work->mWork;
    if (stepWork->mState != STUFF_STATE_CIRCLE) {
        return;
    }
    if (stepWork->mStep == 0) {
        work->mHasPrevAngle = FALSE;
        work->mAngleSum = 0;
        return;
    }
    piece = work->mPicture;
    penDx = piece->mX - touch->mX;
    penDy = piece->mY - touch->mY;
    if (penDx * penDx + penDy * penDy > 0x10) {
        angle = FX_Atan2Idx(penDy, penDx);
        if (work->mHasPrevAngle == FALSE) {
            work->mHasPrevAngle = TRUE;
        } else {
            turn = angle - work->mPrevAngle;
            if (turn > 0x8000) {
                work->mAngleSum = work->mAngleSum + (turn - 0x10000);
            } else if (turn < -0x8000) {
                work->mAngleSum = work->mAngleSum + (turn + 0x10000);
            } else {
                work->mAngleSum = work->mAngleSum + turn;
            }
        }
        turned = work->mAngleSum;
        if (turned < 0) {
            turned = -turned;
        }
        if (turned > 0xe000) {
            work->mWork->mSoundPending = TRUE;
            work->mUpdateCallback = AdvanceStuffPieceWaitLift;
        }
        work->mPrevAngle = angle;
        return;
    }
    work->mHasPrevAngle = FALSE;
    work->mAngleSum = 0;
}

void AdvanceStuffPieceWaitLift(void) {
    struct StuffPieceWork *work;
    struct StuffWork *stepWork;
    struct StuffWork *countWork;
    struct StuffWork *takenWork;

    work = GetCurrentTask();
    if (GetClockState() == CLOCK_STOPPED) {
        return;
    }
    stepWork = work->mWork;
    if (stepWork->mStep != 0) {
        return;
    }
    if (stepWork->mSoundPending == TRUE) {
        PlaySoundEffect(0x1b);
        work->mWork->mSoundPending = FALSE;
    }
    countWork = work->mWork;
    countWork->mPortionCount = countWork->mPortionCount + 1;
    takenWork = work->mWork;
    takenWork->mTakenCount = takenWork->mTakenCount + 1;
    work->mPicture->mPriority = 0xf;
    work->mSecondPicture->mPriority = 0x10;
    work->mUpdateCallback = AdvanceStuffPieceLift;
}

void AdvanceStuffPieceLift(void) {
    struct StuffPieceWork *work;
    struct Picture *piece;
    s32 fade;

    work = GetCurrentTask();
    work->mStateFrames = work->mStateFrames + 1;
    piece = work->mPicture;
    piece->mY = piece->mY - 4;
    work->mSecondPicture->mY = work->mPicture->mY;
    fade = work->mStateFrames * 0x1f;
    work->mPicture->mAlpha = 0x1f - fade / 0x10;
    work->mSecondPicture->mAlpha = 0;
    if (work->mStateFrames == 0x10) {
        work->mUpdateCallback = NopStuffPiece;
    }
}

void NopStuffPiece(void) {
    GetCurrentTask();
}

void SauteTossInit(void) {
    struct Unk0202f834Z *task;
    s32 variant;

    task = GetCurrentTask();
    gSauteTossNextScene = NULL;
    variant = GetCooking()->mUnk_14;
    gSauteTossRecipeIndex = variant;
    if (variant >= 0xc) {
        gSauteTossRecipeIndex = 0;
    }
    if (gSauteTossRecipes[gSauteTossRecipeIndex].mSp00Number == -1) {
        gSauteTossRecipeIndex = 0;
    }
    gSauteTossRecipe = &gSauteTossRecipes[gSauteTossRecipeIndex];
    SauteTossLoadScreen();
    SauteTossLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(SauteTossStart, 0x10);
    task->mUpdateCallback = SauteTossUpdate;
    task->mExitCallback = SauteTossExit;
    SetDisplaysOn(1);
}

void SauteTossUpdate(void) {
    struct Unk0202f834Z *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gSauteTossNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gSauteTossNextScene = NULL;
    }
}

void SauteTossExit(void) {
    ReleaseCaption();
    DeleteAllTexts();
    FreeAllPictures();
    SauteTossRelease();
}

s32 SauteTossLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_b00b.NCGR", 0, "data/com/bg/MG_bg02_b00b.NSCR"}, 0, 2, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadCookUBackgrounds();
    LoadPaletteRange(0, 1, 5, 4, gSauteTossBgPaletteName);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void SauteTossLoad(void) {
    struct PictureFileNames names[3] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG049_sp00.NCBR", "data/yama/sp/MG049_sp00.NCER", "data/yama/sp/MG049_sp00.NANR",
          "data/yama/sp/MG049_sp00.NCLR"}},
        {{0,
          0,
          "data/yama/sp/MG049_sp10.NCBR",
          "data/yama/sp/MG049_sp10.NCER",
          "data/yama/sp/MG049_sp10.NANR",
          "data/yama/sp/MG049_sp10.NCLR",
          {0},
          0x17c00}},
    };

    names[1].mSource.mNcbrName[0x16] = gSauteTossRecipe->mSp00Number + 0x30;
    names[1].mSource.mCellsName[0x16] = gSauteTossRecipe->mSp00Number + 0x30;
    names[1].mSource.mCellAnimsName[0x16] = gSauteTossRecipe->mSp00Number + 0x30;
    names[1].mSource.mPaletteName[0x16] = gSauteTossRecipe->mSp00Number + 0x30;
    names[2].mSource.mNcbrName[0x16] = gSauteTossRecipe->mSp10Number + 0x30;
    names[2].mSource.mCellsName[0x16] = gSauteTossRecipe->mSp10Number + 0x30;
    names[2].mSource.mCellAnimsName[0x16] = gSauteTossRecipe->mSp10Number + 0x30;
    names[2].mSource.mPaletteName[0x16] = gSauteTossRecipe->mSp10Number + 0x30;
    LoadPictureFiles(&names[0], &gSauteTossKsp00Files);
    LoadPictureFiles(&names[1], gSauteTossSp00Files);
    LoadPictureFiles(&names[2], gSauteTossSp10Files);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, gSauteTossFontFiles);
    LoadFontFiles(FONT_SCREEN_MAIN, gSauteTossMainFontFiles);
}

void SauteTossRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gSauteTossKsp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 5);
}

void SauteTossStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    PrintStepTitle(gSauteTossFontFiles);
    CreateCaption(&gSauteTossKsp00Files, gSauteTossMainFontFiles);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0x708);
    CreateFirstYaji(gSauteTossSp00Files);
    SauteTossCreatePictures();
    *updateCallback = SauteTossWaitStart;
}
