#include "main/code_02050af8.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0204ff68.h"
#include "main/code_020517bc.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct RemoveTendonRowValue gRemoveTendonExampleFrameCounts[3] = {{300, 400, 5}, {480, 360, 6}, {600, 320, 8}};
struct RemoveTendonOffset gRemoveTendonOffsets[8] = {{-72, -16}, {-48, -32}, {0, -24}, {0x20, 0x10},
                                                     {0x38, 8},  {-56, 0},   {-8, 8},  {0x18, 8}};
struct PictureFiles gRemoveTendonMainSp00Files;
struct CookingState *gBreakEggCooking;

u8 gRemoveTendonBgPaletteName[32] = "data/com/bg/MG_bg01_b00b.NCLR";
struct RemoveTendonPictures gRemoveTendonPictures;
struct RemoveTendonTendon gRemoveTendonTendons[8];
struct PictureFiles gRemoveTendonSp00Files;
struct PictureFiles gRemoveTendonSp10Files;
struct PictureFiles gRemoveTendonMainFontFiles;
struct PictureFiles gRemoveTendonFontFiles;
s32 data_02110b6c;

void BreakEggWaitNextEgg(void) {
    struct BreakEggResultWork *work;
    struct Picture *egg;
    struct Picture *front;
    struct Picture *eggPicture;
    struct Picture *offsetBase;

    work = GetCurrentTask();
    work->mWaitFrames++;
    if (work->mWaitFrames < 0x14) {
        return;
    }
    SetYajiState(YAJI_STATE_START_BLINK);
    FreePictureAndClearPointer(&gBreakEggPictures.mEggPicture);
    egg = CreatePicture(PICTURE_KIND_3D_CELL, &gBreakEggSp10Files, 1, -1, 0);
    gBreakEggPictures.mEggPicture = egg;
    PlacePicture(egg, 0xc8, 0x3c, 3);
    FreePictureAndClearPointer(&gBreakEggPictures.mFrontPicture);
    front = CreatePicture(PICTURE_KIND_3D_CELL, &gBreakEggSp00Files, 4, -1, 0);
    gBreakEggPictures.mFrontPicture = front;
    eggPicture = gBreakEggPictures.mEggPicture;
    PlacePicture(front, eggPicture->mX, eggPicture->mY, (s16) (eggPicture->mPriority - 1));
    offsetBase = gBreakEggPictures.mEggPicture;
    PlacePicture(gBreakEggPictures.mOffsetPicture, (s16) (offsetBase->mX + 0x58), (s16) (offsetBase->mY + 0x60),
                 (s16) (gBreakEggPictures.mPictures[0]->mPriority - 1));
    work->mWaitFrames = 0;
    work->mUpdateCallback = BreakEggPlay;
}

void BreakEggSetResult(void) {
    struct BreakEggResultWork *work;
    s32 eggCount;
    s32 result;
    struct CookingState *cooking;

    work = GetCurrentTask();
    eggCount = work->mEggCount;
    result = (eggCount >= 3 && (work->mFlags & BREAK_EGG_WASTED) == 0) ? 0 : eggCount >= 1 ? 1 : 2;
    cooking = gBreakEggCooking;
    if (cooking->mCookMode == 4) {
        cooking->mStage.mPoints = eggCount;
        gBreakEggCooking->mStage.mOutcome = 1;
    }
    RecordStepResultWrapper(result);
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = BreakEggWaitEnd;
}

void BreakEggWaitEnd(void) {
    struct Unk02031a8cZ *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    data_02110b6c = 0;
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

void RemoveTendonInit(void) {
    struct Unk0202f834Z *work;
    struct CookingState *cooking;

    work = GetCurrentTask();
    cooking = GetCooking();
    RemoveTendonLoadScreen();
    RemoveTendonLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    cooking->mUnk_1c = 1;
    AddCommonTasks(1);
    RequestNextScene(NULL);
    AddTask(RemoveTendonStart, 0x10);
    work->mUpdateCallback = UpdateSceneRequest;
    work->mExitCallback = RemoveTendonExit;
    SetDisplaysOn(1);
}

void RemoveTendonExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 2; i++) {
        gRemoveTendonPictures.mPictures[i] = NULL;
    }
    RemoveTendonRelease();
}

