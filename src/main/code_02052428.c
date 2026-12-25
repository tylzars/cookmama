#include "main/code_02052428.h"
#include "main/code_02053080.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02050af8.h"
#include "main/code_020517bc.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

#define MEASURE_RICE_FALLING 2
#define MEASURE_RICE_LANDED 4
#define MEASURE_RICE_FILLING 0x10
#define MEASURE_RICE_CUP_FREE 0x20
#define MEASURE_RICE_CUP_HELD 0x40
#define MEASURE_RICE_MISSED 0x80

struct MeasureRicePictures gMeasureRicePictures;

s16 gMeasureRiceHintY;
#define MEASURE_RICE_OVERFLOW_FRAMES 0xb4
s16 gMeasureRiceVariant;
s16 gMeasureRiceHintX;
struct PictureFiles gMeasureRiceSp00Files;
struct PictureFiles gMeasureRiceSp10Files;

// The switch fills the cup; once it is off the cup is carried with the touch.
void MeasureRicePlay(void) {
    struct MeasureRiceWork *work;
    struct TouchState *touch;
    s32 flags;
    s32 frames;
    struct Picture *splash;
    struct Picture *levelPicture;
    s32 level;
    struct Picture *cup;
    s32 oldX;
    s32 oldY;

    work = GetCurrentTask();
    touch = GetTouch();
    if (GetClockState() == CLOCK_TIME_UP) {
        MeasureRiceSetResult();
        return;
    }
    flags = work->mFlags;
    if ((flags & MEASURE_RICE_FILLING) == 0) {
        if (IsPicturePressed(gMeasureRicePictures.mSwitchPicture, 0) != 0) {
            SetPictureCell(gMeasureRicePictures.mSwitchPicture, 0xe);
            SetPictureCell(gMeasureRicePictures.mStreamPicture, 7);
            PlacePicture(gMeasureRicePictures.mStreamPicture, 0xe4, 0x9c, 0x14);
            if (gMeasureRiceVariant != 0) {
                if (work->mStateFrames < MEASURE_RICE_OVERFLOW_FRAMES) {
                    PlaySoundEffect(0x40);
                } else {
                    PlaySoundEffect(0x41);
                }
            } else if (work->mStateFrames < MEASURE_RICE_OVERFLOW_FRAMES) {
                PlaySoundEffect(0x51);
            } else {
                PlaySoundEffect(0x52);
            }
            if ((work->mFlags & MEASURE_RICE_CUP_FREE) == 0) {
                levelPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceSp10Files, 1, -1, 0);
                gMeasureRicePictures.mCupLevelPicture = levelPicture;
                PlacePicture(levelPicture, 0xe2, 0x89, 0xc);
            } else {
                PlacePicture(gMeasureRicePictures.mHintPicture, gMeasureRiceHintX, gMeasureRiceHintY, 0xc);
                work->mFlags = work->mFlags & 0xffdf;
                if (work->mStateFrames >= MEASURE_RICE_OVERFLOW_FRAMES) {
                    PlacePicture(gMeasureRicePictures.mCupTopPicture, 0xe2, 0x89, 0xc);
                }
            }
            PlacePicture(gMeasureRicePictures.mSplashPicture, 0xe2, (s16) (0x94 - (s16) work->mCupLevel * 6), 0xe);
            work->mFlags = work->mFlags | MEASURE_RICE_FILLING;
        }
    } else if ((flags & MEASURE_RICE_CUP_FREE) == 0) {
        work->mStateFrames = work->mStateFrames + 1;
        frames = work->mStateFrames;
        if (frames % 0x1e == 0 && frames <= 0x96) {
            work->mCupLevel = work->mCupLevel + 1;
            SetPictureCell(gMeasureRicePictures.mCupLevelPicture, work->mCupLevel + 1);
            splash = gMeasureRicePictures.mSplashPicture;
            splash->mY = splash->mY - 6;
        }
        if (work->mStateFrames == MEASURE_RICE_OVERFLOW_FRAMES) {
            work->mFlags = work->mFlags | MEASURE_RICE_MISSED;
            SetPictureAnim(gMeasureRicePictures.mCupTopPicture, 4);
            PlacePicture(gMeasureRicePictures.mCupTopPicture, 0xe2, 0x89, 0xc);
            if (gMeasureRiceVariant != 0) {
                StopSound(0x40);
                PlaySoundEffect(0x41);
            } else {
                StopSound(0x51);
                PlaySoundEffect(0x52);
            }
        }
        if (IsPicturePressed(gMeasureRicePictures.mSwitchPicture, 0) != 0) {
            gMeasureRicePictures.mStreamPicture->mX = -0x32;
            SetPictureCell(gMeasureRicePictures.mSwitchPicture, 0xd);
            gMeasureRicePictures.mSplashPicture->mX = -0x14;
            gMeasureRicePictures.mCupTopPicture->mX = -0x32;
            if (gMeasureRiceVariant != 0) {
                if (work->mStateFrames < MEASURE_RICE_OVERFLOW_FRAMES) {
                    StopSound(0x40);
                } else {
                    StopSound(0x41);
                }
            } else if (work->mStateFrames < MEASURE_RICE_OVERFLOW_FRAMES) {
                StopSound(0x51);
            } else {
                StopSound(0x52);
            }
            PlacePicture(gMeasureRicePictures.mHintPicture, 0xc9, 0x89, 0xa);
            work->mFlags = work->mFlags | MEASURE_RICE_CUP_FREE;
            work->mFlags = work->mFlags & 0xffef;
        }
    }
    if ((work->mFlags & MEASURE_RICE_CUP_FREE) == 0) {
        return;
    }
    if (IsPicturePressed(gMeasureRicePictures.mCupPicture, 0) != 0) {
        PlaySoundEffect(0xb);
        FreePictureAndClearPointer((struct Picture **) &gMeasureRicePictures.mHintPicture);
        level = work->mCupLevel;
        if (level < 3) {
            SetPictureAnim(gMeasureRicePictures.mCupTopPicture, 5);
        } else {
            SetPictureAnim(gMeasureRicePictures.mCupTopPicture, level + 3);
        }
        PlacePicture(gMeasureRicePictures.mCupTopPicture, 0xe2, (s16) (0x18 - (s16) work->mCupLevel * 6), 0xc);
        work->mFlags = work->mFlags | MEASURE_RICE_CUP_HELD;
    }
    if ((work->mFlags & MEASURE_RICE_CUP_HELD) == 0) {
        return;
    }
    if (touch->mTouch == 1) {
        cup = gMeasureRicePictures.mCupPicture;
        oldX = cup->mX;
        oldY = cup->mY;
        cup->mX = touch->mX;
        gMeasureRicePictures.mCupPicture->mY = touch->mY;
        if (MeasureRiceDoPicturesOverlap(gMeasureRicePictures.mCupPicture, gMeasureRicePictures.mContainerPicture) ==
            0) {
            gMeasureRicePictures.mCupLevelPicture->mX = touch->mX;
            gMeasureRicePictures.mCupLevelPicture->mY = touch->mY;
            gMeasureRicePictures.mCupTopPicture->mX = touch->mX;
            gMeasureRicePictures.mCupTopPicture->mY = touch->mY + 0xe - (s16) work->mCupLevel * 6;
            return;
        }
        gMeasureRicePictures.mCupPicture->mX = oldX;
        gMeasureRicePictures.mCupPicture->mY = oldY;
        return;
    }
    work->mStateFrames = 0;
    SetPictureAnim(gMeasureRicePictures.mCupPicture, 0);
    FreePictureAndClearPointer(&gMeasureRicePictures.mCupLevelPicture);
    gMeasureRicePictures.mCupTopPicture->mX = -0x14;
    work->mFlags = work->mFlags & 0xffbf;
    work->mFlags = work->mFlags & 0xffdf;
    gMeasureRicePictures.mCupPicture->mPriority = gMeasureRicePictures.mContentsPicture->mPriority - 2;
    work->mUpdateCallback = MeasureRicePour;
}

