#include "main/code_02064878.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020517bc.h"
#include "main/code_020590d4.h"
#include "main/code_0205b34c.h"
#include "main/code_02062f34.h"
#include "main/code_02063be0.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_02065420(void) {
    struct Unk02065420Z *v1;
    struct Unk020d3328 *v2;
    s32 v3;
    s32 v4;
    s32 v5;

    v1 = func_0202f368();
    v2 = func_020197fc();
    if (v1->mUnk_58 == 0) {
        if (v2->mUnk_16 == 4) {
            v2->mUnk_30.mUnk_02 = v1->mUnk_54;
            v2->mUnk_30.mUnk_04 = 2;
            func_02019818(0);
        } else {
            v3 = v1->mUnk_5c;
            v4 = v1->mUnk_54;
            if (v4 == v3) {
                func_02019818(0);
            } else {
                v5 = v3 << 3;
                if (v4 >= v5 / 0xa) {
                    func_02019818(1);
                } else {
                    func_02019818(2);
                }
            }
        }
    }
    v1->mUnk_58 = v1->mUnk_58 + 1;
    if (func_02019808() == 3) {
        data_02112acc = (s32(*)()) func_02019c34;
        v1->mUnk_10 = 1;
    }
}

// non-matching: frame, regs, order: 19 words differ (first +0x0)
void func_020651b4(void) {
    struct Unk020651b4X *v1;
    s32 v2;
    struct Unk0211399c *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    struct Unk02059208X *v7;
    struct Unk02059208X *v8;
    struct Unk0210bc6c *v9;
    s32 v10;

    v1 = func_0202f368();
    v2 = v1->mUnk_44;
    v3 = func_0206e770();
    if (v2 == 0) {
        if (func_0202acbc(v1->mUnk_20, 0) == 0) {
            return;
        }
        v1->mUnk_44 = 1;
        v1->mUnk_50 = func_02065170(v3->mUnk_00 - 0x80, v3->mUnk_02 - 0x60);
        v1->mUnk_20->mUnk_06 = 0x7c;
        v1->mUnk_38->mUnk_20 = 1;
        return;
    }
    if (v2 == 1) {
        if (v3->mUnk_04 == 1) {
            v4 = func_02065170(v3->mUnk_00 - 0x80, v3->mUnk_02 - 0x60);
            v1->mUnk_20->mUnk_10 = v4;
            v5 = v1->mUnk_40;
            v6 = v1->mUnk_50 - v4;
            if (v6 < 0) {
                v6 = -v6;
            }
            v1->mUnk_40 = v5 + v6;
            if (v6 > 0x1999) {
                func_0202ec14(0x71);
            }
            if (v1->mUnk_40 >= 0xa0000) {
                v1->mUnk_40 = 0;
                v1->mUnk_20->mUnk_10 = 0;
                v1->mUnk_44 = 2;
                func_0202ec14(0x72);
                if (data_02112ad0 == 1) {
                    func_0202c03c(v1->mUnk_20, 3);
                    func_0202c03c(v1->mUnk_1c, 2);
                    v7 = func_0202b024(1, &data_02112ad4, 0, 0, 0x40);
                    v7->mUnk_06 = 0x80;
                    v7->mUnk_08 = 0x60;
                } else {
                    v8 = func_0202b024(1, &data_02112ad4, 0, 0, 0x40);
                    v8->mUnk_06 = 0x78;
                    v8->mUnk_08 = 0x60;
                }
            }
            v1->mUnk_50 = v4;
            return;
        }
        v1->mUnk_20->mUnk_06 = 0x80;
        v1->mUnk_20->mUnk_10 = 0;
        v1->mUnk_44 = 0;
        v1->mUnk_38->mUnk_20 = 3;
        return;
    }
    v1->mUnk_58 = v1->mUnk_58 + 1;
    v9 = v1->mUnk_20;
    v9->mUnk_06 = v9->mUnk_06 - 2;
    v10 = v1->mUnk_58 * 0x1f;
    v1->mUnk_20->mUnk_1a = 0x1f - v10 / 0x20;
    if (v1->mUnk_58 != 0x20) {
        return;
    }
    v1->mUnk_44 = 0;
    v1->mUnk_58 = 0;
    if (data_02112ad0 != 0) {
        v1->mUnk_3c = 5;
        return;
    }
    v1->mUnk_3c = v1->mUnk_3c + 1;
    v1->mUnk_38->mUnk_20 = 4;
}

