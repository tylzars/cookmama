#include "main/code_02040d64.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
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
#include "main/code_0203fac4.h"
#include "main/code_0204028c.h"
#include "main/code_02053080.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

u8 data_020b7fd4[32] = "data/com/bg/MG_bg02_b00b.NCLR";
char data_0210e074[32];
struct PictureFiles data_0210e19c;
struct PictureFiles data_0210e204;
struct PictureFiles data_0210e26c;
struct PictureFiles data_0210e2d4;
struct PictureFiles data_0210e33c;

static inline s32 func_020416dc_inline(s32 a0) {
    return a0 < 0 ? -a0 : a0;
}

static inline u16 func_020416dc_inline2(u16 a0, s16 a1) {
    return a0 - a1 >= 0 ? (u16) (a0 - a1) : (u16) (0xffff - a0);
}

static inline u16 func_020416dc_inline3(s32 a0, s32 a1) {
    return a0 + a1 <= 0xffff ? (u16) (a0 + a1) : (u16) (a0 + a1 - 0xffff);
}

void func_020416dc(void) {
    struct Unk020416dcX *v1;
    s16 v2;
    s16 v3;
    struct Unk020416dcY *v4;
    struct Unk020416dcZ *v5;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_2a + 6;
    if (v1->mUnk_48 > 0) {
        v1->mUnk_46 = 0;
    } else {
        v1->mUnk_46 = 1;
    }
    if (func_020416dc_inline(v1->mUnk_48) > 0) {
        v3 = (func_020416dc_inline(v1->mUnk_48) + 1) * 0x64;
        if (v1->mUnk_46 == 0) {
            v4 = (*(struct Unk020416dcW *) data_0210e3a8).mUnk_28;
            v4->mUnk_10 = func_020416dc_inline2(v4->mUnk_10, v3);
            v3 = (func_020416dc_inline(v1->mUnk_48) + 1) * 0xc8;
            v5 = (*(struct Unk020416dcW *) data_0210e3a8).mUnk_00[v2];
            if (v5->mUnk_06 == 0xbe && v5->mUnk_08 == 0x87) {
                v5->mUnk_10 = func_020416dc_inline2(v5->mUnk_10, v3);
            }
        } else {
            v4 = (*(struct Unk020416dcW *) data_0210e3a8).mUnk_28;
            v4->mUnk_10 = func_020416dc_inline3(v4->mUnk_10, v3);
            v3 = (func_020416dc_inline(v1->mUnk_48) + 1) * 0xc8;
            v5 = (*(struct Unk020416dcW *) data_0210e3a8).mUnk_00[v2];
            if (v5->mUnk_06 == 0xbe && v5->mUnk_08 == 0x87) {
                v5->mUnk_10 = func_020416dc_inline3(v3, v5->mUnk_10);
            }
        }
    }
    v1->mUnk_4c++;
    if (v1->mUnk_4c < 0x32) {
        return;
    }
    if (v1->mUnk_48 != 0) {
        v1->mUnk_48 += v1->mUnk_48 > 0 ? -1 : 1;
    }
    v1->mUnk_4c = 0;
}

void func_02041654(void) {
    struct Unk020327f8Z *v1;
    struct Unk02041654Y *v2;
    struct Unk02041654Y *v3;
    struct Unk02041654Y *v4;

    v1 = GetCurrentTask();
    v2 = ((struct Unk02041654Y **) data_0210e3a8)[v1->mStirFrames + 0xb];
    v2->mUnk_0c = v2->mUnk_0c + 0xc8;
    v3 = ((struct Unk02041654Y **) data_0210e3a8)[v1->mStirFrames + 0xb];
    v3->mUnk_0e = v3->mUnk_0e + 0xc8;
    v4 = ((struct Unk02041654Y **) data_0210e3a8)[v1->mStirFrames + 0xb];
    if (v4->mUnk_0c < 0x1000) {
        return;
    }
    v4->mUnk_0c = 0x1000;
    ((struct Unk02041654Y **) data_0210e3a8)[v1->mStirFrames + 0xb]->mUnk_0e = 0x1000;
    v1->mRemoveRequested = 1;
}

