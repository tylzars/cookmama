#include "main/code_020692b4.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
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
#include "main/code_020552c0.h"
#include "main/code_02056b40.h"
#include "main/code_020685ec.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

s32 data_02113104;
struct Unk020d34c4 data_02113170;

void (*data_020be66c[6])() = {func_020693dc, func_020692b4, func_02068ddc, func_02069114, func_020690b8, func_02068f84};
u8 data_020be864[32] = "data/yama/sp/MG057_sp12.NANR";
void (*data_02113100)();
struct Unk020d34c4 data_02113108;
struct Unk020d34c4 data_021131d8;
struct Unk020d34c4 data_02113240[1];

void func_02069d40(s32 a0) {
    struct Unk0210bc6c *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;

    GetCurrentTask();
    if (a0 == 0) {
        v1 = func_0202b024(1, &data_021132ac, 0, 2, 0x40);
        v1->mUnk_06 = 0x80;
        v1->mUnk_08 = 0x60;
        v2 = func_0202b024(1, &data_021132ac, 0, 2, 0x50);
        v2->mUnk_06 = 0x80;
        v2->mUnk_08 = 0x60;
        return;
    }
    v3 = func_0202b024(1, &data_021132ac, 0, 3, 0x40);
    v3->mUnk_06 = 0x80;
    v3->mUnk_08 = 0x60;
    v3->mUnk_0a = 0x21;
}

void func_02069c8c(void) {
    struct Unk0202f834Z *v1;
    s32 v2;

    v1 = GetCurrentTask();
    data_02113100 = 0;
    v2 = func_020197fc()->mUnk_14;
    data_02113104 = v2;
    if (v2 >= 3) {
        data_02113104 = 0;
    }
    func_02069bac();
    func_02069abc();
    AddTask(func_0202caf0, 0xff01);
    AddTask(func_0206e77c, 5);
    AddTask(func_0206e494, 5);
    AddCommonTasks(1);
    AddTask(func_02069a00, 0x10);
    v1->mUpdateCallback = func_02069c50;
    v1->mExitCallback = func_02069c34;
    func_0202c1a0(1);
}

void func_02069c50(void) {
    struct Unk0202f834Z *v1;
    void (*v2)();

    v1 = GetCurrentTask();
    v2 = data_02113100;
    if (v2 != 0) {
        v1->mNextSceneFunc = v2;
        v1->mUpdateCallback = FadeOutToNextScene;
        data_02113100 = 0;
    }
}

void func_02069c34(void) {
    func_0202dd48();
    func_0202b0f0();
    func_02069a88();
}