s32 func_02065170(s32 a0, s32 a1) {
    u32 v1;
    u16 v2;

    v1 = FX_Atan2Idx(a1, a0);
    if (v1 < 0x7800) {
        return 0xf800;
    }
    if (v1 > 0x8800) {
        v2 = 0x800;
    } else {
        v2 = v1 + 0x8000;
    }
    return v2;
}

// non-matching: frame, regs, order: 56 words differ (first +0x0)
void func_02064fa4(void) {
    struct Unk02064fa4X *v1;
    s32 v2;
    s32 v3;
    struct Unk0211399c *v4;
    s32 v5;
    struct Unk02064fa4Z *v6;
    struct Unk02064fa4Z *v7;
    s32 v8;
    s32 v9;

    v1 = func_0202f368();
    v2 = v1->mUnk_3c;
    v3 = v1->mUnk_44;
    v4 = func_0206e770();
    v5 = v2 + 1;
    if (v3 == 0) {
        if (func_0202ac30(v1->mUnk_1c[v5], 0) == 0) {
            return;
        }
        v1->mUnk_44 = 1;
        v1->mUnk_4c = v4->mUnk_02;
        if ((v1->mUnk_3c & 1) == 1) {
            v1->mUnk_1c[v5]->mUnk_08 = 0x62;
        } else {
            v1->mUnk_1c[v5]->mUnk_08 = 0x5c;
        }
        v1->mUnk_38->mUnk_20 = 1;
        return;
    }
    if (v3 == 1) {
        if (v4->mUnk_04 == 1) {
            if ((v2 & 1) == 1) {
                if (v4->mUnk_02 - v1->mUnk_4c <= 0x18) {
                    return;
                }
                func_0202ec14(0x72);
                v1->mUnk_44 = 2;
                return;
            }
            if (v1->mUnk_4c - v4->mUnk_02 <= 0x18) {
                return;
            }
            func_0202ec14(0x72);
            v1->mUnk_44 = 2;
            return;
        }
        v1->mUnk_1c[v5]->mUnk_08 = 0x60;
        v1->mUnk_44 = 0;
        v1->mUnk_38->mUnk_20 = 3;
        return;
    }
    v1->mUnk_58 = v1->mUnk_58 + 1;
    if ((v1->mUnk_3c & 1) != 1) {
        v6 = v1->mUnk_1c[v5];
        v6->mUnk_08 = v6->mUnk_08 - 2;
    } else {
        v7 = v1->mUnk_1c[v5];
        v7->mUnk_08 = v7->mUnk_08 + 2;
    }
    v8 = v1->mUnk_58 * 0x1f;
    v1->mUnk_1c[v5]->mUnk_1a = 0x1f - v8 / 0x20;
    if (v1->mUnk_58 != 0x20) {
        return;
    }
    v1->mUnk_44 = 0;
    v1->mUnk_58 = 0;
    v1->mUnk_3c = v1->mUnk_3c + 1;
    v9 = v1->mUnk_3c;
    if (v9 != 5) {
        v1->mUnk_38->mUnk_20 = v9 + 3;
    }
}

