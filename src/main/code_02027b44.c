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

s32 data_020d4eec;
s32 data_020d4ef0;
s32 data_020d4ef4;
s32 data_020d4f08;
s16 data_020d4f14[82];

u8 data_020af340[36] = "data/is/title/bg/top_U01_bg000.NCLR";
u8 data_020af364[36] = "data/is/title/bg/top_D01_bg00.NCLR";
u8 data_020af388[36] = "data/is/title/bg/top_D01_bg02.NCLR";
u8 data_020d51c0[104];

s32 func_02027f38(struct TitlePictureWork *a0) {
    struct Unk02019544 *v1;
    s32 v2;

    v1 = func_0201955c(0);
    for (v2 = 0; v1[v2].mUnk_00 != -1; v2++) {
        if (v1[v2].mUnk_04 == data_020d4f14[a0->mRow + (data_020d4f08 << 2)]) {
            return v2;
        }
    }
    return 0;
}

s32 func_02027ee8(s32 a0) {
    struct Unk02019544 *v1;
    s32 v2;

    v1 = func_0201955c(0);
    v2 = 0;
    if (v1[0].mUnk_00 != -1) {
        do {
            if (a0 == v1[v2].mUnk_04) {
                return v2;
            }
            v2++;
        } while (v1[v2].mUnk_00 != -1);
    }
    return 0;
}

s32 func_02027e18(void) {
    s32 v4;
    s32 v1;
    struct Unk02027e18Z *v2;
    s32 v3;
    struct Unk02027e18Z *v6;
    s32 v7;
    s32 v8;
    s32 v9;

    v1 = func_0201943c();
    func_02019758(0);
    GetSaveData();
    v2 = func_0201955c(0);
    v3 = data_020d4ef4;
    if (v3 != 0) {
        return v3;
    }
    func_020537c4(data_020d4f14, 0, 0xa2);
    v4 = 0;
    data_020d4ef0 = v4;
    if (v1 > 0) {
        do {
            v6 = &v2[func_020193bc(v4 + 1)];
            ((u16 *) data_020d4f14)[data_020d4ef0] = v6->mUnk_04;
            data_020d4ef0++;
            v4++;
        } while (v4 < v1);
    }
    v7 = data_020d4ef0;
    v8 = v7 / 4;
    v9 = v7 % 4;
    data_020d4eec = v8;
    if (v9 != 0) {
        v9 = v8 + 1;
        data_020d4eec = v9;
    }
    return v9;
}

void *func_02027e0c(void) {
    return data_020d51c0;
}

void func_02027d70(void) {
    struct Unk02008cf8B *v1;

    v1 = GetCurrentTask();
    data_020d4c74 = 0;
    data_020d4c6c = 0;
    StopMusic();
    func_02027c80();
    func_02027b44();
    AddTask(func_0206e77c, 5);
    AddTask(func_0206e494, 5);
    AddCommonTasks(0);
    AddTask(func_0202750c, 0x10);
    v1->mUnk_00 = func_02027d30;
    v1->mUnk_14 = func_02027cf0;
    SetDisplaysOn(1);
    data_020d4c6c = func_020263d4();
}

void func_02027d30(void) {
    struct Unk02008cf8B *v1;

    v1 = GetCurrentTask();
    if (data_020d4c74 == 0) {
        return;
    }
    StopMusic();
    v1->mUnk_1c = data_020d4c74;
    v1->mUnk_00 = FadeOutToNextScene;
}

void func_02027cf0(void) {
    s32 v2;
    struct PictureFiles *v1;

    DeleteAllTexts();
    FreeAllPictures();
    FreeAllShapes();
    v1 = &data_020d4c78;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 6);
}

s32 func_02027c80(void) {
    s32 v1;

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    *(volatile s32 *) 0x4000000 = *(volatile s32 *) 0x4000000 & ~0x1f00;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 7, 0xa);
    *(volatile s32 *) 0x4001000 = *(volatile s32 *) 0x4001000 & ~0x1f00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02027bac(s32 a0) {
    struct BackgroundFileNames b4[8] = {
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

    LoadBackground(&b4[a0], 0);
    if (a0 == 7) {
        LoadPaletteRange(0, 2, 4, 8, data_020af340);
        return;
    }
    if (a0 == 4) {
        LoadPaletteRange(0, 1, 1, 8, data_020af364);
        return;
    }
    if (a0 != 5) {
        return;
    }
    LoadPaletteRange(0, 1, 1, 8, data_020af388);
}

void func_02027b44(void) {
    s32 v5;
    struct PictureFiles *v3;
    struct PictureFileNames *v4;
    struct PictureFileNames b0[6] = {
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

    v3 = &data_020d4c78;
    v4 = b0;
    for (v5 = 0; v5 < 6; v5++) {
        LoadPictureFiles(v4, v3);
        v3++;
        v4++;
    }
    LoadFontPalette(3);
}