// Drops portions from the cup; those that land in the container are added up.
void MeasureRicePour(void) {
    struct MeasureRiceWork *work;
    s32 sinkFrames;
    struct Picture *stream;
    struct Picture *cup;
    struct Picture *portion;
    s32 halfWidth;
    s32 containerX;
    s32 portionX;
    struct Picture *contents;
    struct Picture *falling;
    s32 flags;
    s32 mouthHalfWidth;
    s32 landed;
    struct Picture *newCup;
    struct Picture *hint;

    work = GetCurrentTask();
    sinkFrames = work->mCupLevel + 1 << 1;
    if ((work->mFlags & MEASURE_RICE_FALLING) == 0 && (work->mStateFrames = work->mStateFrames + 1) >= 4) {
        FreePictureAndClearPointer(&gMeasureRicePictures.mStreamPicture);
        stream = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceSp10Files, 8, -1, 0);
        cup = gMeasureRicePictures.mCupPicture;
        gMeasureRicePictures.mStreamPicture = stream;
        stream->mX = cup->mX - 0x1b;
        gMeasureRicePictures.mStreamPicture->mY = gMeasureRicePictures.mCupPicture->mY + 0x20;
        portion = gMeasureRicePictures.mStreamPicture;
        halfWidth = gMeasureRiceSp00Numbers[gMeasureRiceVariant].mUnk_06;
        containerX = gMeasureRicePictures.mContainerPicture->mX;
        portionX = portion->mX;
        if (containerX - halfWidth < portionX && portionX < containerX + halfWidth) {
            portion->mPriority = gMeasureRicePictures.mContentsPicture->mPriority + 1;
        } else {
            portion->mPriority = (*(struct Unk0205267c_108 *) &gMeasureRicePictures).mGoalLinePicture->mPriority + 1;
        }
        work->mFlags = work->mFlags | MEASURE_RICE_FALLING;
        work->mStateFrames = 0;
    }
    if ((work->mFlags & MEASURE_RICE_LANDED) != 0) {
        work->mStateFrames = work->mStateFrames + 1;
        if (work->mStateFrames <= sinkFrames) {
            contents = gMeasureRicePictures.mContentsPicture;
            contents->mY = contents->mY - 1;
        }
        gMeasureRicePictures.mSplashPicture->mY = gMeasureRicePictures.mContentsPicture->mY;
        if (gMeasureRicePictures.mStreamPicture->mY - 0x10 > gMeasureRicePictures.mContentsPicture->mY - 0x20) {
            gMeasureRicePictures.mSplashPicture->mX = -0x14;
        }
    }
    if ((work->mFlags & MEASURE_RICE_FALLING) == 0) {
        return;
    }
    falling = gMeasureRicePictures.mStreamPicture;
    falling->mY = falling->mY + 5;
    flags = work->mFlags;
    if ((flags & MEASURE_RICE_LANDED) == 0) {
        if (gMeasureRicePictures.mCupPicture->mY < gMeasureRicePictures.mContainerPicture->mY) {
            if (gMeasureRicePictures.mStreamPicture->mY > gMeasureRicePictures.mContentsPicture->mY - 0x20) {
                mouthHalfWidth = gMeasureRiceSp00Numbers[gMeasureRiceVariant].mUnk_06;
                if (gMeasureRicePictures.mContainerPicture->mX - mouthHalfWidth <
                        gMeasureRicePictures.mStreamPicture->mX &&
                    gMeasureRicePictures.mStreamPicture->mX <
                        gMeasureRicePictures.mContainerPicture->mX + mouthHalfWidth) {
                    work->mFlags = flags | MEASURE_RICE_LANDED;
                    gMeasureRicePictures.mSplashPicture->mX = gMeasureRicePictures.mStreamPicture->mX;
                    gMeasureRicePictures.mSplashPicture->mY = gMeasureRicePictures.mContentsPicture->mY - 4;
                    gMeasureRicePictures.mSplashPicture->mPriority =
                        (*(struct Unk0205267c_108 *) &gMeasureRicePictures).mContainerBackPicture->mPriority + 1;
                    if (gMeasureRiceVariant != 0) {
                        PlaySoundEffect(0x3f);
                    } else {
                        PlaySoundEffect(0x53);
                    }
                }
            }
        }
    }
    landed = work->mFlags & MEASURE_RICE_LANDED;
    if (!(landed != 0 && gMeasureRicePictures.mStreamPicture->mY >= 0x9c && work->mStateFrames > sinkFrames)) {
        if (landed != 0) {
            return;
        }
        if (gMeasureRicePictures.mStreamPicture->mY < 0xfc) {
            return;
        }
    }
    if (landed == 0) {
        work->mFlags = work->mFlags | MEASURE_RICE_MISSED;
        AddClockFrames(0x64);
    }
    if ((work->mFlags & MEASURE_RICE_LANDED) != 0) {
        work->mPouredAmount = work->mPouredAmount + (s16) (work->mCupLevel + 1);
        work->mFlags = work->mFlags & 0xfffb;
    }
    work->mFlags = work->mFlags & 0xfffd;
    work->mStateFrames = 0;
    gMeasureRicePictures.mSplashPicture->mX = -0x14;
    FreePictureAndClearPointer(&gMeasureRicePictures.mStreamPicture);
    if (gMeasureRiceVariant != 0) {
        gMeasureRicePictures.mStreamPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceSp10Files, 7, -1, 0);
    } else {
        gMeasureRicePictures.mStreamPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceSp10Files, -1, 9, 0);
    }
    PlacePicture(gMeasureRicePictures.mStreamPicture, -0x14, 0, 0xf);
    if (work->mPouredAmount >= work->mGoalAmount) {
        MeasureRiceSetResult();
        return;
    }
    work->mCupLevel = 0;
    FreePictureAndClearPointer(&gMeasureRicePictures.mCupPicture);
    newCup = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceSp10Files, 0, -1, 0);
    gMeasureRicePictures.mCupPicture = newCup;
    PlacePicture(newCup, 0xe2, 0x89, 0xb);
    hint = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceSp00Files, -1, 0, 0);
    gMeasureRicePictures.mHintPicture = hint;
    PlacePicture(hint, gMeasureRiceHintX, gMeasureRiceHintY, 0xc);
    work->mUpdateCallback = MeasureRicePlay;
}

