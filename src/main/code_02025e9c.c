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

s32 data_020d4c68;
s32 data_020d4c70;
struct PictureFiles data_020d4c78;

u8 data_020aed74[32] = "data/com/obj/cook_U_oj00.NCLR";
s32 data_020d4584;

void func_020265b8(void) {
    struct Unk020265b8Y *v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    s32 v4;
    struct Unk0210bc6c *v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    s32 v10;
    struct Unk0210bc6c *v11;
    struct Unk0210bc6c *v12;
    struct Unk0210bc6c *v13;
    struct Unk0210bc6c *v14;
    struct Unk0210bc6c *v15;
    struct Unk0210bc6c *v16;
    struct Unk0210bc6c *v17;
    struct Unk0210bc6c *v18;
    struct Unk0210bc6c *v19;

    func_020197fc();
    v1 = GetCurrentTask();
    v2 = v1->mUnk_20;
    switch (v2) {
        case 0:
            v1->mUnk_38 = CreatePicture(1, &data_020d4c78, -1, 0, 1);
            PlacePicture(v1->mUnk_38, 0x80, 0x60, 0x1f);
            v1->mUnk_38->mScaleY = 0;
            v3 = v1->mUnk_38;
            v3->mScaleX = v3->mScaleY;
            SetPictureAlpha(v1->mUnk_38, 0x1a);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 1:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            v4 = v1->mUnk_1c - v1->mUnk_28;
            if (v4 <= 9) {
                v5 = v1->mUnk_38;
                v5->mScaleX = v5->mScaleX + 0x200;
                v6 = v1->mUnk_38;
                v6->mScaleY = v6->mScaleX;
                if (v1->mUnk_1c - v1->mUnk_28 != 4) {
                    return;
                }
                PlaySoundEffect(0x15);
                return;
            }
            if (v4 <= 0xb) {
                v7 = v1->mUnk_38;
                v7->mScaleX = v7->mScaleX - 0x100;
                v8 = v1->mUnk_38;
                v8->mScaleY = v8->mScaleX;
                return;
            }
            v1->mUnk_38->mScaleY = 0x1000;
            v9 = v1->mUnk_38;
            v9->mScaleX = v9->mScaleY;
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 3;
            break;
        case 2:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            v10 = v1->mUnk_1c - v1->mUnk_28;
            if (v10 <= 2) {
                v11 = v1->mUnk_38;
                v11->mScaleX = v11->mScaleX + 0x100;
                v12 = v1->mUnk_38;
                v12->mScaleY = v12->mScaleX;
                return;
            }
            if (v10 <= 9) {
                v13 = v1->mUnk_38;
                v13->mScaleX = v13->mScaleX - 0x200;
                v14 = v1->mUnk_38;
                v14->mScaleY = v14->mScaleX;
                if (v1->mUnk_1c - v1->mUnk_28 != 4) {
                    return;
                }
                PlaySoundEffect(0x16);
                return;
            }
            v1->mUnk_38->mScaleY = 0;
            v15 = v1->mUnk_38;
            v15->mScaleX = v15->mScaleY;
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 0x63;
            break;
        case 3:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            if (v1->mUnk_1c > 0x708) {
                v1->mUnk_1c = 0;
                v1->mUnk_20 = 2;
                v1->mUnk_24 = -1;
            }
            if (IsPicturePressed(v1->mUnk_38, 0) != 0) {
                FreePictureAnim(v1->mUnk_38);
                SetPictureCell(v1->mUnk_38, 0x2b);
                PlaySoundEffect(2);
                v1->mUnk_1c = 0;
                v1->mUnk_20 = 2;
                v1->mUnk_24 = 1;
            }
            if (v1->mUnk_2c == 0) {
                v16 = v1->mUnk_38;
                v16->mScaleX = v16->mScaleX + 0x1f;
                v17 = v1->mUnk_38;
                v17->mScaleY = v17->mScaleX;
                v1->mUnk_30 = v1->mUnk_30 + 1;
                if (v1->mUnk_30 > 0xa) {
                    v1->mUnk_30 = 0;
                    v1->mUnk_2c = 1;
                }
                return;
            }
            v18 = v1->mUnk_38;
            v18->mScaleX = v18->mScaleX - 0x1f;
            v19 = v1->mUnk_38;
            v19->mScaleY = v19->mScaleX;
            v1->mUnk_30 = v1->mUnk_30 + 1;
            if (v1->mUnk_30 > 0xa) {
                v1->mUnk_30 = 0;
                v1->mUnk_2c = 0;
            }
            break;
        case 0x63:
            FreePictureAndClearPointer((&v1->mUnk_38));
            data_020d4c68 = v1->mUnk_24;
            v1->mUnk_10 = 1;
            break;
    }
}

void func_02026428(void) {
    struct Unk02026428Z *v1;
    s32 v2;

    func_020197fc();
    v1 = GetCurrentTask();
    v2 = v1->mUnk_20;
    switch (v2) {
        case 0:
            v1->mUnk_38 = CreatePicture(1, &data_020d4c78, 1, -1, 0);
            PlacePicture(v1->mUnk_38, 0x80, 0x60, 0x1f);
            SetPictureAlpha(v1->mUnk_38, 0);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 1:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            SetPictureAlpha(v1->mUnk_38, v1->mUnk_1c);
            if (v1->mUnk_1c <= 0x20) {
                return;
            }
            SetPictureAlpha(v1->mUnk_38, 0x1f);
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 3;
            break;
        case 2:
            v1->mUnk_1c = v1->mUnk_1c - 1;
            SetPictureAlpha(v1->mUnk_38, v1->mUnk_1c << 1);
            if (v1->mUnk_1c <= 0x20) {
                return;
            }
            SetPictureAlpha(v1->mUnk_38, 0);
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 0x63;
            break;
        case 3:
            if (data_020d4c70 == 1) {
                v1->mUnk_20 = 0x63;
            }
            break;
        case 0x63:
            FreePictureAndClearPointer((&v1->mUnk_38));
            FreePictureAndClearPointer(&v1->mUnk_3c);
            data_020d4c68 = v1->mUnk_24;
            v1->mUnk_10 = 1;
            break;
    }
}

