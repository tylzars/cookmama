#include "main/code_0204f49c.h"
#include "code_02003d08.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_0203058c.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02043afc.h"
#include "main/code_0204d404.h"
#include "main/code_0204de70.h"
#include "main/code_0204ec4c.h"
#include "main/code_0204f2b8.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk020d34c4 data_02110580;

char data_020ba858[16] = "%d_a00a.NCGR";
char data_020ba868[16] = "%d_a00a.NCLR";
char data_020ba878[16] = "%d_a00a.NSCR";
u8 data_020ba888[32] = "data/com/bg/MG_bg02_a00b.NCLR";
struct Unk020d34c4 data_02110518;

static inline u16 func_0204faf0_inline(u16 a0) {
    struct Unk021139dc *v1;

    v1 = func_0206eab8();
    v1->mUnk_00 = v1->mUnk_04 * v1->mUnk_00 + v1->mUnk_08;
    if (a0 == 0) {
        return v1->mUnk_00 >> 0x10;
    }
    return ((v1->mUnk_00 >> 0x10) * a0) >> 0x10;
}

s32 func_0204faf0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    struct Unk0204faf0Z *v3;
    struct Unk0211399c *v4;
    s32 v5;
    s32 v14;
    s32 v6;
    s16 v9;
    s16 v10;
    s32 v11;
    s32 v12;
    s32 v18;
    s32 v23;

    v3 = GetCurrentTask();
    v4 = func_0206e770();
    v5 = 0;
    if (v3->mUnk_28 == -1 && func_0202ac30(data_021105ec.mUnk_00[a0], v5) != 0) {
        v3->mUnk_28 = a0;
        v3->mUnk_52 = data_021105ec.mUnk_00[a0]->mUnk_06;
        v3->mUnk_54 = data_021105ec.mUnk_00[a0]->mUnk_08;
        v3->mUnk_56 = data_021105ec.mUnk_00[a0]->mUnk_0a;
        PlaySoundEffect(0xb);
    }
    if (v3->mUnk_28 == a0) {
        if (v4->mUnk_04 == 1) {
            data_021105ec.mUnk_00[a0]->mUnk_06 = v4->mUnk_00;
            data_021105ec.mUnk_00[a0]->mUnk_08 = v4->mUnk_02;
            data_021105ec.mUnk_00[a0]->mUnk_0a = 0;
            data_021105ec.mUnk_00[0x12]->mUnk_06 = -0x32;
            data_021105ec.mUnk_00[0x13]->mUnk_06 = -0x32;
            return 1;
        }
        v6 = a3 * a3;
        v9 = data_021105ec.mUnk_00[a0]->mUnk_08 - data_021105ec.mUnk_00[0xe]->mUnk_08;
        v10 = data_021105ec.mUnk_00[a0]->mUnk_06 - data_021105ec.mUnk_00[0xe]->mUnk_06;
        if (v10 * v10 + v9 * v9 < v6) {
            if ((v3->mUnk_24 & 1) == 0) {
                for (v11 = 0; v11 < v3->mUnk_34; v11++) {
                    if (func_0204f98c(data_021105ec.mUnk_00[a0], data_021105ec.mUnk_00[v11 + 5], 0) != 0 &&
                        a0 != v11 + 5) {
                        v5 = 1;
                        break;
                    }
                }
            }
            if (v5 == 1) {
                v12 = a3 * 2;
                for (v14 = 0; v14 < 0x2710; v14++) {
                    v18 = 1;
                    data_021105ec.mUnk_00[a0]->mUnk_06 =
                        data_021105ec.mUnk_00[0xe]->mUnk_06 - a3 + func_0204faf0_inline(v12);
                    data_021105ec.mUnk_00[a0]->mUnk_08 =
                        data_021105ec.mUnk_00[0xe]->mUnk_08 - a3 + func_0204faf0_inline(v12);
                    for (v23 = 0; v23 < v3->mUnk_34; v23++) {
                        if (func_0204f98c(data_021105ec.mUnk_00[a0], data_021105ec.mUnk_00[v23 + 5], 0) != 0 &&
                            a0 != v23 + 5) {
                            v18 = 0;
                            break;
                        }
                    }
                    v9 = data_021105ec.mUnk_00[a0]->mUnk_08 - data_021105ec.mUnk_00[0xe]->mUnk_08;
                    v10 = data_021105ec.mUnk_00[a0]->mUnk_06 - data_021105ec.mUnk_00[0xe]->mUnk_06;
                    if (v10 * v10 + v9 * v9 < v6 && v18 == 1) {
                        break;
                    }
                }
                if (v14 == 0x2710) {
                    v3->mUnk_28 = -1;
                    func_0204f804();
                    data_021105ec.mUnk_00[a0]->mUnk_06 = v3->mUnk_52;
                    data_021105ec.mUnk_00[a0]->mUnk_08 = v3->mUnk_54;
                    data_021105ec.mUnk_00[a0]->mUnk_0a = v3->mUnk_56;
                    return 0;
                }
            }
            if (v3->mUnk_38[a0] == 0) {
                v3->mUnk_32++;
                v3->mUnk_36++;
            }
            if (v3->mUnk_32 >= a1) {
                v3->mUnk_24 |= a2;
                v3->mUnk_32 = 0;
            }
            if (a4 != 0) {
                PlaySoundEffect(a4);
            }
            if (a0 == 0) {
                data_021105ec.mUnk_00[a0]->mUnk_0a = 3;
            } else {
                data_021105ec.mUnk_00[a0]->mUnk_0a = 0x10;
            }
            v3->mUnk_38[a0] = 1;
        } else {
            data_021105ec.mUnk_00[a0]->mUnk_06 = v3->mUnk_52;
            data_021105ec.mUnk_00[a0]->mUnk_08 = v3->mUnk_54;
            data_021105ec.mUnk_00[a0]->mUnk_0a = v3->mUnk_56;
        }
        v3->mUnk_28 = -1;
        func_0204f804();
    }
    return 0;
}

