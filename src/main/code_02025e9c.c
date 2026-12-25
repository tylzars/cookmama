#include "main/code_02025e9c.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_020222d8.h"
#include "main/code_02022cdc.h"
#include "main/code_020232a0.h"
#include "main/code_02024c68.h"
#include "main/code_02025208.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

s32 gOpeningOutcome;
s32 gOpeningState;
struct PictureFiles gOpeningFiles;

u8 gRecipeSelectPalettePath[32] = "data/com/obj/cook_U_oj00.NCLR";
s32 gMixBackgroundShown;

void AdvanceOpeningButton(void) {
    struct OpeningButtonWork *work;
    s32 state;
    struct Unk0210bc6c *flatPicture;
    s32 elapsed;
    struct Unk0210bc6c *growX;
    struct Unk0210bc6c *growY;
    struct Unk0210bc6c *settleX;
    struct Unk0210bc6c *settleY;
    struct Unk0210bc6c *full;
    s32 outElapsed;
    struct Unk0210bc6c *swellX;
    struct Unk0210bc6c *swellY;
    struct Unk0210bc6c *shrinkX;
    struct Unk0210bc6c *shrinkY;
    struct Unk0210bc6c *gone;
    struct Unk0210bc6c *pulseGrowX;
    struct Unk0210bc6c *pulseGrowY;
    struct Unk0210bc6c *pulseShrinkX;
    struct Unk0210bc6c *pulseShrinkY;

    GetCooking();
    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case 0:
            work->mPicture = CreatePicture(1, &gOpeningFiles, -1, 0, 1);
            PlacePicture(work->mPicture, 0x80, 0x60, 0x1f);
            work->mPicture->mScaleY = 0;
            flatPicture = work->mPicture;
            flatPicture->mScaleX = flatPicture->mScaleY;
            SetPictureAlpha(work->mPicture, 0x1a);
            work->mState = work->mState + 1;
            break;
        case 1:
            work->mStateFrames = work->mStateFrames + 1;
            elapsed = work->mStateFrames - work->mDelayFrameCount;
            if (elapsed <= 9) {
                growX = work->mPicture;
                growX->mScaleX = growX->mScaleX + 0x200;
                growY = work->mPicture;
                growY->mScaleY = growY->mScaleX;
                if (work->mStateFrames - work->mDelayFrameCount != 4) {
                    return;
                }
                PlaySoundEffect(0x15);
                return;
            }
            if (elapsed <= 0xb) {
                settleX = work->mPicture;
                settleX->mScaleX = settleX->mScaleX - 0x100;
                settleY = work->mPicture;
                settleY->mScaleY = settleY->mScaleX;
                return;
            }
            work->mPicture->mScaleY = 0x1000;
            full = work->mPicture;
            full->mScaleX = full->mScaleY;
            work->mStateFrames = 0;
            work->mState = 3;
            break;
        case 2:
            work->mStateFrames = work->mStateFrames + 1;
            outElapsed = work->mStateFrames - work->mDelayFrameCount;
            if (outElapsed <= 2) {
                swellX = work->mPicture;
                swellX->mScaleX = swellX->mScaleX + 0x100;
                swellY = work->mPicture;
                swellY->mScaleY = swellY->mScaleX;
                return;
            }
            if (outElapsed <= 9) {
                shrinkX = work->mPicture;
                shrinkX->mScaleX = shrinkX->mScaleX - 0x200;
                shrinkY = work->mPicture;
                shrinkY->mScaleY = shrinkY->mScaleX;
                if (work->mStateFrames - work->mDelayFrameCount != 4) {
                    return;
                }
                PlaySoundEffect(0x16);
                return;
            }
            work->mPicture->mScaleY = 0;
            gone = work->mPicture;
            gone->mScaleX = gone->mScaleY;
            work->mStateFrames = 0;
            work->mState = 0x63;
            break;
        case 3:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > 0x708) {
                work->mStateFrames = 0;
                work->mState = 2;
                work->mOutcome = -1;
            }
            if (IsPicturePressed(work->mPicture, 0) != 0) {
                FreePictureAnim(work->mPicture);
                SetPictureCell(work->mPicture, 0x2b);
                PlaySoundEffect(2);
                work->mStateFrames = 0;
                work->mState = 2;
                work->mOutcome = 1;
            }
            if (work->mShrinking == 0) {
                pulseGrowX = work->mPicture;
                pulseGrowX->mScaleX = pulseGrowX->mScaleX + 0x1f;
                pulseGrowY = work->mPicture;
                pulseGrowY->mScaleY = pulseGrowY->mScaleX;
                work->mScaleFrames = work->mScaleFrames + 1;
                if (work->mScaleFrames > 0xa) {
                    work->mScaleFrames = 0;
                    work->mShrinking = 1;
                }
                return;
            }
            pulseShrinkX = work->mPicture;
            pulseShrinkX->mScaleX = pulseShrinkX->mScaleX - 0x1f;
            pulseShrinkY = work->mPicture;
            pulseShrinkY->mScaleY = pulseShrinkY->mScaleX;
            work->mScaleFrames = work->mScaleFrames + 1;
            if (work->mScaleFrames > 0xa) {
                work->mScaleFrames = 0;
                work->mShrinking = 0;
            }
            break;
        case 0x63:
            FreePictureAndClearPointer((&work->mPicture));
            gOpeningOutcome = work->mOutcome;
            work->mRemoveRequested = TRUE;
            break;
    }
}

