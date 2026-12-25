#include "main/code_02072074.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02033f08.h"
#include "main/code_02037b8c.h"
#include "main/code_020590d4.h"
#include "main/code_0206e6a4.h"
#include "main/code_020717b0.h"

void func_02072c7c(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02113dec;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 6);
}

// non-matching: size: 16 bytes larger (0x1c4 vs 0x1b4); 34 words differ (first +0x34)
void func_02072ac8(void) {
    struct Unk02072ac8Z *v1;
    struct Unk020d3328 *v2;
    s32 v3;
    struct Unk0202f35c *v4;
    s32 v5;
    u16 v6;
    struct Unk021139dc *v7;
    u16 v8;
    s32 v9;
    s32 v10;

    v1 = func_0202f368();
    v2 = func_020197fc();
    func_02019b4c(data_02113f8c);
    func_02034394(data_02113f24, data_02113ff4);
    func_020718dc();
    func_020729e8();
    v3 = 0;
    while (data_02113de8->mUnk_04[v3] != -1) {
        v4 = func_0202f564((s32(*)()) func_0207259c, 0x10);
        v4->mUnk_28 = v3;
        v4->mUnk_1c = (s32 *) v1;
        v1->mUnk_24[v3] = v3;
        v3++;
        data_02113ddc = data_02113ddc + 1;
        if (v3 < 8) {
            continue;
        }
        break;
    }
    v5 = 0;
    do {
        v6 = data_02113ddc - 1;
        v7 = func_0206eab8();
        v7->mUnk_00 = v7->mUnk_04 * v7->mUnk_00 + v7->mUnk_08;
        if (v6 == 0) {
            v8 = v7->mUnk_00 >> 0x10;
        } else {
            v8 = (u32) ((v7->mUnk_00 >> 0x10) * v6) >> 0x10;
        }
        v5++;
        v9 = v1->mUnk_24[v8 + 1];
        v1->mUnk_24[v8 + 1] = v1->mUnk_24[0];
        v1->mUnk_24[0] = v9;
    } while (v5 < 0xa);
    func_0202f564((s32(*)()) func_02038288, 0x15);
    if (v2->mUnk_16 == 4) {
        v10 = v2->mUnk_30.mUnk_00 * 0x3c;
        func_02038394((s16) (data_02113ddc * (0xb4 - v10 / 4)));
    } else {
        func_02038394((s16) (data_02113ddc * 0xb4));
    }
    v1->mUnk_00 = (s32(*)()) func_020729a4;
}

void func_020729e8(void) {
    void *v1;

    v1 = func_0202f368();
    if (*(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_02113de8)) == 0xe) {
        *(s32 *) ((u8 *) v1 + 0x1c) = (s32) func_0202b024(1, (void *) ((s32) data_02113e54), 0xa, -1, 0);
    } else {
        *(s32 *) ((u8 *) v1 + 0x1c) = (s32) func_0202b024(1, (void *) ((s32) &data_02113dec), 0, -1, 0);
    }
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 6) = 0x80;
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 8) = 0x88;
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x1c) + 0xa) = 0x29;
    *(s32 *) ((u8 *) v1 + 0x20) = (s32) func_0202b024(1, (void *) ((s32) data_02113e54), 2, -1, 0);
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x20) + 6) = 0x80;
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x20) + 8) = 0x88;
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x20) + 0xa) = 0x28;
}

void func_020729a4(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    func_0202f564((s32(*)()) func_02071af4, 0x11)->mUnk_24 = (s32) v1;
    *v1 = (s32(*)()) func_02072944;
}

void func_02072944(void) {
    struct Unk02072944Z *v1;

    v1 = func_0202f368();
    if (v1->mUnk_54 != 0) {
        return;
    }
    if (func_02038374() != 2 && v1->mUnk_44 != data_02113ddc && v1->mUnk_48 < 3) {
        return;
    }
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_02072848;
}

void func_02072848(void) {
    struct Unk02072848Z *v1;
    struct Unk020d3328 *v2;
    s32 v3;
    s32 v4;

    v1 = func_0202f368();
    v2 = func_020197fc();
    if (v1->mUnk_50 == 0) {
        if (v2->mUnk_16 == 4) {
            v2->mUnk_30.mUnk_02 = v2->mUnk_30.mUnk_00;
            if (v1->mUnk_44 == data_02113ddc) {
                if (v2->mUnk_30.mUnk_00 == v2->mUnk_30.mUnk_01 - 1) {
                    v2->mUnk_30.mUnk_04 = 2;
                }
                func_02019818(0);
            } else {
                v2->mUnk_30.mUnk_04 = 1;
                func_02019818(2);
            }
        } else {
            v3 = v1->mUnk_44;
            v4 = data_02113ddc;
            if (v3 == v4 && v1->mUnk_48 == 0) {
                func_02019818(0);
            } else if (v3 == v4) {
                func_02019818(1);
            } else {
                func_02019818(2);
            }
        }
    }
    v1->mUnk_50 = v1->mUnk_50 + 1;
    if (func_02019808() == 3) {
        data_02113de0 = (s32(*)()) func_02019c34;
        v1->mUnk_10 = 1;
    }
}

