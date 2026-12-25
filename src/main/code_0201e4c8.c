#include "main/code_0201e4c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"
#include "main/code_0206e6a4.h"

// non-matching: size: 16 bytes smaller (0x7c vs 0x8c); 14 words differ (first +0x28)
void func_0201f118(void) {
    struct Unk0201f118Z *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    func_0206e764();
    v1 = func_0202f368();
    v2 = func_020197fc();
    v3 = v1->mUnk_20;
    switch (v3) {
        case 0:
            v2->mUnk_1a = 0;
            data_020d3ae8 = 1;
            func_0202f564((s32(*)()) func_0201efb8, 0x10);
            func_0201ee7c();
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 1:
            if (func_0202cab4() == 0) {
                v1->mUnk_20 = 0xa;
            }
            break;
    }
}

void func_0201efb8(void) {
    struct Unk0201efb8Y *v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    s32 v4;
    struct Unk0210bc6c *v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;

    v1 = func_0202f368();
    v2 = v1->mUnk_20;
    switch (v2) {
        case 0:
            v1->mUnk_24 = func_0202b024(1, &data_020d3af4, -1, 0, 1);
            func_0202b014(v1->mUnk_24, 0x80, 0x14, 0x3c);
            v1->mUnk_24->mUnk_0e = 0;
            v3 = v1->mUnk_24;
            v3->mUnk_0c = v3->mUnk_0e;
            v1->mUnk_38 = func_0202b024(4, data_020d3e34, -1, 0, 8);
            func_0202b014(v1->mUnk_38, 0x80, 0x6c, 3);
            func_0202beb4(v1->mUnk_38);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 1:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            v4 = v1->mUnk_1c;
            if (v4 <= 9) {
                v5 = v1->mUnk_24;
                v5->mUnk_0c = v5->mUnk_0c + 0x200;
                v6 = v1->mUnk_24;
                v6->mUnk_0e = v6->mUnk_0c;
                return;
            }
            if (v4 <= 0xb) {
                v7 = v1->mUnk_24;
                v7->mUnk_0c = v7->mUnk_0c - 0x100;
                v8 = v1->mUnk_24;
                v8->mUnk_0e = v8->mUnk_0c;
                return;
            }
            v1->mUnk_24->mUnk_0e = 0x1000;
            v9 = v1->mUnk_24;
            v9->mUnk_0c = v9->mUnk_0e;
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 3;
            break;
    }
}

void func_0201ee7c(void) {
    s32 v1;
    struct Unk0202f35c *v2;
    struct Unk021139dc *v3;
    struct Unk0202f35c *v4;
    struct Unk021139dc *v5;
    struct Unk0202f35c *v6;
    struct Unk021139dc *v7;

    func_020197fc();
    func_0202ec14(8);
    for (v1 = 0; v1 < 4; v1++) {
        v2 = func_0202f564((s32(*)()) func_0201ec00, 0x20);
        v2->mUnk_24 = v1;
        v2->mUnk_28 = 0;
        v3 = func_0206eab8();
        v3->mUnk_00 = v3->mUnk_04 * v3->mUnk_00 + v3->mUnk_08;
        v2->mUnk_68 = (u16) ((u32) ((v3->mUnk_00 >> 0x10) * 6) >> 0x10);
        v4 = func_0202f564((s32(*)()) func_0201e9e8, 0x20);
        v4->mUnk_24 = v1;
        v4->mUnk_28 = 1;
        v5 = func_0206eab8();
        v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
        v4->mUnk_68 = (u16) ((u32) ((v5->mUnk_00 >> 0x10) * 6) >> 0x10);
        v6 = func_0202f564((s32(*)()) func_0201e9e8, 0x20);
        v6->mUnk_24 = v1;
        v6->mUnk_28 = 2;
        v7 = func_0206eab8();
        v7->mUnk_00 = v7->mUnk_04 * v7->mUnk_00 + v7->mUnk_08;
        v6->mUnk_68 = (u16) ((u32) ((v7->mUnk_00 >> 0x10) * 6) >> 0x10);
    }
}

