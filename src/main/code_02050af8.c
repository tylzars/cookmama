#include "main/code_02050af8.h"
#include "code_020084c8.h"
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
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0204ff68.h"
#include "main/code_020517bc.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk020bac26 data_020bac24[3] = {{300, 400, 5}, {480, 360, 6}, {600, 320, 8}};
struct Unk02050d6cV data_020baeb8[8] = {{-72, -16}, {-48, -32}, {0, -24}, {0x20, 0x10},
                                        {0x38, 8},  {-56, 0},   {-8, 8},  {0x18, 8}};
struct Unk020d34c4 data_021109cc;
struct Unk020d3328 *data_02110b70;

u8 data_020baed8[32] = "data/com/bg/MG_bg01_b00b.NCLR";
struct Unk02050d6cU data_021108bc;
struct Unk021108c4 data_021108c4[8];
struct Unk020d34c4 data_02110964;
struct Unk020d34c4 data_02110a34;
struct Unk020d34c4 data_02110a9c;
struct Unk020d34c4 data_02110b04;
s32 data_02110b6c;

void func_0205168c(void) {
    struct Unk02051618Z *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;

    v1 = GetCurrentTask();
    v1->mUnk_28++;
    if (v1->mUnk_28 < 0x14) {
        return;
    }
    func_0206dc78(1);
    func_0202b1a0(&data_02110b7c.mUnk_10);
    v2 = func_0202b024(1, &data_02110c04, 1, -1, 0);
    data_02110b7c.mUnk_10 = v2;
    func_0202b014(v2, 0xc8, 0x3c, 3);
    func_0202b1a0(&data_02110b7c.mUnk_18);
    v3 = func_0202b024(1, &data_02110b9c, 4, -1, 0);
    data_02110b7c.mUnk_18 = v3;
    v4 = data_02110b7c.mUnk_10;
    func_0202b014(v3, v4->mUnk_06, v4->mUnk_08, (s16) (v4->mUnk_0a - 1));
    v5 = data_02110b7c.mUnk_10;
    func_0202b014(data_02110b7c.mUnk_1c, (s16) (v5->mUnk_06 + 0x58), (s16) (v5->mUnk_08 + 0x60),
                  (s16) (data_02110b7c.mUnk_00[0]->mUnk_0a - 1));
    v1->mUnk_28 = 0;
    v1->mUnk_00 = func_02051e14;
}

void func_02051618(void) {
    struct Unk02051618Z *v1;
    s32 v2;
    s32 v3;
    struct Unk020d3328 *v4;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_2c;
    v3 = (v2 >= 3 && (v1->mUnk_24 & 0x40) == 0) ? 0 : v2 >= 1 ? 1 : 2;
    v4 = data_02110b70;
    if (v4->mUnk_16 == 4) {
        v4->mUnk_30.mUnk_02 = v2;
        data_02110b70->mUnk_30.mUnk_04 = 1;
    }
    func_0203773c(v3);
    func_02038384(0);
    v1->mUnk_00 = func_020515d4;
}

void func_020515d4(void) {
    struct Unk02031a8cZ *v1;

    v1 = GetCurrentTask();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    data_02110b6c = 0;
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_02051534(void) {
    struct Unk0202f834Z *v1;
    struct Unk020d3328 *v2;

    v1 = GetCurrentTask();
    v2 = func_020197fc();
    func_02051450();
    func_02051374();
    AddTask(func_0202caf0, 0xff01);
    AddTask(func_0206e77c, 5);
    AddTask(func_0206e494, 5);
    v2->mUnk_1c = 1;
    AddCommonTasks(1);
    func_020380f0(0);
    AddTask(func_020511f4, 0x10);
    v1->mUpdateCallback = func_02038100;
    v1->mExitCallback = func_020514f8;
    func_0202c1a0(1);
}

void func_020514f8(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 2; v1++) {
        data_021108bc.mUnk_00[v1] = 0;
    }
    func_02051340();
}

