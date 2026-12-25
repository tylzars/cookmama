#include "main/code_020365a4.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_0203058c.h"
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02033f08.h"
#include "main/code_02034b08.h"
#include "main/code_020352f4.h"
#include "main/code_0203611c.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_02036eb8(void) {
    struct Unk0203058cZ *v1;
    struct Unk02036f34 *v2;
    u32 v3;
    struct Unk02036f34 *v4;

    v1 = func_0202f368();
    func_0206e764();
    if ((v1->mUnk_24 & 2) != 0) {
        v2 = data_0210c0b0.mUnk_00;
        v3 = v2->mUnk_0c;
        if (v3 != 0) {
            if (v3 >= 0x14) {
                v2->mUnk_0c = v3 - 0x14;
            } else {
                v2->mUnk_0c = 0;
            }
            v4 = data_0210c0b0.mUnk_00;
            v4->mUnk_0e = v4->mUnk_0c;
        }
    }
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

// non-matching: size, frame: 4 bytes smaller (0x340 vs 0x344); 101 words differ (first +0x10)
void func_02036b74(void) {
    s32 v33;
    s32 v32;
    s32 v31;
    s16 v30;
    s16 v29;
    s32 v28;
    s32 v27;
    s32 v26;
    s32 v25;
    s32 v24;
    s32 v23;
    s32 v22;
    s32 v21;
    s32 v20;
    s32 v19;
    s32 v18;
    s32 v17;
    s32 v16;
    struct Unk0210c0bc *v15;
    s32 v14;
    s32 v13;
    s32 v12;
    s32 v11;
    s32 v10;
    s32 v9;
    s32 v8;
    s32 v7;
    s32 v6;
    s32 v5;
    s32 v4;
    s32 v3;
    s32 v2;
    struct Unk02036b74X *v1;

    v1 = func_0202f368();
    v2 = v1->mUnk_30;
    v3 = v1->mUnk_2e - 0xc << 0x10;
    v4 = (s16) (v1->mUnk_2c - 0xc);
    v5 = v3 >> 0x10;
    v6 = 1;
    if (v2 >= 0x168) {
        return;
    }
    v7 = v1->mUnk_34;
    v8 = 0;
    if (v7 > 0) {
        v9 = v4;
        v10 = v9 + 2;
        v11 = v9 - 2;
        v12 = v5;
        v13 = v12 + 2;
        v14 = v12 - 2;
        do {
            v15 = ((struct Unk0210c0bc **) data_0210c344)[v8];
            v16 = v15->mUnk_06;
            if (v16 - 2 < v10 && v11 <= v16 + 2) {
                v17 = v15->mUnk_08;
                if (v17 - 2 < v13 && v14 <= v17 + 2) {
                    v6 = 0;
                }
            }
            v8++;
        } while (v8 < v7);
    }
    if (v6 == 1) {
        ((struct Unk0210c0bc **) data_0210c344)[v1->mUnk_34] = func_0202b024(2, &data_0210c20c, 3, -1, 8);
        ((struct Unk0210c0bc **) data_0210c344)[v1->mUnk_34]->mUnk_06 = v4;
        ((struct Unk0210c0bc **) data_0210c344)[v1->mUnk_34]->mUnk_08 = v5;
        ((struct Unk0210c0bc **) data_0210c344)[v1->mUnk_34]->mUnk_0a = 9;
        ((struct Unk0210c0bc **) data_0210c344)[v1->mUnk_34]->mUnk_1a = 0x10;
        func_0202b464(((struct Unk0210c0bc **) data_0210c344)[v1->mUnk_34], 0, 0, 0x18, 0x18);
        ((struct Unk0210c0bc **) data_0210c344)[v1->mUnk_34]->mUnk_24->mUnk_18 = 0;
        v1->mUnk_34 = v1->mUnk_34 + 1;
    }
    v1->mUnk_30 = v1->mUnk_30 + 1;
    v18 = v1->mUnk_30;
    if (v18 % 0x14 == 0) {
        ((struct Unk0210c0bc **) data_0210c0bc)[v1->mUnk_38] = func_0202b024(1, &data_0210c20c, -1, 1, 0);
        ((struct Unk0210c0bc **) data_0210c0bc)[v1->mUnk_38]->mUnk_06 = v1->mUnk_2c;
        ((struct Unk0210c0bc **) data_0210c0bc)[v1->mUnk_38]->mUnk_08 = v1->mUnk_2e;
        ((struct Unk0210c0bc **) data_0210c0bc)[v1->mUnk_38]->mUnk_0a = 4;
        v1->mUnk_38 = v1->mUnk_38 + 1;
    }
    v19 = 0;
    v20 = 0;
    v21 = 0;
    do {
        v22 = 0;
        v23 = ((s16 *) data_0207c53c)[(v19 + ((u32) (v19 >> 3) >> 0x1c) >> 8 << 1) + 1];
        v24 = ((s16 *) data_0207c53c)[v19 + ((u32) (v19 >> 3) >> 0x1c) >> 8 << 1];
        v25 = v21;
        do {
            v26 = v22 * 0x3c / 5;
            v27 = v26 * v24;
            v28 = v26 * v23;
            v29 = v27 / 0x1000 + 0x58;
            v30 = v28 / 0x1000 + 0x80;
            v31 = v1->mUnk_2c;
            if (v31 - 0xc <= v30 && v30 <= v31 + 0xc) {
                v32 = v1->mUnk_2e;
                if (v32 - 0xc <= v29 && v29 <= v32 + 0xc) {
                    if (data_0210c104[v25] == 0) {
                        data_0210c104[v25] = 1;
                    }
                }
            }
            v25 += 0x10;
            v22++;
        } while (v22 < 5);
        v33 = v21 + 1;
        v21 = v33;
        v19 += 0xffff;
    } while (v33 < 0x10);
}