// non-matching: size: 4 bytes smaller (0x2a8 vs 0x2ac); 16 words differ (first +0x14)
void func_0207259c(void) {
    struct Unk0207259cY *v1;
    s32 v2;
    struct Unk02113de4B *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;

    v1 = func_0202f368();
    v2 = data_02113de8->mUnk_04[v1->mUnk_28] * 0x1c;
    v3 = (struct Unk02113de4B *) data_02113de4;
    if (*(s32 *) ((u8 *) v3 + v2 + 4) < 2) {
        v1->mUnk_20 = func_0202b024(1, &data_02113dec, 1, -1, 2);
        v4 = (u16) (0xc000 / (data_02113ddc + 1) * (v1->mUnk_28 + 1) - 0x2000) >> 4 << 1;
        v5 = -((s16 *) data_0207c53c)[v4 + 1] * 0x60;
        v1->mUnk_20->mUnk_06 = v5 / 0x1000 + 0x80;
        v6 = -((s16 *) data_0207c53c)[v4] * 0x60;
        v1->mUnk_20->mUnk_08 = v6 / 0x1000 + 0x88;
        v1->mUnk_20->mUnk_0a = 0xd;
        v1->mUnk_24 = func_0202b024(
            1, data_02113e54,
            ((struct Unk02113de4B *) data_02113de4)->mUnk_00[data_02113de8->mUnk_04[v1->mUnk_28]].mUnk_00, -1, 0);
        v1->mUnk_24->mUnk_06 = v1->mUnk_20->mUnk_06;
        v1->mUnk_24->mUnk_08 = v1->mUnk_20->mUnk_08;
        v1->mUnk_24->mUnk_0a = 0xc;
    } else {
        v1->mUnk_20 = func_0202b024(1, data_02113e54, *(s32 *) ((u8 *) v3 + v2), -1, 2);
        v7 = (u16) (0xc000 / (data_02113ddc + 1) * (v1->mUnk_28 + 1) - 0x2000) >> 4 << 1;
        v8 = -((s16 *) data_0207c53c)[v7 + 1] * 0x60;
        v1->mUnk_20->mUnk_06 = v8 / 0x1000 + 0x80;
        v9 = -((s16 *) data_0207c53c)[v7] * 0x60;
        v1->mUnk_20->mUnk_08 = v9 / 0x1000 + 0x88;
        v1->mUnk_20->mUnk_0a = 0xd;
        v1->mUnk_24 = func_0202b024(
            1, data_02113e54,
            ((struct Unk02113de4B *) data_02113de4)->mUnk_00[data_02113de8->mUnk_04[v1->mUnk_28]].mUnk_00, -1, 0);
        v1->mUnk_24->mUnk_1a = 0;
    }
    v1->mUnk_00 = (s32(*)()) func_02072578;
}

void func_02072578(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() == 0) {
        *v1 = (s32(*)()) func_020722b8;
    }
}

