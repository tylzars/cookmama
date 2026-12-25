#include "main/code_0201c690.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

u8 gCookUOj00NclrName[32] = "data/com/obj/cook_U_oj00.NCLR";
u8 gInfoU03Oj000NclrName[40] = "data/is/menu/obj/info_U03_oj000.NCLR";
struct SteamArea gSteamAreas[6] = {
    {0x36, 0x94, 0x6e, 3}, {0x50, 0x60, 0x64, 2}, {0x40, 0x80, 0x5a, 2},
    {0x30, 0xa0, 0x6e, 4}, {0x4a, 0x6a, 0x46, 2}, {0, 0, 0, 1},
};
s32 gSteamGrowPuffsEnabled;

void *StartSteam(struct PictureFiles *files) {
    s32 kind;
    s32 puffIndex;
    struct SteamPuffWork *puffWork;
    s32 puffCount;
    struct CookingState *cooking;
    struct Recipe *recipe;

    cooking = GetCooking();
    if (GetCooking()->mCookMode == 1) {
        recipe = cooking->mRecipe;
        kind = recipe->mUnk_14;
        if (kind == 5) {
            return recipe;
        }
        puffCount = gSteamAreas[kind].mPuffPairCount << 1;
    } else {
        puffCount = 4;
    }
    gSteamGrowPuffsEnabled = TRUE;
    puffIndex = 0;
    if (puffCount > 0) {
        do {
            if (GetCooking()->mCookMode == 3) {
                puffWork = (struct SteamPuffWork *) AddTask(AdvanceSteamGrowPuff, 0x10);
            } else {
                puffWork = (struct SteamPuffWork *) AddTask(AdvanceSteamPuff, 0x10);
                puffWork->mAreaIndex = cooking->mRecipe->mUnk_14;
            }
            puffIndex++;
            puffWork->mFiles = files;
        } while (puffIndex < puffCount);
        return puffWork;
    }
    return &gSteamGrowPuffsEnabled;
}

void AdvanceSteamPuff(void) {
    struct SteamPuffWork *work;
    s32 state;
    struct RandomState *waitRandom;
    u16 xRange;
    struct RandomState *xRandom;
    u16 xOffset;
    struct RandomState *yRandom;
    struct RandomState *endRandom;
    s32 minX;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case 0:
            work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, work->mFiles, -1, 0, PICTURE_SCALED);
            work->mPicture->mPriority = 0xa;
            work->mPicture->mAlpha = 0x14;
            waitRandom = GetRandomState();
            waitRandom->mValue = waitRandom->mMultiplier * waitRandom->mValue + waitRandom->mIncrement;
            work->mWaitFrameCount = (u16) ((u32) ((waitRandom->mValue >> 0x10) * 0x10e) >> 0x10);
            work->mState = -2;
            break;
        case -2:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > work->mWaitFrameCount) {
                work->mStateFrames = 0;
                work->mState = -1;
            }
            break;
        case -1:
            SetPictureAnimSpeed(work->mPicture, 0x800);
            xRange = gSteamAreas[work->mAreaIndex].mWidth;
            xRandom = GetRandomState();
            xRandom->mValue = xRandom->mMultiplier * xRandom->mValue + xRandom->mIncrement;
            if (xRange == 0) {
                xOffset = xRandom->mValue >> 0x10;
            } else {
                xOffset = (u32) ((xRandom->mValue >> 0x10) * xRange) >> 0x10;
            }
            minX = gSteamAreas[work->mAreaIndex].mX;
            work->mPicture->mX = minX + xOffset;
            yRandom = GetRandomState();
            yRandom->mValue = yRandom->mMultiplier * yRandom->mValue + yRandom->mIncrement;
            work->mPicture->mY =
                gSteamAreas[work->mAreaIndex].mY - (u16) ((u32) ((yRandom->mValue >> 0x10) * 0x14) >> 0x10);
            work->mState = 1;
            work->mStateFrames = 0;
            break;
        case 1:
            work->mPicture->mAlpha = GetPictureAnimFrame(work->mPicture);
            if (IsPictureAnimFinished(work->mPicture) != 1) {
                return;
            }
            endRandom = GetRandomState();
            endRandom->mValue = endRandom->mMultiplier * endRandom->mValue + endRandom->mIncrement;
            work->mWaitFrameCount = (u16) ((u32) ((endRandom->mValue >> 0x10) * 0x10e) >> 0x10);
            work->mStateFrames = 0;
            work->mState = 9;
            break;
        case 9:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= work->mWaitFrameCount) {
                return;
            }
            RestartPictureAnim(1, work->mPicture);
            work->mState = -1;
            break;
        case 0x63:
            FreePictureAndClearPointer((&work->mPicture));
            work->mRemoveRequested = TRUE;
            break;
    }
}

