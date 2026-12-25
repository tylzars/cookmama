#include "main/code_0205b34c.h"
#include "code_020015b0.h"
#include "code_02003d08.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020517bc.h"
#include "main/code_020590d4.h"
#include "main/code_02059c34.h"
#include "main/code_0205a8b0.h"
#include "main/code_0205bfd4.h"
#include "main/code_0206c3d4.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk020d34c4 data_02111d5c;
struct Unk020d34c4 data_02111e98;

s32 data_020bc244[5] = {7, 0, 4, 0xa, 1};
struct Unk020bc3f8 data_020bc3f8[5] = {{0xb4, 0x19, {0}, 0, 0, 0x50, 0x50, 8, 1, 8, 0x66},
                                       {0xb4, 0xa, {0}, 0, 0, 0x50, 0x50, 4, 0, 0x10, 0x66},
                                       {0xf0, 0xc, {0}, 0, 0, 0x70, 0x20, 4, 0, 0x18, 0x62},
                                       {0x12c, 0xd, {0}, 0, 0, 0x98, 0x30, 4, 0, 0x20, 0x63},
                                       {0x168, 0x17, {0}, 0, 0, 0xcc, 0x30, 4, 1, 0x28, 0x63}};
struct Unk020bc3f8 data_020bc45c[19] = {
    {0x12c, 0xa, {0}, 0, 0, 0x50, 0x50, 4, 0, 0x10, 0x66},  {0x258, 0x17, {0}, 0, 0, 0xcc, 0x30, 4, 1, 0x28, 0x63},
    {0x12c, 0x14, {0}, 0, 0, 0xa0, 0x38, 8, 1, 0x12, 0x61}, {0x12c, 0xb, {0}, 0, 0, 0x64, 0x48, 4, 0, 0x14, 0x64},
    {0x168, 0xc, {0}, 0, 0, 0x70, 0x20, 4, 0, 0x18, 0x62},  {0x12c, 0x18, {0}, 0, 0, 0x30, 0x50, 4, 1, 0xa, 0x65},
    {0x258, 0xa, {0}, 0, 0, 0x50, 0x50, 4, 0, 0x10, 0},     {0x12c, 0x19, {0}, 0, 0, 0x50, 0x50, 8, 1, 8, 0x66},
    {0x258, 0xa, {0}, 0, 0, 0x50, 0x50, 4, 0, 0x10, 0},     {0x258, 0xa, {0}, 0, 0, 0x50, 0x50, 4, 0, 0x10, 0},
    {0x1e0, 0xd, {0}, 0, 0, 0x98, 0x30, 4, 0, 0x20, 0x63},  {0x12c, 0xe, {0}, 0, 0, 0x58, 0x50, 8, 0, 0xa, 0x61},
    {0x12c, 0x1b, {0}, 0, 0, 0x88, 0x58, 8, 1, 0x10, 0x62}, {0x12c, 0xf, {0}, 0, 0, 0x28, 0x20, 4, 0, 9, 0x61},
    {0x12c, 0x15, {0}, 0, 0, 0x98, 0x38, 8, 1, 0x11, 0x61}, {0x12c, 0x16, {0}, 0, 0, 0x40, 0x30, 4, 1, 0xe, 0x62},
    {0x258, 0xa, {0}, 0, 0, 0x50, 0x50, 4, 0, 0x10, 0},     {0x12c, 0x1c, {0}, 0, 0, 0xc0, 0x20, 8, 1, 0x12, 0x61},
    {0x12c, 0x1d, {0}, 0, 0, 0x58, 0x50, 4, 1, 0x15, 0x61}};
char data_020bc5d8[12] = "%02d.NCBR";
char data_020bc5e4[12] = "%02d.NCER";
char data_020bc5f0[12] = "%02d.NANR";
char data_020bc5fc[12] = "%02d.NCLR";
u8 data_020bc608[32] = "data/com/bg/MG_bg01_b00b.NCLR";
struct Unk020d34c4 data_02111cf4;
struct Unk020d34c4 data_02111dc4;