s32 RemoveTendonLoadScreen(void) {
    s32 powerControl;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_b00b.NCGR", 0, "data/com/bg/MG_bg01_b00b.NSCR"}, 0, 1, 4},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 8, gRemoveTendonBgPaletteName);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    powerControl = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = powerControl;
    return powerControl;
}

void RemoveTendonLoad(void) {
    s32 variant;
    struct PictureFileNames pictureNames[5] = {
        {{0, 0, "data/tonaki/obj/MG042_sp00.NCBR", "data/tonaki/obj/MG042_sp00.NCER", "data/tonaki/obj/MG042_sp00.NANR",
          "data/tonaki/obj/MG042_sp00.NCLR"}},
        {{1, "data/tonaki/obj/MG042_sp00.NCGR", 0, "data/tonaki/obj/MG042_sp00.NCER", "data/tonaki/obj/MG042_sp00.NANR",
          "data/tonaki/obj/MG042_sp00.NCLR"}},
        {{1, "data/tonaki/obj/MG042_sp10.NCGR", 0, "data/tonaki/obj/MG042_sp10.NCER", 0,
          "data/tonaki/obj/MG042_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    variant = GetCooking()->mUnk_14;
    if (variant >= 2) {
        variant = 1;
    }
    SetPictureFileNumber(&pictureNames[2], 0x18, variant + 0xa);
    LoadPictureFiles(&pictureNames[0], &gRemoveTendonSp00Files);
    LoadPictureFiles(&pictureNames[2], &gRemoveTendonSp10Files);
    LoadPictureFiles(&pictureNames[1], &gRemoveTendonMainSp00Files);
    LoadPictureFiles(&pictureNames[3], &gRemoveTendonMainFontFiles);
    LoadPictureFiles(&pictureNames[4], &gRemoveTendonFontFiles);
    CreateCookUPictures(0);
    LoadPaletteRange(1, 1, 5, 1, pictureNames[2].mSource.mPaletteName);
    InitBubble(&gRemoveTendonFontFiles);
    LoadFontPalette(3);
}

void RemoveTendonRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gRemoveTendonSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 5);
}

void RemoveTendonStart(void) {
    struct RemoveTendonWork *work = GetCurrentTask();
    struct CookingState *cooking;
    struct RandomState *random;
    s32 i;
    char *texts[5] = {"Remember!", "Remember!", "Remember!", "Remember!", "Remember!"};

    cooking = GetCooking();
    gRemoveTendonStage = &cooking->mStage;
    gRemoveTendonStage->mStageCount = 3;
    if (cooking->mCookMode != 4) {
        work->mExampleFrameCount = 0x12c;
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        work->mTendonCount = (s16) ((u16) (((random->mValue >> 0x10) * 2) >> 0x10) + 2);
    } else {
        work->mExampleFrameCount = gRemoveTendonExampleFrameCounts[gRemoveTendonStage->mStageIndex].mValue;
        work->mTendonCount = gRemoveTendonExampleFrameCounts[gRemoveTendonStage->mStageIndex].mTendonCount;
    }
    work->mCutCount = 0;
    work->mFlags = 0;
    for (i = 0; i < 8; i++) {
        work->mIsOffsetUsed[i] = FALSE;
    }
    RemoveTendonPrintTitle();
    RemoveTendonCreatePictures();
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_RUNNING);
    SetClockFrameCount(work->mExampleFrameCount);
    ShowBubble(texts[GetLanguage()]);
    work->mUpdateCallback = RemoveTendonWaitExample;
}

void RemoveTendonWaitExample(void) {
    struct RemoveTendonWork *work;
    struct TouchPoint *press;
    struct CookingState *cooking;
    s32 i;

    work = GetCurrentTask();
    press = GetPressedTouch();
    cooking = GetCooking();
    work->mExampleFrames = work->mExampleFrames + 1;
    if ((press->mPressed != 1 || work->mExampleFrames < 6) && work->mExampleFrames < work->mExampleFrameCount) {
        return;
    }
    StopSound(0xe);
    StopSound(0xf);
    StopSound(0x10);
    work->mExampleFrames = 0;
    SetClockState(CLOCK_STOPPED);
    SetClockFrames(0);
    for (i = 0; i < work->mTendonCount; i++) {
        gRemoveTendonTendons[i].mPicture->mAlpha = 0;
    }
    if (cooking->mCookMode != 4) {
        SetClockFrameCount((s16) (work->mTendonCount * 0x5a));
    } else {
        SetClockFrameCount(gRemoveTendonExampleFrameCounts[gRemoveTendonStage->mStageIndex].mClockFrameCount);
    }
    GetCooking()->mUnk_1c = 0;
    work->mUpdateCallback = RemoveTendonWaitStart;
}