s32 func_02051450(void) {
    s32 v1;
    struct Unk02019338 b4[2] = {
        {{3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_b00b.NCGR", 0, "data/com/bg/MG_bg01_b00b.NSCR"}, 0, 1, 4},
    };

    func_0202c490();
    func_0202c3c4();
    func_02038554();
    LoadBackground(&b4[0], 0);
    LoadBackground(&b4[1], 0);
    LoadPaletteRange(0, 1, 5, 8, data_020baed8);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_02051374(void) {
    s32 v3;
    struct Unk020226d0 b4[5] = {
        {{0, 0, "data/tonaki/obj/MG042_sp00.NCBR", "data/tonaki/obj/MG042_sp00.NCER", "data/tonaki/obj/MG042_sp00.NANR",
          "data/tonaki/obj/MG042_sp00.NCLR"}},
        {{1, "data/tonaki/obj/MG042_sp00.NCGR", 0, "data/tonaki/obj/MG042_sp00.NCER", "data/tonaki/obj/MG042_sp00.NANR",
          "data/tonaki/obj/MG042_sp00.NCLR"}},
        {{1, "data/tonaki/obj/MG042_sp10.NCGR", 0, "data/tonaki/obj/MG042_sp10.NCER", 0,
          "data/tonaki/obj/MG042_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    v3 = func_020197fc()->mUnk_14;
    if (v3 >= 2) {
        v3 = 1;
    }
    func_020379c8(&b4[2], 0x18, v3 + 0xa);
    LoadPictureFiles(&b4[0], &data_02110964);
    LoadPictureFiles(&b4[2], &data_02110a34);
    LoadPictureFiles(&b4[1], &data_021109cc);
    LoadPictureFiles(&b4[3], &data_02110a9c);
    LoadPictureFiles(&b4[4], &data_02110b04);
    func_020383bc(0);
    LoadPaletteRange(1, 1, 5, 1, b4[2].mUnk_00.mUnk_14);
    func_02037fd8(&data_02110b04);
    LoadFontPalette(3);
}

void func_02051340(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02110964;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 5);
}

void func_020511f4(void) {
    struct Unk02050af8Z *v1 = GetCurrentTask();
    struct Unk020d3328 *v2;
    struct Unk021139dc *v4;
    s32 v5;
    char *b0[5] = {"Remember!", "Remember!", "Remember!", "Remember!", "Remember!"};

    v2 = func_020197fc();
    data_021108b8 = &v2->mUnk_30;
    data_021108b8->mUnk_01 = 3;
    if (v2->mUnk_16 != 4) {
        v1->mUnk_44 = 0x12c;
        v4 = func_0206eab8();
        v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
        v1->mUnk_2c = (s16) ((u16) (((v4->mUnk_00 >> 0x10) * 2) >> 0x10) + 2);
    } else {
        v1->mUnk_44 = data_020bac24[data_021108b8->mUnk_00].mUnk_00;
        v1->mUnk_2c = data_020bac24[data_021108b8->mUnk_00].mUnk_04;
    }
    v1->mUnk_30 = 0;
    v1->mUnk_24 = 0;
    for (v5 = 0; v5 < 8; v5++) {
        v1->mUnk_34[v5] = 0;
    }
    func_02051090();
    func_02050d6c();
    AddTask(func_02038288, 0x15);
    func_02038384(1);
    func_02038394(v1->mUnk_44);
    func_02037f5c(b0[GetLanguage()]);
    v1->mUnk_00 = func_020510d8;
}

void func_020510d8(void) {
    struct Unk02050af8Z *v1;
    struct Unk021139ac *v2;
    struct Unk020d3328 *v3;
    s32 v5;

    v1 = GetCurrentTask();
    v2 = func_0206e764();
    v3 = func_020197fc();
    v1->mUnk_28 = v1->mUnk_28 + 1;
    if ((v2->mUnk_04 != 1 || v1->mUnk_28 < 6) && v1->mUnk_28 < v1->mUnk_44) {
        return;
    }
    StopSound(0xe);
    StopSound(0xf);
    StopSound(0x10);
    v1->mUnk_28 = 0;
    func_02038384(0);
    func_0203830c(0);
    for (v5 = 0; v5 < v1->mUnk_2c; v5++) {
        data_021108c4[v5].mUnk_00->mUnk_1a = 0;
    }
    if (v3->mUnk_16 != 4) {
        func_02038394((s16) (v1->mUnk_2c * 0x5a));
    } else {
        func_02038394(data_020bac24[data_021108b8->mUnk_00].mUnk_02);
    }
    func_020197fc()->mUnk_1c = 0;
    v1->mUnk_00 = func_020510a4;
}

void func_020510a4(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (func_0201e140() != 0) {
        return;
    }
    func_02037f40();
    func_02038384(1);
    *v1 = func_02050af8;
}

s32 func_02051090(void) {
    return func_02019b4c(&data_02110b04);
}

static inline u16 func_02050d6c_inline(u16 a0) {
    struct Unk021139dc *v1;

    v1 = func_0206eab8();
    v1->mUnk_00 = v1->mUnk_04 * v1->mUnk_00 + v1->mUnk_08;
    return ((v1->mUnk_00 >> 0x10) * a0) >> 0x10;
}

void func_02050d6c(void) {
    struct Unk02050af8Z *v1;
    u32 v2;
    s32 v4;
    u16 v8;

    v1 = GetCurrentTask();
    data_021108bc.mUnk_00[0] = func_0202b024(3, &data_02110a34, 0, -1, 0);
    func_0202b014(data_021108bc.mUnk_00[0], 0x80, 0x60, 2);
    data_021108bc.mUnk_00[1] = func_0202b024(3, &data_02110a34, 1, -1, 0);
    func_0202b014(data_021108bc.mUnk_00[1], 0x80, 0x60, 0);
    func_0202bd2c(data_021108bc.mUnk_00[1]);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0xe000) | 0x8000;
    v2 = (reg_G2_WINOUT & ~0x3f00) | 0x1700;
    reg_G2_WINOUT = v2 | 0x2000;
    v2 = (reg_G2_WINOUT & ~0x3f) | 0xd;
    reg_G2_WINOUT = v2 | 0x20;
    for (v4 = 0; v4 < v1->mUnk_2c; v4++) {
        do {
            v8 = func_02050d6c_inline(8);
        } while (v1->mUnk_34[v8] == 1);
        v1->mUnk_34[v8] = 1;
        data_021108c4[v4].mUnk_0c = func_02050d6c_inline(2);
        data_021108c4[v4].mUnk_00 = func_0202b024(1, &data_02110964, 0, data_021108c4[v4].mUnk_0c + 4, 8);
        data_021108c4[v4].mUnk_00->mUnk_06 = data_021108bc.mUnk_00[0]->mUnk_06 + data_020baeb8[v8].mUnk_00;
        data_021108c4[v4].mUnk_00->mUnk_06 += (s16) func_02050d6c_inline(8);
        data_021108c4[v4].mUnk_00->mUnk_08 = data_021108bc.mUnk_00[0]->mUnk_08 + data_020baeb8[v8].mUnk_02;
        data_021108c4[v4].mUnk_00->mUnk_08 += (s16) func_02050d6c_inline(8);
        data_021108c4[v4].mUnk_00->mUnk_0a = 2;
        if (data_021108c4[v4].mUnk_0c == 1) {
            data_021108c4[v4].mUnk_06 = data_021108c4[v4].mUnk_00->mUnk_08 - 0x14;
            data_021108c4[v4].mUnk_0a = data_021108c4[v4].mUnk_00->mUnk_08 + 0x14;
            data_021108c4[v4].mUnk_04 = data_021108c4[v4].mUnk_00->mUnk_06 - 0x20;
            data_021108c4[v4].mUnk_08 = data_021108c4[v4].mUnk_00->mUnk_06 + 0x20;
        } else {
            data_021108c4[v4].mUnk_06 = data_021108c4[v4].mUnk_00->mUnk_08 - 0x20;
            data_021108c4[v4].mUnk_0a = data_021108c4[v4].mUnk_00->mUnk_08 + 0x20;
            data_021108c4[v4].mUnk_04 = data_021108c4[v4].mUnk_00->mUnk_06 - 0x14;
            data_021108c4[v4].mUnk_08 = data_021108c4[v4].mUnk_00->mUnk_06 + 0x14;
        }
        data_021108c4[v4].mUnk_10 = 0;
    }
}

void func_02050af8(void) {
    struct Unk02050af8Z *v1;
    struct Unk0211399c *v2;
    s32 v4;

    v1 = GetCurrentTask();
    v2 = func_0206e770();
    if ((v1->mUnk_24 & 2) == 0) {
        for (v4 = 0; v4 < v1->mUnk_2c; v4++) {
            if ((data_021108c4[v4].mUnk_10 & 1) == 0) {
                if (data_021108c4[v4].mUnk_0c == 0) {
                    if (v2->mUnk_04 == 1 && data_021108c4[v4].mUnk_04 <= v2->mUnk_00 &&
                        v2->mUnk_00 <= data_021108c4[v4].mUnk_08) {
                        if (v2->mUnk_02 < data_021108c4[v4].mUnk_06 + 0xa) {
                            data_021108c4[v4].mUnk_10 |= 4;
                        }
                        if (v2->mUnk_02 > data_021108c4[v4].mUnk_0a - 0xa) {
                            data_021108c4[v4].mUnk_10 |= 8;
                        }
                    } else {
                        if ((data_021108c4[v4].mUnk_10 & 4) != 0) {
                            data_021108c4[v4].mUnk_10 &= 0xfffb;
                        }
                        if ((data_021108c4[v4].mUnk_10 & 8) != 0) {
                            data_021108c4[v4].mUnk_10 &= 0xfff7;
                        }
                    }
                } else {
                    if (v2->mUnk_04 == 1 && data_021108c4[v4].mUnk_06 <= v2->mUnk_02 &&
                        v2->mUnk_02 <= data_021108c4[v4].mUnk_0a) {
                        if (v2->mUnk_00 < data_021108c4[v4].mUnk_04 + 0xa) {
                            data_021108c4[v4].mUnk_10 |= 4;
                        }
                        if (v2->mUnk_00 > data_021108c4[v4].mUnk_08 - 0xa) {
                            data_021108c4[v4].mUnk_10 |= 8;
                        }
                    } else {
                        if ((data_021108c4[v4].mUnk_10 & 4) != 0) {
                            data_021108c4[v4].mUnk_10 &= 0xfffb;
                        }
                        if ((data_021108c4[v4].mUnk_10 & 8) != 0) {
                            data_021108c4[v4].mUnk_10 &= 0xfff7;
                        }
                    }
                }
                if ((data_021108c4[v4].mUnk_10 & 4) != 0 && (data_021108c4[v4].mUnk_10 & 8) != 0) {
                    PlaySoundEffect(0x75);
                    if (data_021108c4[v4].mUnk_0c == 0) {
                        func_0202bfe4(data_021108c4[v4].mUnk_00, 6);
                    } else {
                        func_0202bfe4(data_021108c4[v4].mUnk_00, 7);
                    }
                    data_021108c4[v4].mUnk_00->mUnk_1a = 0x1f;
                    data_021108c4[v4].mUnk_10 |= 1;
                    v1->mUnk_24 |= 2;
                    v1->mUnk_30++;
                    AddTask(func_02050a1c, 0x15)->mUnk_24 = v4;
                    break;
                }
            }
        }
    } else if (v2->mUnk_04 != 1) {
        v1->mUnk_24 &= 0xfffd;
    }
    if (v1->mUnk_30 != v1->mUnk_2c && func_02038374() != 2) {
        return;
    }
    func_0205094c();
}