void func_0205bc78(void) {
    struct Unk0205bfd4W *v1;
    s32 v2;
    struct Unk0211399c *v3;
    struct Unk0210bc6c *v4;
    s32 v5;
    s32 v6;
    s32 v7;
    u32 v8;
    u32 v9;
    s32 v10;
    s32 v11;
    struct Unk0210bc6c *v12;
    u32 v13;
    s32 v14;
    s32 v15;
    struct Unk0210bc6c *v16;
    s32 v17;
    s32 v18;
    s32 v19;

    v1 = GetCurrentTask();
    v3 = func_0206e770();
    v2 = v1->mUnk_54;
    if (v2 == 0) {
        if (v3->mUnk_04 != 1) {
            return;
        }
        v4 = v1->mUnk_48->mUnk_1c;
        v6 = v3->mUnk_00 - v4->mUnk_06;
        v5 = v3->mUnk_02 - v4->mUnk_08;
        v7 = v6 * v6 + v5 * v5;
        if (v7 < 0x240) {
            return;
        }
        if (v7 > 0x1000) {
            return;
        }
        v8 = FX_Atan2Idx(v5, v6);
        if (v8 >= 0xb000 && v8 <= 0xd000) {
            v1->mUnk_54 = 1;
        } else if (v8 >= 0x3000 && v8 <= 0x5000) {
            v1->mUnk_54 = 3;
        }
        if (v1->mUnk_54 == 0) {
            return;
        }
        v1->mUnk_5a = v3->mUnk_00;
        v1->mUnk_56 = v1->mUnk_5a;
        v1->mUnk_5c = v3->mUnk_02;
        v1->mUnk_58 = v1->mUnk_5c;
        v1->mUnk_48->mUnk_20 = 1;
        return;
    }
    if (v2 == 1) {
        if (v3->mUnk_04 == 1) {
            v9 = FX_Atan2Idx(v3->mUnk_02 - (v1->mUnk_58 - 2), v3->mUnk_00 - v1->mUnk_56);
            if (v9 >= 0x3000 && v9 <= 0x5000) {
                v1->mUnk_56 = v3->mUnk_00;
                v1->mUnk_58 = v3->mUnk_02;
                v11 = v3->mUnk_00 - v1->mUnk_5a;
                v10 = v3->mUnk_02 - v1->mUnk_5c;
                if (v11 * v11 + v10 * v10 < 0x900) {
                    return;
                }
                PlaySoundEffect(0x55);
                v1->mUnk_54 = 2;
                v12 = v1->mUnk_1c[v1->mUnk_4c];
                func_0202c03c(v12, v12->mUnk_18 + 7);
                func_0205bc1c(6);
                return;
            }
            v1->mUnk_54 = 0;
            v1->mUnk_48->mUnk_20 = v1->mUnk_4c + 3;
            return;
        }
        v1->mUnk_54 = 0;
        v1->mUnk_48->mUnk_20 = v1->mUnk_4c + 3;
        return;
    }
    if (v2 == 3) {
        if (v3->mUnk_04 == 1) {
            v13 = FX_Atan2Idx(v3->mUnk_02 - (v1->mUnk_58 + 2), v3->mUnk_00 - v1->mUnk_56);
            if (v13 >= 0xb000 && v13 <= 0xd000) {
                v1->mUnk_56 = v3->mUnk_00;
                v1->mUnk_58 = v3->mUnk_02;
                v15 = v3->mUnk_00 - v1->mUnk_5a;
                v14 = v3->mUnk_02 - v1->mUnk_5c;
                if (v15 * v15 + v14 * v14 < 0x900) {
                    return;
                }
                PlaySoundEffect(0x55);
                v1->mUnk_54 = 2;
                v16 = v1->mUnk_1c[v1->mUnk_4c];
                func_0202c03c(v16, v16->mUnk_18 + 7);
                func_0205bc1c(6);
                return;
            }
            v1->mUnk_54 = 0;
            v1->mUnk_48->mUnk_20 = v1->mUnk_4c + 3;
            return;
        }
        v1->mUnk_54 = 0;
        v1->mUnk_48->mUnk_20 = v1->mUnk_4c + 3;
        return;
    }
    v1->mUnk_64 = v1->mUnk_64 + 1;
    v17 = v1->mUnk_4c;
    v18 = v1->mUnk_64 * (0x20 - (v17 - 4 << 1));
    v1->mUnk_1c[v17]->mUnk_06 = v18 / 0x10 + 0x68;
    if (v1->mUnk_64 != 0x10) {
        return;
    }
    v1->mUnk_54 = 0;
    v1->mUnk_64 = 0;
    v1->mUnk_4c = v1->mUnk_4c + 1;
    v19 = v1->mUnk_4c;
    if (v19 < 0xa) {
        v1->mUnk_48->mUnk_20 = v19 + 3;
    }
}