// non-matching: size: 8 bytes smaller (0x274 vs 0x27c); 16 words differ (first +0x24)
void func_0201ec00(void) {
    struct Unk020d3328 *v1;
    struct Unk0201e4c8 *v2;
    s32 v3;
    s32 v4;
    struct Unk0210bc6c *v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;

    func_0206e764();
    v1 = func_020197fc();
    v2 = func_0202f368();
    v3 = v2->mUnk_20;
    if (v3 > 1) {
        return;
    }
    if (v3 < -1) {
        return;
    }
    switch (v3) {
        case 0:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            if (v2->mUnk_1c < 0xa) {
                return;
            }
            v2->mUnk_58 = func_0202b024(1, &data_020d3af4, v2->mUnk_24 + 4, -1, 1);
            func_0201e948(v2, 0);
            v2->mUnk_58->mUnk_0c = 0;
            v2->mUnk_58->mUnk_0e = 0;
            v2->mUnk_1c = 0;
            v2->mUnk_20 = -1;
            break;
        case -1:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            v4 = v2->mUnk_1c - v2->mUnk_68;
            if (v4 < 0) {
                return;
            }
            if (v4 <= 9) {
                v5 = v2->mUnk_58;
                v5->mUnk_0c = v5->mUnk_0c + 0x200;
                v6 = v2->mUnk_58;
                v6->mUnk_0e = v6->mUnk_0c;
                if (v2->mUnk_24 != 0) {
                    return;
                }
                if (v2->mUnk_1c - v2->mUnk_68 != 6) {
                    return;
                }
                func_0202ec14(0x15);
                return;
            }
            if (v4 <= 0xb) {
                v7 = v2->mUnk_58;
                v7->mUnk_0c = v7->mUnk_0c - 0x100;
                v8 = v2->mUnk_58;
                v8->mUnk_0e = v8->mUnk_0c;
                return;
            }
            v2->mUnk_58->mUnk_0e = 0x1000;
            v9 = v2->mUnk_58;
            v9->mUnk_0c = v9->mUnk_0e;
            v2->mUnk_1c = 0;
            v2->mUnk_20 = 1;
            break;
        case 1:
            if (func_0202ac30(v2->mUnk_58, v1->mUnk_16) != 0) {
                func_0202bda4(v2->mUnk_58);
                func_0202c03c(v2->mUnk_58, v2->mUnk_24 + 8);
                func_0202ec14(2);
                if (data_020aa3ec[data_020d3af0].mUnk_00[v2->mUnk_24].mUnk_00 == 1) {
                    v2->mUnk_20 = 0x63;
                    data_020d3aec = data_020aa3f0[data_020d3af0].mUnk_00[v2->mUnk_24].mUnk_00;
                    func_020537c4(v1, 0, 0x180);
                    v1->mUnk_16 = data_020aa3ee[data_020d3af0].mUnk_00[v2->mUnk_24].mUnk_00;
                }
            }
            func_0201e4c8(v2);
            break;
    }
}

// non-matching: size: 8 bytes smaller (0x210 vs 0x218); 28 words differ (first +0x54)
void func_0201e9e8(void) {
    struct Unk0201e4c8 *v1;
    s32 v2;
    struct Unk021139dc *v3;
    u16 v4;
    struct Unk021139dc *v5;
    struct Unk0210bc6c *v6;
    s32 v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    struct Unk0210bc6c *v10;
    struct Unk0210bc6c *v11;
    struct Unk0210bc6c *v12;

    func_0206e764();
    func_020197fc();
    v1 = func_0202f368();
    v2 = v1->mUnk_20;
    if (v2 <= 1) {
        if (v2 < -1) {
            return;
        }
        switch (v2) {
            case 0:
                v1->mUnk_1c = v1->mUnk_1c + 1;
                if (v1->mUnk_1c < 0x14) {
                    return;
                }
                v3 = func_0206eab8();
                v3->mUnk_00 = v3->mUnk_04 * v3->mUnk_00 + v3->mUnk_08;
                v4 = (u32) ((v3->mUnk_00 >> 0x10) * 5) >> 0x10;
                v5 = func_0206eab8();
                v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
                v1->mUnk_58 = func_0202b024(1, &((u8 *) &data_020d3af4)[v4 + 2],
                                            (u16) ((u32) ((v5->mUnk_00 >> 0x10) * 0xf) >> 0x10), -1, 1);
                func_0201e948(v1, v1->mUnk_28);
                v1->mUnk_58->mUnk_0e = 0;
                v6 = v1->mUnk_58;
                v6->mUnk_0c = v6->mUnk_0e;
                v1->mUnk_1c = 0;
                v1->mUnk_20 = -1;
                break;
            case -1:
                v1->mUnk_1c = v1->mUnk_1c + 1;
                v7 = v1->mUnk_1c - v1->mUnk_68;
                if (v7 < 0) {
                    return;
                }
                if (v7 <= 9) {
                    v8 = v1->mUnk_58;
                    v8->mUnk_0c = v8->mUnk_0c + 0x200;
                    v9 = v1->mUnk_58;
                    v9->mUnk_0e = v9->mUnk_0c;
                    return;
                }
                if (v7 <= 0xb) {
                    v10 = v1->mUnk_58;
                    v10->mUnk_0c = v10->mUnk_0c - 0x100;
                    v11 = v1->mUnk_58;
                    v11->mUnk_0e = v11->mUnk_0c;
                    return;
                }
                v1->mUnk_58->mUnk_0e = 0x1000;
                v12 = v1->mUnk_58;
                v12->mUnk_0c = v12->mUnk_0e;
                v1->mUnk_1c = 0;
                v1->mUnk_20 = 1;
                break;
            case 1:
                func_0201e4c8(v1);
                break;
        }
    } else {
        if (v2 != 0x63) {
            return;
        }
        func_0202b1a0((struct Unk0206dd7c **) (&v1->mUnk_58));
        v1->mUnk_10 = 1;
    }
}

