#include "main/code_02052428.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02050af8.h"
#include "main/code_020517bc.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_02052b00(void) {
    struct Unk02052b00Z *v1;
    struct Unk0211399c *v2;
    s32 v3;
    s32 v4;
    struct Unk0210bc6c *v5;
    struct Unk0210bc6c *v6;
    s32 v7;
    struct Unk0210bc6c *v8;
    s32 v9;
    s32 v10;

    v1 = func_0202f368();
    v2 = func_0206e770();
    if (func_02038374() == 2) {
        func_02052614();
        return;
    }
    v3 = v1->mUnk_20;
    if ((v3 & 0x10) == 0) {
        if (func_0202ac30(data_02110db0.mUnk_20, 0) != 0) {
            func_0202c03c(data_02110db0.mUnk_20, 0xe);
            func_0202c03c(data_02110db0.mUnk_10, 7);
            func_0202b014(data_02110db0.mUnk_10, 0xe4, 0x9c, 0x14);
            if (data_02110da8 != 0) {
                if (v1->mUnk_1c < 0xb4) {
                    func_0202ec14(0x40);
                } else {
                    func_0202ec14(0x41);
                }
            } else if (v1->mUnk_1c < 0xb4) {
                func_0202ec14(0x51);
            } else {
                func_0202ec14(0x52);
            }
            if ((v1->mUnk_20 & 0x20) == 0) {
                v6 = func_0202b024(1, &data_02110e50, 1, -1, 0);
                data_02110db0.mUnk_28 = v6;
                func_0202b014(v6, 0xe2, 0x89, 0xc);
            } else {
                func_0202b014(data_02110db0.mUnk_24, data_02110dac, data_02110da4, 0xc);
                v1->mUnk_20 = v1->mUnk_20 & 0xffdf;
                if (v1->mUnk_1c >= 0xb4) {
                    func_0202b014(data_02110db0.mUnk_2c, 0xe2, 0x89, 0xc);
                }
            }
            func_0202b014(data_02110db0.mUnk_18, 0xe2, (s16) (0x94 - (s16) v1->mUnk_24 * 6), 0xe);
            v1->mUnk_20 = v1->mUnk_20 | 0x10;
        }
    } else if ((v3 & 0x20) == 0) {
        v1->mUnk_1c = v1->mUnk_1c + 1;
        v4 = v1->mUnk_1c;
        if (v4 % 0x1e == 0 && v4 <= 0x96) {
            v1->mUnk_24 = v1->mUnk_24 + 1;
            func_0202c03c(data_02110db0.mUnk_28, v1->mUnk_24 + 1);
            v5 = data_02110db0.mUnk_18;
            v5->mUnk_08 = v5->mUnk_08 - 6;
        }
        if (v1->mUnk_1c == 0xb4) {
            v1->mUnk_20 = v1->mUnk_20 | 0x80;
            func_0202bfe4(data_02110db0.mUnk_2c, 4);
            func_0202b014(data_02110db0.mUnk_2c, 0xe2, 0x89, 0xc);
            if (data_02110da8 != 0) {
                func_0202ebc4(0x40);
                func_0202ec14(0x41);
            } else {
                func_0202ebc4(0x51);
                func_0202ec14(0x52);
            }
        }
        if (func_0202ac30(data_02110db0.mUnk_20, 0) != 0) {
            data_02110db0.mUnk_10->mUnk_06 = -0x32;
            func_0202c03c(data_02110db0.mUnk_20, 0xd);
            data_02110db0.mUnk_18->mUnk_06 = -0x14;
            data_02110db0.mUnk_2c->mUnk_06 = -0x32;
            if (data_02110da8 != 0) {
                if (v1->mUnk_1c < 0xb4) {
                    func_0202ebc4(0x40);
                } else {
                    func_0202ebc4(0x41);
                }
            } else if (v1->mUnk_1c < 0xb4) {
                func_0202ebc4(0x51);
            } else {
                func_0202ebc4(0x52);
            }
            func_0202b014(data_02110db0.mUnk_24, 0xc9, 0x89, 0xa);
            v1->mUnk_20 = v1->mUnk_20 | 0x20;
            v1->mUnk_20 = v1->mUnk_20 & 0xffef;
        }
    }
    if ((v1->mUnk_20 & 0x20) == 0) {
        return;
    }
    if (func_0202ac30(data_02110db0.mUnk_14, 0) != 0) {
        func_0202ec14(0xb);
        func_0202b1a0((struct Unk0206dd7c **) data_02110dd4);
        v7 = v1->mUnk_24;
        if (v7 < 3) {
            func_0202bfe4(data_02110db0.mUnk_2c, 5);
        } else {
            func_0202bfe4(data_02110db0.mUnk_2c, v7 + 3);
        }
        func_0202b014(data_02110db0.mUnk_2c, 0xe2, (s16) (0x18 - (s16) v1->mUnk_24 * 6), 0xc);
        v1->mUnk_20 = v1->mUnk_20 | 0x40;
    }
    if ((v1->mUnk_20 & 0x40) == 0) {
        return;
    }
    if (v2->mUnk_04 == 1) {
        v8 = data_02110db0.mUnk_14;
        v9 = v8->mUnk_06;
        v10 = v8->mUnk_08;
        v8->mUnk_06 = v2->mUnk_00;
        data_02110db0.mUnk_14->mUnk_08 = v2->mUnk_02;
        if (func_020525ac(data_02110db0.mUnk_14, data_02110db0.mUnk_00) == 0) {
            data_02110db0.mUnk_28->mUnk_06 = v2->mUnk_00;
            data_02110db0.mUnk_28->mUnk_08 = v2->mUnk_02;
            data_02110db0.mUnk_2c->mUnk_06 = v2->mUnk_00;
            data_02110db0.mUnk_2c->mUnk_08 = v2->mUnk_02 + 0xe - (s16) v1->mUnk_24 * 6;
            return;
        }
        data_02110db0.mUnk_14->mUnk_06 = v9;
        data_02110db0.mUnk_14->mUnk_08 = v10;
        return;
    }
    v1->mUnk_1c = 0;
    func_0202bfe4(data_02110db0.mUnk_14, 0);
    func_0202b1a0((struct Unk0206dd7c **) data_02110dd8);
    data_02110db0.mUnk_2c->mUnk_06 = -0x14;
    v1->mUnk_20 = v1->mUnk_20 & 0xffbf;
    v1->mUnk_20 = v1->mUnk_20 & 0xffdf;
    data_02110db0.mUnk_14->mUnk_0a = data_02110db0.mUnk_0c->mUnk_0a - 2;
    v1->mUnk_00 = (s32(*)()) func_0205267c;
}

