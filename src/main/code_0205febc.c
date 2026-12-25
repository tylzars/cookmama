#include "main/code_0205febc.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020590d4.h"
#include "main/code_0205e5cc.h"
#include "main/code_0205f254.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void (*data_021123f4)();
struct PictureFiles data_021123f8;

s32 data_020bce10[5] = {0x32, 0x28, 0x1e, 0x14, 0xf};
struct PictureFiles data_0211238c;

void func_020609a8(void) {
    struct Unk02060778X *v1;
    struct Unk021139dc *v2;
    s32 v3;
    s32 v4;

    v1 = GetCurrentTask();
    v1->mUnk_1c = CreatePicture(1, &data_021123f8, 0, 0, 2);
    v2 = func_0206eab8();
    v2->mUnk_00 = v2->mUnk_04 * v2->mUnk_00 + v2->mUnk_08;
    v1->mUnk_24 = (u16) ((u32) ((v2->mUnk_00 >> 0x10) * 0x8000) >> 0x10) * 2;
    v3 = -data_0207c53c[v1->mUnk_24 >> 4].mUnk_00[0] * 0x28;
    v1->mUnk_1c->mX = v3 / 0x1000 + 0x80;
    v4 = data_0207c53c->mUnk_00[(v1->mUnk_24 >> 4) * 2 + 1] * 0x28;
    v1->mUnk_1c->mY = v4 / 0x1000 + 0x60;
    v1->mUnk_1c->mPriority = 6;
    v1->mUnk_1c->mAngle = v1->mUnk_24;
    SetPictureAnimSpeed(v1->mUnk_1c, 0x400);
    v1->mUnk_00 = func_020608a4;
}

void func_020608a4(void) {
    struct Unk02060778X *v1;
    s32 v2;
    s32 v4;
    s32 v5;
    s32 v6;

    v1 = GetCurrentTask();
    v1->mUnk_30++;
    v2 = v1->mUnk_30;
    if (v2 <= 0x3c) {
        v4 = v2 * 0x12 / 0x3c + 0x28;
        v5 = v4 * -data_0207c53c[v1->mUnk_24 >> 4].mUnk_00[0];
        v1->mUnk_1c->mX = v5 / 0x1000 + 0x80;
        v6 = v4 * data_0207c53c->mUnk_00[(v1->mUnk_24 >> 4) * 2 + 1];
        v1->mUnk_1c->mY = v6 / 0x1000 + 0x60;
        return;
    }
    v1->mUnk_20->mUnk_2c++;
    SetPictureAnim(v1->mUnk_1c, 1);
    SetPictureAnimSpeed(v1->mUnk_1c, 0x400);
    v1->mUnk_24 = 0;
    v1->mUnk_30 = v1->mUnk_24;
    v1->mUnk_00 = func_02060778;
}

void func_02060778(void) {
    struct Unk02060778X *v1;
    struct Unk0211399c *v2;
    struct Unk0210bc6c *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    struct Unk02060390Z *v9;
    struct Unk02060390Z *v10;

    v1 = GetCurrentTask();
    v2 = func_0206e770();
    if (v1->mUnk_20->mUnk_28 == 0) {
        v1->mUnk_2c = 0;
        v1->mUnk_24 = 0;
        return;
    }
    v3 = v1->mUnk_1c;
    v4 = v3->mX - v2->mUnk_00;
    v5 = v3->mY - v2->mUnk_02;
    if (v4 * v4 + v5 * v5 > 0x10) {
        v6 = FX_Atan2Idx(v5, v4);
        if (v1->mUnk_2c == 0) {
            v1->mUnk_2c = 1;
        } else {
            v7 = v6 - v1->mUnk_28;
            if (v7 > 0x8000) {
                v1->mUnk_24 = v1->mUnk_24 + (v7 - 0x10000);
            } else if (v7 < -0x8000) {
                v1->mUnk_24 = v1->mUnk_24 + (v7 + 0x10000);
            } else {
                v1->mUnk_24 = v1->mUnk_24 + v7;
            }
        }
        v8 = v1->mUnk_24;
        if (v8 < 0) {
            v8 = -v8;
        }
        if (v8 > 0xe000) {
            PlaySoundEffect(0x6d);
            v9 = v1->mUnk_20;
            v9->mUnk_2c = v9->mUnk_2c - 1;
            v10 = v1->mUnk_20;
            v10->mUnk_30 = v10->mUnk_30 + 1;
            v1->mUnk_00 = func_0206070c;
        }
        v1->mUnk_28 = v6;
        return;
    }
    v1->mUnk_2c = 0;
    v1->mUnk_24 = 0;
}

void func_0206070c(void) {
    struct Unk02060778X *v1;
    s32 v2;
    s32 v3;

    v1 = GetCurrentTask();
    v1->mUnk_30 = v1->mUnk_30 + 1;
    v2 = v1->mUnk_30;
    if (v2 <= 0x1e) {
        v3 = v2 * 0x1f;
        v1->mUnk_1c->mAlpha = 0x1f - v3 / 0x1e;
        return;
    }
    FreePictureAndClearPointer(&v1->mUnk_1c);
    v1->mUnk_10 = 1;
}

