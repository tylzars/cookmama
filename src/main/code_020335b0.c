#include "main/code_020335b0.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02032a5c.h"
#include "main/code_02033f08.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles data_0210ba60;
struct PictureFiles data_0210bb30;

u8 data_020b45c4[32] = "data/com/bg/MG_bg02_b00b.NCLR";
struct PictureFiles data_0210b9f8;
struct PictureFiles data_0210bac8;
struct PictureFiles data_0210bb98;
struct PictureFiles data_0210bc00;

void func_02033ec8(void) {
    s32 v1;

    DeleteAllTexts();
    FreeAllPictures();
    for (v1 = 0; v1 < 0x53; v1++) {
        ((s32 *) data_0210b8ac)[v1] = 0;
    }
    func_02034174();
    func_02033d30();
}

s32 func_02033e20(void) {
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
    func_02038554();
    LoadBackground(&b4[0], 0);
    LoadBackground(&b4[1], 0);
    LoadPaletteRange(0, 1, 5, 8, (void *) ((s32) data_020b45c4));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02033d64(void) {
    struct PictureFileNames b0[6] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG004_sp10.NCBR", "data/tonaki/obj/MG004_sp10.NCER", "data/tonaki/obj/MG004_sp10.NANR",
          "data/tonaki/obj/MG004_sp10.NCLR", 0, 20992, 512}},
        {{0, 0, "data/com/obj/MG_b_ksp02.NCBR", "data/com/obj/MG_b_ksp02.NCER", "data/com/obj/MG_b_ksp02.NANR",
          "data/com/obj/MG_b_ksp02.NCLR"}},
        {{2, "data/tonaki/obj/MG001_up00*.NCGR", 0, "data/tonaki/obj/MG001_up00.NCER",
          "data/tonaki/obj/MG001_up00.NANR", "data/tonaki/obj/MG001_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    func_020379c8(&b0[1], 0x18, data_0210b87c->mUnk_02);
    LoadPictureFiles(&b0[0], &data_0210b9f8);
    LoadPictureFiles(&b0[1], &data_0210ba60);
    LoadPictureFiles(&b0[2], &data_0210bac8);
    LoadPictureFiles(&b0[4], &data_0210bb98);
    LoadPictureFiles(&b0[5], &data_0210bc00);
    LoadPictureFiles(&b0[3], &data_0210bb30);
    func_020383bc(0);
    LoadFontPalette(3);
}

void func_02033d30(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_0210b9f8;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 6);
}

void func_02033c40(void) {
    struct Unk02033c40Z *v1;
    s32 v2;

    v1 = GetCurrentTask();
    func_020197fc();
    v1->mUnk_24 = 0;
    v1->mUnk_28 = 0;
    v1->mUnk_2c = 0;
    v1->mUnk_30 = 0;
    v1->mUnk_32 = 2;
    v1->mUnk_34 = v1->mUnk_32;
    v1->mUnk_36 = 0;
    v1->mUnk_38 = data_0210b87c->mUnk_00;
    v1->mUnk_3e = data_0210b87c->mUnk_0c;
    v1->mUnk_3a = 0;
    v1->mUnk_44 = 0;
    v1->mUnk_46 = 0;
    v1->mUnk_3c = data_0210b878->mUnk_00 + 1;
    v1->mUnk_40 = data_0210b87c->mUnk_06;
    v1->mUnk_42 = data_0210b87c->mUnk_06;
    for (v2 = 0; v2 < 0x14; v2++) {
        data_0210b884[v2] = 0;
    }
    func_02033b1c();
    func_020335b0();
    func_02034394(&data_0210b9f8, &data_0210bc00);
    AddTask(func_0206e510, 0x15);
    v1->mUnk_00 = func_02033c10;
}

void func_02033c10(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    PlaySoundEffect(0x2e);
    *v1 = func_02032a5c;
}