void func_020369dc(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;
    s32 v3;
    struct Unk021139dc *v4;
    u16 v5;
    s32 v6;

    v1 = func_0202f368();
    v2 = func_020197fc();
    data_0210bc78 = &v2->mUnk_30;
    if (v2->mUnk_16 != 4) {
        v3 = v2->mUnk_14;
        if (v3 >= 0xc) {
            v3 = 0xb;
        }
        data_0210bc84 = v3;
    } else {
        do {
            v4 = func_0206eab8();
            v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
            v5 = (u32) ((v4->mUnk_00 >> 0x10) * 0xc) >> 0x10;
            data_0210bc84 = v5;
        } while (v5 == 3 || v5 == 9 || (data_0210bc78->mUnk_00 != 0 && data_020b4cf4[v5].mUnk_04 <= 8));
    }
    v2->mUnk_30.mUnk_01 = 3;
    v6 = data_0210bc84;
    data_0210bc74 = &data_020b4cf4[v6];
    data_0210bc88 = &data_020b5354[v6];
    func_020368f4();
    func_020367f0();
    func_0206df2c();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_020366e0, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_0203699c;
    func_0202c1a0(1);
}

void func_0203699c(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0x48; v1++) {
        ((s32 *) &data_0210bcb4)[v1] = 0;
    }
    func_02034174();
    func_020367bc();
}

