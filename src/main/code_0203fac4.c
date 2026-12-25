#include "main/code_0203fac4.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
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
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0203e208.h"
#include "main/code_0203f31c.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles data_0210deb8;
s32 data_0210e058;

u8 data_020b7aa8[32] = "data/com/bg/MG_bg02_b00b.NCLR";
struct PictureFiles data_0210de50;
struct PictureFiles data_0210df20;
struct PictureFiles data_0210df88;
struct PictureFiles data_0210dff0;

void func_02040258(void) {
    struct Unk02031a8cZ *v1;

    v1 = GetCurrentTask();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

s32 func_0204017c(s32 a0, s32 a1) {
    s32 v2;
    s32 v1;
    s32 v3;
    s32 v4;

    v1 = data_0210e058 == 0 ? 0x30 : 0x24;
    v2 = a0 - data_0210e0b4[18]->mX;
    v1 = v1 * ((s16 *) data_0207c53c)[(FX_Atan2Idx((a1 - 0x3b) * (v1 / 0x18), v2) >> 4) * 2 + 1] / 0x1000;
    v4 = a1 - 0x3b;
    v3 = ((s16 *) data_0207c53c)[(FX_Atan2Idx(v4, v2) >> 4) * 2] * 0x18 / 0x1000;
    return v2 * v2 + v4 * v4 < v1 * v1 + v3 * v3;
}

void func_020400ec(void) {
    struct Unk02008cf8B *v1;

    v1 = GetCurrentTask();
    func_0203fff4();
    func_0203ff3c();
    func_0206df2c();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(func_0206e77c, 5);
    AddTask(func_0206e494, 5);
    AddCommonTasks(1);
    func_020380f0(0);
    AddTask(func_0203fecc, 0x10);
    v1->mUnk_00 = func_02038100;
    v1->mUnk_14 = func_020400b0;
    SetDisplaysOn(1);
}

void func_020400b0(void) {
    s32 v1;

    DeleteAllTexts();
    FreeAllPictures();
    for (v1 = 0; v1 < 0x23; v1++) {
        data_0210ddc4.mUnk_00[v1] = 0;
    }
    func_0203ff08();
}

s32 func_0203fff4(void) {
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
    *(volatile s32 *) 0x4000018 = 0x1bf;
    LoadPaletteRange(0, 1, 5, 8, (void *) ((s32) data_020b7aa8));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = *(vu16 *) 0x4000304 & ~0x8000;
    *(vu16 *) 0x4000304 = v1;
    return v1;
}

void func_0203ff3c(void) {
    s32 v1;
    struct PictureFileNames b0[5] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG031_sp00.NCBR", "data/tonaki/obj/MG031_sp00.NCER", "data/tonaki/obj/MG031_sp00.NANR",
          "data/tonaki/obj/MG031_sp00.NCLR", 0, 0, 512}},
        {{0, 0, "data/tonaki/obj/MG031_sp10.NCBR", "data/tonaki/obj/MG031_sp10.NCER", "data/tonaki/obj/MG031_sp10.NANR",
          "data/tonaki/obj/MG031_sp10.NCLR", 0, 0, 512}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    v1 = func_020197fc()->mUnk_14;
    if (v1 >= 2) {
        v1 = 1;
    }
    func_020379c8(&b0[2], 0x18, v1 + 0xa);
    LoadPictureFiles(&b0[0], &data_0210de50);
    LoadPictureFiles(&b0[1], &data_0210deb8);
    LoadPictureFiles(&b0[2], &data_0210df20);
    LoadPictureFiles(&b0[3], &data_0210df88);
    LoadPictureFiles(&b0[4], &data_0210dff0);
    func_020383bc(0);
    LoadFontPalette(3);
}

void func_0203ff08(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_0210de50;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 5);
}

void func_0203fecc(void) {
    struct Unk0203feccZ *v1;

    v1 = GetCurrentTask();
    v1->mUnk_24 = 0;
    v1->mUnk_28 = 0;
    v1->mUnk_2a = 0;
    v1->mUnk_2c = 0;
    v1->mUnk_2e = 0;
    func_0203fe88();
    func_0203fac4();
    v1->mUnk_00 = func_0203fe9c;
}