void RemoveTendonWaitStart(void) {
    void (**work)();

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    HideBubble();
    SetClockState(CLOCK_RUNNING);
    *work = RemoveTendonPlay;
}

s32 RemoveTendonPrintTitle(void) {
    return PrintStepTitle(&gRemoveTendonFontFiles);
}

static inline u16 RemoveTendonRandom(u16 bound) {
    struct RandomState *random;

    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    return ((random->mValue >> 0x10) * bound) >> 0x10;
}

void RemoveTendonCreatePictures(void) {
    struct RemoveTendonWork *work;
    u32 winOut;
    s32 i;
    u16 offsetIndex;

    work = GetCurrentTask();
    gRemoveTendonPictures.mPictures[0] = CreatePicture(PICTURE_KIND_MAIN, &gRemoveTendonSp10Files, 0, -1, 0);
    PlacePicture(gRemoveTendonPictures.mPictures[0], 0x80, 0x60, 2);
    gRemoveTendonPictures.mPictures[1] = CreatePicture(PICTURE_KIND_MAIN, &gRemoveTendonSp10Files, 1, -1, 0);
    PlacePicture(gRemoveTendonPictures.mPictures[1], 0x80, 0x60, 0);
    SetPictureWindowMode(gRemoveTendonPictures.mPictures[1]);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0xe000) | 0x8000;
    winOut = (reg_G2_WINOUT & ~0x3f00) | 0x1700;
    reg_G2_WINOUT = winOut | 0x2000;
    winOut = (reg_G2_WINOUT & ~0x3f) | 0xd;
    reg_G2_WINOUT = winOut | 0x20;
    for (i = 0; i < work->mTendonCount; i++) {
        do {
            offsetIndex = RemoveTendonRandom(8);
        } while (work->mIsOffsetUsed[offsetIndex] == TRUE);
        work->mIsOffsetUsed[offsetIndex] = TRUE;
        gRemoveTendonTendons[i].mIsSideways = RemoveTendonRandom(2);
        gRemoveTendonTendons[i].mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gRemoveTendonSp00Files, 0,
                                                         gRemoveTendonTendons[i].mIsSideways + 4, PICTURE_SUB_OBJ_MODE);
        gRemoveTendonTendons[i].mPicture->mX =
            gRemoveTendonPictures.mPictures[0]->mX + gRemoveTendonOffsets[offsetIndex].mX;
        gRemoveTendonTendons[i].mPicture->mX += (s16) RemoveTendonRandom(8);
        gRemoveTendonTendons[i].mPicture->mY =
            gRemoveTendonPictures.mPictures[0]->mY + gRemoveTendonOffsets[offsetIndex].mY;
        gRemoveTendonTendons[i].mPicture->mY += (s16) RemoveTendonRandom(8);
        gRemoveTendonTendons[i].mPicture->mPriority = 2;
        if (gRemoveTendonTendons[i].mIsSideways == TRUE) {
            gRemoveTendonTendons[i].mTop = gRemoveTendonTendons[i].mPicture->mY - 0x14;
            gRemoveTendonTendons[i].mBottom = gRemoveTendonTendons[i].mPicture->mY + 0x14;
            gRemoveTendonTendons[i].mLeft = gRemoveTendonTendons[i].mPicture->mX - 0x20;
            gRemoveTendonTendons[i].mRight = gRemoveTendonTendons[i].mPicture->mX + 0x20;
        } else {
            gRemoveTendonTendons[i].mTop = gRemoveTendonTendons[i].mPicture->mY - 0x20;
            gRemoveTendonTendons[i].mBottom = gRemoveTendonTendons[i].mPicture->mY + 0x20;
            gRemoveTendonTendons[i].mLeft = gRemoveTendonTendons[i].mPicture->mX - 0x14;
            gRemoveTendonTendons[i].mRight = gRemoveTendonTendons[i].mPicture->mX + 0x14;
        }
        gRemoveTendonTendons[i].mFlags = 0;
    }
}