void func_0204f9f4(void) {
    struct Unk0204faf0Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    struct Unk021139dc *v5;
    struct Unk021139dc *v6;

    v1 = GetCurrentTask();
    func_0206e764();
    v2 = v1->mUnk_24;
    if ((v2 & 8) != 0 && (v2 & 4) != 0) {
        for (v3 = 0; v3 < 3; v3++) {
            v4 = v3 + 0xf;
            if (func_0202bdf4(data_021105ec.mUnk_00[v4]) != 0) {
                v5 = func_0206eab8();
                v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
                if ((u16) ((u32) ((v5->mUnk_00 >> 0x10) * 0xa) >> 0x10) == 0) {
                    func_0202bfe4(data_021105ec.mUnk_00[v4], 6);
                    v6 = func_0206eab8();
                    v6->mUnk_00 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
                    data_021105ec.mUnk_00[v4]->mUnk_06 = (u16) ((u32) ((v6->mUnk_00 >> 0x10) * 0x50) >> 0x10) + 0x58;
                }
            }
        }
    }
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

s32 func_0204f98c(void *a0, void *a1, s32 a2) {
    struct Unk0202add4 b0;
    struct Unk0202add4 b8;

    func_0202ae20(a0, &b0);
    func_0202ae20(a1, &b8);
    b0.mUnk_00 = b0.mUnk_00 + a2;
    b0.mUnk_04 = b0.mUnk_04 - a2;
    b0.mUnk_02 = b0.mUnk_02 + a2;
    b0.mUnk_06 = b0.mUnk_06 - a2;
    return func_0202add4(&b0, &b8);
}

void func_0204f804(void) {
    s32 v1;
    s32 v2;
    s32 v3;

    v1 = ((struct Unk0204faf0Z *) GetCurrentTask())->mUnk_24;
    if ((v1 & 1) == 0) {
        func_0202b014(data_021105ec.mUnk_00[0x12], 0xe6, 0x1e, 1);
        return;
    }
    if ((v1 & 2) == 0) {
        func_0202bfe4(data_021105ec.mUnk_00[0x12], 8);
        func_0202bfe4(data_021105ec.mUnk_00[0x13], 8);
        func_0202b014(data_021105ec.mUnk_00[0x12], 0xa0, 0x5f, 1);
        func_0202b014(data_021105ec.mUnk_00[0x13], 0x5c, 0x91, 1);
        func_0202b014(data_021105ec.mUnk_00[0x14], 0x20, 0x5f, 1);
        func_0202b014(data_021105ec.mUnk_00[0x15], 0x5c, 0x13, 1);
        return;
    }
    if ((v1 & 4) == 0) {
        v2 = 2;
        do {
            v3 = v2 + 0x12;
            v2++;
            data_021105ec.mUnk_00[v3]->mUnk_06 = -0x32;
        } while (v2 < 4);
        func_0202bfe4(data_021105ec.mUnk_00[0x12], 2);
        func_0202bfe4(data_021105ec.mUnk_00[0x13], 0xa);
        func_0202b014(data_021105ec.mUnk_00[0x12], 0xb4, 0, 1);
        func_0202b014(data_021105ec.mUnk_00[0x13], 0x82, 0x3c, 1);
        return;
    }
    data_021105ec.mUnk_00[0x13]->mUnk_06 = -0x32;
    func_0202bfe4(data_021105ec.mUnk_00[0x12], 8);
    func_0202b014(data_021105ec.mUnk_00[0x12], 0x14, 0xa2, 1);
}

void func_0204f73c(void) {
    struct Unk0204f73cZ *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = GetCurrentTask();
    v2 = func_020197fc();
    v1->mUnk_30 = 1;
    v3 = v2->mUnk_14;
    if (v3 >= 0xd) {
        v3 = 0xc;
    }
    data_021102c8 = v3;
    if (v3 == 2) {
        data_021102c8 = 1;
    }
    func_0204f588();
    func_0204f49c();
    func_0206df2c();
    AddTask(func_0202caf0, 0xff01);
    AddTask(func_0206e77c, 5);
    AddTask(func_0206e494, 5);
    AddCommonTasks(1);
    func_020380f0(0);
    AddTask(func_0204f3d4, 0x10)->mUnk_30 = v1->mUnk_30;
    v1->mUnk_00 = func_02038100;
    v1->mUnk_14 = func_0204f700;
    func_0202c1a0(1);
}

void func_0204f700(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0x31; v1++) {
        data_0211031c.mUnk_00[v1] = 0;
    }
    func_0204f468();
}

