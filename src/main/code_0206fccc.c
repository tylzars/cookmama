#include "main/code_0206fccc.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020552c0.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206f058.h"

void func_020706b4(void) {
    struct Unk020706b4W *v1;
    s32 v2;
    struct Unk020706b4X *v3;
    s32 v4;
    s32 v5;
    struct Unk0210bc6c *v6;
    struct Unk020706b4X *v7;
    s32 v8;

    v1 = func_0202f368();
    v2 = v1->mUnk_34;
    if (v2 == 0) {
        v3 = v1->mUnk_24;
        if (v3->mUnk_58 - 1 != v1->mUnk_2c) {
            return;
        }
        if (v3->mUnk_5c == 1) {
            func_0202ec14(0x19);
            v1->mUnk_24->mUnk_5c = 2;
        }
        v1->mUnk_34 = v1->mUnk_34 + 1;
        return;
    }
    v4 = v2 * 0x1f;
    v1->mUnk_1c->mUnk_1a = v4 / 0x1e;
    v5 = v1->mUnk_34;
    v1->mUnk_1c->mUnk_0e = 0x2000 - (v5 << 0xc) / 0x1e;
    v6 = v1->mUnk_1c;
    v6->mUnk_0c = v6->mUnk_0e;
    v1->mUnk_34 = v1->mUnk_34 + 1;
    if (v1->mUnk_34 <= 0x1e) {
        return;
    }
    v7 = v1->mUnk_24;
    if (v7->mUnk_5c != 0) {
        if (v7->mUnk_5a == 1) {
            func_0202ebc4(0x35);
            func_0202ec14(0x27);
        }
        func_0202ec14(0x29);
        v1->mUnk_24->mUnk_5c = 0;
    }
    v8 = data_02113b5c->mUnk_02;
    if (v8 == 0xa || (v8 == 0x13 && v1->mUnk_2c == 0)) {
        func_0202c03c(v1->mUnk_1c, v1->mUnk_30 * 5 + 8);
    }
    v1->mUnk_34 = 0;
    v1->mUnk_1c->mUnk_04 = 2;
    v1->mUnk_1c->mUnk_0a = v1->mUnk_28 + 0x14;
    v1->mUnk_20->mUnk_1a = 0x10;
    v1->mUnk_00 = (s32(*)()) func_020701fc;
}

