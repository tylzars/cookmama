#include "main/code_0205b34c.h"
#include "code_020015b0.h"
#include "code_02003d08.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020517bc.h"
#include "main/code_020590d4.h"
#include "main/code_02059c34.h"
#include "main/code_0205a8b0.h"
#include "main/code_0205bfd4.h"
#include "main/code_0206c3d4.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles gChopSp10Files;
struct PictureFiles gCutSquidSp00Files;

s32 gChopRoundKinds[5] = {7, 0, 4, 0xa, 1};
struct ChopParams gChopRoundParams[5] = {{0xb4, 0x19, {0}, 0, 0, 0x50, 0x50, 8, 1, 8, 0x66},
                                         {0xb4, 0xa, {0}, 0, 0, 0x50, 0x50, 4, 0, 0x10, 0x66},
                                         {0xf0, 0xc, {0}, 0, 0, 0x70, 0x20, 4, 0, 0x18, 0x62},
                                         {0x12c, 0xd, {0}, 0, 0, 0x98, 0x30, 4, 0, 0x20, 0x63},
                                         {0x168, 0x17, {0}, 0, 0, 0xcc, 0x30, 4, 1, 0x28, 0x63}};
struct ChopParams gChopKindParams[19] = {
    {0x12c, 0xa, {0}, 0, 0, 0x50, 0x50, 4, 0, 0x10, 0x66},  {0x258, 0x17, {0}, 0, 0, 0xcc, 0x30, 4, 1, 0x28, 0x63},
    {0x12c, 0x14, {0}, 0, 0, 0xa0, 0x38, 8, 1, 0x12, 0x61}, {0x12c, 0xb, {0}, 0, 0, 0x64, 0x48, 4, 0, 0x14, 0x64},
    {0x168, 0xc, {0}, 0, 0, 0x70, 0x20, 4, 0, 0x18, 0x62},  {0x12c, 0x18, {0}, 0, 0, 0x30, 0x50, 4, 1, 0xa, 0x65},
    {0x258, 0xa, {0}, 0, 0, 0x50, 0x50, 4, 0, 0x10, 0},     {0x12c, 0x19, {0}, 0, 0, 0x50, 0x50, 8, 1, 8, 0x66},
    {0x258, 0xa, {0}, 0, 0, 0x50, 0x50, 4, 0, 0x10, 0},     {0x258, 0xa, {0}, 0, 0, 0x50, 0x50, 4, 0, 0x10, 0},
    {0x1e0, 0xd, {0}, 0, 0, 0x98, 0x30, 4, 0, 0x20, 0x63},  {0x12c, 0xe, {0}, 0, 0, 0x58, 0x50, 8, 0, 0xa, 0x61},
    {0x12c, 0x1b, {0}, 0, 0, 0x88, 0x58, 8, 1, 0x10, 0x62}, {0x12c, 0xf, {0}, 0, 0, 0x28, 0x20, 4, 0, 9, 0x61},
    {0x12c, 0x15, {0}, 0, 0, 0x98, 0x38, 8, 1, 0x11, 0x61}, {0x12c, 0x16, {0}, 0, 0, 0x40, 0x30, 4, 1, 0xe, 0x62},
    {0x258, 0xa, {0}, 0, 0, 0x50, 0x50, 4, 0, 0x10, 0},     {0x12c, 0x1c, {0}, 0, 0, 0xc0, 0x20, 8, 1, 0x12, 0x61},
    {0x12c, 0x1d, {0}, 0, 0, 0x58, 0x50, 4, 1, 0x15, 0x61}};
char gChopSpNcbrFormat[12] = "%02d.NCBR";
char gChopSpNcerFormat[12] = "%02d.NCER";
char gChopSpNanrFormat[12] = "%02d.NANR";
char gChopSpNclrFormat[12] = "%02d.NCLR";
u8 gChopBgPaletteName[32] = "data/com/bg/MG_bg01_b00b.NCLR";
struct PictureFiles gChopSp00Files;
struct PictureFiles gChopFontFiles;