// non-matching: size, frame: 16 bytes larger (0x494 vs 0x484); 58 words differ (first +0x0)
void func_0205267c(void) {
    struct Unk0205267cZ *v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;
    s32 v6;
    s32 v7;
    s32 v8;
    struct Unk0205267cX *v9;
    struct Unk0210bc6c *v10;
    s32 v11;
    struct Unk0202ae20 *v12;
    struct Unk0210bc6c *v13;
    s32 v14;
    s32 v15;
    s32 v16;
    s32 v17;
    struct Unk0210bc6c *v18;
    struct Unk0210bc6c *v19;

    v1 = func_0202f368();
    v2 = v1->mUnk_24 + 1 << 1;
    if ((v1->mUnk_20 & 2) == 0 && (v1->mUnk_1c = v1->mUnk_1c + 1) >= 4) {
        func_0202b1a0((struct Unk0206dd7c **) data_02110dc0);
        v3 = func_0202b024(1, &data_02110e50, 8, -1, 0);
        v4 = data_02110db0.mUnk_14;
        data_02110db0.mUnk_10 = v3;
        v3->mUnk_06 = v4->mUnk_06 - 0x1b;
        data_02110db0.mUnk_10->mUnk_08 = data_02110db0.mUnk_14->mUnk_08 + 0x20;
        v5 = data_02110db0.mUnk_10;
        v6 = data_020bb25e[data_02110da8].mUnk_00;
        v7 = data_02110db0.mUnk_00->mUnk_06;
        v8 = v5->mUnk_06;
        if (v7 - v6 < v8 && v8 < v7 + v6) {
            v5->mUnk_0a = data_02110db0.mUnk_0c->mUnk_0a + 1;
        } else {
            v5->mUnk_0a = (*(struct Unk0205267c_108 *) &data_02110db0).mUnk_1c->mUnk_0a + 1;
        }
        v1->mUnk_20 = v1->mUnk_20 | 2;
        v1->mUnk_1c = 0;
    }
    if ((v1->mUnk_20 & 4) != 0) {
        v1->mUnk_1c = v1->mUnk_1c + 1;
        if (v1->mUnk_1c <= v2) {
            v9 = data_02110db0.mUnk_0c;
            v9->mUnk_08 = v9->mUnk_08 - 1;
        }
        data_02110db0.mUnk_18->mUnk_08 = data_02110db0.mUnk_0c->mUnk_08;
        if (data_02110db0.mUnk_10->mUnk_08 - 0x10 > data_02110db0.mUnk_0c->mUnk_08 - 0x20) {
            data_02110db0.mUnk_18->mUnk_06 = -0x14;
        }
    }
    if ((v1->mUnk_20 & 2) == 0) {
        return;
    }
    v10 = data_02110db0.mUnk_10;
    v10->mUnk_08 = v10->mUnk_08 + 5;
    v11 = v1->mUnk_20;
    if ((v11 & 4) == 0) {
        v12 = data_02110db0.mUnk_00;
        if (data_02110db0.mUnk_14->mUnk_08 < v12->mUnk_08) {
            v13 = data_02110db0.mUnk_10;
            if (v13->mUnk_08 > data_02110db0.mUnk_0c->mUnk_08 - 0x20) {
                v14 = v12->mUnk_06;
                v15 = v13->mUnk_06;
                v16 = data_020bb25e[data_02110da8].mUnk_00;
                if (v14 - v16 < v15 && v15 < v14 + v16) {
                    v1->mUnk_20 = v11 | 4;
                    data_02110db0.mUnk_18->mUnk_06 = data_02110db0.mUnk_10->mUnk_06;
                    data_02110db0.mUnk_18->mUnk_08 = data_02110db0.mUnk_0c->mUnk_08 - 4;
                    data_02110db0.mUnk_18->mUnk_0a = (*(struct Unk0205267c_108 *) &data_02110db0).mUnk_34->mUnk_0a + 1;
                    if (data_02110da8 != 0) {
                        func_0202ec14(0x3f);
                    } else {
                        func_0202ec14(0x53);
                    }
                }
            }
        }
    }
    v17 = v1->mUnk_20 & 4;
    if (v17 != 0) {
        if (data_02110db0.mUnk_10->mUnk_08 < 0x9c || v1->mUnk_1c <= v2) {
            if (v17 != 0) {
                return;
            }
            if (data_02110db0.mUnk_10->mUnk_08 < 0xfc) {
                return;
            }
        }
    } else if (data_02110db0.mUnk_10->mUnk_08 < 0xfc) {
        return;
    }
    if (v17 == 0) {
        v1->mUnk_20 = v1->mUnk_20 | 0x80;
        func_0203835c(0x64);
    }
    if ((v1->mUnk_20 & 4) != 0) {
        v1->mUnk_28 = v1->mUnk_28 + (s16) (v1->mUnk_24 + 1);
        v1->mUnk_20 = v1->mUnk_20 & 0xfffb;
    }
    v1->mUnk_20 = v1->mUnk_20 & 0xfffd;
    v1->mUnk_1c = 0;
    data_02110db0.mUnk_18->mUnk_06 = -0x14;
    func_0202b1a0((struct Unk0206dd7c **) data_02110dc0);
    if (data_02110da8 != 0) {
        data_02110db0.mUnk_10 = func_0202b024(1, &data_02110e50, 7, -1, 0);
    } else {
        data_02110db0.mUnk_10 = func_0202b024(1, &data_02110e50, -1, 9, 0);
    }
    func_0202b014(data_02110db0.mUnk_10, -0x14, 0, 0xf);
    if (v1->mUnk_28 >= v1->mUnk_26) {
        func_02052614();
        return;
    }
    v1->mUnk_24 = 0;
    func_0202b1a0((struct Unk0206dd7c **) data_02110dc4);
    v18 = func_0202b024(1, &data_02110e50, 0, -1, 0);
    data_02110db0.mUnk_14 = v18;
    func_0202b014(v18, 0xe2, 0x89, 0xb);
    v19 = func_0202b024(1, &data_02110de8, -1, 0, 0);
    data_02110db0.mUnk_24 = v19;
    func_0202b014(v19, data_02110dac, data_02110da4, 0xc);
    v1->mUnk_00 = (s32(*)()) func_02052b00;
}