s32 func_02069bac(void) {
    s32 v1;
    struct Unk02019338 b4 = {
        {3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
        0,
        0,
        1};

    func_0202c490();
    func_0202c3c4();
    LoadBackground(&b4, 0);
    func_02038554();
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0xc, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02069abc(void) {
    s32 v1;
    struct Unk020226d0 b0[4] = {
        {{0, 0, "data/yama/sp/MG048_sp00.NCBR", "data/yama/sp/MG048_sp00.NCER", 0, "data/yama/sp/MG048_sp00.NCLR"}},
        {{0, 0, "data/yama/sp/MG057_sp10.NCBR", "data/yama/sp/MG057_sp10.NCER", 0, "data/yama/sp/MG057_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", 0, "data/com/obj/MG_a_ksp01.NCLR"}},
        {{0, 0, "data/yama/sp/MG057_sp01.NCBR", "data/yama/sp/MG057_sp01.NCER", 0, "data/yama/sp/MG057_sp01.NCLR"}},
    };

    v1 = (s32) data_020be864;
    b0[1].mUnk_00.mUnk_08[0x16] = data_02113104 + 0x30;
    b0[1].mUnk_00.mUnk_0c[0x16] = data_02113104 + 0x30;
    b0[1].mUnk_00.mUnk_14[0x16] = data_02113104 + 0x30;
    if (data_02113104 == 2) {
        b0[1].mUnk_00.mUnk_10 = (char *) v1;
    } else {
        b0[1].mUnk_00.mUnk_10 = 0;
    }
    LoadPictureFiles(&b0[0], &data_02113108);
    LoadPictureFiles(&b0[1], &data_02113170);
    if (data_02113104 != 1) {
        LoadPictureFiles(&b0[2], &data_021131d8);
    } else {
        LoadPictureFiles(&b0[3], &data_021131d8);
    }
    func_020383bc(0);
    func_0206df2c();
    func_0206ea34(2, data_02113240);
}

void func_02069a88(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02113108;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_02069a00(void) {
    struct Unk020693dcZ *v1;
    s32 v2;
    struct Unk02068ae4X *v3;

    v1 = GetCurrentTask();
    func_02019b4c(data_02113240);
    AddTask(func_02038288, 0x15);
    func_02038394(0xe10);
    func_0206d550(0x39, 5);
    func_020697ac();
    for (v2 = 0; v2 < 0x3c; v2++) {
        v3 = (struct Unk02068ae4X *) AddTask(func_02068be8, 0x11);
        v3->mUnk_24 = v1;
        v3->mUnk_28 = v2;
    }
    v1->mUnk_00 = func_0206977c;
}

void func_020697ac(void) {
    struct Unk020693dcZ *v1;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;

    v1 = GetCurrentTask();
    v1->mUnk_1c = func_0202b024(1, &data_02113108, data_02113104 == 2, -1, 0);
    v1->mUnk_1c->mUnk_06 = 0x40;
    v1->mUnk_1c->mUnk_08 = 0x68;
    v1->mUnk_1c->mUnk_0a = 0x32;
    v1->mUnk_20 = func_0202b024(1, &data_02113170, 1, -1, 0);
    v1->mUnk_20->mUnk_06 = 0x40;
    v1->mUnk_20->mUnk_08 = 0x68;
    v1->mUnk_20->mUnk_0a = 0x28;
    v1->mUnk_24 = func_0202b024(1, &data_02113170, 0xf, -1, 0);
    v1->mUnk_24->mUnk_06 = 0x40;
    v1->mUnk_24->mUnk_08 = 0x68;
    v1->mUnk_24->mUnk_0a = 0x1e;
    v1->mUnk_24->mUnk_1a = 0;
    if (data_02113104 == 2) {
        v1->mUnk_28 = func_0202b024(1, &data_02113170, 0x15, -1, 0);
        v1->mUnk_28->mUnk_06 = 0x40;
        v1->mUnk_28->mUnk_08 = 0x40;
        v1->mUnk_28->mUnk_0a = 0x3c;
        v3 = func_0202b024(1, &data_02113170, 0x14, -1, 0);
        v3->mUnk_06 = 0x40;
        v3->mUnk_08 = 0x40;
        v3->mUnk_0a = 0x37;
        v1->mUnk_2c = func_0202b024(1, &data_02113170, 0, 0, 0);
        v1->mUnk_2c->mUnk_06 = 0x40;
        v1->mUnk_2c->mUnk_08 = 0x68;
        v1->mUnk_2c->mUnk_0a = 0x14;
        v1->mUnk_2c->mUnk_1a = 0;
        v1->mUnk_30 = func_0202b024(1, &data_02113170, 0x13, -1, 0);
        v1->mUnk_30->mUnk_06 = 0x40;
        v1->mUnk_30->mUnk_08 = 0x70;
        v1->mUnk_30->mUnk_0a = 0x14;
        v1->mUnk_30->mUnk_1a = 0;
    }
    v4 = func_0202b024(1, &data_021131d8, 0, -1, 0);
    v4->mUnk_06 = 0xb8;
    v4->mUnk_08 = 0x60;
    v4->mUnk_0a = 0x3c;
}

void func_0206977c(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = func_020696c0;
}

void func_020696c0(void) {
    struct Unk020693dcZ *v1;
    s32 v2;

    v1 = GetCurrentTask();
    v2 = 0;
    data_020be66c[v1->mUnk_48]();
    if (v1->mUnk_48 == 0 && (func_02038374() == 2 || v1->mUnk_4c == 5 || v1->mUnk_44 == 0x3c)) {
        v2 = 1;
    }
    if ((u32) (v1->mUnk_48 - 3) <= 2 && func_02038374() == 2 && v1->mUnk_38 != 2) {
        v2 = 1;
    }
    if (v2 != 1) {
        return;
    }
    v1->mUnk_54 = 0;
    func_0202b284(0x1000);
    func_02038384(0);
    v1->mUnk_00 = func_02069640;
}

void func_02069640(void) {
    struct Unk020693dcZ *v1;
    s32 v2;

    v1 = GetCurrentTask();
    if (v1->mUnk_54 == 0) {
        v2 = v1->mUnk_50;
        if (v2 == 0xa) {
            func_02019818(0);
        } else if (v2 >= 5) {
            func_02019818(1);
        } else {
            func_02019818(2);
        }
    }
    v1->mUnk_54 = v1->mUnk_54 + 1;
    if (func_02019808() == 3) {
        data_02113100 = func_02019c34;
        v1->mUnk_10 = 1;
    }
}

void func_020693dc(void) {
    struct Unk020693dcZ *v1;
    s32 v2;
    struct Unk021139ac *v3;
    struct Unk0211399c *v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v15;
    s32 v11;
    s32 v12;
    s32 v17;
    s32 v18;
    s32 v16;
    s32 v13;
    s32 v14;
    s32 v19;
    s32 v20;

    v1 = GetCurrentTask();
    if (v1->mUnk_58 == 0) {
        func_0206dd48(0xb8, 0x60);
        v1->mUnk_58 = 1;
    }
    v2 = v1->mUnk_38;
    if (v2 == 0) {
        if (v1->mUnk_40 != 0) {
            func_0202b284(0x1000);
            v1->mUnk_58 = 0;
            v1->mUnk_48 = 1;
            return;
        }
        v3 = func_0206e764();
        if (func_0206e764()->mUnk_04 == 1) {
            v1->mUnk_54 = 0;
            if (v1->mUnk_3c != 0) {
                v1->mUnk_3c = 0;
                func_0202b284(0x1000);
            }
            v1->mUnk_34 = v3->mUnk_00;
            v1->mUnk_36 = v3->mUnk_02;
            func_02068d80();
            PlaySoundEffect(0x1c);
            func_0206dc78(6);
            v1->mUnk_38 = 1;
            return;
        }
        if (v1->mUnk_3c == 0) {
            return;
        }
        v1->mUnk_54 = v1->mUnk_54 + 1;
        if (v1->mUnk_54 != 0x1e) {
            return;
        }
        func_0202b284(0x1000);
        func_0206dc78(-5);
        v1->mUnk_3c = 0;
        v1->mUnk_54 = 0;
        return;
    }
    if (v2 != 1) {
        return;
    }
    v4 = func_0206e770();
    if (v4->mUnk_04 == 1) {
        v5 = v4->mUnk_02;
        v6 = v1->mUnk_36;
        if (v6 < v5 + 2 && v6 > v5 - 2) {
            v7 = v4->mUnk_00;
            v8 = v1->mUnk_34;
            if (v8 >= v7 + 2 || v8 <= v7 - 2) {
                goto l100;
            }
        } else {
        l100:;
            v9 = v5 - v6;
            v10 = v4->mUnk_00 - v1->mUnk_34;
            v11 = v10 * v10 + v9 * v9;
            v12 = FX_Atan2Idx(v9, v10);
            v13 = v1->mUnk_34;
            v14 = v1->mUnk_36;
            v15 = 0;
            if (v11 > 0) {
                v16 = v12 >> 4 << 1;
                v17 = ((s16 *) data_0207c53c)[v16 + 1];
                v18 = ((s16 *) data_0207c53c)[v16];
                do {
                    v19 = (s32) (u32) v15 * v17;
                    v20 = (s32) (u32) v15 * v18;
                    v1->mUnk_34 = v13 + v19 / 0x1000;
                    v1->mUnk_36 = v14 + v20 / 0x1000;
                    func_02068d80();
                    if (v1->mUnk_3c > 0x60) {
                        v1->mUnk_38 = 0;
                        break;
                    }
                    v15 += 4;
                } while (v11 > v15 * v15);
            }
            v1->mUnk_34 = v4->mUnk_00;
            v1->mUnk_36 = v4->mUnk_02;
        }
    } else {
        v1->mUnk_38 = 0;
    }
    if (v1->mUnk_38 != 0) {
        return;
    }
    StopSound(0x1c);
}

void func_020692b4(void) {
    struct Unk020693dcZ *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = GetCurrentTask();
    v1->mUnk_54 = v1->mUnk_54 + 1;
    v2 = v1->mUnk_54;
    if (v2 < 0x10) {
        return;
    }
    if (v2 != 0x10) {
        return;
    }
    v1->mUnk_54 = 0;
    if (data_02113104 == 2) {
        func_0202c03c(v1->mUnk_20, 2);
    }
    v3 = v1->mUnk_40;
    if (v3 >= 0xf) {
        func_0202c03c(v1->mUnk_24, 0x12);
        if (data_02113104 == 1) {
            func_0202c03c(v1->mUnk_20, 0x15);
        }
    } else if (v3 >= 0xa) {
        func_0202c03c(v1->mUnk_24, 0x11);
    } else if (v3 >= 5) {
        func_0202c03c(v1->mUnk_24, 0x10);
    } else {
        func_0202c03c(v1->mUnk_24, 0xf);
    }
    v1->mUnk_24->mUnk_1a = 0x1f;
    v4 = data_02113104;
    if (v4 == 1) {
        v1->mUnk_48 = 3;
        return;
    }
    if (v4 != 2) {
        v1->mUnk_48 = 2;
        return;
    }
    v1->mUnk_48 = 4;
    v1->mUnk_2c->mUnk_06 = 0x40;
    v1->mUnk_2c->mUnk_08 = 0x68;
    v1->mUnk_2c->mUnk_1a = 0x1f;
}