void func_02041620(void) {
    struct Unk02031a8cZ *v1;

    v1 = GetCurrentTask();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_02041548(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = GetCurrentTask();
    v2 = func_020197fc();
    data_0210e05c = &v2->mUnk_30;
    if (v2->mUnk_16 != 4) {
        v3 = v2->mUnk_14;
        if (v3 >= 2) {
            v3 = 1;
        }
        data_0210e058 = v3;
    } else {
        data_0210e058 = 0;
    }
    func_02041454();
    func_02041398();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(func_0206e77c, 5);
    AddTask(func_0206e494, 5);
    AddCommonTasks(1);
    func_0206df2c();
    func_020380f0(0);
    AddTask(func_02041190, 0x10);
    v1->mUnk_00 = func_02038100;
    v1->mUnk_14 = func_0204150c;
    SetDisplaysOn(1);
}

void func_0204150c(void) {
    s32 v1;

    DeleteAllTexts();
    FreeAllPictures();
    for (v1 = 0; v1 < 0x20; v1++) {
        ((s32 *) data_0210e0b4)[v1] = 0;
    }
    func_02041364();
}

s32 func_02041454(void) {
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
    *(volatile s32 *) 0x4000018 = 0x28;
    LoadPaletteRange(0, 1, 5, 8, (void *) ((s32) data_020b7fd4));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02041398(void) {
    struct PictureFileNames b0[6] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG039_sp10.NCBR", "data/tonaki/obj/MG039_sp10.NCER", 0,
          "data/tonaki/obj/MG039_sp10.NCLR", 0, 0, 512}},
        {{0, 0, "data/tonaki/obj/MG039_sp00.NCBR", "data/tonaki/obj/MG039_sp00.NCER", "data/tonaki/obj/MG039_sp00.NANR",
          "data/tonaki/obj/MG039_sp00.NCLR", 0, 0, 512}},
        {{0, 0, "data/tonaki/obj/MG039_sp01.NCBR", "data/tonaki/obj/MG039_sp01.NCER", "data/tonaki/obj/MG039_sp01.NANR",
          "data/tonaki/obj/MG039_sp01.NCLR", 0, 0, 512}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    func_020379c8(&b0[1], 0x18, data_0210e058 + 0xa);
    LoadPictureFiles(&b0[0], &data_0210e134);
    LoadPictureFiles(&b0[1], &data_0210e19c);
    LoadPictureFiles(&b0[2], &data_0210e204);
    LoadPictureFiles(&b0[3], &data_0210e26c);
    LoadPictureFiles(&b0[4], &data_0210e2d4);
    LoadPictureFiles(&b0[5], &data_0210e33c);
    func_020383bc(0);
    LoadFontPalette(3);
}

void func_02041364(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_0210e134;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 6);
}

static inline u16 func_02041190_inline(u16 a0) {
    struct Unk021139dc *v1;

    v1 = func_0206eab8();
    v1->mUnk_00 = v1->mUnk_04 * v1->mUnk_00 + v1->mUnk_08;
    if (a0 == 0) {
        return v1->mUnk_00 >> 0x10;
    }
    return ((v1->mUnk_00 >> 0x10) * a0) >> 0x10;
}

void func_02041190(void) {
    struct Unk02041190Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = GetCurrentTask();
    func_020197fc();
    data_0210e05c->mUnk_01 = 3;
    v1->mUnk_38 = 3;
    if (data_0210e058 == 0) {
        v3 = (s16) (v1->mUnk_38 + func_02041190_inline(0xa - v1->mUnk_38));
    } else {
        v3 = (s16) (v1->mUnk_38 + func_02041190_inline(5 - v1->mUnk_38));
    }
    do {
        v4 = 0;
        for (v2 = 0; v2 < 5; v2++) {
            if (v2 >= v1->mUnk_38) {
                v1->mUnk_2a[v2] = 0;
            } else {
                v1->mUnk_2a[v2] = func_02041190_inline(8) + 1;
            }
            v4 += v1->mUnk_2a[v2];
        }
    } while (v4 != v3);
    for (v2 = 0; v2 < 0xa; v2++) {
        data_0210e060[v2] = 0;
    }
    func_02041094();
    func_02040d64();
    func_02037fd8(&data_0210e33c);
    v1->mUnk_00 = func_020410b4;
}