s32 func_0204f588(void) {
    struct Unk0204f73cZ *v3 = GetCurrentTask();
    s32 v1;
    s32 v5;
    struct Unk02019338 b4[3] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_a00b.NCGR", 0, "data/com/bg/MG_bg02_a00b.NSCR"}, 0, 1, 5},
        {{3, "data/com/bg/MG_bg02_a00a.NCGR", "data/com/bg/MG_bg02_a00a.NCLR", "data/com/bg/MG_bg02_a00a.NSCR"},
         0,
         0,
         1},
    };

    if (v3->mUnk_30 == 0) {
        v1 = 2;
    } else {
        v1 = 0;
    }
    OS_SPrintf((char *) (b4[0].mUnk_00.mUnk_04 + 0x12), data_020ba858, v1);
    OS_SPrintf((char *) (b4[0].mUnk_00.mUnk_08 + 0x12), data_020ba868, v1);
    OS_SPrintf((char *) (b4[0].mUnk_00.mUnk_0c + 0x12), data_020ba878, v1);
    func_0202c490();
    func_0202c3c4();
    if (data_021102c8 != 0xb) {
        LoadBackground(&b4[0], 0);
    } else {
        LoadBackground(&b4[2], 0);
    }
    if (v3->mUnk_30 == 0 || data_021102c8 == 0xb) {
        LoadBackground(&b4[1], 0);
    }
    func_02038554();
    LoadPaletteRange(0, 1, 5, 8, data_020ba888);
    if (v3->mUnk_30 == 0 || data_021102c8 == 0xb) {
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    } else {
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    }
    v5 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v5;
    return v5;
}

void func_0204f49c(void) {
    void *v1 = GetCurrentTask();
    struct Unk020226d0 b0[5] = {
        {{0, 0, "data/tonaki/obj/MG005_sp11.NCBR", "data/tonaki/obj/MG005_sp11.NCER", "data/tonaki/obj/MG005_sp11.NANR",
          "data/tonaki/obj/MG005_sp11.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", 0, "data/com/obj/MG_a_ksp01.NCLR"}},
        {{2, "data/com/obj/MG012_up00.NCGR", 0, "data/com/obj/MG012_up00.NCER", "data/com/obj/MG012_up00.NANR",
          "data/com/obj/MG012_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 20992, 1024}},
    };

    func_020379c8(&b0[0], 0x18, data_021102c8 + 0xa);
    if (data_021102c8 == 0xb) {
        func_020379c8(&b0[1], 0x15, 0);
    } else {
        func_020379c8(&b0[1], 0x15, 1);
    }
    LoadPictureFiles(&b0[0], &data_021103e0);
    LoadPictureFiles(&b0[1], &data_02110448);
    LoadPictureFiles(&b0[3], &data_02110518);
    LoadPictureFiles(&b0[4], &data_02110580);
    LoadPictureFiles(&b0[2], &data_021104b0);
    func_020383bc(0);
    LoadFontPalette(3);
}
