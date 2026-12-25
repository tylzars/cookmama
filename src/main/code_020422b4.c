#include "main/code_020422b4.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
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
#include "main/code_02040d64.h"
#include "main/code_020418e0.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk0210bc6c *data_0210e3a8[0x1c];
struct PictureFiles data_0210e418;
struct PictureFiles data_0210e480;
s16 data_0210e688;
struct Unk0210e68c data_0210e68c;

u8 data_020b82d4[32] = "data/com/bg/MG_bg00_a01b.NCLR";
struct Unk020b849c data_020b849c[3] = {{80, 40, 818, 2048, 5, 3, 80, 40, 104, 56},
                                       {80, 40, 818, 2048, 5, 3, 80, 40, 104, 56},
                                       {56, 56, 2048, 2048, 3, 5, 56, 56, 80, 80}};
s32 data_0210e3a4;
struct PictureFiles data_0210e4e8;
struct PictureFiles data_0210e550;
struct PictureFiles data_0210e5b8;
struct PictureFiles data_0210e620;

void func_02042cfc(void) {
    struct Unk020429d8Y *v1;
    s16 v2;
    u16 v3;
    u16 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;

    v1 = GetCurrentTask();
    v2 = data_020b849c[data_0210e688].mUnk_0e;
    v3 = data_0210e68c.mUnk_00->mScaleX * data_020b849c[data_0210e688].mUnk_00 / 0x1000;
    v4 = data_0210e68c.mUnk_00->mScaleY * data_020b849c[data_0210e688].mUnk_02 / 0x1000;
    v5 = v3 >= data_020b849c[data_0210e688].mUnk_0c ? (u16) (v3 - data_020b849c[data_0210e688].mUnk_0c) : 0;
    v6 = v4 >= v2 ? (u16) (v4 - v2) : 0;
    v7 = (u16) data_020b849c[data_0210e688].mUnk_08 + (u16) data_020b849c[data_0210e688].mUnk_0a;
    v8 = v1->mUnk_30[0] + v1->mUnk_30[1];
    if (v8 >= v7 && v5 + v6 == 0) {
        v9 = 0;
    } else if (v8 >= v7 / 2) {
        v9 = 1;
    } else {
        v9 = 2;
    }
    func_0203773c(v9);
    func_02038384(0);
    v1->mUnk_00 = func_02042cc8;
}

void func_02042cc8(void) {
    struct Unk02031a8cZ *v1;

    v1 = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    func_020380f0(AdvanceCooking);
    v1->mUnk_10 = 1;
}

void func_02042c10(void) {
    struct Unk02008cf8B *v1;
    s32 v2;

    v1 = GetCurrentTask();
    v2 = GetCooking()->mUnk_14;
    if (v2 >= 7) {
        v2 = 6;
    }
    data_0210e3a4 = v2;
    if (v2 == 5) {
        data_0210e3a4 = 6;
    }
    func_02042b48();
    func_02042a8c();
    LoadYaji();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    func_020380f0(0);
    AddTask(func_020429d8, 0x10);
    v1->mUnk_00 = func_02038100;
    v1->mUnk_14 = func_02042bd4;
    SetDisplaysOn(1);
}

void func_02042bd4(void) {
    s32 v1;

    DeleteAllTexts();
    FreeAllPictures();
    for (v1 = 0; v1 < 0x1c; v1++) {
        ((s32 *) data_0210e3a8)[v1] = 0;
    }
    func_02042a58();
}