void func_0205bc1c(s32 a0) {
    struct Unk0205bfd4W *v1;
    struct Unk0210bc6c *v2;

    v1 = GetCurrentTask();
    v2 = func_0202b024(1, &data_02111e98, 0, a0, 0x40);
    v2->mUnk_06 = v1->mUnk_48->mUnk_1c->mUnk_06;
    v2->mUnk_08 = v1->mUnk_48->mUnk_1c->mUnk_08;
}

void func_0205bba8(void) {
    struct Unk0205ba0cY *v1;

    v1 = GetCurrentTask();
    v1->mUnk_1c = func_0202b024(1, &data_02111e98, 0, -1, 0);
    v1->mUnk_1c->mUnk_06 = 0xd0;
    v1->mUnk_1c->mUnk_08 = 0x60;
    v1->mUnk_1c->mUnk_1a = 0;
    v1->mUnk_14 = func_0205b9fc;
    v1->mUnk_00 = func_0205ba0c;
}

void func_0205ba0c(void) {
    struct Unk0205ba0cY *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_20;
    if (v2 > 0) {
        if (v2 == 1) {
            v1->mUnk_1c->mUnk_1a = 0;
            v1->mUnk_20 = v1->mUnk_20 + 1;
            return;
        }
        if (v2 == 3) {
            v1->mUnk_24 = 0;
            v1->mUnk_20 = 0;
            return;
        }
        if (v2 < 4) {
            return;
        }
        switch (v2) {
            case 4:
                func_0202bfe4(v1->mUnk_1c, 4);
                v1->mUnk_1c->mUnk_06 = 0x30;
                v1->mUnk_1c->mUnk_08 = 0x58;
                break;
            case 5:
                func_0202bfe4(v1->mUnk_1c, 3);
                v1->mUnk_1c->mUnk_06 = 0x30;
                v1->mUnk_1c->mUnk_08 = 0x68;
                break;
            case 6:
                func_0202bfe4(v1->mUnk_1c, 1);
                v1->mUnk_1c->mUnk_06 = 0x58;
                v1->mUnk_1c->mUnk_08 = 0x60;
                break;
            default:
                func_0202bfe4(v1->mUnk_1c, 2);
                v1->mUnk_1c->mUnk_06 = 0x78 - (v1->mUnk_20 - 7 << 4);
                v1->mUnk_1c->mUnk_08 = 0x60;
                break;
        }
        v1->mUnk_1c->mUnk_1a = 0x1f;
        v1->mUnk_24 = 0;
        v1->mUnk_20 = 2;
        return;
    }
    v1->mUnk_24 = v1->mUnk_24 + 1;
    if (v1->mUnk_24 >= 0x20) {
        v1->mUnk_24 = 0;
    }
    v3 = v1->mUnk_24 << 0xf;
    v4 = data_0207c53c[v3 / 32 >> 4].mUnk_00[0] * 0x1f;
    v1->mUnk_1c->mUnk_1a = v4 / 0x1000;
}

