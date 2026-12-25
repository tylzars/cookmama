#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_0203058c.h"
#include "main/code_0203089c.h"
#include "main/code_02033f08.h"
#include "main/code_02037b8c.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles data_0210b340;
struct PictureFiles data_0210b3a8;
struct PictureFiles data_0210b410;

u8 data_020b05e4[32] = "data/com/bg/MG_bg02_b00b.NCLR";
struct PictureFiles data_0210b2d8;
struct PictureFiles data_0210b478;
struct PictureFiles data_0210b4e0;

void func_02031ac0(void) {
    struct Unk02031ac0Y *v1;
    s32 v3;
    s32 v4;
    s32 v10;

    v1 = GetCurrentTask();
    v4 = v1->mUnk_30 + 0x32;
    v1->mUnk_28 = v1->mUnk_28 + 1;
    v3 = v1->mUnk_28;
    if (v3 <= 8) {
        return;
    }
    if (gTenderizeVariants[gTenderizeVariant].mSquashes == 1) {
        if (v3 < 0xd) {
            data_0210b584.mUnk_e0->mScaleX += 0x64;
            data_0210b584.mUnk_e0->mScaleY += 0x64;
            for (v10 = 0; v10 < 0x1a; v10++) {
                data_0210b584.mUnk_00[v10]->mScaleX += 0x190;
                data_0210b584.mUnk_00[v10]->mScaleY += 0x190;
            }
        } else if (v3 < 0x11) {
            data_0210b584.mUnk_e0->mScaleX -= 0x64;
            data_0210b584.mUnk_e0->mScaleY -= 0x64;
            for (v10 = 0; v10 < 0x1a; v10++) {
                data_0210b584.mUnk_00[v10]->mScaleX -= 0x190;
                data_0210b584.mUnk_00[v10]->mScaleY -= 0x190;
            }
        }
    }
    if (v1->mUnk_28 < 0x11) {
        return;
    }
    if (data_0210b584.mUnk_00[v1->mUnk_32]->mAlpha == 0) {
        *v1->mUnk_2c += 0x19;
    } else {
        *v1->mUnk_2c += 1;
    }
    data_0210b584.mUnk_00[v1->mUnk_32]->mAlpha = 0x14;
    gTenderizeTimers[v1->mUnk_32] = 0x10;
    for (v10 = 0; v10 < 0x1a; v10++) {
        if (gTenderizeTimers[v10] > 0) {
            gTenderizeTimers[v10]--;
            if (gTenderizeTimers[v10] == 0) {
                data_0210b584.mUnk_00[v10]->mAlpha = 0;
            }
        }
    }
    if (*v1->mUnk_2c > v1->mUnk_38) {
        *v1->mUnk_2c = v1->mUnk_38;
    }
    FreePictureAndClearPointer(&data_0210b584.mUnk_00[v4]);
    *v1->mUnk_34 -= 1;
    v1->mUnk_10 = 1;
}

void func_02031a8c(void) {
    struct Unk02031a8cZ *v1;

    v1 = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    v1->mUnk_10 = 1;
}

void func_02031a00(void) {
    struct Unk02008cf8B *v1;

    v1 = GetCurrentTask();
    func_02031918();
    func_02031878();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(NULL);
    AddTask(func_020317b8, 0x10);
    v1->mUnk_00 = UpdateSceneRequest;
    v1->mUnk_14 = func_020319c0;
    SetDisplaysOn(1);
}

void func_020319c0(void) {
    s32 v1;

    DeleteAllTexts();
    FreeAllPictures();
    for (v1 = 0; v1 < 0x43; v1++) {
        data_0210b1cc.mUnk_00[v1] = NULL;
    }
    ReleaseCaption();
    func_02031844();
}