void func_02033b1c(void) {
    void *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;

    v1 = func_020383b0();
    func_02019b4c(&data_0210bc00);
    v2 = CreatePicture(4, &data_0210bb30, 0, -1, 0);
    (*(struct Unk02033b1cZ *) data_0210b8ac).mUnk_a8 = v2;
    PlacePicture(v2, 0x80, 0x60, 2);
    v3 = CreatePicture(4, &data_0210bb30, 1, -1, 0);
    (*(struct Unk02033b1cZ *) data_0210b8ac).mUnk_ac = v3;
    PlacePicture(v3, 0x80, 0x60, 0);
    v4 = CreatePicture(4, &data_0210bb30, -1, 0, 0);
    (*(struct Unk02033b1cZ *) data_0210b8ac).mUnk_04 = v4;
    PlacePicture(v4, 0x28, 0x91, 0);
    v5 = CreatePicture(4, v1, 0x11, -1, 0);
    (*(struct Unk02033b1cZ *) data_0210b8ac).mUnk_00 = v5;
    PlacePicture(v5, 0x14, 0xa8, 0);
}

static inline u16 func_020335b0_inline(struct Unk021139dc *v1, u16 v2) {
    v1->mUnk_00 = v1->mUnk_04 * v1->mUnk_00 + v1->mUnk_08;
    if (v2 == 0) {
        return v1->mUnk_00 >> 0x10;
    }
    return ((v1->mUnk_00 >> 0x10) * v2) >> 0x10;
}