// non-matching: size: 24 bytes smaller (0x4a0 vs 0x4b8); 49 words differ (first +0x100)
void func_020701fc(void) {
    struct Unk020701fcV *v1;
    struct Unk0211399c *v2;
    s32 v3;
    struct Unk020701fcW *v4;
    struct Unk020701fcW *v5;
    struct Unk021139dc *v6;
    struct Unk0210bc6c *v7;
    s32 v8;
    struct Unk0210bc6c *v9;
    s32 v10;
    s32 v11;
    s32 v12;
    struct Unk021139dc *v13;
    s32 v14;
    struct Unk021139dc *v15;
    struct Unk0207c53c *v16;
    s32 v17;
    s32 v18;
    s32 v19;
    struct Unk0210bc6c *v20;
    s32 v21;
    struct Unk021139dc *v22;
    struct Unk021139dc *v23;
    s32 v24;
    struct Unk0210bc6c *v25;
    s32 v26;
    s32 v27;
    s32 v28;
    struct Unk0207c53c *v29;
    s32 v30;
    s32 v31;
    s32 v32;
    struct Unk020701fcW *v33;
    s32 v34;
    s32 v35;

    v1 = func_0202f368();
    v2 = func_0206e770();
    if (func_02038374() == 0) {
        v3 = v1->mUnk_34 / data_020bf708[data_02113b5c->mUnk_0e[v1->mUnk_2c]];
        if (v3 == 2) {
            v5 = v1->mUnk_24;
            v5->mUnk_40 = v5->mUnk_40 + 1;
        } else if (v3 == 3) {
            v4 = v1->mUnk_24;
            v4->mUnk_42 = v4->mUnk_42 + 1;
        }
        v1->mUnk_34 = 0;
        v1->mUnk_00 = (s32(*)()) func_020701b0;
        return;
    }
    v6 = func_0206eab8();
    v6->mUnk_00 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
    v7 = v1->mUnk_1c;
    v8 = v1->mUnk_24->mUnk_6c * ((u16) ((u32) ((v6->mUnk_00 >> 0x10) * 3) >> 0x10) + 1);
    v7->mUnk_08 = v7->mUnk_08 + v8 / 3;
    if (v2->mUnk_04 == 1 && v1->mUnk_24->mUnk_5e > 3) {
        v9 = v1->mUnk_1c;
        v10 = v9->mUnk_08 - v2->mUnk_02;
        v11 = v9->mUnk_06 - v2->mUnk_00;
        if (v11 * v11 + v10 * v10 <= 0x400) {
            func_0202bfe4(v9, v1->mUnk_30 * 6 + v1->mUnk_34 / data_020bf708[data_02113b5c->mUnk_0e[v1->mUnk_2c]]);
            v12 = FX_Atan2Idx(v10, v11);
            v13 = func_0206eab8();
            v13->mUnk_00 = v13->mUnk_04 * v13->mUnk_00 + v13->mUnk_08;
            v14 = (u16) (v13->mUnk_00 >> 0x10 >> 0xf) == 0 ? 1 : -1;
            v15 = func_0206eab8();
            v16 = data_0207c53c;
            v15->mUnk_00 = v15->mUnk_04 * v15->mUnk_00 + v15->mUnk_08;
            v17 = (u16) (v12 + (u16) (v15->mUnk_00 >> 0x10 >> 6) * v14) >> 4 << 1;
            v18 = v16->mUnk_00[v17 + 1] << 5;
            v1->mUnk_1c->mUnk_06 = v2->mUnk_00 + v18 / 0x1000;
            v19 = v16->mUnk_00[v17] << 5;
            v1->mUnk_1c->mUnk_08 = v2->mUnk_02 + v19 / 0x1000;
            v20 = v1->mUnk_1c;
            v20->mUnk_10 = v20->mUnk_10 + (v1->mUnk_38 << 9);
            v21 = v1->mUnk_1c->mUnk_10;
            if (v21 % 0x2000 == 0) {
                v22 = func_0206eab8();
                v22->mUnk_00 = v22->mUnk_04 * v22->mUnk_00 + v22->mUnk_08;
                if ((u16) ((u32) ((v22->mUnk_00 >> 0x10) * 0xa) >> 0x10) == 0) {
                    func_0202ec14(0x2a);
                }
                v23 = func_0206eab8();
                v23->mUnk_00 = v23->mUnk_04 * v23->mUnk_00 + v23->mUnk_08;
                v24 = (u16) (v23->mUnk_00 >> 0x10 >> 0xf) == 0 ? 1 : -1;
                v1->mUnk_38 = v24;
            }
            v1->mUnk_24->mUnk_54[v1->mUnk_2c] = 2;
            if (v1->mUnk_34 % data_020bf708[data_02113b5c->mUnk_0e[v1->mUnk_2c]] > 2) {
                v1->mUnk_34 = v1->mUnk_34 - 2;
            }
        }
    }
    v25 = v1->mUnk_1c;
    v26 = v25->mUnk_06 - 0x80;
    v27 = v25->mUnk_08 - v1->mUnk_24->mUnk_1c->mUnk_08;
    if (v26 * v26 + v27 * v27 > 0x900) {
        v28 = FX_Atan2Idx(v27, v26) >> 4 << 1;
        v29 = data_0207c53c;
        v30 = (s16) v29->mUnk_00[v28 + 1] * 0x30;
        v1->mUnk_1c->mUnk_06 = v30 / 0x1000 + 0x80;
        v31 = (s16) v29->mUnk_00[v28] * 0x30;
        v1->mUnk_1c->mUnk_08 = v1->mUnk_24->mUnk_1c->mUnk_08 + v31 / 0x1000;
    }
    v1->mUnk_20->mUnk_06 = v1->mUnk_1c->mUnk_06;
    v1->mUnk_20->mUnk_08 = v1->mUnk_1c->mUnk_08;
    v1->mUnk_20->mUnk_10 = v1->mUnk_1c->mUnk_10;
    v32 = v1->mUnk_2c;
    v33 = v1->mUnk_24;
    if (v33->mUnk_54[v32] != 1) {
        return;
    }
    v1->mUnk_34 = v33->mUnk_44[v32];
    func_0206fff8();
    v34 = v1->mUnk_34;
    v35 = data_020bf708[data_02113b5c->mUnk_0e[v1->mUnk_2c]];
    if (v34 > v35 << 2) {
        return;
    }
    if (v34 % v35 != 0) {
        return;
    }
    func_0202bda4(v1->mUnk_1c);
    func_0202c03c(v1->mUnk_1c, v1->mUnk_30 * 5 + 8 + v1->mUnk_34 / data_020bf708[data_02113b5c->mUnk_0e[v1->mUnk_2c]]);
}

void func_020701b0(void) {
    struct Unk020701b0Z *v1;
    s32 v2;

    v1 = func_0202f368();
    v2 = v1->mUnk_34 + 1;
    v1->mUnk_34 = v2 % 0x14;
    func_0206fff8();
}