// non-matching: size, frame: 36 bytes smaller (0x250 vs 0x274); 32 words differ (first +0x0)
void func_02064d30(void) {
    void *v1;
    s32 v2;
    struct Unk0211399c *v3;
    u16 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;

    v1 = func_0202f368();
    v2 = *(s32 *) ((u8 *) v1 + 0x44);
    v3 = func_0206e770();
    if (v2 == 0) {
        if (func_0202ac30((void *) (*(s32 *) ((u8 *) v1 + 0x34)), 0) == 0) {
            return;
        }
        *(s32 *) ((u8 *) v1 + 0x44) = 1;
        *(s32 *) ((u8 *) v1 + 0x48) = *(u16 *) ((u8 *) v3);
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x34) + 6) = 0x84;
        return;
    }
    if (v2 == 1) {
        if (*(u16 *) ((u8 *) v3 + 4) == 1) {
            v4 = FX_Atan2Idx(*(u16 *) ((u8 *) v3 + 2) - 0x60, *(u16 *) ((u8 *) v3) - 0x80) + 0x4000;
            if (v4 < 0x3800) {
                *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x34) + 0x10) = 0xf800;
            } else if (v4 > 0x4800) {
                *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x34) + 0x10) = 0x800;
            } else {
                *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x34) + 0x10) = v4 - 0x4000;
            }
            v5 = *(u16 *) ((u8 *) v3);
            v6 = *(s32 *) ((u8 *) v1 + 0x48);
            if (v5 <= v6) {
                return;
            }
            if (v5 - v6 <= 0x18) {
                return;
            }
            if (v4 >= 0x3800 && v4 <= 0x4800) {
                *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x34) + 0x10) = 0;
                *(s32 *) ((u8 *) v1 + 0x44) = 2;
                return;
            }
            *(u16 *) ((u8 *) v1 + 0x50) = v4;
            *(s32 *) ((u8 *) v1 + 0x44) = 3;
            return;
        }
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x34) + 6) = 0x80;
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x34) + 8) = 0x60;
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x34) + 0x10) = 0;
        *(s32 *) ((u8 *) v1 + 0x44) = 0;
        return;
    }
    if (v2 == 2) {
        (*(s32 *) ((u8 *) v1 + 0x58))++;
        v10 = *(s32 *) ((u8 *) v1 + 0x34);
        *(u16 *) ((u8 *) v10 + 6) = *(s16 *) ((u8 *) v10 + 6) + 2;
        v11 = *(s32 *) ((u8 *) v1 + 0x58) * 0x1f;
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x34) + 0x1a) = 0x1f - v11 / 0x20;
    } else if (v2 == 3) {
        (*(s32 *) ((u8 *) v1 + 0x58))++;
        v7 = *(s32 *) ((u8 *) v1 + 0x58) * *(s16 *) ((u8 *) data_0207c53c + (*(u16 *) ((u8 *) v1 + 0x50) >> 4 << 2))
             << 1;
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x34) + 6) = v7 / 0x1000 + 0x80;
        v8 = *(s32 *) ((u8 *) v1 + 0x58) *
                 -*(s16 *) ((u8 *) data_0207c53c + ((*(u16 *) ((u8 *) v1 + 0x50) >> 4 << 1) + 1 << 1))
             << 1;
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x34) + 8) = v8 / 0x1000 + 0x60;
        v9 = *(s32 *) ((u8 *) v1 + 0x58) * 0x1f;
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x34) + 0x1a) = 0x1f - v9 / 0x20;
    }
    if (*(s32 *) ((u8 *) v1 + 0x58) == 0x20) {
        *(s32 *) ((u8 *) v1 + 0x44) = 0;
        *(s32 *) ((u8 *) v1 + 0x58) = 0;
    }
}

void func_02064cc0(void) {
    struct Unk0205bba8Y *v1;

    v1 = func_0202f368();
    v1->mUnk_1c = func_0202b024(1, &data_02112b3c, 0, 0, 0);
    v1->mUnk_1c->mUnk_06 = 0x60;
    v1->mUnk_1c->mUnk_08 = 0x60;
    v1->mUnk_1c->mUnk_1a = 0;
    v1->mUnk_14 = (s32(*)()) func_02064b7c;
    v1->mUnk_00 = (s32(*)()) func_02064b8c;
}