void func_020335b0(void) {
    s32 v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;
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
    s32 v21;
    s32 v22;
    s32 v24;
    s32 v28;
    s32 v29;
    s32 v26;

    v1 = data_0210b87c->mUnk_04;
    v2 = v1 != 2 ? 0 : 0x10;
    if (v1 == 0) {
        v6 = CreatePicture(1, &data_0210b9f8, 4, -1, 0);
        (*(struct Unk020335b0W *) data_0210b8ac).mUnk_b0 = v6;
        PlacePicture(v6, 0x81, 0x3f, 3);
        v7 = CreatePicture(1, &data_0210b9f8, 3, -1, 0);
        (*(struct Unk020335b0W *) data_0210b8ac).mUnk_b4 = v7;
        PlacePicture(v7, 0x81, 0x3f, 0x28);
    } else if (v1 == 1) {
        v3 = CreatePicture(1, &data_0210b9f8, 2, -1, 0);
        (*(struct Unk020335b0W *) data_0210b8ac).mUnk_b0 = v3;
        PlacePicture(v3, 0x81, 0x47, 0x28);
    } else {
        v4 = CreatePicture(1, &data_0210bac8, 2, -1, 0);
        (*(struct Unk020335b0W *) data_0210b8ac).mUnk_b0 = v4;
        PlacePicture(v4, 0x81, 0x3f, 3);
        v5 = CreatePicture(1, &data_0210bac8, 1, -1, 0);
        (*(struct Unk020335b0W *) data_0210b8ac).mUnk_b4 = v5;
        PlacePicture(v5, 0x81, 0x3f, 0x28);
    }
    v8 = CreatePicture(1, &data_0210b9f8, 1, -1, 0);
    (*(struct Unk020335b0W *) data_0210b8ac).mUnk_d8 = v8;
    PlacePicture(v8, 0xb4, 0xb3, 3);
    v9 = CreatePicture(1, &data_0210b9f8, 0, -1, 0);
    (*(struct Unk020335b0W *) data_0210b8ac).mUnk_dc = v9;
    PlacePicture(v9, 0x98, 0xb4, 2);
    v10 = CreatePicture(1, &data_0210b9f8, 9, -1, 0);
    (*(struct Unk020335b0W *) data_0210b8ac).mUnk_148 = v10;
    PlacePicture(v10, -0x32, 0x9f, 1);
    v11 = CreatePicture(1, &data_0210b9f8, -1, 8, 0x10);
    (*(struct Unk020335b0W *) data_0210b8ac).mUnk_b8 = v11;
    PlacePicture(v11, 0x74, 0x77, 2);
    v12 = CreatePicture(1, &data_0210b9f8, -1, 8, 0);
    (*(struct Unk020335b0W *) data_0210b8ac).mUnk_bc = v12;
    PlacePicture(v12, 0x8e, 0x77, 2);
    v13 = CreatePicture(1, &data_0210b9f8, -1, 0xb, 0x10);
    (*(struct Unk020335b0W *) data_0210b8ac).mUnk_c0 = v13;
    PlacePicture(v13, 0x60, 0x63, 0x29);
    v14 = CreatePicture(1, &data_0210b9f8, -1, 0xb, 0);
    (*(struct Unk020335b0W *) data_0210b8ac).mUnk_c4 = v14;
    PlacePicture(v14, 0xa2, 0x63, 0x29);
    v15 = CreatePicture(1, &data_0210b9f8, -1, 8, 0x10);
    (*(struct Unk020335b0W *) data_0210b8ac).mUnk_c8 = v15;
    PlacePicture(v15, 0x74, 0x54, 0x29);
    v16 = CreatePicture(1, &data_0210b9f8, -1, 0xb, 0);
    (*(struct Unk020335b0W *) data_0210b8ac).mUnk_cc = v16;
    PlacePicture(v16, 0x8e, 0x54, 0x29);
    (*(struct Unk020335b0W *) data_0210b8ac).mUnk_138 = CreatePicture(1, &data_0210ba60, 3, -1, 0);
    if (data_0210b87c->mUnk_04 == 1) {
        PlacePicture((*(struct Unk020335b0W *) data_0210b8ac).mUnk_138, 0x81, 0x5b, 0x27);
    } else {
        PlacePicture((*(struct Unk020335b0W *) data_0210b8ac).mUnk_138, 0x81, (s16) (v2 + 0x3f), 0x27);
    }
    (*(struct Unk020335b0W *) data_0210b8ac).mUnk_e0 = CreatePicture(1, &data_0210ba60, 0x10, -1, 0);
    PlacePicture((*(struct Unk020335b0W *) data_0210b8ac).mUnk_e0, 0x81, (s16) (data_0210b87c->mUnk_08 + 0x2b + v2),
                 0x22);
    v21 = data_0210b874;
    if (v21 != 1 && v21 != 0x16) {
        for (v22 = 0; v22 < 6; v22++) {
            u16 v23 = func_020335b0_inline(func_0206eab8(), 3);
            v24 = v22 + 0x39;
            (*(struct Unk020335b0W *) data_0210b8ac).mUnk_00[v24] = CreatePicture(1, &data_0210ba60, -1, v23 + 4, 0);
            (*(struct Unk020335b0W *) data_0210b8ac).mUnk_00[v24]->mPriority = 0x24;
            func_020324b4(v24);
        }
        func_02037748(data_0210b8ac, 6, 0x39, 0x19);
    }
    for (v26 = 0; v26 < data_0210b87c->mUnk_0a * 3; v26++) {
        v28 = v26 + 0x3f;
        v29 = v26 / 3;
        (*(struct Unk020335b0W *) data_0210b8ac).mUnk_00[v28] =
            CreatePicture(1, &data_0210ba60, -1, (v29 + data_0210b87c->mUnk_06) * 3 + 0xb, 0);
        (*(struct Unk020335b0W *) data_0210b8ac).mUnk_00[v28]->mPriority = 5;
        if (v29 >= data_0210b87c->mUnk_0c) {
            (*(struct Unk020335b0W *) data_0210b8ac).mUnk_00[v28]->mX = -0x64;
        } else {
            func_020324b4(v28);
        }
    }
    func_02032410(data_0210b87c->mUnk_0c * 3);
}