// non-matching: size: 28 bytes smaller (0x84 vs 0xa0); 11 words differ (first +0x48)
void func_0201e948(struct Unk0201e4c8 *a0, s32 a1) {
    s32 v1;

    func_020197fc();
    if (a1 == 0) {
        func_0202b014(a0->mUnk_58, 0x80, (s16) (a0->mUnk_24 * 0x26 + 0x38), 0x28);
    } else {
        v1 = a0->mUnk_24 * 0x26 + 0x38 << 0x10;
        func_0202b014(a0->mUnk_58, a1 == 1 ? 0x18 : 0xe8);
    }
    a0->mUnk_50 = a0->mUnk_58->mUnk_06;
    a0->mUnk_54 = a0->mUnk_58->mUnk_08;
    func_0201e78c(a0);
}

// non-matching: size: 40 bytes smaller (0x194 vs 0x1bc); 21 words differ (first +0x64)
void func_0201e78c(struct Unk0201e4c8 *a0) {
    struct Unk021139dc *v1;
    struct Unk021139dc *v2;
    struct Unk021139dc *v3;
    struct Unk021139dc *v4;
    struct Unk021139dc *v5;
    struct Unk021139dc *v6;

    v1 = func_0206eab8();
    v1->mUnk_00 = v1->mUnk_04 * v1->mUnk_00 + v1->mUnk_08;
    a0->mUnk_30 = (u16) ((u32) ((v1->mUnk_00 >> 0x10) * 3) >> 0x10);
    a0->mUnk_30 = 0;
    v2 = func_0206eab8();
    v2->mUnk_00 = v2->mUnk_04 * v2->mUnk_00 + v2->mUnk_08;
    a0->mUnk_2c = (u16) (v2->mUnk_00 >> 0x10 >> 0xf);
    v3 = func_0206eab8();
    v3->mUnk_00 = v3->mUnk_04 * v3->mUnk_00 + v3->mUnk_08;
    a0->mUnk_40 = (u16) (v3->mUnk_00 >> 0x10 >> 0xf);
    v4 = func_0206eab8();
    v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
    a0->mUnk_3c = (u16) (v4->mUnk_00 >> 0x10 >> 0xf);
    v5 = func_0206eab8();
    v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
    if ((u16) (v5->mUnk_00 >> 0x10 >> 0xf) != 0) {
        a0->mUnk_40 = -1;
    } else {
        a0->mUnk_30 = -1;
    }
    a0->mUnk_4c = 2;
    if (a0->mUnk_28 == 0) {
        a0->mUnk_4c = 1;
        if (a0->mUnk_30 != -1) {
            a0->mUnk_30 = -1;
            v6 = func_0206eab8();
            v6->mUnk_00 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
            a0->mUnk_40 = (u16) (v6->mUnk_00 >> 0x10 >> 0xf);
        }
    }
    a0->mUnk_38 = 0;
    a0->mUnk_34 = a0->mUnk_38;
    a0->mUnk_48 = 0;
    a0->mUnk_44 = a0->mUnk_48;
    a0->mUnk_58->mUnk_0c = 0x1000;
    a0->mUnk_58->mUnk_0e = 0x1000;
}