void func_020722b8(void) {
    struct Unk020722b8W *v1;
    struct Unk0211399c *v2;
    struct Unk020722b8Z *v3;
    s32 v4;
    s32 v5;
    struct Unk020722b8Y *v6;
    struct Unk020722b8Y *v7;
    struct Unk020722b8X *v8;
    struct Unk020722b8X *v9;
    struct Unk020722b8Y *v10;
    s32 v11;
    s32 v12;
    s32 v13;
    struct Unk020722b8Z *v14;
    struct Unk020722b8Z *v15;

    v1 = func_0202f368();
    v2 = func_0206e770();
    if (func_02038374() == 0) {
        return;
    }
    v3 = v1->mUnk_1c;
    if (v3->mUnk_54 != 0) {
        return;
    }
    if (v1->mUnk_30 == 1) {
        return;
    }
    v4 = v3->mUnk_4c;
    if (v4 == 0) {
        if (func_0202acbc(v1->mUnk_20, 0) == 0) {
            return;
        }
        v1->mUnk_1c->mUnk_4c = v1->mUnk_28 + 1;
        v1->mUnk_34 = v2->mUnk_00;
        v1->mUnk_38 = v2->mUnk_02;
        func_0202ec14(0xb);
        return;
    }
    v5 = v1->mUnk_28;
    if (v4 != v5 + 1) {
        return;
    }
    if (v2->mUnk_04 == 1) {
        v6 = v1->mUnk_20;
        v6->mUnk_06 = v6->mUnk_06 + (v2->mUnk_00 - v1->mUnk_34);
        v7 = v1->mUnk_20;
        v7->mUnk_08 = v7->mUnk_08 + (v2->mUnk_02 - v1->mUnk_38);
        v1->mUnk_20->mUnk_0a = 0xb;
        v8 = v1->mUnk_24;
        v8->mUnk_06 = v8->mUnk_06 + (v2->mUnk_00 - v1->mUnk_34);
        v9 = v1->mUnk_24;
        v9->mUnk_08 = v9->mUnk_08 + (v2->mUnk_02 - v1->mUnk_38);
        v1->mUnk_24->mUnk_0a = 0xa;
        v1->mUnk_34 = v2->mUnk_00;
        v1->mUnk_38 = v2->mUnk_02;
        return;
    }
    v10 = v1->mUnk_20;
    v11 = v10->mUnk_06 - 0x80;
    v12 = v10->mUnk_08 - 0x88;
    if (v11 * v11 + v12 * v12 <= 0x1900) {
        if (v5 == v3->mUnk_24[v3->mUnk_44]) {
            v13 = data_02113de4->mUnk_04[data_02113de8->mUnk_04[v5]].mUnk_00;
            if (v13 < 2) {
                if (v13 == 1) {
                    func_0202ec14(0x32);
                }
                v1->mUnk_00 = (s32(*)()) func_02072074;
            } else {
                func_0202ec14(0x33);
                v1->mUnk_00 = (s32(*)()) func_02071e7c;
            }
            v14 = v1->mUnk_1c;
            v14->mUnk_44 = v14->mUnk_44 + 1;
            v1->mUnk_1c->mUnk_54 = 1;
            func_0202ec14(8);
            func_02034384(data_02113de4->mUnk_04[data_02113de8->mUnk_04[v1->mUnk_28]].mUnk_04[func_0202f6d0()]);
        } else {
            v1->mUnk_00 = (s32(*)()) func_02071cb8;
            func_0207225c();
            v15 = v1->mUnk_1c;
            v15->mUnk_48 = v15->mUnk_48 + 1;
        }
        v1->mUnk_30 = 1;
        v1->mUnk_1c->mUnk_4c = 0;
        return;
    }
    v1->mUnk_00 = (s32(*)()) func_02071ba8;
    v1->mUnk_30 = 1;
    v1->mUnk_1c->mUnk_4c = 0;
}

void func_0207225c(void) {
    struct Unk0207225cY *v1;
    struct Unk02059208X *v2;

    v1 = func_0202f368();
    v2 = func_0202b024(4, func_020383b0(), 0, 2, 0);
    v2->mUnk_06 = v1->mUnk_1c->mUnk_48 * 0x28 + 0x20;
    v2->mUnk_08 = 0xc0;
    func_0202ec14(0xa);
}

void func_02072074(void) {
    struct Unk02072074W *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    struct Unk02072074Y *v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;

    v1 = func_0202f368();
    v2 = v1->mUnk_2c;
    if (v2 == 0) {
        v6 = v1->mUnk_20;
        v7 = v6->mUnk_06 < 0x80 ? 0x6000 : 0xa000;
        v6->mUnk_10 = v7;
        v8 = 0x10000 / data_02113ddc * v1->mUnk_28 >> 4 << 1;
        v9 = ((s16 *) data_0207c53c)[v8] << 4;
        v1->mUnk_24->mUnk_06 = v9 / 0x1000 + 0x80;
        v10 = -((s16 *) data_0207c53c)[v8 + 1] << 4;
        v1->mUnk_24->mUnk_08 = v10 / 0x1000 + 0x90;
        v1->mUnk_24->mUnk_0a = data_02113ddc - v1->mUnk_1c->mUnk_44 + 0x14;
    } else if (v2 == 0x14) {
        v3 = (u16) (0xc000 / (data_02113ddc + 1) * (v1->mUnk_28 + 1) - 0x2000) >> 4 << 1;
        v4 = -((s16 *) data_0207c53c)[v3 + 1] * 0x60;
        v1->mUnk_20->mUnk_06 = v4 / 0x1000 + 0x80;
        v5 = -((s16 *) data_0207c53c)[v3] * 0x60;
        v1->mUnk_20->mUnk_08 = v5 / 0x1000 + 0x88;
        v1->mUnk_20->mUnk_0a = 0xd;
        v1->mUnk_20->mUnk_10 = 0;
    } else if (v2 > 0x14) {
        if (data_02113de4->mUnk_04[data_02113de8->mUnk_04[v1->mUnk_28]].mUnk_00 == 1) {
            v1->mUnk_2c = 0;
            v1->mUnk_00 = (s32(*)()) func_02072024;
        }
        return;
    }
    v1->mUnk_2c = v1->mUnk_2c + 1;
}
