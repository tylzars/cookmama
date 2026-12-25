#include "main/code_0205781c.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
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
#include "main/code_02056b40.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

// non-matching: regs, order: 93 words differ (first +0xc)
s32 func_02057fd8(void) {
    struct Unk02057b18X *v1;
    s32 v2;
    struct Unk0211399c *v3;
    s32 v4;
    s32 v5;
    u16 v6;
    struct Unk0207c53c *v7;
    s32 v8;
    s32 v9;
    s32 v10;
    u16 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    struct Unk02057b18Z *v17;
    s32 v18;
    struct Unk02057b18Z *v19;
    s32 v20;
    s32 v21;
    struct Unk021139dc *v22;
    s32 v23;
    struct Unk021139dc *v24;
    s32 v25;
    u16 v26;
    s32 v27;
    s32 v28;
    u32 v29;

    v1 = func_0202f368();
    v2 = v1->mUnk_6c;
    v3 = func_0206e770();
    if (v2 == 0) {
        if (v3->mUnk_04 == 1 &&
            (u32) (v29 = (u16) (0x10000 - (FX_Atan2Idx(v3->mUnk_02 - 0x60, v3->mUnk_00 - 0x80) + 0x4000))) >= 0x1000 &&
            v29 <= 0x3000) {
            v1->mUnk_6c = 1;
            v1->mUnk_70 = v3->mUnk_00;
            v1->mUnk_78 = v1->mUnk_70;
            v1->mUnk_74 = v3->mUnk_02;
            v1->mUnk_7c = v1->mUnk_74;
            func_0206dc78(2);
        }
    } else if (v2 == 1) {
        if (v3->mUnk_04 != 1) {
            func_0206dc78(1);
            v1->mUnk_6c = 0;
        } else {
            v26 = FX_Atan2Idx(v3->mUnk_02 - (v1->mUnk_74 - 2), v3->mUnk_00 - (v1->mUnk_70 - 2)) + 0x4000;
            if (v26 >= 0x5000 && v26 <= 0x7000) {
                v1->mUnk_70 = v3->mUnk_00;
                v1->mUnk_74 = v3->mUnk_02;
                v27 = v3->mUnk_02 - v1->mUnk_7c;
                v28 = v3->mUnk_00 - v1->mUnk_78;
                if (v28 * v28 + v27 * v27 >= 0x1e40) {
                    v1->mUnk_6c = 2;
                }
            } else {
                func_0206dc78(1);
                v1->mUnk_6c = 0;
            }
        }
    } else if (v2 == 2) {
        if (v1->mUnk_80 == 0) {
            func_0202ec14(0x1d);
            func_0202bfe4(v1->mUnk_20, 0);
            func_0202bea8(v1->mUnk_20, 0x2000);
        }
        v4 = 0;
        v1->mUnk_80 = v1->mUnk_80 + 1;
        v5 = v1->mUnk_80 << 0x10;
        v6 = v5 / 0x16;
        v7 = data_0207c53c;
        v8 = -v7->mUnk_00[(v6 >> 4 << 1) + 1];
        v9 = v8 << 3;
        v10 = v8 << 4;
        v1->mUnk_20->mUnk_06 = v9 / 0x1000 + 0x88;
        v1->mUnk_20->mUnk_08 = v10 / 0x1000 + 0x60;
        do {
            v11 = v4 * 0x10000 + ((u32) (v4 * 0x10000 >> 2) >> 0x1d) >> 3;
            if (func_020197fc()->mUnk_14 == 2) {
                v12 = v4 + 3;
                v13 = v7->mUnk_00[(v11 >> 4 << 1) + 1] << 4;
                v1->mUnk_1c[v12]->mUnk_06 = v13 / 0x1000 + 0x80;
                v14 = -v7->mUnk_00[v11 >> 4 << 1] << 4;
                v1->mUnk_1c[v12]->mUnk_08 = v14 / 0x1000 + 0x60;
            } else {
                v12 = v4 + 3;
                v15 = (0x10 - v1->mUnk_68) * v7->mUnk_00[(v11 >> 4 << 1) + 1];
                v1->mUnk_1c[v12]->mUnk_06 = v15 / 0x1000 + 0x80;
                v16 = (0x10 - v1->mUnk_68) * -v7->mUnk_00[v11 >> 4 << 1];
                v1->mUnk_1c[v12]->mUnk_08 = v16 / 0x1000 + 0x60;
            }
            v17 = v1->mUnk_1c[v12];
            v18 = v7->mUnk_00[((u16) (v6 + v11) >> 4 << 1) + 1] << 3;
            v17->mUnk_06 = v17->mUnk_06 + (v18 + ((u32) (v18 >> 0xb) >> 0x14) << 4 >> 0x10);
            v19 = v1->mUnk_1c[v12];
            v20 = v4 + 0xb;
            v21 = -v7->mUnk_00[(u16) (v6 + v11) >> 4 << 1] << 3;
            v19->mUnk_08 = v19->mUnk_08 + (v21 + ((u32) (v21 >> 0xb) >> 0x14) << 4 >> 0x10);
            v1->mUnk_1c[v20]->mUnk_06 = v1->mUnk_1c[v12]->mUnk_06;
            v1->mUnk_1c[v20]->mUnk_08 = v1->mUnk_1c[v12]->mUnk_08;
            if (v1->mUnk_80 == 0xb) {
                v22 = func_0206eab8();
                v22->mUnk_00 = v22->mUnk_04 * v22->mUnk_00 + v22->mUnk_08;
                v23 = (u16) ((u32) ((v22->mUnk_00 >> 0x10) * 3) >> 0x10) * 0x418;
                v1->mUnk_1c[v12]->mUnk_0c = 0x1000 - v23 / 2;
                v24 = func_0206eab8();
                v24->mUnk_00 = v24->mUnk_04 * v24->mUnk_00 + v24->mUnk_08;
                v25 = (u16) ((u32) ((v24->mUnk_00 >> 0x10) * 3) >> 0x10) * 0x418;
                v1->mUnk_1c[v12]->mUnk_0e = 0x1000 - v25 / 2;
                v1->mUnk_1c[v20]->mUnk_0c = v1->mUnk_1c[v12]->mUnk_0c;
                v1->mUnk_1c[v20]->mUnk_0e = v1->mUnk_1c[v12]->mUnk_0e;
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

// non-matching: regs, order: 93 words differ (first +0xc)
s32 func_02057b18(void) {
    struct Unk02057b18X *v1;
    s32 v2;
    struct Unk0211399c *v3;
    s32 v4;
    s32 v5;
    u16 v6;
    struct Unk0207c53c *v7;
    s32 v8;
    s32 v9;
    s32 v10;
    u16 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    struct Unk02057b18Z *v17;
    s32 v18;
    struct Unk02057b18Z *v19;
    s32 v20;
    s32 v21;
    struct Unk021139dc *v22;
    s32 v23;
    struct Unk021139dc *v24;
    s32 v25;
    u16 v26;
    s32 v27;
    s32 v28;
    u32 v29;

    v1 = func_0202f368();
    v2 = v1->mUnk_6c;
    v3 = func_0206e770();
    if (v2 == 0) {
        if (v3->mUnk_04 == 1 &&
            (u32) (v29 = (u16) (FX_Atan2Idx(v3->mUnk_02 - 0x60, v3->mUnk_00 - 0x80) + 0x4000)) >= 0x1000 &&
            v29 <= 0x3000) {
            v1->mUnk_6c = 1;
            v1->mUnk_70 = v3->mUnk_00;
            v1->mUnk_78 = v1->mUnk_70;
            v1->mUnk_74 = v3->mUnk_02;
            v1->mUnk_7c = v1->mUnk_74;
            func_0206dc78(2);
        }
    } else if (v2 == 1) {
        if (v3->mUnk_04 != 1) {
            func_0206dc78(1);
            v1->mUnk_6c = 0;
        } else {
            v26 = FX_Atan2Idx(v3->mUnk_02 - (v1->mUnk_74 - 2), v3->mUnk_00 - (v1->mUnk_70 + 2)) + 0x4000;
            if (v26 >= 0x9000 && v26 <= 0xb000) {
                v1->mUnk_70 = v3->mUnk_00;
                v1->mUnk_74 = v3->mUnk_02;
                v27 = v3->mUnk_02 - v1->mUnk_7c;
                v28 = v3->mUnk_00 - v1->mUnk_78;
                if (v28 * v28 + v27 * v27 >= 0x1e40) {
                    v1->mUnk_6c = 2;
                }
            } else {
                func_0206dc78(1);
                v1->mUnk_6c = 0;
            }
        }
    } else if (v2 == 2) {
        if (v1->mUnk_80 == 0) {
            func_0202ec14(0x1d);
            func_0202bfe4(v1->mUnk_20, 0);
            func_0202bea8(v1->mUnk_20, 0x2000);
        }
        v4 = 0;
        v1->mUnk_80 = v1->mUnk_80 + 1;
        v5 = v1->mUnk_80 << 0x10;
        v6 = v5 / 0x16;
        v7 = data_0207c53c;
        v8 = v7->mUnk_00[(v6 >> 4 << 1) + 1];
        v9 = v8 << 3;
        v10 = -v8 << 4;
        v1->mUnk_20->mUnk_06 = v9 / 0x1000 + 0x78;
        v1->mUnk_20->mUnk_08 = v10 / 0x1000 + 0x60;
        do {
            v11 = v4 * 0x10000 + ((u32) (v4 * 0x10000 >> 2) >> 0x1d) >> 3;
            if (func_020197fc()->mUnk_14 == 2) {
                v12 = v4 + 3;
                v13 = v7->mUnk_00[(v11 >> 4 << 1) + 1] << 4;
                v1->mUnk_1c[v12]->mUnk_06 = v13 / 0x1000 + 0x80;
                v14 = -v7->mUnk_00[v11 >> 4 << 1] << 4;
                v1->mUnk_1c[v12]->mUnk_08 = v14 / 0x1000 + 0x60;
            } else {
                v12 = v4 + 3;
                v15 = (0x10 - v1->mUnk_68) * v7->mUnk_00[(v11 >> 4 << 1) + 1];
                v1->mUnk_1c[v12]->mUnk_06 = v15 / 0x1000 + 0x80;
                v16 = (0x10 - v1->mUnk_68) * -v7->mUnk_00[v11 >> 4 << 1];
                v1->mUnk_1c[v12]->mUnk_08 = v16 / 0x1000 + 0x60;
            }
            v17 = v1->mUnk_1c[v12];
            v18 = v7->mUnk_00[((u16) (v6 + v11) >> 4 << 1) + 1] << 3;
            v17->mUnk_06 = v17->mUnk_06 + (v18 + ((u32) (v18 >> 0xb) >> 0x14) << 4 >> 0x10);
            v19 = v1->mUnk_1c[v12];
            v20 = v4 + 0xb;
            v21 = -v7->mUnk_00[(u16) (v6 + v11) >> 4 << 1] << 3;
            v19->mUnk_08 = v19->mUnk_08 + (v21 + ((u32) (v21 >> 0xb) >> 0x14) << 4 >> 0x10);
            v1->mUnk_1c[v20]->mUnk_06 = v1->mUnk_1c[v12]->mUnk_06;
            v1->mUnk_1c[v20]->mUnk_08 = v1->mUnk_1c[v12]->mUnk_08;
            if (v1->mUnk_80 == 0xb) {
                v22 = func_0206eab8();
                v22->mUnk_00 = v22->mUnk_04 * v22->mUnk_00 + v22->mUnk_08;
                v23 = (u16) ((u32) ((v22->mUnk_00 >> 0x10) * 3) >> 0x10) * 0x418;
                v1->mUnk_1c[v12]->mUnk_0c = 0x1000 - v23 / 2;
                v24 = func_0206eab8();
                v24->mUnk_00 = v24->mUnk_04 * v24->mUnk_00 + v24->mUnk_08;
                v25 = (u16) ((u32) ((v24->mUnk_00 >> 0x10) * 3) >> 0x10) * 0x418;
                v1->mUnk_1c[v12]->mUnk_0e = 0x1000 - v25 / 2;
                v1->mUnk_1c[v20]->mUnk_0c = v1->mUnk_1c[v12]->mUnk_0c;
                v1->mUnk_1c[v20]->mUnk_0e = v1->mUnk_1c[v12]->mUnk_0e;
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

s32 func_02057ae0(void) {
    struct Unk02057ae0Z *v1;

    v1 = func_0202f368();
    v1->mUnk_80 = v1->mUnk_80 + 1;
    if (v1->mUnk_80 == 0x1e) {
        v1->mUnk_80 = 0;
        v1->mUnk_6c = 0;
    }
    return 0;
}

void func_02057a30(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    data_0211183c = 0;
    func_020578d4();
    func_02057874();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_0205781c, 0x10);
    v1->mUnk_00 = (s32(*)()) func_020579f4;
    v1->mUnk_14 = (s32(*)()) func_0205799c;
    func_0202c1a0(1);
    data_02111840 = func_0202e6ac(0x2d0, 0, -0x10);
}

void func_020579f4(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_0211183c;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
        data_0211183c = 0;
    }
}

void func_0205799c(void) {
    struct Unk020d3328 *v1;

    v1 = func_020197fc();
    func_0202e6ec((s32 *) (&data_02111840));
    func_0202dd48();
    if (v1->mUnk_16 == 1 && v1->mUnk_14 != 3) {
        func_0202b220(0x2000);
    } else {
        func_0202b0f0();
        func_02056f88();
        v1->mUnk_17c = 0;
    }
    func_02057860();
}

// non-matching: size: 4 bytes larger (0xcc vs 0xc8); 15 words differ (first +0x14)
s32 func_020578d4(void) {
    struct Unk02083d6c *v1;
    struct Unk02019338 *v2;
    s32 v3;
    s32 v4;
    struct Unk02019338 b0;
    u8 b28[28];
    u8 b56[32];

    v1 = &data_02083d6c;
    v2 = &b0;
    for (v3 = 5; v3 != 0; v3--) {
        v2->mUnk_00 = v1->mUnk_00;
    }
    v2->mUnk_00.mUnk_00 = v1->mUnk_00.mUnk_00;
    func_0202c490();
    func_0202c3c4();
    if (func_020197fc()->mUnk_14 == 3) {
        func_0202e4c4(b56, 0);
        *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    } else {
        func_02019338(&b0);
        func_02019338((struct Unk02019338 *) b28);
        func_0202e4c4(&b0, 0);
        func_0202e4c4(b28, 0);
        *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    }
    func_02038554();
    v4 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v4;
    return v4;
}

void func_02057874(void) {
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;

    v1 = &b0;
    v1->mUnk_00 = data_02083d44.mUnk_00;
    func_0202e0b8(v1, &data_02111844);
    func_020383bc(0);
    func_0206ea34(2, (struct Unk020d34c4 *) data_021118ac);
}

void func_02057860(void) {
    func_0202e5e0((struct Unk020d34c4 *) data_021118ac);
}

void func_0205781c(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    func_02019b4c(data_021118ac);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038394(0xe10);
    func_02057754();
    *v1 = (s32(*)()) func_02057724;
}
