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

struct PictureFiles data_020d44a8;

u8 data_020ae538[36] = "data/is/menu/obj/info_U01_oj01.NCLR";

void func_02021ae8(struct Unk02021928Z *a0) {
    s32 v1;
    struct Unk0210bc6c **v2;
    struct PictureFiles *v3;
    s32 v4;

    DeleteAllTexts();
    v1 = 0;
    v2 = &a0->mUnk_38;
    do {
        FreePictureAndClearPointer(v2);
        v1++;
        v2++;
    } while (v1 < 0xa);
    v3 = &data_020d44a8;
    v4 = 0;
    do {
        ReleasePictureFiles(v3);
        v4++;
        v3++;
    } while (v4 < 2);
}

void func_020219f4(void) {
    struct Unk020d3328 *v1 = func_020197fc();
    s32 v2;
    char *v3;
    s32 v4;
    s32 v5;
    struct PictureFileNames b0[2] = {
        {{2, "data/is/menu/obj/info_U01_oj00*.NCGR", 0, "data/is/menu/obj/info_U01_oj00*.NCER",
          "data/is/menu/obj/info_U01_oj00*.NANR", "data/is/menu/obj/info_U01_oj00*.NCLR"}},
        {{2, "data/is/menu/obj/info_U01_oj01.NCGR", 0, "data/is/menu/obj/info_U01_oj01.NCER",
          "data/is/menu/obj/info_U01_oj01.NANR"}},
    };

    v2 = v1->mUnk_3c[v1->mUnk_38].mUnk_04;
    if (v1->mUnk_16 == 4 && v1->mUnk_30.mUnk_04 == 0) {
        v2 = 1;
    }
    v3 = (char *) b0[1].mSource.mCharsName;
    v4 = func_020537a0(v3) - 6;
    v3[v4] = v2 + 0x31;
    v3 = (char *) b0[1].mSource.mCellsName;
    v4 = func_020537a0(v3) - 6;
    v3[v4] = v2 + 0x31;
    v3 = (char *) b0[1].mSource.mCellAnimsName;
    v4 = func_020537a0(v3) - 6;
    v3[v4] = v2 + 0x31;
    for (v5 = 0; v5 < 2; v5++) {
        LoadPictureFiles(&b0[v5], &(&data_020d44a8)[v5]);
    }
    LoadPaletteRange(1, 2, 6, 3, data_020ae538);
}

void func_02021928(struct Unk02021928Z *a0) {
    struct Unk020d3328 *v1;

    v1 = func_020197fc();
    a0->mUnk_3c = CreatePicture(4, &data_020d44a8, -1, 1, 0);
    PlacePicture(a0->mUnk_3c, 0x80, 0x60, 2);
    SetPictureAnimSpeed(a0->mUnk_3c, 0x2000);
    a0->mUnk_40 = CreatePicture(4, &data_020d44a8, -1, v1->mUnk_3c[v1->mUnk_38].mUnk_04 + 3, 0);
    PlacePicture(a0->mUnk_40, 0x80, 0x60, 0);
    if (v1->mUnk_16 != 4) {
        return;
    }
    if (v1->mUnk_30.mUnk_04 != 0) {
        return;
    }
    SetPictureAlpha(a0->mUnk_40, 0);
}