s32 func_020368f4(void) {
    s32 v1;
    u8 b4[28];
    u8 b32[28];

    *(struct Unk020368f4Z *) ((u8 *) b4) = *(struct Unk020368f4Z *) ((u8 *) data_02081f20);
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4((void *) ((s32) b4), 0);
    func_0202e4c4((void *) ((s32) b32), 0);
    func_0202e404(0, 1, 5, 8, (void *) ((s32) data_020b58f4));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size, frame: 24 bytes larger (0x11c vs 0x104); 47 words differ (first +0x0)
void func_020367f0(void) {
    s32 v1;
    s32 v2;
    u8 b0[40];
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];
    u8 b160[40];
    u8 b200[40];
    u8 b240[40];

    v1 = (s32) b0;
    for (v2 = 0x11; v2 != 0; v2--) {
        *(struct Unk020367f0Z *) ((u8 *) v1) = *(struct Unk020367f0Z *) ((u8 *) data_02081f58);
    }
    *(struct Unk020367f0Y *) ((u8 *) v1) = *(struct Unk020367f0Y *) ((u8 *) data_02081f58);
    func_020379c8((struct Unk020379c8 *) ((s32) b40), 0x18, *(s16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210bc74) + 8));
    func_020379c8((struct Unk020379c8 *) ((s32) b80), 0x18, *(s16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210bc74) + 0xa));
    func_020379c8((struct Unk020379c8 *) ((s32) b120), 0x18, *(s16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210bc74) + 0xc));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b0), (struct Unk020d34c4 *) ((s32) &data_0210bdd4));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b40), (struct Unk020d34c4 *) ((s32) data_0210be3c));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b80), (struct Unk020d34c4 *) ((s32) data_0210bea4));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b120), (struct Unk020d34c4 *) ((s32) data_0210bf0c));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b200), (struct Unk020d34c4 *) ((s32) data_0210bfdc));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b240), (struct Unk020d34c4 *) ((s32) data_0210c044));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b160), (struct Unk020d34c4 *) ((s32) data_0210bf74));
    func_020383bc(0);
    func_0202e38c(3);
}

void func_020367bc(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210bdd4;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 7);
}

// non-matching: regs, order: 36 words differ (first +0x20)
void func_020366e0(void) {
    struct Unk020366e0Z *v1;
    s32 v2;
    s32 v3;

    v1 = func_0202f368();
    func_020365a4();
    func_0203611c();
    func_02034394(&data_0210bdd4, data_0210c044);
    v2 = 0;
    if (data_0210bc74->mUnk_00 == 0) {
        v1->mUnk_24 = 0;
    } else {
        v1->mUnk_24 = 4;
    }
    v1->mUnk_28 = v2;
    v1->mUnk_2a = v2;
    v1->mUnk_2e = 2;
    v1->mUnk_30 = v1->mUnk_2e;
    v1->mUnk_32 = v2;
    v1->mUnk_34 = data_0210bc74->mUnk_04;
    v1->mUnk_38 = v2;
    v1->mUnk_3a = v2;
    v1->mUnk_36 = v2;
    v1->mUnk_3e = v2;
    v1->mUnk_40 = v2;
    v1->mUnk_2c = v2;
    v1->mUnk_3c = data_0210bc78->mUnk_00 + 1;
    do {
        v3 = v2 << 1;
        v2++;
        *(u16 *) ((u8 *) data_0210bc8c + v3) = 0;
    } while (v2 < 0x14);
    v1->mUnk_00 = (s32(*)()) func_02036698;
}

void func_02036698(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    if (data_0210bc74->mUnk_00 == 1) {
        func_0202ec14(0x28);
    }
    *v1 = (s32(*)()) func_020352f4;
}

struct Unk0210bc6c *func_020365a4(void) {
    void *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;

    v1 = func_020383b0();
    func_02019b4c(data_0210c044);
    v2 = func_0202b024(4, data_0210bf74, 0, -1, 0);
    data_0210bcb4.mUnk_b8 = v2;
    func_0202b014(v2, 0x80, 0x60, 2);
    v3 = func_0202b024(4, data_0210bf74, 1, -1, 0);
    data_0210bcb4.mUnk_bc = v3;
    func_0202b014(v3, 0x80, 0x60, 0);
    v4 = func_0202b024(4, data_0210bf74, -1, 0, 0);
    data_0210bcb4.mUnk_14 = v4;
    func_0202b014(v4, 0x28, 0x91, 0);
    v5 = func_0202b024(4, v1, 0x11, -1, 0);
    data_0210bcb4.mUnk_10 = v5;
    return func_0202b014(v5, 0x14, 0xa8, 0);
}