void func_020606c8(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    func_02038384(1);
    PlaySoundEffect(0x2d);
    func_0206dd48(0x80, 0x60);
    *v1 = func_02060390;
}

void func_02060390(void) {
    struct Unk02060390Z *v1;
    s32 v3;
    struct Unk021139ac *v4;
    struct Unk0211399c *v5;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v17;
    s32 v13;
    s32 v11;
    s32 v12;
    s32 v23;
    s32 v24;
    s32 v16;
    s32 v15;
    s32 v22;
    s32 v14;
    s32 v19;
    s32 v20;
    s32 *v21;

    v1 = GetCurrentTask();
    v3 = 0;
    v1->mUnk_20->mAngle += 0x24;
    if (v1->mUnk_28 == 0) {
        v4 = func_0206e764();
        if (func_0206e764()->mUnk_04 == 1) {
            func_0206dc78(6);
            FreePicturesWithFlags(0x1000);
            v1->mUnk_24 = v4->mUnk_00;
            v1->mUnk_26 = v4->mUnk_02;
            func_02060260();
            v1->mUnk_3c = 1;
            v1->mUnk_38 = 0;
            v1->mUnk_28++;
            PlaySoundEffect(0x1c);
        } else if (v1->mUnk_3c != 0) {
            v1->mUnk_38++;
            if (v1->mUnk_38 > 0x3c) {
                FreePicturesWithFlags(0x1000);
                v1->mUnk_3c = 0;
                v1->mUnk_38 = 0;
            }
        }
    } else {
        v5 = func_0206e770();
        if (v5->mUnk_04 == 1) {
            v7 = v5->mUnk_02;
            v8 = v1->mUnk_26;
            if (v8 < v7 + 2 && v8 > v7 - 2) {
                v9 = v5->mUnk_00;
                v10 = v1->mUnk_24;
                if (v10 >= v9 + 2 || v10 <= v9 - 2) {
                    goto l76;
                }
            } else {
            l76:;
                v11 = v7 - v8;
                v12 = v5->mUnk_00 - v1->mUnk_24;
                v13 = v12 * v12 + v11 * v11;
                v14 = FX_Atan2Idx(v11, v12);
                v15 = v1->mUnk_24;
                v22 = v1->mUnk_26;
                v17 = 0;
                if (v13 > 0) {
                    v16 = v14 >> 4 << 1;
                    v23 = data_0207c53c->mUnk_00[v16 + 1];
                    v24 = data_0207c53c->mUnk_00[v16];
                    v21 = &v1->mUnk_3c;
                    do {
                        v19 = (s32) (u32) v17 * v23;
                        v20 = (s32) (u32) v17 * v24;
                        v1->mUnk_24 = v15 + v19 / 0x1000;
                        v1->mUnk_26 = v22 + v20 / 0x1000;
                        func_02060260();
                        (*v21)++;
                        if (v1->mUnk_3c > 0x80) {
                            v1->mUnk_28 = 0;
                            break;
                        }
                        v17 += 2;
                    } while (v13 > v17 * v17);
                }
                v1->mUnk_24 = v5->mUnk_00;
                v1->mUnk_26 = v5->mUnk_02;
            }
        } else {
            v1->mUnk_28 = 0;
        }
        if (v1->mUnk_28 == 0) {
            StopSound(0x1c);
        }
    }
    if (v1->mUnk_2c < 0xa && func_0203834c() < 0x654) {
        v1->mUnk_34++;
        if (func_020197fc()->mUnk_16 == 4) {
            if (v1->mUnk_34 == data_020bce10[func_020197fc()->mUnk_30.mUnk_00]) {
                v3 = 1;
            }
        } else if (v1->mUnk_34 == 0x3c) {
            v3 = 1;
        }
        if (v3 == 1) {
            v1->mUnk_34 = 0;
            ((struct Unk02060778X *) AddTask(func_020609a8, 0x11))->mUnk_20 = v1;
        }
    }
    if (func_02038374() != 2 && v1->mUnk_2c < 0xa) {
        return;
    }
    FreePicturesWithFlags(0x1000);
    v1->mUnk_34 = 0;
    if (v1->mUnk_2c >= 0xa) {
        PlaySoundEffect(0x2f);
        SetPictureAnim(v1->mUnk_1c, 2);
        v1->mUnk_1c->mPriority = 2;
    }
    func_02038384(0);
    StopSound(0x1c);
    v1->mUnk_00 = func_020602a8;
}

void func_020602a8(void) {
    struct Unk02060390Z *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = GetCurrentTask();
    v2 = func_020197fc();
    if (v1->mUnk_34 == 0) {
        if (v2->mUnk_16 == 4) {
            if (v1->mUnk_2c == 0) {
                if (v2->mUnk_30.mUnk_00 == v2->mUnk_30.mUnk_01 - 1) {
                    v2->mUnk_30.mUnk_04 = 2;
                }
                func_02019818(0);
            } else {
                v2->mUnk_30.mUnk_04 = 1;
                func_02019818(2);
            }
        } else {
            v3 = v1->mUnk_2c;
            if (v3 >= 0xa) {
                func_02019818(2);
            } else if (v3 == 0) {
                func_02019818(0);
            } else if (v3 <= 3) {
                func_02019818(1);
            } else {
                func_02019818(2);
            }
        }
    }
    v1->mUnk_34 = v1->mUnk_34 + 1;
    if (func_02019808() == 3) {
        data_021123f4 = func_02019c34;
        v1->mUnk_10 = 1;
    }
}