void AdvanceCutSquidStrokeVertical(void) {
    struct CutSquidWork *work;
    s32 dragState;
    struct TouchState *touch;
    struct Picture *guidePicture;
    s32 offsetY;
    s32 offsetX;
    s32 distanceSquared;
    u32 angle;
    u32 dragAngle;
    s32 dragY;
    s32 dragX;
    struct Picture *cutPicture;
    u32 backAngle;
    s32 backY;
    s32 backX;
    struct Picture *backPicture;
    s32 index;
    s32 scaled;
    s32 next;

    work = GetCurrentTask();
    touch = GetTouch();
    dragState = work->mDragState;
    if (dragState == CUT_SQUID_DRAG_IDLE) {
        if (touch->mTouch != 1) {
            return;
        }
        guidePicture = work->mGuideTask->mPicture;
        offsetX = touch->mX - guidePicture->mX;
        offsetY = touch->mY - guidePicture->mY;
        distanceSquared = offsetX * offsetX + offsetY * offsetY;
        if (distanceSquared < 0x240) {
            return;
        }
        if (distanceSquared > 0x1000) {
            return;
        }
        angle = FX_Atan2Idx(offsetY, offsetX);
        if (angle >= 0xb000 && angle <= 0xd000) {
            work->mDragState = CUT_SQUID_DRAG_ACTIVE;
        } else if (angle >= 0x3000 && angle <= 0x5000) {
            work->mDragState = CUT_SQUID_DRAG_REVERSE;
        }
        if (work->mDragState == CUT_SQUID_DRAG_IDLE) {
            return;
        }
        work->mStartTouchX = touch->mX;
        work->mPrevTouchX = work->mStartTouchX;
        work->mStartTouchY = touch->mY;
        work->mPrevTouchY = work->mStartTouchY;
        work->mGuideTask->mState = 1;
        return;
    }
    if (dragState == CUT_SQUID_DRAG_ACTIVE) {
        if (touch->mTouch == 1) {
            dragAngle = FX_Atan2Idx(touch->mY - (work->mPrevTouchY - 2), touch->mX - work->mPrevTouchX);
            if (dragAngle >= 0x3000 && dragAngle <= 0x5000) {
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
                dragX = touch->mX - work->mStartTouchX;
                dragY = touch->mY - work->mStartTouchY;
                if (dragX * dragX + dragY * dragY < 0x900) {
                    return;
                }
                PlaySoundEffect(0x55);
                work->mDragState = CUT_SQUID_DRAG_DONE;
                cutPicture = work->mPictures[work->mStrokeIndex];
                SetPictureCell(cutPicture, cutPicture->mImageIndex + 7);
                CutSquidShowStrokeMark(6);
                return;
            }
            work->mDragState = CUT_SQUID_DRAG_IDLE;
            work->mGuideTask->mState = work->mStrokeIndex + 3;
            return;
        }
        work->mDragState = CUT_SQUID_DRAG_IDLE;
        work->mGuideTask->mState = work->mStrokeIndex + 3;
        return;
    }
    if (dragState == CUT_SQUID_DRAG_REVERSE) {
        if (touch->mTouch == 1) {
            backAngle = FX_Atan2Idx(touch->mY - (work->mPrevTouchY + 2), touch->mX - work->mPrevTouchX);
            if (backAngle >= 0xb000 && backAngle <= 0xd000) {
                work->mPrevTouchX = touch->mX;
                work->mPrevTouchY = touch->mY;
                backX = touch->mX - work->mStartTouchX;
                backY = touch->mY - work->mStartTouchY;
                if (backX * backX + backY * backY < 0x900) {
                    return;
                }
                PlaySoundEffect(0x55);
                work->mDragState = CUT_SQUID_DRAG_DONE;
                backPicture = work->mPictures[work->mStrokeIndex];
                SetPictureCell(backPicture, backPicture->mImageIndex + 7);
                CutSquidShowStrokeMark(6);
                return;
            }
            work->mDragState = CUT_SQUID_DRAG_IDLE;
            work->mGuideTask->mState = work->mStrokeIndex + 3;
            return;
        }
        work->mDragState = CUT_SQUID_DRAG_IDLE;
        work->mGuideTask->mState = work->mStrokeIndex + 3;
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    index = work->mStrokeIndex;
    scaled = work->mStateFrames * (0x20 - (index - 4 << 1));
    work->mPictures[index]->mX = scaled / 0x10 + 0x68;
    if (work->mStateFrames != 0x10) {
        return;
    }
    work->mDragState = CUT_SQUID_DRAG_IDLE;
    work->mStateFrames = 0;
    work->mStrokeIndex = work->mStrokeIndex + 1;
    next = work->mStrokeIndex;
    if (next < 0xa) {
        work->mGuideTask->mState = next + 3;
    }
}

void CutSquidShowStrokeMark(s32 anim) {
    struct CutSquidWork *work;
    struct Picture *picture;

    work = GetCurrentTask();
    picture = CreatePicture(PICTURE_KIND_3D_CELL, &gCutSquidSp00Files, 0, anim, PICTURE_FREE_AT_END);
    picture->mX = work->mGuideTask->mPicture->mX;
    picture->mY = work->mGuideTask->mPicture->mY;
}

void CutSquidGuideInit(void) {
    struct GuideWork *guide;

    guide = GetCurrentTask();
    guide->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCutSquidSp00Files, 0, -1, 0);
    guide->mPicture->mX = 0xd0;
    guide->mPicture->mY = 0x60;
    guide->mPicture->mAlpha = 0;
    guide->mExitCallback = CutSquidGuideExit;
    guide->mUpdateCallback = AdvanceCutSquidGuide;
}

