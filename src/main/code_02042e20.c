#include "main/code_02042e20.h"
#include "main/code_02000b44.h"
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

void func_02043ac0(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 4; v1++) {
        ((s32 *) &data_0210e68c)[v1] = 0;
    }
    func_02043928();
}

// non-matching: order: 7 words differ (first +0x7c)
s32 func_020439f0(void) {
    s32 v1;
    u8 b4[28];
    u8 b32[28];

    *(struct Unk020439f0Z *) ((u8 *) b4) = *(struct Unk020439f0Z *) ((u8 *) data_02082bf0);
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4((void *) ((s32) b4), 0);
    func_0202e4c4((void *) ((s32) b32), 0);
    func_0202e404(0, 1, 5, 8, (void *) ((s32) data_020b84d8));
    if (*(s16 *) ((u8 *) &data_0210e688) == 2) {
        *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    } else {
        *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    }
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size, frame: 12 bytes larger (0xa0 vs 0x94); 22 words differ (first +0x8)
void func_0204395c(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    u8 b0[40];
    u8 b40[40];
    u8 b80[40];

    v1 = (s32) b0;
    for (v2 = 7; v2 != 0; v2--) {
        *(struct Unk0204395cZ *) ((u8 *) v1) = *(struct Unk0204395cZ *) ((u8 *) data_02082c28);
    }
    v3 = *(s16 *) ((u8 *) &data_0210e688);
    *(struct Unk0204395cY *) ((u8 *) v1) = *(struct Unk0204395cY *) ((u8 *) data_02082c28);
    func_020379c8((struct Unk020379c8 *) ((s32) b0), 0x18, v3 + 0xa);
    func_0202e0b8((struct Unk020226d0 *) ((s32) b0), (struct Unk020d34c4 *) ((s32) &data_0210e69c));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b40), (struct Unk020d34c4 *) ((s32) data_0210e704));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b80), (struct Unk020d34c4 *) ((s32) data_0210e76c));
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
    struct Unk020438c4Z *v1;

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
    return func_02019b4c(data_0210e76c);
}

void func_02043758(void) {
    struct Unk0210bc6c *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;

    v1 = func_0202b024(1, &data_0210e69c, 2, -1, 1);
    data_0210e68c.mUnk_00 = v1;
    func_0202b014(v1, 0x80, 0x60, 5);
    data_0210e68c.mUnk_00->mUnk_0c = data_020b84a0[data_0210e688].mUnk_00;
    data_0210e68c.mUnk_00->mUnk_0e = data_020b84a2[data_0210e688].mUnk_00;
    v2 = func_0202b024(1, &data_0210e69c, 5, -1, 0);
    data_0210e68c.mUnk_08 = v2;
    func_0202b014(v2, 0x80, 0x60, 4);
    v3 = func_0202b024(1, &data_0210e69c, 0, -1, 0);
    data_0210e68c.mUnk_0c = v3;
    func_0202b014(v3, 0x80, 0x60, 4);
    v4 = func_0202b024(1, &data_0210e69c, 0x14, -1, 0);
    data_0210e68c.mUnk_04 = v4;
    func_0202b014(v4, -0xc8, 0x60, 3);
}