void AdvanceOpeningFade(void) {
    struct OpeningFadeWork *work;
    s32 state;

    GetCooking();
    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case 0:
            work->mPicture = CreatePicture(1, &gOpeningFiles, 1, -1, 0);
            PlacePicture(work->mPicture, 0x80, 0x60, 0x1f);
            SetPictureAlpha(work->mPicture, 0);
            work->mState = work->mState + 1;
            break;
        case 1:
            work->mStateFrames = work->mStateFrames + 1;
            SetPictureAlpha(work->mPicture, work->mStateFrames);
            if (work->mStateFrames <= 0x20) {
                return;
            }
            SetPictureAlpha(work->mPicture, 0x1f);
            work->mStateFrames = 0;
            work->mState = 3;
            break;
        case 2:
            work->mStateFrames = work->mStateFrames - 1;
            SetPictureAlpha(work->mPicture, work->mStateFrames << 1);
            if (work->mStateFrames <= 0x20) {
                return;
            }
            SetPictureAlpha(work->mPicture, 0);
            work->mStateFrames = 0;
            work->mState = 0x63;
            break;
        case 3:
            if (gOpeningState == 1) {
                work->mState = 0x63;
            }
            break;
        case 0x63:
            FreePictureAndClearPointer((&work->mPicture));
            FreePictureAndClearPointer(&work->mUnk_3c);
            gOpeningOutcome = work->mOutcome;
            work->mRemoveRequested = TRUE;
            break;
    }
}

s32 GetCompletionFlags(void) {
    s32 flags;
    s32 unlockedCount;

    flags = 0;
    GetSingleStepCount();
    GetRecipe(flags);
    GetSaveData();
    GetSaveData();
    GetSingleStep(flags);
    if (GetUnlockedRecipeCount() == 0x4c) {
        flags = 1;
    }
    unlockedCount = GetUnlockedSingleStepCount();
    if (unlockedCount == GetSingleStepCount()) {
        flags += 2;
    }
    return flags;
}

