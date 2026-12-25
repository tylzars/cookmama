#include "main/code_02045f20.h"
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
#include "main/code_02043afc.h"
#include "main/code_020447a8.h"
#include "main/code_02045404.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct PictureFiles data_0210f03c;
struct Unk020468ccT data_0210f174;

s16 data_020b8c10[8] = {0xc, 0x1a, 0x29, 0x35, 0x3c, 0x43, 0x45, 0};
struct PictureFiles data_0210efd4;
struct PictureFiles data_0210f0a4;
struct PictureFiles data_0210f10c;

void func_020468cc(void) {
    struct Unk020468ccZ *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;

    v1 = GetCurrentTask();
    func_0206e770();
    if (func_02038374() == 2) {
        func_0204684c();
        return;
    }
    if ((v1->mUnk_20 & 1) == 0) {
        if (func_0203781c(data_0210f174.mUnk_3c, 0x10, 0x10) == 0) {
            return;
        }
        if (v1->mUnk_1c < 0xd2) {
            PlaySoundEffect(0x40);
        } else {
            PlaySoundEffect(0x41);
        }
        SetPictureCell(data_0210f174.mUnk_3c, 0x10);
        v2 = v1->mUnk_26;
        v3 = v2 == 0 ? 0 : data_020b8c10[v2 - 1];
        v4 = 0xa0 - v3;
        PlacePicture(data_0210f174.mUnk_28, 0x70, (s16) v4, 9);
        PlacePicture(data_0210f174.mUnk_2c, 0x70, (s16) v4, 4);
        if (v1->mUnk_1c >= 0xd2) {
            PlacePicture(data_0210f174.mUnk_30, 0x70, 0x54, 7);
        }
        data_0210f174.mUnk_38->mX = -0x32;
        v1->mUnk_20 = v1->mUnk_20 | 1;
        return;
    }
    v1->mUnk_1c = v1->mUnk_1c + 1;
    v5 = v1->mUnk_1c;
    if (v5 % 0x1e == 0 && v5 <= 0xd2) {
        data_0210f174.mUnk_00[v1->mUnk_26 + 3]->mAlpha = 0x10;
        v1->mUnk_26 = v1->mUnk_26 + 1;
        v6 = 0x65 - data_020b8c10[v1->mUnk_26 - 1] << 0xc;
        data_0210f174.mUnk_28->mScaleY = v6 / 0x65;
        PlacePicture(data_0210f174.mUnk_28, 0x70, (s16) (0xa0 - data_020b8c10[v1->mUnk_26 - 1]), 4);
        PlacePicture(data_0210f174.mUnk_2c, 0x70, (s16) (0xa0 - data_020b8c10[v1->mUnk_26 - 1]), 4);
        if (v1->mUnk_1c >= 0xd2) {
            StopSound(0x40);
            PlaySoundEffect(0x41);
            PlacePicture(data_0210f174.mUnk_30, 0x70, 0x54, 7);
        }
    }
    if (func_0203781c(data_0210f174.mUnk_3c, 0x10, 0x10) == 0) {
        return;
    }
    if (v1->mUnk_1c < 0xd2) {
        StopSound(0x40);
    } else {
        StopSound(0x41);
    }
    data_0210f174.mUnk_28->mX = -0x32;
    SetPictureCell(data_0210f174.mUnk_3c, 0xf);
    data_0210f174.mUnk_2c->mX = -0x64;
    data_0210f174.mUnk_30->mX = -0x64;
    PlacePicture(data_0210f174.mUnk_38, 0x62, 0x19, 6);
    v1->mUnk_20 = v1->mUnk_20 & 0xfffe;
}

void func_0204684c(void) {
    struct Unk0204684cZ *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_26;
    if (v2 >= 7) {
        v3 = 2;
    } else {
        v4 = v1->mUnk_24;
        v3 = v2 <= v4 - 4 || v4 + 4 <= v2 ? 2 : v2 <= v4 - 1 || v4 + 1 <= v2;
    }
    func_0203773c(v3);
    func_02038384(0);
    v1->mUnk_00 = func_02046818;
}