void func_0205b9fc(struct Unk0205ba0cY *a0) {
    func_0202b1a0(&a0->mUnk_1c);
}

void func_0205b8d4(void) {
    struct Unk0202f834Z *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = GetCurrentTask();
    v2 = func_020197fc();
    data_02111ce8 = 0;
    v2->mUnk_1c = 1;
    if (v2->mUnk_16 == 4) {
        v2->mUnk_30.mUnk_01 = 5;
        data_02111cec = data_020bc244[v2->mUnk_30.mUnk_00];
        data_02111cf0 = &data_020bc3f8[v2->mUnk_30.mUnk_00];
    } else {
        v3 = v2->mUnk_14;
        data_02111cec = v3;
        if (v3 >= 0x13) {
            data_02111cec = 0;
        }
        data_02111cf0 = &data_020bc45c[data_02111cec];
    }
    func_0205b7b8();
    func_0205b6cc();
    AddTask(func_0202caf0, 0xff01);
    AddTask(func_0206e77c, 5);
    AddTask(func_0206e494, 5);
    AddCommonTasks(1);
    AddTask(func_0205b630, 0x10);
    v1->mUpdateCallback = func_0205b898;
    v1->mExitCallback = func_0205b87c;
    func_0202c1a0(1);
}

void func_0205b898(void) {
    struct Unk0202f834Z *v1;
    void (*v2)();

    v1 = GetCurrentTask();
    v2 = data_02111ce8;
    if (v2 != 0) {
        v1->mNextSceneFunc = v2;
        v1->mUpdateCallback = FadeOutToNextScene;
        data_02111ce8 = 0;
    }
}

void func_0205b87c(void) {
    func_0202dd48();
    func_0202b0f0();
    func_0205b698();
}