void RecipeSelectInit(void) {
    struct Unk02008cf8B *task;
    struct CookingState *cooking;

    task = GetCurrentTask();
    cooking = GetCooking();
    gRecipeSelectNextScene = NULL;
    gConfirmingMix = FALSE;
    gSelectedRecipe = 0;
    gNewRecipeShowing = FALSE;
    gRecipeCloseRequested = FALSE;
    gRecipeSelectState = 0;
    if (cooking->mCookMode == 3) {
        if (gFirstMixRecipe != 0) {
            BuildRecipeTable(RECIPE_TABLE_MIX_WITH);
        } else {
            BuildRecipeTable(RECIPE_TABLE_MIX_BASE);
        }
    } else {
        cooking->mCookMode = 1;
        BuildRecipeTable(RECIPE_TABLE_ALL);
    }
    RecipeSelectInitDisplay();
    RecipeSelectLoadBg(0);
    RecipeSelectLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(0);
    AddTask(AdvanceRecipeSelect, 0x10);
    AddTask(AdvanceRecipeSelectScroll, 0x10);
    task->mUnk_00 = RecipeSelectUpdate;
    task->mUnk_14 = RecipeSelectExit;
    SetDisplaysOn(1);
    PlayMusic(1);
}

void RecipeSelectUpdate(void) {
    struct Unk02008cf8B *task;
    void (*nextScene)();

    task = GetCurrentTask();
    nextScene = gRecipeSelectNextScene;
    if (nextScene != NULL) {
        task->mUnk_1c = nextScene;
        task->mUnk_00 = FadeOutToNextScene;
    }
}

void RecipeSelectExit(void) {
    s32 fileIndex;
    struct PictureFiles *files;

    DeleteAllTexts();
    FreeAllPictures();
    FreeAllShapes();
    files = gRecipeSelectFiles;
    fileIndex = 0;
    do {
        ReleasePictureFiles(files);
        fileIndex++;
        files++;
    } while (fileIndex < 0xd);
    ReleaseRecipeFoodFiles();
}

void RecipeSelectInitDisplay(void) {
    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    *(volatile s32 *) 0x4001000 = (*(volatile s32 *) 0x4001000 & ~0x1f00) | 0x1900;
    reg_GX_POWCNT = reg_GX_POWCNT & ~0x8000;
}

void RecipeSelectLoadBg(s32 layout) {
    struct BackgroundFileNames backgrounds[4] = {
        {{3, "data/is/menu/bg/info_D03_bg02.NCGR", "data/is/menu/bg/info_D03_bg02.NCLR",
          "data/is/menu/bg/info_D03_bg02.NSCR"},
         0,
         0,
         1},
        {{3, "data/is/menu/bg/info_D03_bg01.NCGR", "data/is/menu/bg/info_D03_bg01.NCLR",
          "data/is/menu/bg/info_D03_bg01.NSCR"},
         0,
         0,
         1},
        {{7, "data/com/bg/cook_U_BG00.NCGR", "data/com/bg/cook_U_BG00.NCLR", "data/com/bg/cook_U_BG00.NSCR"}, 0, 0, 1},
        {{4, "data/com/bg/cook_U_BG00.NCGR", 0, "data/com/bg/cook_U_BG02.NSCR"}, 0, 2, 3},
    };

    switch (layout) {
        case 0:
            if (GetCooking()->mCookMode == 3) {
                LoadBackground(&backgrounds[0], 0);
            } else {
                LoadBackground(&backgrounds[1], 0);
            }
            LoadBackground(&backgrounds[2], 0);
            LoadBackground(&backgrounds[3], 0);
            gMixBackgroundShown = FALSE;
            break;
        case 1:
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
            if (GetCooking()->mCookMode == 3) {
                LoadBackground(&backgrounds[0], 0);
            } else {
                LoadBackground(&backgrounds[1], 0);
            }
            *(volatile s32 *) 0x4000018 = 0;
            gMixBackgroundShown = FALSE;
            break;
        case 2:
            LoadMixRecipeBg();
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
            *(volatile s32 *) 0x400001c = 0;
            gMixBackgroundShown = TRUE;
            break;
    }
}

void LoadMixRecipeBg(void) {
    struct BackgroundFileNames background = {
        {3, "data/is/food/bg/menu_070b.NCGR", "data/is/food/bg/menu_070b.NCLR", "data/is/food/bg/menu_070b.NSCR"},
        0,
        0,
        1};

    SetBgFileNumberOfRecipe((struct Unk0202274c *) &background, gFirstMixRecipe);
    LoadBackground(&background, 0);
}