// non-matching: pool, regs, order: 55 words differ (first +0xc)
void func_020434f0(void) {
    struct Unk020434f0Z *v1;
    struct Unk0210bc6c *v2;
    s32 v3;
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
    v2 = data_0210e68c.mUnk_00;
    v3 = (s16) data_0210e688 * 0x14;
    v4 = v2->mUnk_0c * *(s16 *) ((u8 *) data_020b849c + v3);
    v5 = func_0206e770();
    v6 = v4 + ((u32) (v4 >> 0xb) >> 0x14) >> 0xc;
    v7 = v2->mUnk_0e * *(s16 *) ((u8 *) data_020b849e + v3);
    v8 = v7 + ((u32) (v7 >> 0xb) >> 0x14) >> 0xc;
    v9 = *(s16 *) ((u8 *) data_020b84a4 + v3);
    v10 = *(s16 *) ((u8 *) data_020b84a6 + v3);
    v11 = *(s16 *) ((u8 *) data_020b84ac + v3);
    v12 = *(s16 *) ((u8 *) data_020b84ae + v3);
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

// non-matching: size: 4 bytes smaller (0x364 vs 0x368); 94 words differ (first +0xc)
void func_02043188(void) {
    struct Unk02043188Z *v1;
    struct Unk0210bc6c *v2;
    s32 v3;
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
    struct Unk0210bc6c *v16;
    s32 v17;
    s32 v18;
    s32 v19;
    s32 v20;
    s32 v21;
    struct Unk0210bc6c *v22;
    s32 v23;
    s32 v24;
    s32 v25;
    s32 v26;
    s32 v27;

    v1 = func_0202f368();
    v2 = data_0210e68c.mUnk_00;
    v3 = (s16) data_0210e688 * 0x14;
    v4 = v2->mUnk_0c * *(s16 *) ((u8 *) data_020b849c + v3);
    v5 = func_0206e770();
    v6 = v4 + ((u32) (v4 >> 0xb) >> 0x14) >> 0xc;
    v7 = v2->mUnk_0e * *(s16 *) ((u8 *) data_020b849e + v3);
    v8 = v7 + ((u32) (v7 >> 0xb) >> 0x14) >> 0xc;
    v9 = *(s16 *) ((u8 *) data_020b84a4 + v3);
    v10 = *(s16 *) ((u8 *) data_020b84a6 + v3);
    v11 = *(s16 *) ((u8 *) data_020b84ac + v3);
    v12 = *(s16 *) ((u8 *) data_020b84ae + v3);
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
        if (v1->mUnk_30 >= v9 && v1->mUnk_32 >= v10) {
            data_0210e68c.mUnk_08->mUnk_06 = -0xc8;
        } else {
            data_0210e68c.mUnk_08->mUnk_06 = 0x80;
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
    v16 = data_0210e68c.mUnk_04;
    v17 = data_0210e68c.mUnk_00->mUnk_06;
    v18 = v16->mUnk_06;
    v19 = v17 - v6;
    if (v18 <= v19) {
        v16->mUnk_06 = v19;
        v1->mUnk_24 = v1->mUnk_24 | 2;
    } else {
        v20 = v17 + v6;
        if (v18 >= v20) {
            v16->mUnk_06 = v20;
            v1->mUnk_24 = v1->mUnk_24 | 4;
        }
    }
    v21 = v1->mUnk_24;
    if ((v21 & 2) != 0 && (v21 & 4) != 0 && v6 < v11) {
        v1->mUnk_24 = v21 & 0xfffd;
        v1->mUnk_24 = v1->mUnk_24 & 0xfffb;
        func_0202ec14(0x1e);
        v22 = data_0210e68c.mUnk_00;
        v22->mUnk_0c = v22->mUnk_0c + 0x199;
        v23 = v1->mUnk_30;
        if (v23 < v9) {
            v24 = data_0210e68c.mUnk_00->mUnk_0c * (data_020b849c[data_0210e688].mUnk_00 << 1);
            if ((u16) (v24 + ((u32) (v24 >> 0xb) >> 0x14) >> 0xc) >= data_0210e68c.mUnk_08->mUnk_14) {
                v1->mUnk_30 = v23 + 1;
                v25 = v1->mUnk_30;
                if (v25 >= v9) {
                    data_0210e68c.mUnk_08->mUnk_06 = -0xc8;
                } else {
                    func_0202c03c(data_0210e68c.mUnk_08, v25 + 0xb);
                }
            }
        }
    }
    v26 = v1->mUnk_2c;
    v27 = data_0210e68c.mUnk_04->mUnk_06;
    if (v27 > v26 - 3 && v26 + 3 > v27) {
        return;
    }
    v1->mUnk_34 = v1->mUnk_34 ^ 1;
    func_0202c03c(data_0210e68c.mUnk_04, v1->mUnk_34 + 0x12);
    v1->mUnk_2c = data_0210e68c.mUnk_04->mUnk_06;
}

// non-matching: size: 12 bytes smaller (0x35c vs 0x368); 103 words differ (first +0xc)
void func_02042e20(void) {
    struct Unk02042e20Z *v1;
    struct Unk0210bc6c *v2;
    s32 v3;
    s32 v4;
    struct Unk0211399c *v5;
    s32 v6;
    u16 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    struct Unk0210bc6c *v15;
    s32 v16;
    s32 v17;
    s32 v18;
    s32 v19;
    s32 v20;
    struct Unk0210bc6c *v21;
    s32 v22;
    s32 v23;
    s32 v24;
    s32 v25;
    s32 v26;

    v1 = func_0202f368();
    v2 = data_0210e68c.mUnk_00;
    v3 = (s16) data_0210e688 * 0x14;
    v4 = v2->mUnk_0c * *(s16 *) ((u8 *) data_020b849c + v3);
    v5 = func_0206e770();
    v6 = v2->mUnk_0e * *(s16 *) ((u8 *) data_020b849e + v3);
    v7 = v6 + ((u32) (v6 >> 0xb) >> 0x14) >> 0xc;
    v8 = *(s16 *) ((u8 *) data_020b84a4 + v3);
    v9 = *(s16 *) ((u8 *) data_020b84a6 + v3);
    v10 = *(s16 *) ((u8 *) data_020b84ac + v3);
    v11 = *(s16 *) ((u8 *) data_020b84ae + v3);
    if (func_02038374() == 2 || (v4 + ((u32) (v4 >> 0xb) >> 0x14) >> 0xc) + v7 >= v10 + v11) {
        func_02042cfc();
        return;
    }
    if (v5->mUnk_04 != 1) {
        data_0210e68c.mUnk_04->mUnk_06 = -0xc8;
        v12 = v1->mUnk_30;
        if (v12 < v8 && v1->mUnk_32 < v9) {
            func_0202c03c(data_0210e68c.mUnk_08, 5);
        } else if (v1->mUnk_32 < v9) {
            func_0202c03c(data_0210e68c.mUnk_08, 6);
        } else if (v12 < v8) {
            func_0202c03c(data_0210e68c.mUnk_08, 0xb);
        }
        if (v1->mUnk_30 >= v8 && v1->mUnk_32 >= v9) {
            data_0210e68c.mUnk_08->mUnk_06 = -0xc8;
        } else {
            data_0210e68c.mUnk_08->mUnk_06 = 0x80;
        }
        v13 = v1->mUnk_24;
        if ((v13 & 2) != 0) {
            v1->mUnk_24 = v13 & 0xfffd;
        }
        v14 = v1->mUnk_24;
        if ((v14 & 4) != 0) {
            v1->mUnk_24 = v14 & 0xfffb;
        }
        v1->mUnk_00 = (s32(*)()) func_020434f0;
        return;
    }
    data_0210e68c.mUnk_04->mUnk_08 = v5->mUnk_02;
    v15 = data_0210e68c.mUnk_04;
    v16 = data_0210e68c.mUnk_00->mUnk_08;
    v17 = v15->mUnk_08;
    v18 = v16 - v7;
    if (v17 <= v18) {
        v15->mUnk_08 = v18;
        v1->mUnk_24 = v1->mUnk_24 | 2;
    } else {
        v19 = v16 + v7;
        if (v17 >= v19) {
            v15->mUnk_08 = v19;
            v1->mUnk_24 = v1->mUnk_24 | 4;
        }
    }
    v20 = v1->mUnk_24;
    if ((v20 & 2) != 0 && (v20 & 4) != 0 && v7 < v11) {
        v1->mUnk_24 = v20 & 0xfffd;
        v1->mUnk_24 = v1->mUnk_24 & 0xfffb;
        func_0202ec14(0x1e);
        v21 = data_0210e68c.mUnk_00;
        v21->mUnk_0e = v21->mUnk_0e + 0x199;
        v22 = v1->mUnk_32;
        if (v22 < v9) {
            v23 = data_0210e68c.mUnk_00->mUnk_0e * (data_020b849e[data_0210e688].mUnk_00 << 1);
            if ((u16) (v23 + ((u32) (v23 >> 0xb) >> 0x14) >> 0xc) >= data_0210e68c.mUnk_08->mUnk_16) {
                v1->mUnk_32 = v22 + 1;
                v24 = v1->mUnk_32;
                if (v24 >= v9) {
                    data_0210e68c.mUnk_08->mUnk_06 = -0xc8;
                } else {
                    func_0202c03c(data_0210e68c.mUnk_08, v24 + 6);
                }
            }
        }
    }
    v25 = v1->mUnk_2e;
    v26 = data_0210e68c.mUnk_04->mUnk_08;
    if (v26 > v25 - 3 && v25 + 3 > v26) {
        return;
    }
    v1->mUnk_36 = v1->mUnk_36 ^ 1;
    func_0202c03c(data_0210e68c.mUnk_04, v1->mUnk_36 + 0x14);
    v1->mUnk_2e = data_0210e68c.mUnk_04->mUnk_08;
}
