#include "main/code_0204b3a0.h"
#include "main/code_02000b44.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0202ae20.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02033f08.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02049618.h"
#include "main/code_0204a7e4.h"

struct PictureFiles data_0210fbe8;
struct PictureFiles data_0210fc50;
struct PictureFiles data_0210fcb8;
struct PictureFiles data_0210fdf0;
struct PictureFiles data_0210fe58;

struct PictureFiles data_0210fd20;
struct PictureFiles data_0210fd88;

void func_0204b978(void) {
    struct PictureFileNames b0[7] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG021_sp10.NCBR", "data/tonaki/obj/MG021_sp10.NCER", "data/tonaki/obj/MG021_sp10.NANR",
          "data/tonaki/obj/MG021_sp10.NCLR", 0, 20992, 512}},
        {{0, 0, "data/tonaki/obj/MG001_sp00.NCBR", "data/tonaki/obj/MG001_sp00.NCER", "data/tonaki/obj/MG001_sp00.NANR",
          "data/tonaki/obj/MG001_sp00.NCLR", 0, 20992, 512}},
        {{0, 0, "data/tonaki/obj/MG021_sp00.NCBR", "data/tonaki/obj/MG021_sp00.NCER", "data/tonaki/obj/MG021_sp00.NANR",
          "data/tonaki/obj/MG021_sp00.NCLR", 0, 20992, 512}},
        {{2, "data/tonaki/obj/MG001_up00*.NCGR", 0, "data/tonaki/obj/MG001_up00.NCER",
          "data/tonaki/obj/MG001_up00.NANR", "data/tonaki/obj/MG001_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    SetPictureFileNumber(&b0[1], 0x18, data_0210faa0 + 0xa);
    SetPictureFileNumber(&b0[3], 0x18, data_0210faa0);
    LoadPictureFiles(&b0[0], &data_0210fbe8);
    LoadPictureFiles(&b0[1], &data_0210fc50);
    LoadPictureFiles(&b0[2], &data_0210fcb8);
    LoadPictureFiles(&b0[3], &data_0210fd20);
    LoadPictureFiles(&b0[5], &data_0210fdf0);
    LoadPictureFiles(&b0[6], &data_0210fe58);
    LoadPictureFiles(&b0[4], &data_0210fd88);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void func_0204b944(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_0210fbe8;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 7);
}

void func_0204b8b4(void) {
    struct Unk0204b8b4Z *v1;
    s32 v2;

    v1 = GetCurrentTask();
    func_0204b79c();
    func_0204b3a0();
    CreateCaption(&data_0210fbe8, &data_0210fe58);
    v1->mUnk_24 = 0;
    v1->mUnk_2c = 0;
    v1->mUnk_30 = 0;
    v1->mUnk_32 = 2;
    v1->mUnk_34 = v1->mUnk_32;
    v1->mUnk_36 = 0;
    v1->mUnk_38 = 0xb;
    v1->mUnk_3a = 0;
    v1->mUnk_3c = 1;
    for (v2 = 0; v2 < 0x14; v2++) {
        data_0210fab0[v2] = 0;
    }
    v1->mUnk_00 = func_0204b890;
}

void func_0204b890(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() == 0) {
        *v1 = func_0204a7e4;
    }
}

void func_0204b79c(void) {
    void *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;

    v1 = GetCookUFiles();
    PrintStepTitle(&data_0210fe58);
    v2 = CreatePicture(4, &data_0210fd88, 0, -1, 0);
    data_0210fad8.mUnk_b0 = v2;
    PlacePicture(v2, 0x80, 0x60, 2);
    v3 = CreatePicture(4, &data_0210fd88, 1, -1, 0);
    data_0210fad8.mUnk_b4 = v3;
    PlacePicture(v3, 0x80, 0x60, 0);
    v4 = CreatePicture(4, &data_0210fd88, -1, 0, 0);
    data_0210fad8.mUnk_0c = v4;
    PlacePicture(v4, 0x28, 0x91, 0);
    v5 = CreatePicture(4, v1, 0x11, -1, 0);
    data_0210fad8.mUnk_08 = v5;
    PlacePicture(v5, 0x14, 0xa8, 0);
}