s32 func_020263d4(void) {
    s32 v1;
    s32 v2;

    v1 = 0;
    func_020193f4();
    func_02019758(v1);
    GetSaveData();
    GetSaveData();
    func_0201955c(v1);
    if (func_020194b8() == 0x4c) {
        v1 = 1;
    }
    v2 = func_0201943c();
    if (v2 == func_020193f4()) {
        v1 += 2;
    }
    return v1;
}

void func_02026298(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;

    v1 = GetCurrentTask();
    v2 = func_020197fc();
    data_020d4578 = 0;
    data_020d4598 = 0;
    data_020d45a4 = 0;
    data_020d4580 = 0;
    data_020d4594 = 0;
    data_020d4590 = 0;
    if (v2->mUnk_16 == 3) {
        if (data_020d457c != 0) {
            func_0202304c(2);
        } else {
            func_0202304c(1);
        }
    } else {
        v2->mUnk_16 = 1;
        func_0202304c(0);
    }
    func_020261ac();
    func_02026068(0);
    func_02025f88();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(func_0206e77c, 5);
    AddTask(func_0206e494, 5);
    AddCommonTasks(0);
    AddTask(func_02025a3c, 0x10);
    AddTask(func_02025e9c, 0x10);
    v1->mUnk_00 = func_02026264;
    v1->mUnk_14 = func_02026220;
    SetDisplaysOn(1);
    PlayMusic(1);
}

void func_02026264(void) {
    struct Unk02008cf8B *v1;
    void (*v2)();

    v1 = GetCurrentTask();
    v2 = data_020d4578;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = FadeOutToNextScene;
    }
}

void func_02026220(void) {
    s32 v2;
    struct PictureFiles *v1;

    DeleteAllTexts();
    FreeAllPictures();
    FreeAllShapes();
    v1 = data_020d471c;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 0xd);
    func_02025f18();
}

void func_020261ac(void) {
    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    *(volatile s32 *) 0x4001000 = (*(volatile s32 *) 0x4001000 & ~0x1f00) | 0x1900;
    reg_GX_POWCNT = reg_GX_POWCNT & ~0x8000;
}

void func_02026068(s32 a0) {
    struct BackgroundFileNames b0[4] = {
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

    switch (a0) {
        case 0:
            if (func_020197fc()->mUnk_16 == 3) {
                LoadBackground(&b0[0], 0);
            } else {
                LoadBackground(&b0[1], 0);
            }
            LoadBackground(&b0[2], 0);
            LoadBackground(&b0[3], 0);
            data_020d4584 = 0;
            break;
        case 1:
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
            if (func_020197fc()->mUnk_16 == 3) {
                LoadBackground(&b0[0], 0);
            } else {
                LoadBackground(&b0[1], 0);
            }
            *(volatile s32 *) 0x4000018 = 0;
            data_020d4584 = 0;
            break;
        case 2:
            func_02026018();
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
            *(volatile s32 *) 0x400001c = 0;
            data_020d4584 = 1;
            break;
    }
}

void func_02026018(void) {
    struct BackgroundFileNames b0 = {
        {3, "data/is/food/bg/menu_070b.NCGR", "data/is/food/bg/menu_070b.NCLR", "data/is/food/bg/menu_070b.NSCR"},
        0,
        0,
        1};

    func_0202274c((struct Unk0202274c *) &b0, data_020d457c);
    LoadBackground(&b0, 0);
}

void func_02025f88(void) {
    struct PictureFileNames b4[13] = {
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
    s32 v5;
    struct PictureFiles *v3;
    struct PictureFileNames *v4;

    v4 = b4;
    v3 = data_020d471c;
    for (v5 = 0; v5 < 0xd; v5++) {
        LoadPictureFiles(v4, v3);
        v3++;
        v4++;
    }
    LoadPaletteRange(1, 2, 5, 3, data_020aed74);
    LoadFontPalette(3);
}

void func_02025f2c(void) {
    struct PictureFileNames b0 = {{0, 0, "data/is/food/obj/menu_120c.NCBR", "data/is/food/obj/menu_120c.NCER", 0,
                                   "data/is/food/obj/menu_120c.NCLR"}};

    func_020226d0(&b0, data_020d45a4);
    LoadPictureFiles(&b0, data_020d464c);
}

void func_02025f18(void) {
    ReleasePictureFiles(data_020d464c);
}

void func_02025e9c(void) {
    struct StepSelectScrollWork *v1;
    s32 v2;
    s32 v3;

    v1 = GetCurrentTask();
    v1->mScrollFrames = v1->mScrollFrames + 1;
    v2 = -v1->mScrollFrames;
    *(volatile s32 *) 0x400101c = 0x1ff & (v2 / 4);
    if (data_020d4584 != 0) {
        return;
    }
    v3 = v1->mScrollFrames;
    *(volatile s32 *) 0x400001c = 0x1ff & (v3 / 4);
}