void AdvanceCutSquidGuide(void) {
    struct GuideWork *guide;
    s32 state;
    s32 angle;
    s32 scaled;

    guide = GetCurrentTask();
    state = guide->mState;
    if (state > 0) {
        if (state == 1) {
            guide->mPicture->mAlpha = 0;
            guide->mState = guide->mState + 1;
            return;
        }
        if (state == 3) {
            guide->mBlinkFrames = 0;
            guide->mState = 0;
            return;
        }
        if (state < 4) {
            return;
        }
        switch (state) {
            case 4:
                SetPictureAnim(guide->mPicture, 4);
                guide->mPicture->mX = 0x30;
                guide->mPicture->mY = 0x58;
                break;
            case 5:
                SetPictureAnim(guide->mPicture, 3);
                guide->mPicture->mX = 0x30;
                guide->mPicture->mY = 0x68;
                break;
            case 6:
                SetPictureAnim(guide->mPicture, 1);
                guide->mPicture->mX = 0x58;
                guide->mPicture->mY = 0x60;
                break;
            default:
                SetPictureAnim(guide->mPicture, 2);
                guide->mPicture->mX = 0x78 - (guide->mState - 7 << 4);
                guide->mPicture->mY = 0x60;
                break;
        }
        guide->mPicture->mAlpha = 0x1f;
        guide->mBlinkFrames = 0;
        guide->mState = 2;
        return;
    }
    guide->mBlinkFrames = guide->mBlinkFrames + 1;
    if (guide->mBlinkFrames >= 0x20) {
        guide->mBlinkFrames = 0;
    }
    angle = guide->mBlinkFrames << 0xf;
    scaled = data_0207c53c[angle / 32 >> 4].mUnk_00[0] * 0x1f;
    guide->mPicture->mAlpha = scaled / 0x1000;
}

void CutSquidGuideExit(struct GuideWork *guide) {
    FreePictureAndClearPointer(&guide->mPicture);
}

void ChopInit(void) {
    struct Unk0202f834Z *task;
    struct CookingState *cooking;
    s32 variant;

    task = GetCurrentTask();
    cooking = GetCooking();
    gChopNextScene = NULL;
    cooking->mUnk_1c = 1;
    if (cooking->mCookMode == 4) {
        cooking->mStage.mStageCount = 5;
        gChopKind = gChopRoundKinds[cooking->mStage.mStageIndex];
        gChopParams = &gChopRoundParams[cooking->mStage.mStageIndex];
    } else {
        variant = cooking->mUnk_14;
        gChopKind = variant;
        if (variant >= 0x13) {
            gChopKind = 0;
        }
        gChopParams = &gChopKindParams[gChopKind];
    }
    ChopLoadScreen();
    ChopLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(ChopStart, 0x10);
    task->mUpdateCallback = ChopUpdate;
    task->mExitCallback = ChopExit;
    SetDisplaysOn(1);
}

void ChopUpdate(void) {
    struct Unk0202f834Z *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gChopNextScene;
    if (nextScene != NULL) {
        task->mNextSceneFunc = nextScene;
        task->mUpdateCallback = FadeOutToNextScene;
        gChopNextScene = NULL;
    }
}

void ChopExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    ChopRelease();
}