void func_020410b4(void) {
    struct Unk02041190Z *v1 = GetCurrentTask();
    struct Unk02040c0cZ *v2;
    s32 v3;
    char *b0[5] = {"%n #for Mama", "%n #for Mama", "%n #for Mama", "%n #for Mama", "%n #for Mama"};

    func_020537c4(data_0210e074, 0x20, 0x20);
    func_020537ac(data_0210e074, b0[GetLanguage()]);
    if (IsIntroPlaying() != 0) {
        return;
    }
    PlaySoundEffect(0x26);
    InsertNumber((char *) data_0210e074, v1->mUnk_2a[0]);
    func_02037f5c(data_0210e074);
    v2 = (struct Unk02040c0cZ *) AddTask(func_02040c0c, 0x15);
    v2->mUnk_1c = &v1->mUnk_24;
    v2->mUnk_20 = 0;
    v2->mUnk_2c = v1->mUnk_38;
    for (v3 = 0; v3 < 5; v3++) {
        v2->mUnk_22[v3] = v1->mUnk_2a[v3];
    }
    v1->mUnk_00 = func_020408f4;
}

s32 func_02041094(void) {
    GetCurrentTask();
    return func_02019b4c(&data_0210e33c);
}

void func_02040d64(void) {
    struct Unk0210bc6c *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;
    struct Unk0210bc6c *v6;
    s32 v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    struct Unk0210bc6c *v10;

    v1 = CreatePicture(1, &data_0210e134, 2, -1, 0);
    (*(struct Unk02040d64Z *) data_0210e0b4).mUnk_48 = v1;
    PlacePicture(v1, 0x59, 0x47, 0x1f);
    v2 = CreatePicture(1, &data_0210e134, 5, -1, 0);
    (*(struct Unk02040d64Z *) data_0210e0b4).mUnk_7c = v2;
    PlacePicture(v2, 0x59, 0x47, 0x1e);
    v3 = CreatePicture(1, &data_0210e134, -1, 8, 0x10);
    (*(struct Unk02040d64Z *) data_0210e0b4).mUnk_4c = v3;
    PlacePicture(v3, 0x4c, 0x77, 2);
    v4 = CreatePicture(1, &data_0210e134, -1, 8, 0);
    (*(struct Unk02040d64Z *) data_0210e0b4).mUnk_50 = v4;
    PlacePicture(v4, 0x66, 0x77, 2);
    v5 = CreatePicture(1, &data_0210e134, -1, 0xb, 0x10);
    (*(struct Unk02040d64Z *) data_0210e0b4).mUnk_54 = v5;
    PlacePicture(v5, 0x38, 0x63, 0x20);
    v6 = CreatePicture(1, &data_0210e134, -1, 0xb, 0);
    (*(struct Unk02040d64Z *) data_0210e0b4).mUnk_58 = v6;
    PlacePicture(v6, 0x7a, 0x63, 0x20);
    for (v7 = 0; v7 < data_020b7b40[data_0210e058]; v7++) {
        (*(struct Unk02040d64Z *) data_0210e0b4).mUnk_00[v7 + 1] = CreatePicture(1, &data_0210e19c, 0, -1, 0);
        if (data_0210e058 == 0) {
            PlacePicture((*(struct Unk02040d64Z *) data_0210e0b4).mUnk_00[v7 + 1],
                         (s16) (0xe1 + v7 / 5 * 0x10 - v7 % 5 * 2), (s16) (0x84 - v7 % 5 * 0x10), 1);
        } else {
            PlacePicture((*(struct Unk02040d64Z *) data_0210e0b4).mUnk_00[v7 + 1], (s16) (0xeb - v7 % 5 * 2),
                         (s16) (0x84 - v7 % 5 * 0x10), 1);
        }
    }
    func_02037748(data_0210e0b4, data_020b7b40[data_0210e058], 1, 5);
    v8 = CreatePicture(1, &data_0210e204, 0x12, -1, 0);
    (*(struct Unk02040d64Z *) data_0210e0b4).mUnk_68 = v8;
    PlacePicture(v8, 0xc8, 1, 5);
    v9 = CreatePicture(1, &data_0210e204, 0x13, -1, 0);
    (*(struct Unk02040d64Z *) data_0210e0b4).mUnk_6c = v9;
    PlacePicture(v9, 0x14, 0xaa, 5);
    v10 = CreatePicture(1, &data_0210e26c, 0, -1, 0);
    (*(struct Unk02040d64Z *) data_0210e0b4).mUnk_70 = v10;
    PlacePicture(v10, 0xe6, 0x63, 0x28);
}
