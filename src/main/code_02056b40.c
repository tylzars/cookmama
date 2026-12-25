#include "main/code_02056b40.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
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
#include "main/code_02037b8c.h"
#include "main/code_020552c0.h"
#include "main/code_02055e74.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

#pragma opt_strength_reduction off

struct PictureFiles data_0211169c;
struct PictureFiles data_02111704;
struct PictureFiles data_0211176c;
struct PictureFiles data_021117d4;
void (*data_0211183c)();
struct Unk02111840B *data_02111840;
struct PictureFiles data_02111844;

void func_02057754(void) {
    struct Unk02057280X *v1;
    s32 v2;
    s32 v3;

    v1 = GetCurrentTask();
    v2 = func_020197fc()->mUnk_14;
    switch (v2) {
        case 0:
            v3 = 2;
            break;
        case 1:
        case 2:
            v3 = 0x12;
            break;
        default:
            v3 = 0x1c;
            break;
    }
    v1->mUnk_1c = CreatePicture(1, &data_02111844, v3, -1, 0);
    v1->mUnk_1c->mPriority = 0xa;
    v1->mUnk_1c->mAlpha = 0;
    v1->mUnk_20 = CreatePicture(1, &data_02111844, 9, -1, 0);
    v1->mUnk_20->mX = 0x28;
    v1->mUnk_20->mY = 0xa8;
    v1->mUnk_20->mPriority = 0xb;
}

void func_02057724(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = func_02057280;
}

static inline void Unk02057280Frame(struct Unk02057280X *v1) {
    s32 base;

    if (v1->mUnk_2c % 30 == 0) {
        switch (func_020197fc()->mUnk_14) {
            case 0:
                base = 2;
                break;
            case 1:
            case 2:
                base = 0x12;
                break;
            default:
                base = 0x1c;
                break;
        }
        SetPictureCell(v1->mUnk_1c, base + v1->mUnk_2c / 30);
    }
}

void func_02057280(void) {
    struct Unk02057280X *v1;
    struct Unk0211399c *v2;
    s32 v3;

    v1 = GetCurrentTask();
    v2 = func_0206e770();
    v3 = 0;
    if (IsPicturePressed(v1->mUnk_20, v3) != 0) {
        PlaySoundEffect(1);
        SetPictureCell(v1->mUnk_20, 0xa);
        v3 = 1;
    } else if (v2->mUnk_04 == 1) {
        v1->mUnk_1c->mX = v2->mUnk_00;
        v1->mUnk_1c->mY = v2->mUnk_02;
        if (v1->mUnk_24 == 0) {
            v1->mUnk_1c->mAlpha = 0x1f;
            v1->mUnk_28 = v2->mUnk_00;
            v1->mUnk_2a = v2->mUnk_02;
            if (func_02057128(v1->mUnk_28, v1->mUnk_2a) == 0) {
                v1->mUnk_24 = 1;
                func_02056fac(v1->mUnk_28, v1->mUnk_2a);
                data_02111840[v1->mUnk_2c].mUnk_00 = v1->mUnk_28;
                data_02111840[v1->mUnk_2c].mUnk_02 = v1->mUnk_2a;
                v1->mUnk_2c++;
                Unk02057280Frame(v1);
                if (v1->mUnk_2c >= 0xb4) {
                    v3 = 1;
                }
                PlaySoundEffect(0x50);
                v1->mUnk_34 = 1;
            }
        } else {
            if (!(v1->mUnk_2a < v2->mUnk_02 + 4 && v1->mUnk_2a > v2->mUnk_02 - 4 && v1->mUnk_28 < v2->mUnk_00 + 4 &&
                  v1->mUnk_28 > v2->mUnk_00 - 4)) {
                s32 t;
                s32 v4 = v2->mUnk_02 - v1->mUnk_2a;
                s32 v5 = v2->mUnk_00 - v1->mUnk_28;
                s32 v6 = v5 * v5 + v4 * v4;
                s32 v7 = FX_Atan2Idx(v4, v5);
                u16 x;
                u16 y;

                t = 0;
                if (v6 > 0) {
                    s16 v8 = data_0207c53c->mUnk_00[(v7 >> 4) * 2 + 1];
                    s16 v9 = data_0207c53c->mUnk_00[(v7 >> 4) * 2];

                    do {
                        x = v1->mUnk_28 + t * v8 / 0x1000;
                        y = v1->mUnk_2a + t * v9 / 0x1000;
                        if (func_02057128(x, y) == 1) {
                            StopSound(0x50);
                            v1->mUnk_34 = 0;
                        } else {
                            if (v1->mUnk_34 == 0) {
                                PlaySoundEffect(0x50);
                                v1->mUnk_34 = 1;
                            }
                            func_02056fac(x, y);
                            data_02111840[v1->mUnk_2c].mUnk_00 = x;
                            data_02111840[v1->mUnk_2c].mUnk_02 = y;
                            v1->mUnk_2c++;
                            Unk02057280Frame(v1);
                            if (v1->mUnk_2c >= 0xb4) {
                                v3 = 1;
                                break;
                            }
                        }
                        t += 4;
                    } while (v6 > t * t);
                }
                v1->mUnk_28 = v2->mUnk_00;
                v1->mUnk_2a = v2->mUnk_02;
            } else {
                v1->mUnk_34++;
                if (v1->mUnk_34 > 0x10) {
                    StopSound(0x50);
                    v1->mUnk_34 = 0;
                }
            }
        }
    } else {
        StopSound(0x50);
        v1->mUnk_1c->mAlpha = 0;
        v1->mUnk_24 = 0;
    }
    if (func_02038374() != 2 && v3 != 1) {
        return;
    }
    if (v1->mUnk_2c >= 0xb4) {
        v1->mUnk_1c->mFlags |= 0x40;
        SetPictureAnim(v1->mUnk_1c, 0);
    }
    func_02038384(0);
    StopSound(0x50);
    v1->mUnk_00 = func_020570a8;
}