void AdvanceSteamGrowPuff(void) {
    struct SteamPuffWork *work;
    s32 state;
    struct RandomState *waitRandom;
    struct RandomState *xRandom;
    struct RandomState *yRandom;
    s32 frames;
    s32 scaled;
    struct Picture *growingPicture;
    s32 fadeFrames;
    struct Picture *hiddenPicture;
    struct RandomState *endRandom;

    work = GetCurrentTask();
    if (gSteamGrowPuffsEnabled == FALSE) {
        work->mState = 0x63;
    }
    state = work->mState;
    switch (state) {
        case 0:
            work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, work->mFiles, 0, -1, PICTURE_SCALED);
            work->mPicture->mPriority = 0x28;
            waitRandom = GetRandomState();
            waitRandom->mValue = waitRandom->mMultiplier * waitRandom->mValue + waitRandom->mIncrement;
            work->mWaitFrameCount = (u16) ((u32) ((waitRandom->mValue >> 0x10) * 0x168) >> 0x10);
            work->mPicture->mAlpha = 0;
            work->mState = -2;
            break;
        case -2:
            work->mStateFrames++;
            if (work->mStateFrames > work->mWaitFrameCount) {
                work->mStateFrames = 0;
                work->mState = -1;
            }
            break;
        case -1:
            work->mPicture->mScaleX = 0;
            work->mPicture->mScaleY = 0;
            xRandom = GetRandomState();
            xRandom->mValue = xRandom->mMultiplier * xRandom->mValue + xRandom->mIncrement;
            work->mPicture->mX = (u16) ((u32) ((xRandom->mValue >> 0x10) * 0x60) >> 0x10) + 0x50;
            yRandom = GetRandomState();
            yRandom->mValue = yRandom->mMultiplier * yRandom->mValue + yRandom->mIncrement;
            work->mPicture->mY = (u16) ((u32) ((yRandom->mValue >> 0x10) * 0x60) >> 0x10) + 0x30;
            work->mPicture->mAlpha = 0x1f;
            work->mPicture->mAlpha = 0x10;
            work->mState = 1;
            work->mStateFrames = 0;
            break;
        case 1:
            work->mStateFrames++;
            frames = work->mStateFrames;
            if (frames < 0x5a) {
                scaled = frames * 0x1800;
                work->mPicture->mScaleY = scaled / 0x5a;
                growingPicture = work->mPicture;
                growingPicture->mScaleX = growingPicture->mScaleY;
                fadeFrames = work->mStateFrames;
                work->mPicture->mAlpha = 0x10 - (fadeFrames << 4) / 0x5a;
                return;
            }
            work->mPicture->mScaleY = 0;
            hiddenPicture = work->mPicture;
            hiddenPicture->mScaleX = hiddenPicture->mScaleY;
            endRandom = GetRandomState();
            endRandom->mValue = endRandom->mMultiplier * endRandom->mValue + endRandom->mIncrement;
            work->mWaitFrameCount = (u16) ((u32) ((endRandom->mValue >> 0x10) * 0x10e) >> 0x10);
            work->mStateFrames = 0;
            work->mState = 9;
            break;
        case 9:
            work->mStateFrames++;
            if (work->mStateFrames > work->mWaitFrameCount) {
                work->mState = -1;
            }
            break;
        case 0x63:
            FreePictureAndClearPointer((&work->mPicture));
            work->mRemoveRequested = TRUE;
            break;
    }
}

struct SteamPuffWork *StopSteamGrowPuffs(void) {
    gSteamGrowPuffsEnabled = FALSE;
    return (struct SteamPuffWork *) &gSteamGrowPuffsEnabled;
}

