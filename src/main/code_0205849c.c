#include "main/code_0205849c.h"
#include "main/code_0205781c.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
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
#include "main/code_0206c3d4.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

s32 (*data_020bbd60[4])() = {func_0205849c, func_02057fd8, func_02057b18, func_02057ae0};
void (*data_02111914)();
struct Unk020d34c4 data_02111918;
struct Unk020d34c4 data_02111980;
struct Unk020d34c4 data_021119e8;
struct Unk020d34c4 data_02111a50;

void func_02059084(void) {
    struct Unk02059084Y *v1;
    s32 v2;
    s32 v3;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_2c;
    if (v2 == 0x20) {
        return;
    }
    v1->mUnk_2c = v2 + 1;
    v3 = v1->mUnk_2c * 0x1f;
    v1->mUnk_1c->mUnk_1a = 0x1f - v3 / 0x20;
}

void func_02058ff0(void) {
    struct Unk0202f834Z *v1;

    v1 = GetCurrentTask();
    data_02111914 = 0;
    func_02058f10();
    func_02058e5c();
    AddTask(func_0202caf0, 0xff01);
    AddTask(func_0206e77c, 5);
    AddTask(func_0206e494, 5);
    AddCommonTasks(1);
    AddTask(func_02058d94, 0x10);
    v1->mUpdateCallback = func_02058fb4;
    v1->mExitCallback = func_02058f98;
    func_0202c1a0(1);
}

void func_02058fb4(void) {
    struct Unk0202f834Z *v1;
    void (*v2)();

    v1 = GetCurrentTask();
    v2 = data_02111914;
    if (v2 != 0) {
        v1->mNextSceneFunc = v2;
        v1->mUpdateCallback = FadeOutToNextScene;
        data_02111914 = 0;
    }
}

void func_02058f98(void) {
    func_0202dd48();
    func_0202b0f0();
    func_02058e28();
}

s32 func_02058f10(void) {
    s32 v1;
    struct Unk02019338 b4 = {
        {3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
        0,
        0,
        1};

    func_0202c490();
    func_0202c3c4();
    func_02038554();
    LoadBackground(&b4, 0);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02058e5c(void) {
    struct Unk020226d0 b0[3] = {
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", "data/com/obj/MG_a_ksp01.NANR",
          "data/com/obj/MG_a_ksp01.NCLR"}},
        {{0, 0, "data/yama/sp/MG012_sp00.NCBR", "data/yama/sp/MG012_sp00.NCER", "data/yama/sp/MG012_sp00.NANR",
          "data/yama/sp/MG012_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG012_sp10.NCBR", "data/yama/sp/MG012_sp10.NCER", 0, "data/yama/sp/MG012_sp10.NCLR"}},
    };
    s32 v3;
    s8 v5;

    v3 = func_020197fc()->mUnk_14;
    if (v3 >= 8) {
        v3 = 0;
    }
    v5 = v3 + 0x30;
    ((s8 *) b0[2].mUnk_00.mUnk_08)[0x16] = v5;
    ((s8 *) b0[2].mUnk_00.mUnk_0c)[0x16] = v5;
    ((s8 *) b0[2].mUnk_00.mUnk_14)[0x16] = v5;
    LoadPictureFiles(&b0[0], &data_02111918);
    LoadPictureFiles(&b0[1], &data_02111980);
    LoadPictureFiles(&b0[2], &data_021119e8);
    func_020383bc(0);
    func_0206ea34(2, &data_02111a50);
}