void func_02046818(void) {
    struct Unk02031a8cZ *v1;

    v1 = GetCurrentTask();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_02046750(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;
    s32 v3;
    s32 v4;

    v1 = GetCurrentTask();
    v2 = func_020197fc();
    for (v3 = 0; v3 < 0x1d; v3++) {
        data_0210ef60.mUnk_00[v3] = 0;
    }
    v4 = v2->mUnk_14;
    if (v4 >= 9) {
        v4 = 8;
    }
    data_0210ef28 = v4;
    func_02046654();
    func_020465b8();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(func_0206e77c, 5);
    AddTask(func_0206e494, 5);
    AddCommonTasks(1);
    func_020380f0(0);
    AddTask(func_0204654c, 0x10);
    v1->mUnk_00 = func_02038100;
    v1->mUnk_14 = func_020466c0;
    SetDisplaysOn(1);
}

void func_020466c0(void) {
    s32 v3;
    struct PictureFiles *v4;
    s32 v5;
    struct Unk020d3328 *v1;
    struct PictureFiles *v2;

    v1 = func_020197fc();
    DeleteAllTexts();
    if (v1->mUnk_16 == 1) {
        FreePicturesOfKind(4);
        FreePicturesWithoutFlags(0x2000);
        v2 = &data_0210efd4;
        v3 = 0;
        do {
            if (v3 != 1) {
                ReleasePictureFiles(v2);
            }
            v3++;
            v2++;
        } while (v3 < 4);
        v1->mUnk_17c = func_020453e0;
        return;
    }
    FreeAllPictures();
    v4 = &data_0210efd4;
    v5 = 0;
    do {
        ReleasePictureFiles(v4);
        v5++;
        v4++;
    } while (v5 < 4);
}

s32 func_02046654(void) {
    s32 v1;
    struct BackgroundFileNames b0[1] = {
        {{3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
         0,
         0,
         1},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&b0[0], 0);
    func_02038554();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_020465b8(void) {
    struct PictureFileNames b0[4] = {
        {{0, 0, "data/com/obj/MG_b_ksp02.NCBR", "data/com/obj/MG_b_ksp02.NCER", 0, "data/com/obj/MG_b_ksp02.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG056_sp10*.NCBR", "data/tonaki/obj/MG056_sp10.NCER",
          "data/tonaki/obj/MG056_sp10.NANR", "data/tonaki/obj/MG056_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    func_020379c8(&b0[1], 0x18, data_0210ef28 + 0xa);
    LoadPictureFiles(&b0[0], &data_0210efd4);
    LoadPictureFiles(&b0[1], &data_0210f03c);
    LoadPictureFiles(&b0[2], &data_0210f0a4);
    LoadPictureFiles(&b0[3], &data_0210f10c);
    func_020383bc(0);
    LoadFontPalette(3);
}

void func_0204654c(void) {
    struct Unk0204654cY *v1;
    s32 v2;

    v1 = GetCurrentTask();
    v1->mUnk_24 = 0;
    v1->mUnk_28 = 0;
    v1->mUnk_2c = 0;
    v1->mUnk_30 = 0;
    v1->mUnk_32 = 0;
    func_0204642c();
    func_0204624c();
    for (v2 = 0; v2 < 0x14; v2++) {
        data_0210ef38[v2] = -1;
        v1->mUnk_38[v2] = 0;
    }
    *(void (**)()) v1 = func_02046440;
}

void func_02046440(void) {
    s32 v2;
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    for (v2 = 0; v2 < 6; v2++) {
        func_0206d8e0(v2, &data_0210f03c, 0xf0 - (v2 / 6 << 5), 0xb0 - (v2 % 6 << 5), v2 + 3);
    }
    func_0206d8e0(7, &data_0210f03c, 0xd0, 0x10, 0);
    if (data_020b8bec[data_0210ef28] == 1) {
        func_0206d8e0(6, &data_0210f03c, 0xd0, 0x30, 9);
    }
    func_0206d8e0(8, &data_0210f03c, 0x10, 0x10, 0xa);
    *v1 = func_02045f20;
}

s32 func_0204642c(void) {
    return func_02019b4c(&data_0210f10c);
}

void func_0204624c(void) {
    struct Unk0210bc6c *v1;
    struct Unk0210bc6c *v2;
    s32 v3;
    struct Unk0210bc6c *v7;
    void *v8;

    GetCurrentTask();
    v1 = CreatePicture(1, &data_0210efd4, 0, -1, 0x1000);
    data_0210ef60.mUnk_68 = v1;
    PlacePicture(v1, 0x80, 0x60, 0x32);
    v2 = CreatePicture(1, &data_0210f03c, 0xb, -1, 0x2000);
    data_0210ef60.mUnk_50 = v2;
    PlacePicture(v2, -0x64, 0xb0, 0x30);
    for (v3 = 0; v3 < 0x14; v3++) {
        data_0210ef60.mUnk_00[v3] = CreatePicture(1, &data_0210f03c, 0xe, -1, 0x2000);
        PlacePicture(data_0210ef60.mUnk_00[v3], -0x64, 0xb0, 0x30);
    }
    if (data_020b8bec[data_0210ef28] == 1) {
        for (v3 = 0; v3 < 5; v3++) {
            data_0210ef60.mUnk_00[v3 + 0x15] = CreatePicture(1, &data_0210f03c, 0x14, -1, 0x2000);
            PlacePicture(data_0210ef60.mUnk_00[v3 + 0x15], -0x64, 0xb0, 0x30);
        }
    }
    v7 = CreatePicture(1, &data_0210f03c, 0x15, -1, 0x1000);
    data_0210ef60.mUnk_6c = v7;
    PlacePicture(v7, 0x1e, 0xa0, 0x30);
    v8 = CreatePicture(1, &data_0210f03c, 0x17, -1, 0);
    data_0210ef60.mUnk_70 = v8;
    PlacePicture(v8, 0x80, 0x83, 2);
}

void func_02045f20(void) {
    struct Unk02045f20Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;

    v1 = GetCurrentTask();
    func_0206e770();
    func_0206e764();
    if (IsPicturePressed(data_0210ef60.mUnk_6c, 0) != 0) {
        PlaySoundEffect(1);
        SetPictureCell(data_0210ef60.mUnk_6c, 0x16);
        v2 = (v1->mUnk_24 & 1) != 0 ? 0 : 2;
        func_0203773c(v2);
        v1->mUnk_00 = func_02045644;
        return;
    }
    v3 = v1->mUnk_28;
    if (v3 > 0) {
        v1->mUnk_28 = v3 - 1;
    }
    v4 = v1->mUnk_2c;
    if (v4 > 0) {
        v1->mUnk_2c = v4 - 1;
    }
    if (v1->mUnk_2c == 1) {
        if ((v1->mUnk_24 & 0x20) != 0) {
            func_0206d8e0(8, &data_0210f03c, 0x10, 0x10, 0x18);
        } else {
            func_0206d8e0(8, &data_0210f03c, 0x10, 0x10, 0xa);
        }
    }
    v5 = func_0206d7c8();
    if (v5 == 8 && v1->mUnk_2c == 0) {
        v6 = v1->mUnk_24;
        if ((v6 & 0x20) == 0) {
            if (v1->mUnk_32 + v1->mUnk_30 <= 0 && (v6 & 1) == 0) {
                PlaySoundEffect(4);
            } else {
                func_0206d788(8);
                v1->mUnk_2c = 0x24;
                v1->mUnk_28 = 0x23;
                PlaySoundEffect(0x15);
                data_0210ef60.mUnk_70->mY = 0x60;
                v1->mUnk_24 = v1->mUnk_24 | 0x20;
                if ((v1->mUnk_24 & 1) == 0) {
                    func_0206d788(7);
                }
                if ((v1->mUnk_24 & 2) == 0) {
                    for (v8 = 0; v8 < 6; v8++) {
                        func_0206d788(v8);
                    }
                }
                if (v1->mUnk_32 < 5 && data_020b8bec[data_0210ef28] == 1) {
                    func_0206d788(6);
                }
            }
        } else if (v1->mUnk_28 == 0) {
            func_0206d788(8);
            data_0210ef60.mUnk_70->mY = 0x83;
            PlaySoundEffect(0x15);
            v1->mUnk_2c = 0x24;
            v1->mUnk_24 = v1->mUnk_24 & 0xffdf;
            if ((v1->mUnk_24 & 2) == 0) {
                for (v7 = 0; v7 < 6; v7++) {
                    func_0206d8e0(v7, &data_0210f03c, 0xf0 - (v7 / 6 << 5), 0xb0 - (v7 % 6 << 5), v7 + 3);
                }
            }
            if ((v1->mUnk_24 & 1) == 0) {
                func_0206d8e0(7, &data_0210f03c, 0xd0, 0x10, 0);
            }
            if (v1->mUnk_32 < 5 && data_020b8bec[data_0210ef28] == 1) {
                func_0206d8e0(6, &data_0210f03c, 0xd0, 0x30, 9);
            }
        }
    }
    if ((v1->mUnk_24 & 0x20) == 0) {
        func_02045a80(v5);
        return;
    }
    func_02045844();
}
