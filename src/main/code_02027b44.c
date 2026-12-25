#include "main/code_02027b44.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201e4c8.h"
#include "main/code_02025e9c.h"
#include "main/code_0202692c.h"
#include "main/code_0202750c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

s32 gSingleStepPageCount;
s32 gSingleStepTableCount;
s32 gInfoMenuMode;
s32 gSingleStepPage;
s16 gSingleStepTable[82];

u8 gTopU01PalettePath[36] = "data/is/title/bg/top_U01_bg000.NCLR";
u8 gTopD01PalettePath[36] = "data/is/title/bg/top_D01_bg00.NCLR";
u8 gTopD01Bg02PalettePath[36] = "data/is/title/bg/top_D01_bg02.NCLR";
struct PictureFiles gLevelIconFiles;

s32 GetEntrySingleStepIndex(struct TitlePictureWork *work) {
    struct SingleStep *singleSteps;
    s32 i;

    singleSteps = GetSingleStep(0);
    for (i = 0; singleSteps[i].mRecordKind != -1; i++) {
        if (singleSteps[i].mStepId == gSingleStepTable[work->mRow + (gSingleStepPage << 2)]) {
            return i;
        }
    }
    return 0;
}

s32 GetInfoMenuSingleStepIndex(s32 stepId) {
    struct SingleStep *singleSteps;
    s32 i;

    singleSteps = GetSingleStep(0);
    i = 0;
    if (singleSteps[0].mRecordKind != -1) {
        do {
            if (stepId == singleSteps[i].mStepId) {
                return i;
            }
            i++;
        } while (singleSteps[i].mRecordKind != -1);
    }
    return 0;
}

s32 BuildSingleStepTable(void) {
    s32 i;
    s32 unlockedCount;
    struct SingleStep *singleSteps;
    s32 menuMode;
    struct SingleStep *singleStep;
    s32 count;
    s32 pages;
    s32 remainder;

    unlockedCount = GetUnlockedSingleStepCount();
    GetRecipe(0);
    GetSaveData();
    singleSteps = GetSingleStep(0);
    menuMode = gInfoMenuMode;
    if (menuMode != 0) {
        return menuMode;
    }
    MemsetWrapper(gSingleStepTable, 0, 0xa2);
    i = 0;
    gSingleStepTableCount = i;
    if (unlockedCount > 0) {
        do {
            singleStep = &singleSteps[GetSingleStepIndexByOrder(i + 1)];
            ((u16 *) gSingleStepTable)[gSingleStepTableCount] = singleStep->mStepId;
            gSingleStepTableCount++;
            i++;
        } while (i < unlockedCount);
    }
    count = gSingleStepTableCount;
    pages = count / 4;
    remainder = count % 4;
    gSingleStepPageCount = pages;
    if (remainder != 0) {
        remainder = pages + 1;
        gSingleStepPageCount = remainder;
    }
    return remainder;
}

void *GetLevelIconFiles(void) {
    return &gLevelIconFiles;
}

void OpeningInit(void) {
    struct Unk02008cf8B *task;

    task = GetCurrentTask();
    gOpeningNextScene = NULL;
    gCompletionFlags = 0;
    StopMusic();
    OpeningInitDisplay();
    OpeningLoad();
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(0);
    AddTask(AdvanceOpening, 0x10);
    task->mUnk_00 = OpeningUpdate;
    task->mUnk_14 = OpeningExit;
    SetDisplaysOn(1);
    gCompletionFlags = GetCompletionFlags();
}

void OpeningUpdate(void) {
    struct Unk02008cf8B *task;

    task = GetCurrentTask();
    if (gOpeningNextScene == NULL) {
        return;
    }
    StopMusic();
    task->mUnk_1c = gOpeningNextScene;
    task->mUnk_00 = FadeOutToNextScene;
}

void OpeningExit(void) {
    s32 fileIndex;
    struct PictureFiles *files;

    DeleteAllTexts();
    FreeAllPictures();
    FreeAllShapes();
    files = &gOpeningFiles;
    fileIndex = 0;
    do {
        ReleasePictureFiles(files);
        fileIndex++;
        files++;
    } while (fileIndex < 6);
}