void func_0203fe9c(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    PlaySoundEffect(0x2c);
    *v1 = func_0203f31c;
}

s32 func_0203fe88(void) {
    return func_02019b4c(&data_0210dff0);
}

void func_0203fac4(void) {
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
    struct Unk0210bc6c *v17;
    struct Unk0210bc6c *v18;

    for (v1 = 0; v1 < 0xa; v1++) {
        v2 = v1 + 0xb;
        data_0210ddc4.mUnk_00[v2] = CreatePicture(1, &data_0210de50, -1, 6, 0);
        PlacePicture(data_0210ddc4.mUnk_00[v2], -0x32, 0x4c, 1);
    }
    v3 = CreatePicture(1, &data_0210de50, -1, 8, 0x10);
    data_0210ddc4.mUnk_64 = v3;
    PlacePicture(v3, 0xb5, 0x77, 2);
    v4 = CreatePicture(1, &data_0210de50, -1, 8, 0);
    data_0210ddc4.mUnk_68 = v4;
    PlacePicture(v4, 0xcf, 0x77, 2);
    v5 = CreatePicture(1, &data_0210de50, -1, 0xb, 0x10);
    data_0210ddc4.mUnk_6c = v5;
    PlacePicture(v5, 0xa1, 0x63, 0x16);
    v6 = CreatePicture(1, &data_0210de50, -1, 0xb, 0);
    data_0210ddc4.mUnk_70 = v6;
    PlacePicture(v6, 0xe3, 0x63, 0x16);
    v7 = CreatePicture(1, &data_0210de50, -1, 8, 0x10);
    data_0210ddc4.mUnk_74 = v7;
    PlacePicture(v7, 0xb5, 0x54, 0x16);
    v8 = CreatePicture(1, &data_0210de50, -1, 0xb, 0);
    data_0210ddc4.mUnk_78 = v8;
    PlacePicture(v8, 0xcf, 0x54, 0x16);
    v9 = CreatePicture(1, &data_0210de50, -1, 0xd, 0x10);
    data_0210ddc4.mUnk_7c = v9;
    PlacePicture(v9, 0xb5, 0x6c, 0x16);
    v10 = CreatePicture(1, &data_0210de50, -1, 0xd, 0);
    data_0210ddc4.mUnk_80 = v10;
    PlacePicture(v10, 0xcf, 0x6c, 0x16);
    v11 = CreatePicture(1, &data_0210deb8, 5, -1, 0);
    data_0210ddc4.mUnk_84 = v11;
    PlacePicture(v11, 0x80, 0x60, 0x19);
    v12 = CreatePicture(1, &data_0210deb8, 4, -1, 0);
    data_0210ddc4.mUnk_88 = v12;
    PlacePicture(v12, 0x80, 0x60, 0x16);
    v13 = CreatePicture(1, &data_0210deb8, 0, -1, 2);
    data_0210ddc4.mUnk_28 = v13;
    PlacePicture(v13, 0xc1, 0x4c, 0x14);
    v14 = CreatePicture(1, &data_0210deb8, 7, -1, 0);
    data_0210ddc4.mUnk_54 = v14;
    PlacePicture(v14, 0xc1, 0x11, 0x14);
    v15 = CreatePicture(1, &data_0210deb8, 6, -1, 0);
    data_0210ddc4.mUnk_5c = v15;
    PlacePicture(v15, 0xc1, 0x11, 0x12);
    v16 = CreatePicture(1, &data_0210deb8, 3, -1, 9);
    data_0210ddc4.mUnk_58 = v16;
    PlacePicture(v16, 0xc1, 0x4c, 0x12);
    data_0210ddc4.mUnk_58->mScaleX = 0;
    data_0210ddc4.mUnk_58->mScaleY = 0;
    v17 = CreatePicture(1, &data_0210df20, 1, -1, 2);
    v18 = data_0210ddc4.mUnk_28;
    data_0210ddc4.mUnk_60 = v17;
    PlacePicture(v17, v18->mX, v18->mY, (s16) (v18->mPriority - 1));
    func_0206dd6c(0xc1, 0x14);
}
