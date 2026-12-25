#include "main/code_02021928.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_02053080.h"

struct PictureFiles gStepResultFiles;

u8 gStepResultPalettePath[36] = "data/is/menu/obj/info_U01_oj01.NCLR";

void StepResultExit(struct StepResultWork *work) {
    s32 i;
    struct Unk0210bc6c **slot;
    struct PictureFiles *files;
    s32 j;

    DeleteAllTexts();
    i = 0;
    slot = &work->mOj01Picture;
    do {
        FreePictureAndClearPointer(slot);
        i++;
        slot++;
    } while (i < 0xa);
    files = &gStepResultFiles;
    j = 0;
    do {
        ReleasePictureFiles(files);
        j++;
        files++;
    } while (j < 2);
}

void StepResultLoad(void) {
    struct Unk020d3328 *cooking = func_020197fc();
    s32 result;
    char *name;
    s32 digitIndex;
    s32 i;
    struct PictureFileNames fileNames[2] = {
        {{2, "data/is/menu/obj/info_U01_oj00*.NCGR", 0, "data/is/menu/obj/info_U01_oj00*.NCER",
          "data/is/menu/obj/info_U01_oj00*.NANR", "data/is/menu/obj/info_U01_oj00*.NCLR"}},
        {{2, "data/is/menu/obj/info_U01_oj01.NCGR", 0, "data/is/menu/obj/info_U01_oj01.NCER",
          "data/is/menu/obj/info_U01_oj01.NANR"}},
    };

    result = cooking->mUnk_3c[cooking->mUnk_38].mUnk_04;
    if (cooking->mUnk_16 == 4 && cooking->mUnk_30.mUnk_04 == 0) {
        result = 1;
    }
    name = (char *) fileNames[1].mSource.mCharsName;
    digitIndex = func_020537a0(name) - 6;
    name[digitIndex] = result + 0x31;
    name = (char *) fileNames[1].mSource.mCellsName;
    digitIndex = func_020537a0(name) - 6;
    name[digitIndex] = result + 0x31;
    name = (char *) fileNames[1].mSource.mCellAnimsName;
    digitIndex = func_020537a0(name) - 6;
    name[digitIndex] = result + 0x31;
    for (i = 0; i < 2; i++) {
        LoadPictureFiles(&fileNames[i], &(&gStepResultFiles)[i]);
    }
    LoadPaletteRange(1, 2, 6, 3, gStepResultPalettePath);
}

void CreateStepResultPictures(struct StepResultWork *work) {
    struct Unk020d3328 *cooking;

    cooking = func_020197fc();
    work->mUnk_3c = CreatePicture(4, &gStepResultFiles, -1, 1, 0);
    PlacePicture(work->mUnk_3c, 0x80, 0x60, 2);
    SetPictureAnimSpeed(work->mUnk_3c, 0x2000);
    work->mUnk_40 = CreatePicture(4, &gStepResultFiles, -1, cooking->mUnk_3c[cooking->mUnk_38].mUnk_04 + 3, 0);
    PlacePicture(work->mUnk_40, 0x80, 0x60, 0);
    if (cooking->mUnk_16 != 4) {
        return;
    }
    if (cooking->mUnk_30.mUnk_04 != 0) {
        return;
    }
    SetPictureAlpha(work->mUnk_40, 0);
}