// non-matching: regs: 18 words differ (first +0x19c)
void func_0201e4c8(struct Unk0201e4c8 *a0) {
    struct Unk0210bc6c *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    u16 v7;
    u16 v8;
    s32 v9;
    struct Unk0210bc6c *v10;
    s32 v11;
    struct Unk0210bc6c *v12;
    s32 v13;
    struct Unk0210bc6c *v14;
    s32 v15;
    s16 v16;
    s16 v17;
    s32 v18;
    struct Unk0210bc6c *v19;
    s32 v20;
    s32 v21;
    struct Unk0210bc6c *v22;
    s32 v23;
    s32 v24;
    struct Unk0210bc6c *v25;

    v1 = a0->mUnk_58;
    v2 = a0->mUnk_30;
    v3 = v1->mUnk_0c;
    v4 = v1->mUnk_0e;
    v5 = v1->mUnk_06;
    v6 = v1->mUnk_08;
    if (v2 != -1) {
        if (a0->mUnk_2c != 0) {
            v7 = v3 - 0xc0;
            v8 = v4 - 0xc0;
        } else {
            v7 = v3 + 0xc0;
            v8 = v4 + 0xc0;
        }
        if (v2 == 0) {
            v1->mUnk_0c = v7;
            a0->mUnk_58->mUnk_0e = v8;
        } else if (v2 == 1) {
            v1->mUnk_0c = v7;
        } else if (v2 == 2) {
            v1->mUnk_0e = v8;
        }
        v9 = a0->mUnk_2c;
        if (v9 != 0) {
            v10 = a0->mUnk_58;
            if (v10->mUnk_0c < 0xd00 || v10->mUnk_0e < 0xd00) {
                v11 = v9 == 0;
                a0->mUnk_2c = v11;
                a0->mUnk_34 = a0->mUnk_34 + 1;
            }
        } else {
            v12 = a0->mUnk_58;
            if (v12->mUnk_0c > 0x1300 || v12->mUnk_0e > 0x1300) {
                v13 = v9 == 0;
                a0->mUnk_2c = v13;
                a0->mUnk_34 = a0->mUnk_34 + 1;
            }
        }
        if (a0->mUnk_34 >= 2) {
            v14 = a0->mUnk_58;
            if (v14->mUnk_0c == 0x1000 && v14->mUnk_0e == 0x1000) {
                func_0201e78c(a0);
            }
        }
    }
    if (a0->mUnk_40 == -1) {
        return;
    }
    a0->mUnk_48 = a0->mUnk_48 + 1;
    v15 = a0->mUnk_48;
    if (v15 % 3 != 0) {
        return;
    }
    if (a0->mUnk_3c != 0) {
        v16 = v5 - 1;
        v17 = v6 - 1;
    } else {
        v16 = v5 + 1;
        v17 = v6 + 1;
    }
    if (a0->mUnk_40 == 0) {
        a0->mUnk_58->mUnk_06 = v16;
    } else {
        a0->mUnk_58->mUnk_08 = v17;
    }
    v18 = a0->mUnk_3c;
    if (v18 != 0) {
        v19 = a0->mUnk_58;
        v20 = a0->mUnk_4c;
        if (v19->mUnk_06 < a0->mUnk_50 - v20 || v19->mUnk_08 < a0->mUnk_54 - v20) {
            v21 = v18 == 0;
            a0->mUnk_3c = v21;
            a0->mUnk_44 = a0->mUnk_44 + 1;
        }
    } else {
        v22 = a0->mUnk_58;
        v23 = a0->mUnk_4c;
        if (v22->mUnk_06 > a0->mUnk_50 + v23 || v22->mUnk_08 > a0->mUnk_54 + v23) {
            v24 = v18 == 0;
            a0->mUnk_3c = v24;
            a0->mUnk_44 = a0->mUnk_44 + 1;
        }
    }
    if (a0->mUnk_44 < 2) {
        return;
    }
    v25 = a0->mUnk_58;
    if (v25->mUnk_06 != a0->mUnk_50) {
        return;
    }
    if (v25->mUnk_08 != a0->mUnk_54) {
        return;
    }
    func_0201e78c(a0);
}