void func_0204b3a0(void) {
    struct Unk0210bc6c *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    s32 v5;
    s32 v6;
    s32 v7;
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
    struct Unk0210bc6c *v19;
    struct Unk0210bc6c *v20;
    struct Unk0210bc6c *v21;

    v1 = CreatePicture(1, &data_0210fc50, 1, -1, 1);
    data_0210fad8.mUnk_00[0] = v1;
    PlacePicture(v1, 0x80, -0x32, 0xd);
    data_0210fad8.mUnk_00[0]->mScaleX = 0x800;
    v2 = CreatePicture(1, &data_0210fbe8, 2, -1, 0);
    data_0210fad8.mUnk_d0 = v2;
    PlacePicture(v2, 0x81, 0x47, 0x14);
    v3 = CreatePicture(1, &data_0210fbe8, 5, -1, 0);
    data_0210fad8.mUnk_04 = v3;
    PlacePicture(v3, 0x80, 0x47, 0x13);
    v4 = CreatePicture(1, &data_0210fd20, -1, 2, 2);
    v5 = 0;
    data_0210fad8.mUnk_104 = v4;
    v4->mX = -0x32;
    v6 = 0xb;
    do {
        v7 = v5 + 0x2e;
        data_0210fad8.mUnk_00[v7] = CreatePicture(1, &data_0210fbe8, -1, 6, 0);
        PlacePicture(data_0210fad8.mUnk_00[v7], -0x32, 0x47, 0xb);
        v5++;
    } while (v5 < 6);
    v8 = CreatePicture(1, &data_0210fd20, 3, -1, 0);
    v9 = data_0210fad8.mUnk_00[0];
    data_0210fad8.mUnk_100 = v8;
    PlacePicture(v8, 0x80, -0x32, (s16) (v9->mPriority - 1));
    v10 = CreatePicture(1, &data_0210fbe8, 1, -1, 0);
    data_0210fad8.mUnk_f8 = v10;
    PlacePicture(v10, 0xb4, 0xb3, 0xd);
    v11 = CreatePicture(1, &data_0210fbe8, 0, -1, 0);
    data_0210fad8.mUnk_fc = v11;
    PlacePicture(v11, 0x98, 0xb4, 0xc);
    v12 = CreatePicture(1, &data_0210fbe8, 9, -1, 0);
    data_0210fad8.mUnk_10c = v12;
    PlacePicture(v12, -0x32, 0x9f, 9);
    v13 = CreatePicture(1, &data_0210fbe8, -1, 8, 0x10);
    data_0210fad8.mUnk_d4 = v13;
    PlacePicture(v13, 0x74, 0x77, 2);
    v14 = CreatePicture(1, &data_0210fbe8, -1, 8, 0);
    data_0210fad8.mUnk_d8 = v14;
    PlacePicture(v14, 0x8e, 0x77, 2);
    v15 = CreatePicture(1, &data_0210fbe8, -1, 0xb, 0x10);
    data_0210fad8.mUnk_dc = v15;
    PlacePicture(v15, 0x60, 0x63, 0x16);
    v16 = CreatePicture(1, &data_0210fbe8, -1, 0xb, 0);
    data_0210fad8.mUnk_e0 = v16;
    PlacePicture(v16, 0xa2, 0x63, 0x16);
    v17 = CreatePicture(1, &data_0210fbe8, -1, 8, 0x10);
    data_0210fad8.mUnk_e4 = v17;
    PlacePicture(v17, 0x74, 0x54, 0x16);
    v18 = CreatePicture(1, &data_0210fbe8, -1, 0xb, 0);
    data_0210fad8.mUnk_e8 = v18;
    PlacePicture(v18, 0x8e, 0x54, 0x16);
    v19 = CreatePicture(1, &data_0210fbe8, -1, 0xd, 0x10);
    data_0210fad8.mUnk_ec = v19;
    PlacePicture(v19, 0x74, 0x6c, 0x16);
    v20 = CreatePicture(1, &data_0210fbe8, -1, 0xd, 0);
    data_0210fad8.mUnk_f0 = v20;
    PlacePicture(v20, 0x8e, 0x6c, 0x16);
    v21 = CreatePicture(1, &data_0210fcb8, 0, 0, 0);
    data_0210fad8.mUnk_f4 = v21;
    v21->mX = -0x32;
}