s32 OpeningInitDisplay(void) {
    s32 power;

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    *(volatile s32 *) 0x4000000 = *(volatile s32 *) 0x4000000 & ~0x1f00;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 7, 0xa);
    *(volatile s32 *) 0x4001000 = *(volatile s32 *) 0x4001000 & ~0x1f00;
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void OpeningLoadBg(s32 backgroundIndex) {
    struct BackgroundFileNames backgrounds[8] = {
        {{3, "data/is/title/bg/sig_office.NCGR", "data/is/title/bg/sig_office.NCLR",
          "data/is/title/bg/sig_office.NSCR"},
         0,
         0,
         1},
        {{3, "data/is/title/bg/tai_lgw01.NCGR", "data/is/title/bg/tai_lgw01.NCLR", "data/is/title/bg/tai_lgw01.NSCR"},
         0,
         0,
         1},
        {{7, "data/is/title/bg/maj_lgw01.NCGR", "data/is/title/bg/maj_lgw01.NCLR", "data/is/title/bg/maj_lgw01.NSCR"},
         0,
         0,
         1},
        {{3, "data/is/title/bg/top_D01_bg01.NCGR", "data/is/title/bg/top_D01_bg01.NCLR",
          "data/is/title/bg/top_D01_bg01.NSCR"},
         0,
         0,
         1},
        {{1, "data/is/title/bg/top_D01_bg00.NCGR", 0, "data/is/title/bg/top_D01_bg00.NSCR"}, 0, 4, 3},
        {{1, "data/is/title/bg/top_D01_bg02.NCGR", 0, "data/is/title/bg/top_D01_bg02.NSCR"}, 0, 4, 3},
        {{7, "data/is/title/bg/top_U01_bg01.NCGR", "data/is/title/bg/top_U01_bg01.NCLR",
          "data/is/title/bg/top_U01_bg01.NSCR"},
         0,
         0,
         1},
        {{6, "data/is/title/bg/top_U01_bg000.NCGR", 0, "data/is/title/bg/top_U01_bg000.NSCR"}, 0, 2, 3},
    };

    LoadBackground(&backgrounds[backgroundIndex], 0);
    if (backgroundIndex == 7) {
        LoadPaletteRange(0, 2, 4, 8, gTopU01PalettePath);
        return;
    }
    if (backgroundIndex == 4) {
        LoadPaletteRange(0, 1, 1, 8, gTopD01PalettePath);
        return;
    }
    if (backgroundIndex != 5) {
        return;
    }
    LoadPaletteRange(0, 1, 1, 8, gTopD01Bg02PalettePath);
}

void OpeningLoad(void) {
    s32 fileIndex;
    struct PictureFiles *files;
    struct PictureFileNames *fileName;
    struct PictureFileNames fileNames[6] = {
        {{0, 0, "data/is/title/obj/top_D01_oj00*.NCBR", "data/is/title/obj/top_D01_oj000.NCER",
          "data/is/title/obj/top_D01_oj000.NANR", "data/is/title/obj/top_D01_oj000.NCLR"}},
        {{1, "data/is/title/obj/top_D01_oj01.NCGR", 0, "data/is/title/obj/top_D01_oj01.NCER",
          "data/is/title/obj/top_D01_oj01.NANR", "data/is/title/obj/top_D01_oj01.NCLR"}},
        {{0, 0, "data/is/menu/obj/info_anim00.NCBR", "data/is/menu/obj/info_anim00.NCER",
          "data/is/menu/obj/info_anim00.NANR", "data/is/menu/obj/info_anim00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/is/title/obj/top_U01_oj00.NCGR", 0, "data/is/title/obj/top_U01_oj00.NCER",
          "data/is/title/obj/top_U01_oj00.NANR", "data/is/title/obj/top_U01_oj00.NCLR"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    files = &gOpeningFiles;
    fileName = fileNames;
    for (fileIndex = 0; fileIndex < 6; fileIndex++) {
        LoadPictureFiles(fileName, files);
        files++;
        fileName++;
    }
    LoadFontPalette(3);
}