void func_02060260(void) {
    struct Unk02060390Z *v1;
    struct Unk0210bc6c *v2;

    v1 = GetCurrentTask();
    v2 = CreatePicture(1, &data_021123f8, 0, -1, 0x1000);
    v2->mX = v1->mUnk_24;
    v2->mY = v1->mUnk_26;
}

void func_02060194(void) {
    struct Unk0202f834Z *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = GetCurrentTask();
    v2 = func_020197fc();
    data_02112250 = 0;
    if (v2->mUnk_16 == 4) {
        v2->mUnk_30.mUnk_01 = 0x28;
        data_0211224c = 0;
    } else {
        v3 = v2->mUnk_14;
        data_0211224c = v3;
        if (v3 >= 2) {
            data_0211224c = 0;
        }
    }
    func_020600b4();
    func_0205fffc();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(func_0206e77c, 5);
    AddTask(func_0206e494, 5);
    AddCommonTasks(1);
    AddTask(func_0205febc, 0x10);
    v1->mUpdateCallback = func_02060158;
    v1->mExitCallback = func_0206013c;
    SetDisplaysOn(1);
}

void func_02060158(void) {
    struct Unk0202f834Z *v1;
    void (*v2)();

    v1 = GetCurrentTask();
    v2 = data_02112250;
    if (v2 != 0) {
        v1->mNextSceneFunc = v2;
        v1->mUpdateCallback = FadeOutToNextScene;
        data_02112250 = 0;
    }
}

void func_0206013c(void) {
    DeleteAllTexts();
    FreeAllPictures();
    func_0205ffc8();
}

s32 func_020600b4(void) {
    s32 v1;
    struct BackgroundFileNames b4 = {
        {3, "data/yama/bg/MG_bg30_b00.NCGR", "data/yama/bg/MG_bg30_b00.NCLR", "data/yama/bg/MG_bg30_b00.NSCR"},
        0,
        0,
        1,
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    func_02038554();
    LoadBackground(&b4, 0);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0xc, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_0205fffc(void) {
    struct PictureFileNames b0[3] = {
        {{0, 0, "data/yama/sp/MG030_sp00.NCBR", "data/yama/sp/MG030_sp00.NCER", "data/yama/sp/MG030_sp00.NANR",
          "data/yama/sp/MG030_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG030_sp01.NCBR", "data/yama/sp/MG030_sp01.NCER", "data/yama/sp/MG030_sp01.NANR",
          "data/yama/sp/MG030_sp01.NCLR"}},
        {{0, 0, "data/yama/sp/MG030_sp10.NCBR", "data/yama/sp/MG030_sp10.NCER", 0, "data/yama/sp/MG030_sp10.NCLR"}},
    };

    b0[2].mSource.mNcbrName[0x16] = data_0211224c + 0x30;
    b0[2].mSource.mCellsName[0x16] = data_0211224c + 0x30;
    b0[2].mSource.mPaletteName[0x16] = data_0211224c + 0x30;
    LoadPictureFiles(&b0[0], &data_02112254);
    LoadPictureFiles(&b0[1], &data_021122bc);
    LoadPictureFiles(&b0[2], &data_02112324);
    func_020383bc(0);
    func_0206ea34(2, &data_0211238c);
}

void func_0205ffc8(void) {
    s32 v2;
    struct PictureFiles *v1;

    v1 = &data_02112254;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_0205febc(void) {
    struct Unk0205febcZ *v1;
    s32 v2;
    struct Unk021139dc *v3;

    v1 = GetCurrentTask();
    func_02019b4c(&data_0211238c);
    AddTask(func_02038288, 0x15);
    if (func_020197fc()->mUnk_16 == 4) {
        func_02038394(0xe10);
    } else {
        func_02038394(0x960);
    }
    if (data_0211224c == 1) {
        v1->mUnk_40 = 0xa;
    } else {
        v1->mUnk_40 = 0x14;
    }
    func_0206d550(0x1e, v1->mUnk_40);
    func_0205fde8();
    for (v2 = 0; v2 < 4; v2++) {
        v3 = func_0206eab8();
        v3->mUnk_00 = v3->mUnk_04 * v3->mUnk_00 + v3->mUnk_08;
        v1->mUnk_1c[v2] = (u16) ((u32) ((v3->mUnk_00 >> 0x10) * 0x12c) >> 0x10);
    }
    v1->mUnk_44 = 0;
    for (v2 = 1; v2 < 4; v2++) {
        if (v1->mUnk_1c[v1->mUnk_44] < v1->mUnk_1c[v2]) {
            v1->mUnk_44 = v2;
        }
    }
    v1->mUnk_00 = func_0205f21c;
}