s32 func_02042b48(void) {
    s32 v1;
    struct BackgroundFileNames b4 = {
        {3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b01a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    func_02038554();
    LoadBackground(&b4, 0);
    LoadPaletteRange(0, 1, 5, 8, data_020b82d4);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02042a8c(void) {
    struct PictureFileNames b0[6] = {
        {{0, 0, "data/tonaki/obj/MG046_sp00.NCBR", "data/tonaki/obj/MG046_sp00.NCER", "data/tonaki/obj/MG046_sp00.NANR",
          "data/tonaki/obj/MG046_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG046_sp10.NCBR", "data/tonaki/obj/MG046_sp10.NCER", "data/tonaki/obj/MG046_sp10.NANR",
          "data/tonaki/obj/MG046_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", "data/com/obj/MG_a_ksp01.NANR",
          "data/com/obj/MG_a_ksp01.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp02.NCBR", "data/com/obj/MG_a_ksp02.NCER", "data/com/obj/MG_a_ksp02.NANR",
          "data/com/obj/MG_a_ksp02.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    func_020379c8(&b0[1], 0x18, data_0210e3a4 + 0xa);
    LoadPictureFiles(&b0[0], &data_0210e418);
    LoadPictureFiles(&b0[1], &data_0210e480);
    LoadPictureFiles(&b0[2], &data_0210e4e8);
    LoadPictureFiles(&b0[3], &data_0210e550);
    LoadPictureFiles(&b0[4], &data_0210e5b8);
    LoadPictureFiles(&b0[5], &data_0210e620);
    func_020383bc(0);
    LoadFontPalette(3);
}

void func_02042a58(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_0210e418;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 6);
}

void func_020429d8(void) {
    struct Unk020429d8Y *v1;
    s32 v2;

    v1 = GetCurrentTask();
    v1->mUnk_1c = 0;
    v1->mUnk_24 = 0;
    v1->mUnk_4c = 0;
    v1->mUnk_2c = 0;
    for (v2 = 0; v2 < 4; v2++) {
        v1->mUnk_30[v2] = 0;
    }
    func_02042994();
    func_0204270c();
    AddTask(func_02038288, 0x15);
    func_02038384(0);
    func_02038394(0x708);
    func_0206d550(0x2e, 4);
    v1->mUnk_00 = func_020429a8;
}

void func_020429a8(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = func_020422b4;
}

s32 func_02042994(void) {
    return PrintStepTitle(&data_0210e620);
}

void func_0204270c(void) {
    struct Unk0210bc6c *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    struct Unk0210bc6c *v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    struct Unk0210bc6c *v10;
    struct Unk0210bc6c *v11;

    v1 = CreatePicture(1, &data_0210e418, 0, -1, 0);
    (*(struct Unk0204270cZ *) data_0210e3a8).mUnk_00[0] = v1;
    PlacePicture(v1, 0x46, 0x37, 0x13);
    v2 = 0;
    v3 = 0x28;
    do {
        v4 = v2 + 6;
        (*(struct Unk0204270cZ *) data_0210e3a8).mUnk_00[v4] = CreatePicture(1, &data_0210e480, 1, -1, 0x82);
        PlacePicture((*(struct Unk0204270cZ *) data_0210e3a8).mUnk_00[v4], (s16) v3, 0x96, (s16) (0xe - v2));
        v2++;
        v3 += 0x14;
    } while (v2 < 4);
    v5 = CreatePicture(1, &data_0210e550, 1, -1, 0);
    (*(struct Unk0204270cZ *) data_0210e3a8).mUnk_08 = v5;
    PlacePicture(v5, 0x3c, 0x96, 0x14);
    v6 = CreatePicture(1, &data_0210e550, 0, -1, 0);
    (*(struct Unk0204270cZ *) data_0210e3a8).mUnk_0c = v6;
    PlacePicture(v6, 0x46, 0x37, 0x14);
    v7 = CreatePicture(1, &data_0210e550, 1, -1, 0);
    (*(struct Unk0204270cZ *) data_0210e3a8).mUnk_10 = v7;
    PlacePicture(v7, 0xbe, 0x2a, 0x14);
    v8 = CreatePicture(1, &data_0210e4e8, 1, -1, 0);
    (*(struct Unk0204270cZ *) data_0210e3a8).mUnk_04 = v8;
    PlacePicture(v8, 0xbe, 0x87, 0x14);
    v9 = CreatePicture(1, &data_0210e418, 1, -1, 2);
    (*(struct Unk0204270cZ *) data_0210e3a8).mUnk_28 = v9;
    PlacePicture(v9, 0xbe, 0x87, 0x13);
    v10 = CreatePicture(1, &data_0210e418, 4, -1, 0);
    (*(struct Unk0204270cZ *) data_0210e3a8).mUnk_14 = v10;
    PlacePicture(v10, 0x3c, 0x96, 0x13);
    v11 = CreatePicture(1, &data_0210e418, 6, -1, 0);
    (*(struct Unk0204270cZ *) data_0210e3a8).mUnk_48 = v11;
    PlacePicture(v11, 0x3c, 0x5f, 0xb);
    for (v2 = 0; v2 < 3; v2++) {
        (*(struct Unk0204270cZ *) data_0210e3a8).mUnk_00[v2 + 0xf] = CreatePicture(1, &data_0210e418, -1, 0, 0);
        PlacePicture((*(struct Unk0204270cZ *) data_0210e3a8).mUnk_00[v2 + 0xf], -0x32, 0x5f, 0xb);
    }
}

void func_020422b4(void) {
    struct Unk020422b4Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s16 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    s32 v17;

    v1 = GetCurrentTask();
    GetTouch();
    if (v1->mUnk_24 == 4 || func_02038374() == 2) {
        v2 = v1->mUnk_24;
        v3 = v2 == 4 ? 0 : v2 > 1 ? 1 : 2;
        func_0203773c(v3);
        func_02038384(0);
        v1->mUnk_00 = CoatFoodsWaitEnd;
        return;
    }
    v4 = v1->mUnk_2c;
    switch (v4) {
        case 0:
            v5 = 0;
            v6 = 0xb;
            v7 = 0;
            v8 = -0x32;
            do {
                if (v1->mUnk_30[v5] == 0) {
                    v9 = v5 + 6;
                    if (IsPicturePressed((*(struct Unk020422b4W *) data_0210e3a8).mUnk_00[v9], v7) != 0) {
                        v1->mUnk_2a = v5;
                        v1->mUnk_28 = 0;
                        v1->mUnk_20 = 0;
                        v10 = 0x3c - (*(struct Unk020422b4W *) data_0210e3a8).mUnk_00[v9]->mUnk_06;
                        v1->mUnk_3c = v10 / 0xf;
                        v11 = 0x37 - (*(struct Unk020422b4W *) data_0210e3a8).mUnk_00[v9]->mUnk_08;
                        v1->mUnk_3e = v11 / 0xf;
                        v1->mUnk_38 = 0x3c;
                        v1->mUnk_3a = 0x37;
                        v1->mUnk_40 = 0;
                        v1->mUnk_2e = 0;
                        v1->mUnk_1c = 0;
                        v1->mUnk_28 = 0;
                        PlaySoundEffect(0xb);
                        v1->mUnk_2c = 1;
                        (*(struct Unk020422b4W *) data_0210e3a8).mUnk_48->mX = v8;
                        v1->mUnk_00 = CoatFoodsMovePiece;
                    }
                }
                v5++;
            } while (v5 < 4);
            break;
        case 1:
            ShowYaji(0x46, 0x23, 6, -1);
            v1->mUnk_2c = 2;
        case 2:
            CoatFoodsPlaySwipe();
            break;
        case 3:
            if (IsPicturePressed((*(struct Unk020422b4W *) data_0210e3a8).mUnk_00[v1->mUnk_2a + 6], 0) != 0) {
                v1->mUnk_20 = 0;
                v1->mUnk_28 = 0;
                v12 = 0xbe - (*(struct Unk020422b4W *) data_0210e3a8).mUnk_00[v1->mUnk_2a + 6]->mUnk_06;
                v1->mUnk_3c = v12 / 0xf;
                v13 = 0x87 - (*(struct Unk020422b4W *) data_0210e3a8).mUnk_00[v1->mUnk_2a + 6]->mUnk_08;
                v1->mUnk_3e = v13 / 0xf;
                v1->mUnk_38 = 0xbe;
                v1->mUnk_3a = 0x87;
                v1->mUnk_40 = 0;
                v1->mUnk_00 = CoatFoodsMovePiece;
                PlaySoundEffect(0xb);
                v1->mUnk_2c = 4;
                (*(struct Unk020422b4W *) data_0210e3a8).mUnk_48->mX = -0x32;
            }
            break;
        case 4:
            ShowYaji(0xbe, 0x87, 4, -1);
            v1->mUnk_2c = 5;
        case 5:
            CoatFoodsPlayCircle();
            break;
        case 6:
            if (IsPicturePressed((*(struct Unk020422b4W *) data_0210e3a8).mUnk_28, 0) != 0) {
                v1->mUnk_20 = 0;
                v14 = v1->mUnk_24 * 0x14 + 0xaa -
                      (*(struct Unk020422b4W *) data_0210e3a8).mUnk_00[v1->mUnk_2a + 6]->mUnk_06;
                v1->mUnk_3c = v14 / 0xf;
                v15 = 0x2a - (*(struct Unk020422b4W *) data_0210e3a8).mUnk_00[v1->mUnk_2a + 6]->mUnk_08;
                v1->mUnk_3e = v15 / 0xf;
                v16 = (*(struct Unk020422b4W *) data_0210e3a8).mUnk_00[v1->mUnk_2a + 6]->mUnk_10;
                if ((u32) v16 < 0x7fff) {
                    v1->mUnk_40 = -(v16 / 0xf);
                } else {
                    v17 = 0xffff - v16;
                    v1->mUnk_40 = v17 / 0xf;
                }
                (*(struct Unk020422b4W *) data_0210e3a8).mUnk_00[v1->mUnk_2a + 6]->mUnk_0a = 9 - v1->mUnk_24;
                v1->mUnk_38 = v1->mUnk_24 * 0x14 + 0xaa;
                v1->mUnk_3a = 0x2a;
                v1->mUnk_2c = 0;
                func_0206ce88();
                v1->mUnk_24 = v1->mUnk_24 + 1;
                v1->mUnk_30[v1->mUnk_2a] = 1;
                if (v1->mUnk_24 < 4) {
                    SetPictureCell((*(struct Unk020422b4W *) data_0210e3a8).mUnk_48, 6);
                    PlacePicture((*(struct Unk020422b4W *) data_0210e3a8).mUnk_48, 0x3c, 0x5f, 1);
                }
                PlaySoundEffect(0xb);
                v1->mUnk_00 = CoatFoodsMovePiece;
            }
            break;
    }
    CoatFoodsUpdateSpin();
}