s32 func_02057128(s32 a0, s32 a1) {
    struct Unk02057280X *p;
    s32 x;
    s32 v1;
    s32 v2;
    s32 y;
    s32 v3;
    s32 v4;
    s32 v5;

    p = GetCurrentTask();
    {
        s32 i;
        for (i = 0; i < p->mUnk_2c; i++) {
            s32 v6 = 0;

            if (a0 >= data_02111840[i].mUnk_00 - 2 && a0 <= data_02111840[i].mUnk_00 + 2) {
                v6++;
            }
            if (a1 >= data_02111840[i].mUnk_02 - 2 && a1 <= data_02111840[i].mUnk_02 + 2) {
                v6++;
            }
            if (v6 == 2) {
                return 1;
            }
        }
    }
    v5 = func_020197fc()->mUnk_14;
    if (v5 == 3) {
        v1 = 0x4c;
        v2 = 0x24;
    } else {
        v1 = 0x5c;
        v2 = 0x2c;
    }
    v3 = a0 - 0x80;
    v4 = a1 - 0x75;
    x = v1 * data_0207c53c->mUnk_00[(FX_Atan2Idx(v4 * (v1 / v2), v3) >> 4) * 2 + 1] / 0x1000;
    v3 = a0 - 0x80;
    v4 = a1 - 0x75;
    y = v2 * data_0207c53c->mUnk_00[(FX_Atan2Idx(v4, v3) >> 4) * 2] / 0x1000;
    return v3 * v3 + v4 * v4 >= x * x + y * y;
}

void func_020570a8(void) {
    struct Unk02057280X *v1;

    v1 = GetCurrentTask();
    if (v1->mUnk_30 == 0) {
        if (v1->mUnk_2c != 0) {
            func_02019818(0);
        } else {
            func_02019818(2);
        }
        v1->mUnk_30 = v1->mUnk_30 + 1;
    }
    if (func_02019808() != 3) {
        return;
    }
    data_0211183c = func_02019c34;
    func_020197fc()->mUnk_17c = func_02056f88;
    v1->mUnk_10 = 1;
}

void func_02056fac(s32 a0, s32 a1) {
    s32 v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;

    v1 = func_020197fc()->mUnk_14;
    switch (v1) {
        case 0:
            v2 = 2;
            break;
        case 1:
        case 2:
            v2 = 4;
            break;
        default:
            v2 = 6;
            break;
    }
    v3 = CreatePicture(2, &data_02111844, 0, -1, 0x2000);
    v3->mX = a0 - 8;
    v3->mY = a1 - 8;
    v3->mPriority = 0x19;
    SetImagePictureRect(v3, 0x20, 0x40, 0x10, 0x10);
    v3->mQuad->mPaletteNumber = v2;
    v4 = CreatePicture(2, &data_02111844, 0, -1, 0x2000);
    v4->mX = a0 - 8;
    v4->mY = a1 - 8;
    v4->mPriority = 0x14;
    SetImagePictureRect(v4, 0x30, 0x40, 0x10, 0x10);
    v4->mQuad->mPaletteNumber = v2;
}

void func_02056f88(void) {
    FreePicturesWithFlags(0x2000);
    ReleasePictureFiles(&data_02111844);
}