s32 ChopLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_b00b.NCGR", NULL, "data/com/bg/MG_bg01_b00b.NSCR"}, 0, 1, 3},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 5, gChopBgPaletteName);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0xc, 0, 0);
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void ChopLoad(void) {
    struct PictureFileNames names[2] = {
        {{0, 0, "data/yama/sp/MG019_sp00.NCBR", "data/yama/sp/MG019_sp00.NCER", "data/yama/sp/MG019_sp00.NANR",
          "data/yama/sp/MG019_sp00.NCLR"}},
        {{0,
          0,
          "data/yama/sp/MG019_sp10.NCBR",
          "data/yama/sp/MG019_sp10.NCER",
          "data/yama/sp/MG019_sp10.NANR",
          "data/yama/sp/MG019_sp10.NCLR",
          {0},
          97280}},
    };

    OS_SPrintf((char *) (names[1].mSource.mNcbrName + 0x15), gChopSpNcbrFormat, gChopParams->mFileNumber);
    OS_SPrintf((char *) (names[1].mSource.mCellsName + 0x15), gChopSpNcerFormat, gChopParams->mFileNumber);
    OS_SPrintf((char *) (names[1].mSource.mCellAnimsName + 0x15), gChopSpNanrFormat, gChopParams->mFileNumber);
    OS_SPrintf((char *) (names[1].mSource.mPaletteName + 0x15), gChopSpNclrFormat, gChopParams->mFileNumber);
    LoadPictureFiles(&names[0], &gChopSp00Files);
    LoadPictureFiles(&names[1], &gChopSp10Files);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, &gChopFontFiles);
}

void ChopRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gChopSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 3);
}

void ChopStart(void) {
    struct ChopWork *work;

    work = GetCurrentTask();
    PrintStepTitle(&gChopFontFiles);
    ShowMeterEx(&work->mCutCount, gChopParams->mCutCount, TRUE);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(gChopParams->mClockFrameCount);
    ChopCreatePictures();
    work->mUpdateCallback = ChopWaitStart;
}

void ChopCreatePictures(void) {
    struct ChopWork *work;
    struct ChopParams *params;
    struct ChopParams *kind17Params;
    struct ChopParams *otherParams;
    struct ChopParams *kind17KnifeParams;
    struct ChopParams *knifeParams;

    work = GetCurrentTask();
    work->mFoodPicture = CreatePicture(PICTURE_KIND_3D_IMAGE, &gChopSp10Files, 0, -1, 0);
    work->mFoodPicture->mX = 0x68 - (gChopParams->mWidth / 2);
    work->mFoodPicture->mY = 0x58 - (gChopParams->mHeight / 2);
    work->mFoodPicture->mPriority = 0x3f;
    params = gChopParams;
    SetImagePictureRect(work->mFoodPicture, params->mSrcX, params->mSrcY, params->mWidth, params->mHeight);
    work->mFoodPicture->mQuad->mPaletteNumber = 0;
    work->mSlidingPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gChopSp00Files, 0, -1, 0);
    if (gChopKind == 0x11) {
        kind17Params = gChopParams;
        work->mSlidingPicture->mX = (kind17Params->mWidth / 2) + 0x24 - kind17Params->mSliceWidth;
    } else {
        otherParams = gChopParams;
        work->mSlidingPicture->mX = (otherParams->mWidth / 2) + 0x44 - otherParams->mSliceWidth;
    }
    work->mSlidingPicture->mY = 0x48;
    work->mSlidingPicture->mPriority = 0xa;
    work->mSlidingShadowPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gChopSp00Files, 1, -1, 0);
    work->mSlidingShadowPicture->mX = work->mSlidingPicture->mX + 4;
    work->mSlidingShadowPicture->mY = work->mSlidingPicture->mY + 4;
    work->mSlidingShadowPicture->mAlpha = 8;
    work->mSlidingShadowPicture->mPriority = 0xc;
    if (gChopKind == 0x11) {
        work->mKnifePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gChopSp00Files, 0xd, -1, PICTURE_CELL_BOUNDS);
        kind17KnifeParams = gChopParams;
        work->mKnifePicture->mX = (kind17KnifeParams->mWidth / 2) + 0x54 - kind17KnifeParams->mSliceWidth;
        work->mKnifePicture->mY = 0x67 - (gChopParams->mHeight / 2);
        work->mKnifePicture->mPriority = 0xb;
        work->mSecondPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gChopSp00Files, 0xc, -1, 0);
        work->mSecondPicture->mX = work->mKnifePicture->mX + gChopParams->mSliceWidth;
        work->mSecondPicture->mY = work->mKnifePicture->mY;
        work->mSecondPicture->mPriority = 0x3d;
        work->mSecondPicture->mAlpha = 0;
        return;
    }
    work->mKnifePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gChopSp00Files, 0x10, -1, PICTURE_CELL_BOUNDS);
    knifeParams = gChopParams;
    work->mKnifePicture->mX = (knifeParams->mWidth / 2) + 0x68 - knifeParams->mSliceWidth;
    work->mKnifePicture->mY = 0x78;
    work->mKnifePicture->mPriority = 0xb;
}