void RecipeSelectLoad(void) {
    struct PictureFileNames fileNames[13] = {
        {{0, 0, "data/is/menu/obj/info_D00_oj00*.NCBR", "data/is/menu/obj/info_D00_oj000.NCER",
          "data/is/menu/obj/info_D00_oj000.NANR", "data/is/menu/obj/info_D00_oj000.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_D03_oj01.NCBR", "data/is/menu/obj/info_D03_oj01.NCER", 0,
          "data/is/menu/obj/info_D03_oj01.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_D03_oj02.NCBR", "data/is/menu/obj/info_D03_oj02.NCER", 0,
          "data/is/menu/obj/info_D03_oj02.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_D03_oj03.NCBR", "data/is/menu/obj/info_D03_oj03.NCER", 0,
          "data/is/menu/obj/info_D03_oj03.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_D03_oj04.NCBR", "data/is/menu/obj/info_D03_oj04.NCER", 0,
          "data/is/menu/obj/info_D03_oj04.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_D03_oj05.NCBR", "data/is/menu/obj/info_D03_oj05.NCER", 0,
          "data/is/menu/obj/info_D03_oj05.NCLR"}},
        {{0, 0, "data/is/menu/obj/rank_obj.NCBR", "data/is/menu/obj/rank_obj.NCER", "data/is/menu/obj/rank_obj.NANR",
          "data/is/menu/obj/rank_obj.NCLR"}},
        {{0, 0, "data/is/menu/obj/MG_steam.NCBR", "data/is/menu/obj/MG_steam.NCER", "data/is/menu/obj/MG_steam.NANR",
          "data/is/menu/obj/MG_steam.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_anim00.NCBR", "data/is/menu/obj/info_anim00.NCER",
          "data/is/menu/obj/info_anim00.NANR", "data/is/menu/obj/info_anim00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/is/menu/obj/info_U03_oj00*.NCGR", 0, "data/is/menu/obj/info_U03_oj000.NCER",
          "data/is/menu/obj/info_U03_oj000.NANR", "data/is/menu/obj/info_U03_oj000.NCLR"}},
        {{2, "data/com/obj/cook_U_oj00.NCGR", 0, "data/com/obj/cook_U_oj00.NCER", "data/com/obj/cook_U_oj00.NANR"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };
    s32 fileIndex;
    struct PictureFiles *files;
    struct PictureFileNames *fileName;

    fileName = fileNames;
    files = gRecipeSelectFiles;
    for (fileIndex = 0; fileIndex < 0xd; fileIndex++) {
        LoadPictureFiles(fileName, files);
        files++;
        fileName++;
    }
    LoadPaletteRange(1, 2, 5, 3, gRecipeSelectPalettePath);
    LoadFontPalette(3);
}

void LoadRecipeFoodFiles(void) {
    struct PictureFileNames fileNames = {{0, 0, "data/is/food/obj/menu_120c.NCBR", "data/is/food/obj/menu_120c.NCER", 0,
                                          "data/is/food/obj/menu_120c.NCLR"}};

    SetPictureFileNumberOfRecipe(&fileNames, gSelectedRecipe);
    LoadPictureFiles(&fileNames, gRecipeFoodFiles);
}

void ReleaseRecipeFoodFiles(void) {
    ReleasePictureFiles(gRecipeFoodFiles);
}

void AdvanceRecipeSelectScroll(void) {
    struct StepSelectScrollWork *work;
    s32 subScroll;
    s32 mainScroll;

    work = GetCurrentTask();
    work->mScrollFrames = work->mScrollFrames + 1;
    subScroll = -work->mScrollFrames;
    *(volatile s32 *) 0x400101c = 0x1ff & (subScroll / 4);
    if (gMixBackgroundShown != FALSE) {
        return;
    }
    mainScroll = work->mScrollFrames;
    *(volatile s32 *) 0x400001c = 0x1ff & (mainScroll / 4);
}