void func_02058e28(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02111918;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_02058d94(void) {
    struct Unk0205849cX *v1;
    struct Unk021139dc *v2;

    v1 = GetCurrentTask();
    func_02019b4c(&data_02111a50);
    func_0206ce78(&v1->mUnk_68, 0xa);
    AddTask(func_02038288, 0x15);
    func_02038394(0x384);
    func_0206df1c(&data_02111980);
    v2 = func_0206eab8();
    v2->mUnk_00 = v2->mUnk_04 * v2->mUnk_00 + v2->mUnk_08;
    v1->mUnk_84 = (u16) ((u32) ((v2->mUnk_00 >> 0x10) * 3) >> 0x10);
    func_02058ac0();
    v1->mUnk_00 = func_02058a78;
}

void func_02058ac0(void) {
    struct Unk0205849cX *v1;
    s32 i;
    s32 v6;
    s32 v7;
    struct Unk021139dc *v8;
    s32 v9;
    struct Unk021139dc *v10;
    s32 v11;
    s32 v3;
    s32 v4;

    v1 = GetCurrentTask();
    v1->mUnk_1c[0] = func_0202b024(1, &data_02111918, 0, -1, 0);
    v1->mUnk_1c[0]->mUnk_06 = 0x80;
    v1->mUnk_1c[0]->mUnk_08 = 0x60;
    v1->mUnk_1c[0]->mUnk_0a = 0x19;
    v1->mUnk_1c[1] = func_0202b024(1, &data_02111980, 1, -1, 0);
    v1->mUnk_1c[1]->mUnk_06 = 0x80;
    v1->mUnk_1c[1]->mUnk_08 = 0x50;
    v1->mUnk_1c[1]->mUnk_0a = 0xc;
    v1->mUnk_1c[2] = func_0202b024(1, &data_02111980, 0, -1, 0);
    i = 0;
    v1->mUnk_1c[2]->mUnk_06 = 0x80;
    v1->mUnk_1c[2]->mUnk_08 = 0x60;
    v1->mUnk_1c[2]->mUnk_0a = 0xc;
    v3 = 0;
    v4 = 0x14;
    do {
        v1->mUnk_1c[i + 3] = func_0202b024(1, &data_021119e8, v3, -1, 1);
        v6 = data_0207c53c->mUnk_00[((i * 0x10000 / 8) >> 4 << 1) + 1] * 0x18;
        v1->mUnk_1c[i + 3]->mUnk_06 = v6 / 0x1000 + 0x80;
        v7 = -data_0207c53c->mUnk_00[(i * 0x10000 / 8) >> 4 << 1] * 0x18;
        v1->mUnk_1c[i + 3]->mUnk_08 = v7 / 0x1000 + 0x60;
        v1->mUnk_1c[i + 3]->mUnk_0a = 0xd;
        v8 = func_0206eab8();
        v8->mUnk_00 = v8->mUnk_04 * v8->mUnk_00 + v8->mUnk_08;
        v9 = (u16) ((u32) ((v8->mUnk_00 >> 0x10) * 3) >> 0x10) * 0x418;
        v1->mUnk_1c[i + 3]->mUnk_0c = 0x1000 - v9 / 2;
        v10 = func_0206eab8();
        v10->mUnk_00 = v10->mUnk_04 * v10->mUnk_00 + v10->mUnk_08;
        v11 = (u16) ((u32) ((v10->mUnk_00 >> 0x10) * 3) >> 0x10) * 0x418;
        v1->mUnk_1c[i + 3]->mUnk_0e = 0x1000 - v11 / 2;
        v1->mUnk_1c[i + 0xb] = func_0202b024(1, &data_021119e8, 1, -1, 1);
        v1->mUnk_1c[i + 0xb]->mUnk_06 = v1->mUnk_1c[i + 3]->mUnk_06;
        v1->mUnk_1c[i + 0xb]->mUnk_08 = v1->mUnk_1c[i + 3]->mUnk_08;
        v1->mUnk_1c[i + 0xb]->mUnk_0a = v4;
        v1->mUnk_1c[i + 0xb]->mUnk_0c = v1->mUnk_1c[i + 3]->mUnk_0c;
        v1->mUnk_1c[i + 0xb]->mUnk_0e = v1->mUnk_1c[i + 3]->mUnk_0e;
        i++;
    } while (i < 8);
}

void func_02058a78(void) {
    struct Unk0205849cX *v1;

    v1 = GetCurrentTask();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    func_0206de68(0x80, 0x60, v1->mUnk_84 + 4, -1);
    v1->mUnk_00 = func_0205899c;
}

void func_0205899c(void) {
    struct Unk0205849cX *v1;
    struct Unk021139dc *v2;

    v1 = GetCurrentTask();
    if (data_020bbd60[v1->mUnk_84]() == 1) {
        v1->mUnk_68 = v1->mUnk_68 + 1;
        if (v1->mUnk_68 >= 0xa) {
            v1->mUnk_6c = 2;
            v1->mUnk_84 = 3;
        } else {
            v2 = func_0206eab8();
            v2->mUnk_00 = v2->mUnk_04 * v2->mUnk_00 + v2->mUnk_08;
            v1->mUnk_84 = (u16) ((u32) ((v2->mUnk_00 >> 0x10) * 3) >> 0x10);
            func_0206de68(0x80, 0x60, v1->mUnk_84 + 4, -1);
        }
    }
    if (v1->mUnk_6c == 2) {
        return;
    }
    if (func_02038374() != 2 && v1->mUnk_68 != 0xa) {
        return;
    }
    func_02038384(0);
    v1->mUnk_00 = func_0205891c;
}

void func_0205891c(void) {
    struct Unk0205849cX *v1;
    s32 v2;

    v1 = GetCurrentTask();
    if (v1->mUnk_80 == 0) {
        v2 = v1->mUnk_68;
        if (v2 == 0xa) {
            func_02019818(0);
        } else if (v2 >= 8) {
            func_02019818(1);
        } else {
            func_02019818(2);
        }
    }
    v1->mUnk_80 = v1->mUnk_80 + 1;
    if (func_02019808() == 3) {
        data_02111914 = func_02019c34;
        v1->mUnk_10 = 1;
    }
}

s32 func_0205849c(void) {
    struct Unk0205849cX *v1;
    struct Unk0211399c *v2;
    s32 v3;
    s32 v5;
    u16 v6;
    s32 v8;
    s32 v9;
    u16 v10;
    s32 v11;
    s32 v12;
    s32 v4;
    s32 v13;
    s32 v14;
    s32 v15;
    struct Unk0210bc6c *v16;
    s32 v17;
    struct Unk0210bc6c *v18;
    s32 v19;
    s32 v20;
    struct Unk021139dc *v21;
    s32 v22;
    struct Unk021139dc *v23;
    s32 v24;
    u16 v25;
    u32 v26;

    v1 = GetCurrentTask();
    v2 = func_0206e770();
    v3 = v1->mUnk_6c;
    if (v3 == 0) {
        if (v2->mUnk_04 == 1 &&
            (u32) (v26 = (u16) (0x10000 - (FX_Atan2Idx(v2->mUnk_02 - 0x60, v2->mUnk_00 - 0x80) + 0x4000))) >= 0x1000 &&
            v26 <= 0x3000) {
            v1->mUnk_6c = 1;
            v1->mUnk_6e = v26;
            func_0206dc78(2);
        }
    } else if (v3 == 1) {
        if (v2->mUnk_04 != 1) {
            func_0206dc78(1);
            v1->mUnk_6c = 0;
        } else {
            v25 = 0x10000 - (FX_Atan2Idx(v2->mUnk_02 - 0x60, v2->mUnk_00 - 0x80) + 0x4000);
            if (v25 < v1->mUnk_6e - 0x400) {
                func_0206dc78(1);
                v1->mUnk_6c = 0;
            } else {
                if (v25 >= 0xd000 && v25 <= 0xf000) {
                    v1->mUnk_6c = 2;
                }
                v1->mUnk_6e = v25;
            }
        }
    } else if (v3 == 2) {
        if (v1->mUnk_80 == 0) {
            PlaySoundEffect(0x1d);
            func_0202bfe4(v1->mUnk_1c[1], 0);
            func_0202bea8(v1->mUnk_1c[1], 0x2000);
        }
        v4 = 0;
        v1->mUnk_80 = v1->mUnk_80 + 1;
        v5 = v1->mUnk_80 << 0x10;
        v6 = v5 / 0x16;
        v8 = -data_0207c53c->mUnk_00[v6 >> 4 << 1] << 4;
        v1->mUnk_1c[1]->mUnk_06 = v8 / 0x1000 + 0x80;
        v9 = -data_0207c53c->mUnk_00[(v6 >> 4 << 1) + 1] << 4;
        v1->mUnk_1c[1]->mUnk_08 = v9 / 0x1000 + 0x60;
        do {
            v10 = v4 * 0x10000 / 8;
            if (func_020197fc()->mUnk_14 == 2) {
                v11 = v4 + 3;
                v12 = data_0207c53c->mUnk_00[(v10 >> 4 << 1) + 1] << 4;
                v1->mUnk_1c[v11]->mUnk_06 = v12 / 0x1000 + 0x80;
                v13 = -data_0207c53c->mUnk_00[v10 >> 4 << 1] << 4;
                v1->mUnk_1c[v11]->mUnk_08 = v13 / 0x1000 + 0x60;
            } else {
                v11 = v4 + 3;
                v14 = (0x10 - v1->mUnk_68) * data_0207c53c->mUnk_00[(v10 >> 4 << 1) + 1];
                v1->mUnk_1c[v11]->mUnk_06 = v14 / 0x1000 + 0x80;
                v15 = (0x10 - v1->mUnk_68) * -data_0207c53c->mUnk_00[v10 >> 4 << 1];
                v1->mUnk_1c[v11]->mUnk_08 = v15 / 0x1000 + 0x60;
            }
            v16 = v1->mUnk_1c[v11];
            v17 = data_0207c53c->mUnk_00[((u16) (v6 + v10) >> 4 << 1) + 1] << 3;
            v16->mUnk_06 += (s16) (v17 / 0x1000);
            v18 = v1->mUnk_1c[v11];
            v19 = v4 + 0xb;
            v20 = -data_0207c53c->mUnk_00[(u16) (v6 + v10) >> 4 << 1] << 3;
            v18->mUnk_08 += (s16) (v20 / 0x1000);
            v1->mUnk_1c[v19]->mUnk_06 = v1->mUnk_1c[v11]->mUnk_06;
            v1->mUnk_1c[v19]->mUnk_08 = v1->mUnk_1c[v11]->mUnk_08;
            if (v1->mUnk_80 == 0xb) {
                v21 = func_0206eab8();
                v21->mUnk_00 = v21->mUnk_04 * v21->mUnk_00 + v21->mUnk_08;
                v22 = (u16) ((u32) ((v21->mUnk_00 >> 0x10) * 3) >> 0x10) * 0x418;
                v1->mUnk_1c[v11]->mUnk_0c = 0x1000 - v22 / 2;
                v23 = func_0206eab8();
                v23->mUnk_00 = v23->mUnk_04 * v23->mUnk_00 + v23->mUnk_08;
                v24 = (u16) ((u32) ((v23->mUnk_00 >> 0x10) * 3) >> 0x10) * 0x418;
                v1->mUnk_1c[v11]->mUnk_0e = 0x1000 - v24 / 2;
                v1->mUnk_1c[v19]->mUnk_0c = v1->mUnk_1c[v11]->mUnk_0c;
                v1->mUnk_1c[v19]->mUnk_0e = v1->mUnk_1c[v11]->mUnk_0e;
            }
            v4++;
        } while (v4 < 8);
        if (v1->mUnk_80 == 0x16) {
            v1->mUnk_6c = 0;
            v1->mUnk_80 = v1->mUnk_6c;
            return 1;
        }
    }
    return 0;
}