void RemoveTendonPlay(void) {
    struct RemoveTendonWork *work;
    struct TouchState *touch;
    s32 i;

    work = GetCurrentTask();
    touch = GetTouch();
    if ((work->mFlags & REMOVE_TENDON_WAIT_RELEASE) == 0) {
        for (i = 0; i < work->mTendonCount; i++) {
            if ((gRemoveTendonTendons[i].mFlags & REMOVE_TENDON_CUT) == 0) {
                if (gRemoveTendonTendons[i].mIsSideways == FALSE) {
                    if (touch->mTouch == 1 && gRemoveTendonTendons[i].mLeft <= touch->mX &&
                        touch->mX <= gRemoveTendonTendons[i].mRight) {
                        if (touch->mY < gRemoveTendonTendons[i].mTop + 0xa) {
                            gRemoveTendonTendons[i].mFlags |= REMOVE_TENDON_TOP_OR_LEFT_END;
                        }
                        if (touch->mY > gRemoveTendonTendons[i].mBottom - 0xa) {
                            gRemoveTendonTendons[i].mFlags |= REMOVE_TENDON_BOTTOM_OR_RIGHT_END;
                        }
                    } else {
                        if ((gRemoveTendonTendons[i].mFlags & REMOVE_TENDON_TOP_OR_LEFT_END) != 0) {
                            gRemoveTendonTendons[i].mFlags &= 0xfffb;
                        }
                        if ((gRemoveTendonTendons[i].mFlags & REMOVE_TENDON_BOTTOM_OR_RIGHT_END) != 0) {
                            gRemoveTendonTendons[i].mFlags &= 0xfff7;
                        }
                    }
                } else {
                    if (touch->mTouch == 1 && gRemoveTendonTendons[i].mTop <= touch->mY &&
                        touch->mY <= gRemoveTendonTendons[i].mBottom) {
                        if (touch->mX < gRemoveTendonTendons[i].mLeft + 0xa) {
                            gRemoveTendonTendons[i].mFlags |= REMOVE_TENDON_TOP_OR_LEFT_END;
                        }
                        if (touch->mX > gRemoveTendonTendons[i].mRight - 0xa) {
                            gRemoveTendonTendons[i].mFlags |= REMOVE_TENDON_BOTTOM_OR_RIGHT_END;
                        }
                    } else {
                        if ((gRemoveTendonTendons[i].mFlags & REMOVE_TENDON_TOP_OR_LEFT_END) != 0) {
                            gRemoveTendonTendons[i].mFlags &= 0xfffb;
                        }
                        if ((gRemoveTendonTendons[i].mFlags & REMOVE_TENDON_BOTTOM_OR_RIGHT_END) != 0) {
                            gRemoveTendonTendons[i].mFlags &= 0xfff7;
                        }
                    }
                }
                if ((gRemoveTendonTendons[i].mFlags & REMOVE_TENDON_TOP_OR_LEFT_END) != 0 &&
                    (gRemoveTendonTendons[i].mFlags & REMOVE_TENDON_BOTTOM_OR_RIGHT_END) != 0) {
                    PlaySoundEffect(0x75);
                    if (gRemoveTendonTendons[i].mIsSideways == FALSE) {
                        SetPictureAnim(gRemoveTendonTendons[i].mPicture, 6);
                    } else {
                        SetPictureAnim(gRemoveTendonTendons[i].mPicture, 7);
                    }
                    gRemoveTendonTendons[i].mPicture->mAlpha = 0x1f;
                    gRemoveTendonTendons[i].mFlags |= REMOVE_TENDON_CUT;
                    work->mFlags |= REMOVE_TENDON_WAIT_RELEASE;
                    work->mCutCount++;
                    AddTask(RemoveTendonCreateCutPicture, 0x15)->mUnk_24 = i;
                    break;
                }
            }
        }
    } else if (touch->mTouch != 1) {
        work->mFlags &= 0xfffd;
    }
    if (work->mCutCount != work->mTendonCount && GetClockState() != CLOCK_TIME_UP) {
        return;
    }
    RemoveTendonSetResult();
}