void StepSelectInit(void) {
    struct Unk02008cf8B *task;

    task = GetCurrentTask();
    gStepSelectNextScene = NULL;
    gStepSelectState = STEP_SELECT_LOADING;
    StepSelectInitDisplay();
    StepSelectLoadBg();
    StepSelectLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(0);
    AddTask(AdvanceStepSelect, 0x10);
    AddTask(ScrollStepSelectBg, 0x10);
    task->mUnk_00 = StepSelectUpdate;
    task->mUnk_14 = StepSelectExit;
    SetDisplaysOn(1);
    PlayMusic(1);
}

void StepSelectUpdate(void) {
    struct Unk02008cf8B *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gStepSelectNextScene;
    if (nextScene != NULL) {
        task->mUnk_1c = nextScene;
        task->mUnk_00 = FadeOutToNextScene;
    }
}

void StepSelectExit(void) {
    s32 fileIndex;
    struct PictureFiles *files;

    DeleteAllTexts();
    FreeAllPictures();
    FreeAllShapes();
    files = &gStepSelectFiles;
    fileIndex = 0;
    do {
        ReleasePictureFiles(files);
        fileIndex++;
        files++;
    } while (fileIndex < 7);
}

s32 StepSelectInitDisplay(void) {
    s32 power;

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1f00) | 0x1900;
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void StepSelectLoadBg(void) {
    struct BackgroundFileNames backgrounds[3] = {
        {{3, "data/com/bg/cook_U_BG00.NCGR", "data/com/bg/cook_U_BG00.NCLR", "data/com/bg/cook_U_BG00.NSCR"}, 0, 0, 1},
        {{7, "data/com/bg/cook_U_BG00.NCGR", "data/com/bg/cook_U_BG00.NCLR", "data/com/bg/cook_U_BG00.NSCR"}, 0, 0, 1},
        {{4, "data/com/bg/cook_U_BG00.NCGR", 0, "data/com/bg/cook_U_BG02.NSCR"}, 0, 2, 3},
    };

    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadBackground(&backgrounds[2], NULL);
}

void ScrollStepSelectBg(void) {
    struct StepSelectScrollWork *work;
    s32 subScroll;
    s32 mainScroll;

    work = GetCurrentTask();
    work->mScrollFrames = work->mScrollFrames + 1;
    subScroll = -work->mScrollFrames;
    reg_G2S_DB_BG3OFS = 0x1ff & (subScroll / 4);
    mainScroll = work->mScrollFrames;
    reg_G2_BG3OFS = 0x1ff & (mainScroll / 4);
}

void StepSelectLoad(void) {
    s32 fileIndex;
    struct PictureFileNames fileNames[7] = {
        {{0, 0, "data/is/menu/obj/info_D00_oj00*.NCBR", "data/is/menu/obj/info_D00_oj000.NCER",
          "data/is/menu/obj/info_D00_oj000.NANR", "data/is/menu/obj/info_D00_oj000.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_D00_oj01.NCBR", "data/is/menu/obj/info_D00_oj01.NCER", 0,
          "data/is/menu/obj/info_D00_oj01.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/is/menu/obj/info_U00_oj00.NCGR", 0, "data/is/menu/obj/info_U00_oj00.NCER",
          "data/is/menu/obj/info_U00_oj00.NANR", "data/is/menu/obj/info_U00_oj00.NCLR"}},
        {{2, "data/com/obj/cook_U_oj00.NCGR", 0, "data/com/obj/cook_U_oj00.NCER", "data/com/obj/cook_U_oj00.NANR"}},
        {{2, "data/is/menu/obj/info_U03_oj00*.NCGR", 0, "data/is/menu/obj/info_U03_oj000.NCER",
          "data/is/menu/obj/info_U03_oj000.NANR"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    for (fileIndex = 0; fileIndex < 7; fileIndex++) {
        LoadPictureFiles(&fileNames[fileIndex], &(&gStepSelectFiles)[fileIndex]);
    }
    LoadPaletteRange(1, 2, 5, 3, gCookUOj00NclrName);
    LoadPaletteRange(1, 2, 3, 1, gInfoU03Oj000NclrName);
    LoadFontPalette(3);
}