void func_0206fff8(void) {
    struct Unk0206fff8Y *v1;
    s32 v2;
    u16 v3;
    s32 v4;
    s32 v5;
    struct Unk021139dc *v6;
    struct Unk021139dc *v7;
    struct Unk021139dc *v8;
    struct Unk021139dc *v9;
    struct Unk0206fdf0Y *v10;

    v1 = func_0202f368();
    v2 = v1->mUnk_34;
    v3 = 0;
    v4 = 0;
    if (v2 % 0x14 != 0) {
        return;
    }
    v5 = v2 / data_020bf708[data_02113b5c->mUnk_0e[v1->mUnk_2c]];
    switch (v5) {
        case 0:
            v3 = 1;
            break;
        case 1:
            v6 = func_0206eab8();
            v6->mUnk_00 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
            v4 = 0;
            v3 = (u32) ((v6->mUnk_00 >> 0x10) * 0x64) >> 0x10;
            break;
        case 2:
            v7 = func_0206eab8();
            v7->mUnk_00 = v7->mUnk_04 * v7->mUnk_00 + v7->mUnk_08;
            v4 = 0;
            v3 = (u32) ((v7->mUnk_00 >> 0x10) * 0x3c) >> 0x10;
            break;
        case 3:
            v8 = func_0206eab8();
            v8->mUnk_00 = v8->mUnk_04 * v8->mUnk_00 + v8->mUnk_08;
            v4 = 1;
            v3 = (u32) ((v8->mUnk_00 >> 0x10) * 0x1e) >> 0x10;
            break;
        case 4:
            v9 = func_0206eab8();
            v9->mUnk_00 = v9->mUnk_04 * v9->mUnk_00 + v9->mUnk_08;
            v4 = 2;
            v3 = (u32) ((v9->mUnk_00 >> 0x10) * 0x1e) >> 0x10;
            break;
    }
    if (v3 != 0) {
        return;
    }
    v10 = (struct Unk0206fdf0Y *) func_0202f564((s32(*)()) func_0206ff90, 0x11);
    v10->mUnk_24 = v4;
    v10->mUnk_20 = v1->mUnk_1c->mUnk_06;
    v10->mUnk_22 = v1->mUnk_1c->mUnk_08;
}

void func_0206ff90(void) {
    struct Unk0206ff90Y *v1;

    v1 = func_0202f368();
    v1->mUnk_1c = func_0202b024(1, &data_02113b6c, 0, v1->mUnk_24, 0);
    v1->mUnk_1c->mUnk_06 = v1->mUnk_20;
    v1->mUnk_1c->mUnk_08 = v1->mUnk_22;
    v1->mUnk_1c->mUnk_0a = 0xe;
    v1->mUnk_00 = (s32(*)()) func_0206ff18;
}

void func_0206ff18(void) {
    struct Unk0206ff18Y *v1;
    s32 v2;
    s32 v3;

    v1 = func_0202f368();
    v2 = v1->mUnk_28;
    if (v2 < 0x1c) {
        v1->mUnk_28 = v2 + 1;
        v3 = v1->mUnk_28 * 0x1f;
        v1->mUnk_1c->mUnk_1a = 0x1f - v3 / 0x1c;
    }
    if (func_0202bdf4(v1->mUnk_1c) != 1) {
        return;
    }
    func_0202b1a0((struct Unk0206dd7c **) (&v1->mUnk_1c));
    v1->mUnk_10 = 1;
}

void func_0206fdf0(void) {
    struct Unk0206fdf0Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    struct Unk0206fdf0Y *v5;
    struct Unk021139dc *v6;
    struct Unk021139dc *v7;

    v1 = func_0202f368();
    v2 = v1->mUnk_24;
    if (v2 == 1) {
        v3 = v1->mUnk_28;
        if (v3 < 0xe) {
            v1->mUnk_28 = v3 + 1;
        } else {
            v1->mUnk_28 = 0;
            v1->mUnk_24 = 0;
        }
        return;
    }
    if (v2 == 0) {
        func_0202ec14(0x29);
        v1->mUnk_24 = 2;
        return;
    }
    v1->mUnk_28 = v1->mUnk_28 + 1;
    if (v1->mUnk_28 < 0x3c) {
        v4 = 0;
        do {
            v5 = (struct Unk0206fdf0Y *) func_0202f564((s32(*)()) func_0206ff90, 0x11);
            v5->mUnk_24 = 0;
            v6 = func_0206eab8();
            v6->mUnk_00 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
            v5->mUnk_20 = (u16) ((u32) ((v6->mUnk_00 >> 0x10) * 0x50) >> 0x10) + 0x58;
            v7 = func_0206eab8();
            v4++;
            v7->mUnk_00 = v7->mUnk_04 * v7->mUnk_00 + v7->mUnk_08;
            v5->mUnk_22 = (u16) ((u32) ((v7->mUnk_00 >> 0x10) * 0x60) >> 0x10) + 0x30;
        } while (v4 < 2);
        return;
    }
    v1->mUnk_10 = 1;
}

void func_0206fccc(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = func_0202f368();
    v2 = func_020197fc();
    data_02113a18 = 0;
    v2->mUnk_1c = 1;
    if (v2->mUnk_16 == 4) {
        v2->mUnk_30.mUnk_01 = 5;
        data_02113a1c = data_020bf000[v2->mUnk_30.mUnk_00];
        data_02113a20 = &data_020bf1b4[v2->mUnk_30.mUnk_00];
    } else {
        v3 = v2->mUnk_14;
        if (v3 < 9) {
            data_02113a1c = v3;
        } else {
            data_02113a1c = 0;
        }
        data_02113a20 = &data_020bf254[data_02113a1c];
    }
    func_0206fbb0();
    func_0206fb00();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_0206fa5c, 0x10);
    v1->mUnk_00 = (s32(*)()) func_0206fc90;
    v1->mUnk_14 = (s32(*)()) func_0206fc74;
    func_0202c1a0(1);
}