s32 func_02031918(void) {
    s32 v1;
    struct BackgroundFileNames b4[2] = {
        {{3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_b00b.NCGR", 0, "data/com/bg/MG_bg02_b00b.NSCR"}, 0, 1, 5},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&b4[0], NULL);
    LoadBackground(&b4[1], NULL);
    LoadPaletteRange(0, 1, 5, 8, data_020b05e4);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02031878(void) {
    struct PictureFileNames b0[6] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG023_sp10.NCBR", "data/tonaki/obj/MG023_sp10.NCER", "data/tonaki/obj/MG023_sp10.NANR",
          "data/tonaki/obj/MG023_sp10.NCLR", 0, 20992, 512}},
        {{0, 0, "data/tonaki/obj/MG021_sp00.NCBR", "data/tonaki/obj/MG021_sp00.NCER", "data/tonaki/obj/MG021_sp00.NANR",
          "data/tonaki/obj/MG021_sp00.NCLR", 0, 20992, 512}},
        {{2, "data/tonaki/obj/MG001_up00*.NCGR", 0, "data/tonaki/obj/MG001_up00.NCER",
          "data/tonaki/obj/MG001_up00.NANR", "data/tonaki/obj/MG001_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    LoadPictureFiles(&b0[0], &data_0210b2d8);
    LoadPictureFiles(&b0[1], &data_0210b340);
    LoadPictureFiles(&b0[2], &data_0210b3a8);
    LoadPictureFiles(&b0[4], &data_0210b478);
    LoadPictureFiles(&b0[5], &data_0210b4e0);
    LoadPictureFiles(&b0[3], &data_0210b410);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void func_02031844(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_0210b2d8;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 6);
}

void func_020317b8(void) {
    struct Unk020317b8Z *v1;
    s32 v2;
    s32 v3;

    v1 = GetCurrentTask();
    func_02031694();
    func_020312f0();
    CreateCaption(&data_0210b2d8, &data_0210b4e0);
    v2 = 0;
    v1->mUnk_24 = v2;
    v1->mUnk_2c = v2;
    v1->mUnk_30 = 2;
    v1->mUnk_32 = v1->mUnk_30;
    v1->mUnk_34 = v2;
    v1->mUnk_36 = 7;
    v1->mUnk_38 = v2;
    v1->mUnk_3a = 1;
    for (v3 = 0; v3 < 0x14; v3++) {
        data_0210b1a4[v3] = 0;
    }
    v1->mUnk_00 = func_02031788;
}

void func_02031788(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    PlaySoundEffect(0x35);
    *v1 = func_0203089c;
}

void func_02031694(void) {
    void *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;

    v1 = GetCookUFiles();
    PrintStepTitle(&data_0210b4e0);
    v2 = CreatePicture(4, &data_0210b410, 0, -1, 0);
    data_0210b1cc.mUnk_00[0x2c] = v2;
    PlacePicture(v2, 0x80, 0x60, 2);
    v3 = CreatePicture(4, &data_0210b410, 1, -1, 0);
    data_0210b1cc.mUnk_00[0x2d] = v3;
    PlacePicture(v3, 0x80, 0x60, 0);
    v4 = CreatePicture(4, &data_0210b410, -1, 0, 0);
    data_0210b1cc.mUnk_00[3] = v4;
    PlacePicture(v4, 0x28, 0x91, 0);
    v5 = CreatePicture(4, v1, 0x11, -1, 0);
    data_0210b1cc.mUnk_00[2] = v5;
    PlacePicture(v5, 0x14, 0xa8, 0);
}

void func_020312f0(void) {
    struct Unk0210bc6c *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    s32 v4;
    s32 v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    struct Unk0210bc6c *v10;
    struct Unk0210bc6c *v11;
    struct Unk0210bc6c *v12;
    struct Unk0210bc6c *v13;
    struct Unk0210bc6c *v14;
    struct Unk0210bc6c *v15;
    struct Unk0210bc6c *v16;
    struct Unk0210bc6c *v17;
    struct Unk0210bc6c *v18;

    v1 = CreatePicture(1, &data_0210b340, 1, -1, 1);
    data_0210b1cc.mUnk_00[0] = v1;
    PlacePicture(v1, 0x80, -0x32, 3);
    data_0210b1cc.mUnk_00[0]->mScaleX = 0x800;
    v2 = CreatePicture(1, &data_0210b3a8, 6, -1, 0);
    data_0210b1cc.mUnk_00[0x34] = v2;
    PlacePicture(v2, 0x81, 0x47, 0xa);
    v3 = CreatePicture(1, &data_0210b3a8, 7, -1, 0);
    data_0210b1cc.mUnk_00[1] = v3;
    PlacePicture(v3, 0x81, 0x47, 9);
    for (v4 = 0; v4 < 6; v4++) {
        v5 = v4 + 0x2e;
        data_0210b1cc.mUnk_00[v5] = CreatePicture(1, &data_0210b2d8, -1, 6, 0);
        PlacePicture(data_0210b1cc.mUnk_00[v5], -0x32, 0x47, 1);
    }
    v6 = CreatePicture(1, &data_0210b3a8, 3, -1, 0);
    v7 = data_0210b1cc.mUnk_00[0];
    data_0210b1cc.mUnk_00[0x40] = v6;
    PlacePicture(v6, 0x80, -0x32, (s16) (v7->mPriority - 1));
    v8 = CreatePicture(1, &data_0210b2d8, 1, -1, 0);
    data_0210b1cc.mUnk_00[0x3e] = v8;
    PlacePicture(v8, 0xb4, 0xb3, 3);
    v9 = CreatePicture(1, &data_0210b2d8, 0, -1, 0);
    data_0210b1cc.mUnk_00[0x3f] = v9;
    PlacePicture(v9, 0x98, 0xb4, 2);
    v10 = CreatePicture(1, &data_0210b2d8, 9, -1, 0);
    data_0210b1cc.mUnk_00[0x42] = v10;
    PlacePicture(v10, -0x32, 0x9f, 1);
    v11 = CreatePicture(1, &data_0210b2d8, -1, 8, 0x10);
    data_0210b1cc.mUnk_00[0x35] = v11;
    PlacePicture(v11, 0x74, 0x77, 2);
    v12 = CreatePicture(1, &data_0210b2d8, -1, 8, 0);
    data_0210b1cc.mUnk_00[0x36] = v12;
    PlacePicture(v12, 0x8e, 0x77, 2);
    v13 = CreatePicture(1, &data_0210b2d8, -1, 0xb, 0x10);
    data_0210b1cc.mUnk_00[0x37] = v13;
    PlacePicture(v13, 0x60, 0x63, 0xc);
    v14 = CreatePicture(1, &data_0210b2d8, -1, 0xb, 0);
    data_0210b1cc.mUnk_00[0x38] = v14;
    PlacePicture(v14, 0xa2, 0x63, 0xc);
    v15 = CreatePicture(1, &data_0210b2d8, -1, 8, 0x10);
    data_0210b1cc.mUnk_00[0x39] = v15;
    PlacePicture(v15, 0x74, 0x54, 0xc);
    v16 = CreatePicture(1, &data_0210b2d8, -1, 0xb, 0);
    data_0210b1cc.mUnk_00[0x3a] = v16;
    PlacePicture(v16, 0x8e, 0x54, 0xc);
    v17 = CreatePicture(1, &data_0210b2d8, -1, 0xd, 0x10);
    data_0210b1cc.mUnk_00[0x3b] = v17;
    PlacePicture(v17, 0x74, 0x6c, 0xc);
    v18 = CreatePicture(1, &data_0210b2d8, -1, 0xd, 0);
    data_0210b1cc.mUnk_00[0x3c] = v18;
    PlacePicture(v18, 0x8e, 0x6c, 0xc);
}