void func_02052614(void) {
    struct Unk02052614Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = func_0202f368();
    v2 = v1->mUnk_28;
    v3 = v1->mUnk_26;
    v4 = (v3 == v2 && (v1->mUnk_20 & 0x80) == 0) ? 0 : (v3 - 2 <= v2 && v2 <= v3 + 5) ? 1 : 2;
    func_0203773c(v4);
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_020525e0;
}

void func_020525e0(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

s32 func_020525ac(void *a0, struct Unk0202ae20 *a1) {
    u8 b0[8];
    u8 b8[8];

    func_0202ae20(a0, (struct Unk0202add4 *) b0);
    func_0202ae20(a1, (struct Unk0202add4 *) b8);
    return func_0202add4((struct Unk0202add4 *) b0, (struct Unk0202add4 *) b8);
}

void func_020524ec(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;

    v1 = func_0202f368();
    func_02052428();
    func_02052390();
    v2 = func_020197fc();
    data_02110b70 = v2;
    if (v2->mUnk_16 != 4) {
        v2->mUnk_30.mUnk_01 = 3;
    } else {
        v2->mUnk_30.mUnk_01 = 4;
    }
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0206df1c(&data_02110c04);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_020522fc, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_020524b0;
    func_0202c1a0(1);
}

void func_020524b0(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 8; v1++) {
        data_02110b7c.mUnk_00[v1] = 0;
    }
    func_0205235c();
}

s32 func_02052428(void) {
    s32 v1;
    struct Unk02052428Y b4;

    b4.mUnk_00 = data_020838e8.mUnk_00;
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4(&b4, 0);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0x18, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}
