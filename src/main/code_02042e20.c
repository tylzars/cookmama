#include "main/code_02042e20.h"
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
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_020422b4.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

u8 data_020b84d8[36] = "data/tonaki/bg/MG_bg54_a00b.NCLR";
struct Unk020d34c4 data_0210e69c;
struct Unk020d34c4 data_0210e704;
struct Unk020d34c4 data_0210e76c;

void func_02043ac0(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 4; v1++) {
        (&data_0210e68c.mUnk_00)[v1] = 0;
    }
    func_02043928();
}

s32 func_020439f0(void) {
    s32 v1;
    struct Unk02019338 b4[2] = {
        {{3, "data/com/bg/MG_bg00_a00a.NCGR", "data/com/bg/MG_bg00_a00a.NCLR", "data/com/bg/MG_bg00_a00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/tonaki/bg/MG_bg54_a00b.NCGR", 0, "data/tonaki/bg/MG_bg54_a00b.NSCR"}, 0, 1, 4},
    };

    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4(&b4[0], 0);
    func_0202e4c4(&b4[1], 0);
    func_0202e404(0, 1, 5, 8, data_020b84d8);
    if (data_0210e688 != 2) {
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    } else {
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    }
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_0204395c(void) {
    struct Unk020226d0 b0[3] = {
        {{0, 0, "data/tonaki/obj/MG052_sp10.NCBR", "data/tonaki/obj/MG052_sp10.NCER", "data/tonaki/obj/MG052_sp10.NANR",
          "data/tonaki/obj/MG052_sp10.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}},
    };

    func_020379c8(&b0[0], 0x18, data_0210e688 + 0xa);
    func_0202e0b8(&b0[0], &data_0210e69c);
    func_0202e0b8(&b0[1], &data_0210e704);
    func_0202e0b8(&b0[2], &data_0210e76c);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_02043928(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210e69c;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 3);
}

void func_020438c4(void) {
    struct Unk020434f0Z *v1;

    v1 = func_0202f368();
    v1->mUnk_24 = 0;
    v1->mUnk_28 = 0;
    v1->mUnk_30 = 0;
    v1->mUnk_32 = 0;
    v1->mUnk_34 = 0;
    v1->mUnk_36 = 0;
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038384(0);
    func_02038394(0x2ee);
    func_02043880();
    func_02043758();
    v1->mUnk_00 = (s32(*)()) func_02043894;
}

void func_02043894(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = (s32(*)()) func_020434f0;
}

s32 func_02043880(void) {
    return func_02019b4c(&data_0210e76c);
}

void func_02043758(void) {
    data_0210e68c.mUnk_00 = func_0202b024(1, &data_0210e69c, 2, -1, 1);
    func_0202b014(data_0210e68c.mUnk_00, 0x80, 0x60, 5);
    data_0210e68c.mUnk_00->mUnk_0c = data_020b849c[data_0210e688].mUnk_04;
    data_0210e68c.mUnk_00->mUnk_0e = data_020b849c[data_0210e688].mUnk_06;
    data_0210e68c.mUnk_08 = func_0202b024(1, &data_0210e69c, 5, -1, 0);
    func_0202b014(data_0210e68c.mUnk_08, 0x80, 0x60, 4);
    data_0210e68c.mUnk_0c = func_0202b024(1, &data_0210e69c, 0, -1, 0);
    func_0202b014(data_0210e68c.mUnk_0c, 0x80, 0x60, 4);
    data_0210e68c.mUnk_04 = func_0202b024(1, &data_0210e69c, 0x14, -1, 0);
    func_0202b014(data_0210e68c.mUnk_04, -0xc8, 0x60, 3);
}

void func_020434f0(void) {
    struct Unk020434f0Z *v1;
    struct Unk0210bc6c *v2;
    s32 v4;
    struct Unk0211399c *v5;
    u16 v6;
    s32 v7;
    u16 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    s32 v17;
    s32 v18;
    s32 v19;

    v1 = func_0202f368();
    v5 = func_0206e770();
    v2 = data_0210e68c.mUnk_00;
    v4 = v2->mUnk_0c * data_020b849c[data_0210e688].mUnk_00;
    v6 = v4 / 0x1000;
    v7 = v2->mUnk_0e * data_020b849c[data_0210e688].mUnk_02;
    v8 = v7 / 0x1000;
    v9 = data_020b849c[data_0210e688].mUnk_08;
    v10 = data_020b849c[data_0210e688].mUnk_0a;
    v11 = data_020b849c[data_0210e688].mUnk_10;
    v12 = data_020b849c[data_0210e688].mUnk_12;
    if (func_02038374() == 2 || v6 + v8 >= v11 + v12) {
        func_02042cfc();
        return;
    }
    if (func_0202ac30(data_0210e68c.mUnk_00, 0) != 0) {
        v1->mUnk_2c = v5->mUnk_00;
        v1->mUnk_2e = v5->mUnk_02;
        v1->mUnk_24 = v1->mUnk_24 | 1;
    }
    if (v5->mUnk_04 != 1 || (v1->mUnk_24 & 1) == 0) {
        v13 = v1->mUnk_24;
        if ((v13 & 1) != 0) {
            v1->mUnk_24 = v13 & 0xfffe;
        }
        return;
    }
    v14 = v1->mUnk_2e;
    v15 = v5->mUnk_02;
    if (v15 <= v14 - 8 || v14 + 8 <= v15) {
        v16 = v1->mUnk_32;
        if (v16 >= v10) {
            data_0210e68c.mUnk_08->mUnk_06 = -0xc8;
        } else {
            func_0202c03c(data_0210e68c.mUnk_08, v16 + 6);
        }
        func_0202c03c(data_0210e68c.mUnk_04, v1->mUnk_36 + 0x14);
        data_0210e68c.mUnk_04->mUnk_06 = 0x80;
        data_0210e68c.mUnk_04->mUnk_08 = v5->mUnk_02;
        v1->mUnk_00 = (s32(*)()) func_02042e20;
        return;
    }
    v17 = v1->mUnk_2c;
    v18 = v5->mUnk_00;
    if (v18 > v17 - 5 && v17 + 5 > v18) {
        return;
    }
    v19 = v1->mUnk_30;
    if (v19 >= v9) {
        data_0210e68c.mUnk_08->mUnk_06 = -0xc8;
    } else {
        func_0202c03c(data_0210e68c.mUnk_08, v19 + 0xb);
    }
    func_0202c03c(data_0210e68c.mUnk_04, v1->mUnk_34 + 0x12);
    data_0210e68c.mUnk_04->mUnk_06 = v5->mUnk_00;
    data_0210e68c.mUnk_04->mUnk_08 = 0x60;
    v1->mUnk_00 = (s32(*)()) func_02043188;
}

void func_02043188(void) {
    struct Unk020434f0Z *v1;
    struct Unk0210bc6c *v2;
    s32 v4;
    struct Unk0211399c *v5;
    u16 v6;
    s32 v7;
    u16 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    struct Unk0210bc6c *v17;
    s32 v18;
    s32 v19;
    s32 v20;
    s32 v21;
    s32 v22;

    v1 = func_0202f368();
    v5 = func_0206e770();
    v2 = data_0210e68c.mUnk_00;
    v4 = v2->mUnk_0c * data_020b849c[data_0210e688].mUnk_00;
    v6 = v4 / 0x1000;
    v7 = v2->mUnk_0e * data_020b849c[data_0210e688].mUnk_02;
    v8 = v7 / 0x1000;
    v9 = data_020b849c[data_0210e688].mUnk_08;
    v10 = data_020b849c[data_0210e688].mUnk_0a;
    v11 = data_020b849c[data_0210e688].mUnk_10;
    v12 = data_020b849c[data_0210e688].mUnk_12;
    if (func_02038374() == 2 || v6 + v8 >= v11 + v12) {
        func_02042cfc();
        return;
    }
    if (v5->mUnk_04 != 1) {
        data_0210e68c.mUnk_04->mUnk_06 = -0xc8;
        v13 = v1->mUnk_30;
        if (v13 < v9 && v1->mUnk_32 < v10) {
            func_0202c03c(data_0210e68c.mUnk_08, 5);
        } else if (v1->mUnk_32 < v10) {
            func_0202c03c(data_0210e68c.mUnk_08, 6);
        } else if (v13 < v9) {
            func_0202c03c(data_0210e68c.mUnk_08, 0xb);
        }
        if (v1->mUnk_30 < v9 || v1->mUnk_32 < v10) {
            data_0210e68c.mUnk_08->mUnk_06 = 0x80;
        } else {
            data_0210e68c.mUnk_08->mUnk_06 = -0xc8;
        }
        v14 = v1->mUnk_24;
        if ((v14 & 2) != 0) {
            v1->mUnk_24 = v14 & 0xfffd;
        }
        v15 = v1->mUnk_24;
        if ((v15 & 4) != 0) {
            v1->mUnk_24 = v15 & 0xfffb;
        }
        v1->mUnk_00 = (s32(*)()) func_020434f0;
        return;
    }
    data_0210e68c.mUnk_04->mUnk_06 = v5->mUnk_00;
    if (data_0210e68c.mUnk_04->mUnk_06 <= data_0210e68c.mUnk_00->mUnk_06 - v6) {
        data_0210e68c.mUnk_04->mUnk_06 = data_0210e68c.mUnk_00->mUnk_06 - v6;
        v1->mUnk_24 |= 2;
    } else if (data_0210e68c.mUnk_04->mUnk_06 >= data_0210e68c.mUnk_00->mUnk_06 + v6) {
        data_0210e68c.mUnk_04->mUnk_06 = data_0210e68c.mUnk_00->mUnk_06 + v6;
        v1->mUnk_24 |= 4;
    }
    v16 = v1->mUnk_24;
    if ((v16 & 2) != 0 && (v16 & 4) != 0 && v6 < v11) {
        v1->mUnk_24 = v16 & 0xfffd;
        v1->mUnk_24 = v1->mUnk_24 & 0xfffb;
        func_0202ec14(0x1e);
        v17 = data_0210e68c.mUnk_00;
        v17->mUnk_0c = v17->mUnk_0c + 0x199;
        v18 = v1->mUnk_30;
        if (v18 < v9) {
            v19 = data_0210e68c.mUnk_00->mUnk_0c * (data_020b849c[data_0210e688].mUnk_00 << 1);
            if ((u16) (v19 / 0x1000) >= data_0210e68c.mUnk_08->mUnk_14) {
                v1->mUnk_30 = v18 + 1;
                v20 = v1->mUnk_30;
                if (v20 >= v9) {
                    data_0210e68c.mUnk_08->mUnk_06 = -0xc8;
                } else {
                    func_0202c03c(data_0210e68c.mUnk_08, v20 + 0xb);
                }
            }
        }
    }
    v21 = v1->mUnk_2c;
    v22 = data_0210e68c.mUnk_04->mUnk_06;
    if (v22 > v21 - 3 && v21 + 3 > v22) {
        return;
    }
    v1->mUnk_34 = v1->mUnk_34 ^ 1;
    func_0202c03c(data_0210e68c.mUnk_04, v1->mUnk_34 + 0x12);
    v1->mUnk_2c = data_0210e68c.mUnk_04->mUnk_06;
}

void func_02042e20(void) {
    struct Unk020434f0Z *v1;
    struct Unk0210bc6c *v2;
    s32 v4;
    struct Unk0211399c *v5;
    s32 v6;
    u16 v7;
    u16 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    struct Unk0210bc6c *v17;
    s32 v18;
    s32 v19;
    s32 v20;
    s32 v21;
    s32 v22;

    v1 = func_0202f368();
    v5 = func_0206e770();
    v2 = data_0210e68c.mUnk_00;
    v4 = v2->mUnk_0c * data_020b849c[data_0210e688].mUnk_00;
    v7 = v4 / 0x1000;
    v6 = v2->mUnk_0e * data_020b849c[data_0210e688].mUnk_02;
    v8 = v6 / 0x1000;
    v9 = data_020b849c[data_0210e688].mUnk_08;
    v10 = data_020b849c[data_0210e688].mUnk_0a;
    v11 = data_020b849c[data_0210e688].mUnk_10;
    v12 = data_020b849c[data_0210e688].mUnk_12;
    if (func_02038374() == 2 || v7 + v8 >= v11 + v12) {
        func_02042cfc();
        return;
    }
    if (v5->mUnk_04 != 1) {
        data_0210e68c.mUnk_04->mUnk_06 = -0xc8;
        v13 = v1->mUnk_30;
        if (v13 < v9 && v1->mUnk_32 < v10) {
            func_0202c03c(data_0210e68c.mUnk_08, 5);
        } else if (v1->mUnk_32 < v10) {
            func_0202c03c(data_0210e68c.mUnk_08, 6);
        } else if (v13 < v9) {
            func_0202c03c(data_0210e68c.mUnk_08, 0xb);
        }
        if (v1->mUnk_30 < v9 || v1->mUnk_32 < v10) {
            data_0210e68c.mUnk_08->mUnk_06 = 0x80;
        } else {
            data_0210e68c.mUnk_08->mUnk_06 = -0xc8;
        }
        v14 = v1->mUnk_24;
        if ((v14 & 2) != 0) {
            v1->mUnk_24 = v14 & 0xfffd;
        }
        v15 = v1->mUnk_24;
        if ((v15 & 4) != 0) {
            v1->mUnk_24 = v15 & 0xfffb;
        }
        v1->mUnk_00 = (s32(*)()) func_020434f0;
        return;
    }
    data_0210e68c.mUnk_04->mUnk_08 = v5->mUnk_02;
    if (data_0210e68c.mUnk_04->mUnk_08 <= data_0210e68c.mUnk_00->mUnk_08 - v8) {
        data_0210e68c.mUnk_04->mUnk_08 = data_0210e68c.mUnk_00->mUnk_08 - v8;
        v1->mUnk_24 |= 2;
    } else if (data_0210e68c.mUnk_04->mUnk_08 >= data_0210e68c.mUnk_00->mUnk_08 + v8) {
        data_0210e68c.mUnk_04->mUnk_08 = data_0210e68c.mUnk_00->mUnk_08 + v8;
        v1->mUnk_24 |= 4;
    }
    v16 = v1->mUnk_24;
    if ((v16 & 2) != 0 && (v16 & 4) != 0 && v8 < v12) {
        v1->mUnk_24 = v16 & 0xfffd;
        v1->mUnk_24 = v1->mUnk_24 & 0xfffb;
        func_0202ec14(0x1e);
        v17 = data_0210e68c.mUnk_00;
        v17->mUnk_0e = v17->mUnk_0e + 0x199;
        v18 = v1->mUnk_32;
        if (v18 < v10) {
            v19 = data_0210e68c.mUnk_00->mUnk_0e * (data_020b849c[data_0210e688].mUnk_02 << 1);
            if ((u16) (v19 / 0x1000) >= data_0210e68c.mUnk_08->mUnk_16) {
                v1->mUnk_32 = v18 + 1;
                v20 = v1->mUnk_32;
                if (v20 >= v10) {
                    data_0210e68c.mUnk_08->mUnk_06 = -0xc8;
                } else {
                    func_0202c03c(data_0210e68c.mUnk_08, v20 + 6);
                }
            }
        }
    }
    v21 = v1->mUnk_2e;
    v22 = data_0210e68c.mUnk_04->mUnk_08;
    if (v22 > v21 - 3 && v21 + 3 > v22) {
        return;
    }
    v1->mUnk_36 = v1->mUnk_36 ^ 1;
    func_0202c03c(data_0210e68c.mUnk_04, v1->mUnk_36 + 0x14);
    v1->mUnk_2e = data_0210e68c.mUnk_04->mUnk_08;
}