s32 func_0205b7b8(void) {
    s32 v1;
    struct Unk02019338 b4[2] = {
        {{3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_b00b.NCGR", 0, "data/com/bg/MG_bg01_b00b.NSCR"}, 0, 1, 3},
    };

    func_0202c490();
    func_0202c3c4();
    func_02038554();
    LoadBackground(&b4[0], 0);
    LoadBackground(&b4[1], 0);
    LoadPaletteRange(0, 1, 5, 5, data_020bc608);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0xc, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_0205b6cc(void) {
    struct Unk020226d0 b0[2] = {
        {{0, 0, "data/yama/sp/MG019_sp00.NCBR", "data/yama/sp/MG019_sp00.NCER", "data/yama/sp/MG019_sp00.NANR",
          "data/yama/sp/MG019_sp00.NCLR"}},
        {{0,
          0,
          "data/yama/sp/MG019_sp10.NCBR",
          "data/yama/sp/MG019_sp10.NCER",
          "data/yama/sp/MG019_sp10.NANR",
          "data/yama/sp/MG019_sp10.NCLR",
          {0},
          97280}},
    };

    OS_SPrintf((char *) (b0[1].mUnk_00.mUnk_08 + 0x15), data_020bc5d8, data_02111cf0->mUnk_02);
    OS_SPrintf((char *) (b0[1].mUnk_00.mUnk_0c + 0x15), data_020bc5e4, data_02111cf0->mUnk_02);
    OS_SPrintf((char *) (b0[1].mUnk_00.mUnk_10 + 0x15), data_020bc5f0, data_02111cf0->mUnk_02);
    OS_SPrintf((char *) (b0[1].mUnk_00.mUnk_14 + 0x15), data_020bc5fc, data_02111cf0->mUnk_02);
    LoadPictureFiles(&b0[0], &data_02111cf4);
    LoadPictureFiles(&b0[1], &data_02111d5c);
    func_020383bc(0);
    func_0206ea34(2, &data_02111dc4);
}

void func_0205b698(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02111cf4;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 3);
}

void func_0205b630(void) {
    struct Unk0205b010V *v1;

    v1 = GetCurrentTask();
    func_02019b4c(&data_02111dc4);
    func_0206ce20(&v1->mUnk_30, data_02111cf0->mUnk_10, 1);
    AddTask(func_02038288, 0x15);
    func_02038394(data_02111cf0->mUnk_00);
    func_0205b34c();
    v1->mUnk_00 = func_0205b1c4;
}

void func_0205b34c(void) {
    struct Unk0205b010V *v1;
    struct Unk020bc3f8 *v2;
    struct Unk020bc3f8 *v3;
    struct Unk020bc3f8 *v4;
    struct Unk020bc3f8 *v5;
    struct Unk020bc3f8 *v6;

    v1 = GetCurrentTask();
    v1->mUnk_1c = func_0202b024(2, &data_02111d5c, 0, -1, 0);
    v1->mUnk_1c->mUnk_06 = 0x68 - (data_02111cf0->mUnk_08 / 2);
    v1->mUnk_1c->mUnk_08 = 0x58 - (data_02111cf0->mUnk_0a / 2);
    v1->mUnk_1c->mUnk_0a = 0x3f;
    v2 = data_02111cf0;
    func_0202b464(v1->mUnk_1c, v2->mUnk_04, v2->mUnk_06, v2->mUnk_08, v2->mUnk_0a);
    v1->mUnk_1c->mUnk_24->mUnk_18 = 0;
    v1->mUnk_20 = func_0202b024(1, &data_02111cf4, 0, -1, 0);
    if (data_02111cec == 0x11) {
        v3 = data_02111cf0;
        v1->mUnk_20->mUnk_06 = (v3->mUnk_08 / 2) + 0x24 - v3->mUnk_0c;
    } else {
        v4 = data_02111cf0;
        v1->mUnk_20->mUnk_06 = (v4->mUnk_08 / 2) + 0x44 - v4->mUnk_0c;
    }
    v1->mUnk_20->mUnk_08 = 0x48;
    v1->mUnk_20->mUnk_0a = 0xa;
    v1->mUnk_24 = func_0202b024(1, &data_02111cf4, 1, -1, 0);
    v1->mUnk_24->mUnk_06 = v1->mUnk_20->mUnk_06 + 4;
    v1->mUnk_24->mUnk_08 = v1->mUnk_20->mUnk_08 + 4;
    v1->mUnk_24->mUnk_1a = 8;
    v1->mUnk_24->mUnk_0a = 0xc;
    if (data_02111cec == 0x11) {
        v1->mUnk_28 = func_0202b024(1, &data_02111cf4, 0xd, -1, 0x80);
        v5 = data_02111cf0;
        v1->mUnk_28->mUnk_06 = (v5->mUnk_08 / 2) + 0x54 - v5->mUnk_0c;
        v1->mUnk_28->mUnk_08 = 0x67 - (data_02111cf0->mUnk_0a / 2);
        v1->mUnk_28->mUnk_0a = 0xb;
        v1->mUnk_2c = func_0202b024(1, &data_02111cf4, 0xc, -1, 0);
        v1->mUnk_2c->mUnk_06 = v1->mUnk_28->mUnk_06 + data_02111cf0->mUnk_0c;
        v1->mUnk_2c->mUnk_08 = v1->mUnk_28->mUnk_08;
        v1->mUnk_2c->mUnk_0a = 0x3d;
        v1->mUnk_2c->mUnk_1a = 0;
        return;
    }
    v1->mUnk_28 = func_0202b024(1, &data_02111cf4, 0x10, -1, 0x80);
    v6 = data_02111cf0;
    v1->mUnk_28->mUnk_06 = (v6->mUnk_08 / 2) + 0x68 - v6->mUnk_0c;
    v1->mUnk_28->mUnk_08 = 0x78;
    v1->mUnk_28->mUnk_0a = 0xb;
}