// non-matching: regs, order: 14 words differ (first +0xd8)
void func_02064b8c(void) {
    struct Unk0205ba0cY *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = func_0202f368();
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
        if ((v2 & 1) == 0) {
            func_0202bda4(v1->mUnk_1c);
            func_0202c03c(v1->mUnk_1c, 1);
            v1->mUnk_1c->mUnk_08 = 0x80;
        } else {
            func_0202bda4(v1->mUnk_1c);
            func_0202c03c(v1->mUnk_1c, 0);
            v1->mUnk_1c->mUnk_08 = 0x48;
        }
        if (v1->mUnk_20 < 6) {
            v1->mUnk_1c->mUnk_06 = 0x80;
        } else {
            v1->mUnk_1c->mUnk_06 = 0x98;
        }
        v1->mUnk_24 = 0;
        v1->mUnk_20 = 0;
        return;
    }
    v1->mUnk_24 = v1->mUnk_24 + 1;
    if (v1->mUnk_24 >= 0x20) {
        v1->mUnk_24 = 0;
    }
    v3 = v1->mUnk_24 << 0xf;
    v4 = (s16) ((struct Unk02064b8cX *) data_0207c53c)[v3 + ((u32) (v3 >> 4) >> 0x1b) >> 9].mUnk_00 * 0x1f;
    v1->mUnk_1c->mUnk_1a = v4 / 0x1000;
}

void func_02064b7c(s32 a0) {
    func_0202b1a0((struct Unk0206dd7c **) (a0 + 0x1c));
}

void func_02064ab0(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = func_0202f368();
    v2 = func_020197fc();
    data_0211298c = 0;
    if (v2->mUnk_16 == 4) {
        v2->mUnk_30.mUnk_01 = 0xa;
        data_02112990 = 0;
    } else {
        v3 = v2->mUnk_14;
        data_02112990 = v3;
        if (v3 >= 4) {
            data_02112990 = 0;
        }
    }
    func_020649d0();
    func_0206491c();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_02064878, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02064a74;
    v1->mUnk_14 = (s32(*)()) func_02064a58;
    func_0202c1a0(1);
}

void func_02064a74(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_0211298c;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
        data_0211298c = 0;
    }
}

void func_02064a58(void) {
    func_0202dd48();
    func_0202b0f0();
    func_020648e8();
}

s32 func_020649d0(void) {
    s32 v1;
    struct Unk020649d0Y b4;

    b4.mUnk_00 = data_02084490.mUnk_00;
    func_0202c490();
    func_0202c3c4();
    func_0202e4c4(&b4, 0);
    func_02038554();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size: 4 bytes larger (0xb8 vs 0xb4); 12 words differ (first +0x8)
void func_0206491c(void) {
    s32 v2;
    struct Unk0206491cX *v1;
    struct Unk0206491cX b0;
    u8 b40[40];

    v1 = &b0;
    for (v2 = 5; v2 != 0; v2--) {
        v1->mUnk_00 = data_020844ac.mUnk_00;
    }
    b0.mUnk_00.mUnk_08->mUnk_16 = data_02112990 + 0x30;
    b0.mUnk_00.mUnk_0c->mUnk_16 = data_02112990 + 0x30;
    b0.mUnk_10->mUnk_16 = data_02112990 + 0x30;
    b0.mUnk_14->mUnk_16 = data_02112990 + 0x30;
    func_0202e0b8((struct Unk020226d0 *) (&b0), &data_02112994);
    func_0202e0b8((struct Unk020226d0 *) b40, &data_021129fc);
    func_020383bc(0);
    func_0206df2c();
    func_0206ea34(2, (struct Unk020d34c4 *) data_02112a64);
}

void func_020648e8(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02112994;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 3);
}

void func_02064878(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    func_02019b4c(data_02112a64);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    if (func_020197fc()->mUnk_16 == 4) {
        func_02038394(0xe10);
    } else {
        func_02038394(0x708);
    }
    func_0206d550(0x26, 5);
    func_020646ec();
    *v1 = (s32(*)()) func_020645fc;
}
