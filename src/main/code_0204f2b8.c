#include "main/code_0204f2b8.h"
#include "main/code_02000b44.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201d884.h"
#include "main/code_0202ae20.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_0204d404.h"
#include "main/code_0204de70.h"
#include "main/code_0204ec4c.h"

struct PictureFiles gWashRiceUp00Files;

void WashRiceRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gWashRiceSp11Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 5);
}

void WashRiceStart(void) {
    struct WashRiceStartWork *work;
    s32 radius;

    work = GetCurrentTask();
    work->mSpotCount = 2;
    radius = work->mMode == 0 ? 0x48 : 0x28;
    work->mRadiusMax = radius;
    WashRiceCreateUpperPictures();
    WashRiceCreatePictures();
    work->mClockFrameCount = 0x3e8;
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(work->mClockFrameCount);
    work->mStirDirection = WASH_RICE_STIR_NONE;
    work->mPlayFrames = 0;
    work->mFadedLayerCount = 0;
    work->mFlags = 0;
    work->mStirSpeed = 0;
    work->mPrevStirSpeed = 0;
    work->mUnk_40 = 0;
    work->mCrossedZero = FALSE;
    work->mIsStirring = FALSE;
    work->mUpdateCallback = WashRiceWaitStart;
}

void WashRiceWaitStart(void) {
    void (**work)();

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *work = WashRicePlay;
}

void WashRiceCreateUpperPictures(void) {
    struct Picture *firstPicture;
    struct Picture *secondPicture;
    void *indicatorPicture;
    struct Picture *lastPicture;

    PrintStepTitle(&gWashRiceFontFiles);
    firstPicture = CreatePicture(PICTURE_KIND_SUB, &gWashRiceUp00Files, 0, -1, 0);
    gWashRicePictures.mUnk_44 = firstPicture;
    PlacePicture(firstPicture, 0x80, 0x60, 2);
    secondPicture = CreatePicture(PICTURE_KIND_SUB, &gWashRiceUp00Files, 1, -1, 0);
    gWashRicePictures.mUnk_70 = secondPicture;
    PlacePicture(secondPicture, 0x80, 0x78, 1);
    indicatorPicture = CreatePicture(PICTURE_KIND_SUB, &gWashRiceUp00Files, -1, 0, 0);
    gWashRicePictures.mIndicatorPicture = indicatorPicture;
    PlacePicture(indicatorPicture, 0x10, 0xb4, 0);
    lastPicture = CreatePicture(PICTURE_KIND_SUB, &gWashRiceUp00Files, 0x1c, -1, 0);
    gWashRicePictures.mUnk_90 = lastPicture;
    PlacePicture(lastPicture, 0x80, 0x60, 1);
}