void MeasureRiceSetResult(void) {
    struct MeasureRiceWork *work;
    s32 poured;
    s32 goal;
    s32 result;

    work = GetCurrentTask();
    poured = work->mPouredAmount;
    goal = work->mGoalAmount;
    result = (goal == poured && (work->mFlags & MEASURE_RICE_MISSED) == 0) ? 0
             : (goal - 2 <= poured && poured <= goal + 5)                  ? 1
                                                                           : 2;
    RecordStepResultWrapper(result);
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = MeasureRiceWaitEnd;
}

void MeasureRiceWaitEnd(void) {
    struct Unk02031a8cZ *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

s32 MeasureRiceDoPicturesOverlap(struct Picture *first, struct Picture *second) {
    u8 firstRect[8];
    u8 secondRect[8];

    GetPictureRect(first, (struct Rect *) firstRect);
    GetPictureRect(second, (struct Rect *) secondRect);
    return DoRectsOverlap((struct Rect *) firstRect, (struct Rect *) secondRect);
}

void BreakEggInit(void) {
    struct Unk02008cf8B *task;
    struct CookingState *cooking;

    task = GetCurrentTask();
    BreakEggLoadScreen();
    BreakEggLoad();
    cooking = GetCooking();
    gBreakEggCooking = cooking;
    if (cooking->mCookMode != 4) {
        cooking->mStage.mStageCount = 3;
    } else {
        cooking->mStage.mStageCount = 4;
    }
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    CreateFirstYaji(&gBreakEggSp10Files);
    RequestNextScene(NULL);
    AddTask(BreakEggStart, 0x10);
    task->mUnk_00 = UpdateSceneRequest;
    task->mUnk_14 = BreakEggExit;
    SetDisplaysOn(1);
}

void BreakEggExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 8; i++) {
        gBreakEggPictures.mPictures[i] = NULL;
    }
    BreakEggRelease();
}

s32 BreakEggLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg01_c01a.NCGR", "data/com/bg/MG_bg01_c01a.NCLR", "data/com/bg/MG_bg01_c01a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&background, NULL);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0x18, 0, 0);
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}