void func_02056ee0(void) {
    struct Unk0202f834Z *v1;
    struct Unk020d3328 *v2;

    v1 = GetCurrentTask();
    v2 = func_020197fc();
    data_02111698 = 0;
    if (v2->mUnk_16 == 4) {
        v2->mUnk_30.mUnk_01 = 0xf;
    }
    func_02056e00();
    func_02056d48();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(func_0206e77c, 5);
    AddTask(func_0206e494, 5);
    AddCommonTasks(1);
    AddTask(func_02056c6c, 0x10);
    v1->mUpdateCallback = func_02056ea4;
    v1->mExitCallback = func_02056e88;
    SetDisplaysOn(1);
}

void func_02056ea4(void) {
    struct Unk0202f834Z *v1;
    void (*v2)();

    v1 = GetCurrentTask();
    v2 = data_02111698;
    if (v2 != 0) {
        v1->mNextSceneFunc = v2;
        v1->mUpdateCallback = FadeOutToNextScene;
        data_02111698 = 0;
    }
}

void func_02056e88(void) {
    DeleteAllTexts();
    FreeAllPictures();
    func_02056d14();
}

s32 func_02056e00(void) {
    s32 v1;
    struct BackgroundFileNames b4 = {
        {3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    func_02038554();
    LoadBackground(&b4, 0);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 9, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02056d48(void) {
    struct PictureFileNames b0[3] = {
        {{0, 0, "data/yama/sp/MG010_sp00.NCBR", "data/yama/sp/MG010_sp00.NCER", "data/yama/sp/MG010_sp00.NANR",
          "data/yama/sp/MG010_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG010_sp10.NCBR", "data/yama/sp/MG010_sp10.NCER", 0, "data/yama/sp/MG010_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_b_ksp01.NCBR", "data/com/obj/MG_b_ksp01.NCER", 0, "data/com/obj/MG_b_ksp01.NCLR"}},
    };
    s32 v3;
    s8 v5;

    v3 = func_020197fc()->mUnk_14;
    if (v3 >= 2) {
        v3 = 0;
    }
    v5 = v3 + 0x30;
    ((s8 *) b0[1].mSource.mNcbrName)[0x16] = v5;
    ((s8 *) b0[1].mSource.mCellsName)[0x16] = v5;
    ((s8 *) b0[1].mSource.mPaletteName)[0x16] = v5;
    LoadPictureFiles(&b0[0], &data_0211169c);
    LoadPictureFiles(&b0[1], &data_02111704);
    LoadPictureFiles(&b0[2], &data_0211176c);
    func_020383bc(0);
    func_0206df2c();
    func_0206ea34(2, &data_021117d4);
}

void func_02056d14(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_0211169c;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_02056c6c(void) {
    void (**v1)();
    s32 v2;
    struct Unk02056c6cZ *v3;

    v1 = GetCurrentTask();
    func_02019b4c(&data_021117d4);
    AddTask(func_02038288, 0x15);
    if (func_020197fc()->mUnk_16 == 4) {
        func_02038394(0xe10);
    } else {
        func_02038394(0x5dc);
    }
    func_0206d550(0xa, 5);
    func_02056b40();
    for (v2 = 1; v2 < 5; v2++) {
        v3 = (struct Unk02056c6cZ *) AddTask(func_0205632c, 0x11);
        v3->mUnk_24 = v1;
        v3->mUnk_28 = v2;
    }
    *v1 = func_02056afc;
}

void func_02056b40(void) {
    struct Unk02056b40Y *v1;

    v1 = GetCurrentTask();
    v1->mUnk_1c = CreatePicture(1, &data_0211169c, 2, -1, 0);
    v1->mUnk_1c->mX = 0x38;
    v1->mUnk_1c->mY = 0x78;
    v1->mUnk_1c->mPriority = 0xf;
    v1->mUnk_20 = CreatePicture(1, &data_0211169c, 3, -1, 0);
    v1->mUnk_20->mX = 0xc8;
    v1->mUnk_20->mY = 0x78;
    v1->mUnk_20->mPriority = 0xf;
    v1->mUnk_24 = CreatePicture(1, &data_02111704, 0, -1, 0);
    v1->mUnk_24->mX = 0xe0;
    v1->mUnk_24->mY = 0x60;
    v1->mUnk_24->mPriority = 0x14;
    v1->mUnk_28 = CreatePicture(1, &data_0211176c, 0, -1, 0);
    v1->mUnk_28->mX = 0x80;
    v1->mUnk_28->mY = 0x60;
    v1->mUnk_28->mPriority = 0x32;
}
