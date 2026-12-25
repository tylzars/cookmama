#include "main/code_02048438.h"
#include "main/code_020166d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02034b08.h"
#include "main/code_02037b8c.h"
#include "main/code_02047844.h"
#include "main/code_0206e6a4.h"

void func_02048bd4(void) {
    struct Unk02034c84Z *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;

    v1 = func_0202f368();
    func_0206e770();
    if ((v1->mUnk_24 & 1) == 0 && func_02038374() == 2) {
        v1->mUnk_00 = (s32(*)()) func_02048194;
        return;
    }
    if (func_0202ac30((*(struct Unk0210f608 *) data_0210f608).mUnk_e4, 0) != 0) {
        (*(struct Unk0210f608 *) data_0210f608).mUnk_04->mUnk_06 = -0x32;
        v1->mUnk_24 = v1->mUnk_24 | 1;
    }
    if ((v1->mUnk_24 & 1) == 0) {
        return;
    }
    v2 = (*(struct Unk0210f608 *) data_0210f608).mUnk_e4;
    v2->mUnk_06 = v2->mUnk_06 - 5;
    v3 = (*(struct Unk0210f608 *) data_0210f608).mUnk_e4;
    v3->mUnk_08 = v3->mUnk_08 - 5;
    if ((*(struct Unk0210f608 *) data_0210f608).mUnk_e4->mUnk_06 <= 0xa3) {
        v1->mUnk_24 = 0;
        v1->mUnk_00 = (s32(*)()) func_020489c8;
    }
}

void func_020489c8(void) {
    struct Unk020489c8Z *v1;
    struct Unk0211399c *v2;
    struct Unk021139ac *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    struct Unk0210bc6c *v8;
    s32 v9;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = func_0206e764();
    if (func_02038374() == 2) {
        v1->mUnk_00 = (s32(*)()) func_02048194;
        return;
    }
    v4 = v1->mUnk_2c;
    if (v4 > 0) {
        v1->mUnk_2c = v4 - 1;
    }
    if (v3->mUnk_04 == 1 && func_0202acbc((*(struct Unk020489c8U *) data_0210f608).mUnk_e4, 0) != 0) {
        (*(struct Unk020489c8U *) data_0210f608).mUnk_04->mUnk_06 = -0x32;
        func_0202c03c((*(struct Unk020489c8U *) data_0210f608).mUnk_e4, 9);
        v1->mUnk_24 = v1->mUnk_24 | 1;
        if (v1->mUnk_2c == 0) {
            func_0202ec14(0x29);
            v1->mUnk_2c = 0x78;
        }
    }
    if (v2->mUnk_04 == 1 && (v1->mUnk_24 & 1) != 0) {
        v1->mUnk_28 = v1->mUnk_28 + 1;
        v5 = v1->mUnk_28;
        if (v5 % 0xa != 0) {
            return;
        }
        func_0202c03c((*(struct Unk020489c8U *) data_0210f608).mUnk_00[v1->mUnk_30 + 0x1d], v5 / 0xa + 2);
        v6 = v1->mUnk_28;
        if (v6 / 0xa < 4) {
            return;
        }
        func_0202c03c((*(struct Unk020489c8U *) data_0210f608).mUnk_e4, 8);
        v1->mUnk_32 = v1->mUnk_32 + 1;
        v1->mUnk_34[v1->mUnk_30] = 0;
        func_02048814();
        return;
    }
    v7 = v1->mUnk_24;
    if ((v7 & 1) != 0) {
        v1->mUnk_24 = v7 & 0xfffe;
    }
    func_0202c03c((*(struct Unk020489c8U *) data_0210f608).mUnk_e4, 8);
    v8 = (*(struct Unk020489c8U *) data_0210f608).mUnk_e4;
    func_0202b014((*(struct Unk020489c8U *) data_0210f608).mUnk_04, v8->mUnk_06, (s16) (v8->mUnk_08 - 0x28), 1);
    v9 = v1->mUnk_28;
    if (v9 / 0xa != 3) {
        return;
    }
    v1->mUnk_34[v1->mUnk_30] = 1;
    v1->mUnk_28 = 0;
    func_02048814();
}

// non-matching: regs, sched: 20 words differ (first +0x7c)
void func_02048814(void) {
    struct Unk02048814Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    struct Unk0210bc6c *v7;
    s32 v8;
    struct Unk0210bc6c *v9;
    s32 v10;
    struct Unk0210bc6c *v11;
    struct Unk0210bc6c *v12;

    v1 = func_0202f368();
    v2 = 0;
    v1->mUnk_30 = v1->mUnk_30 + 1;
    v1->mUnk_28 = v2;
    v3 = v1->mUnk_24;
    if ((v3 & 1) != 0) {
        v1->mUnk_24 = v3 & 0xfffe;
    }
    v4 = v1->mUnk_30;
    if (v4 >= 0xe) {
        v5 = 0;
        do {
            if (v1->mUnk_34[v5] != 0) {
                v6 = v5 + 0xf;
                func_0202c03c((*(struct Unk02048814V *) data_0210f608).mUnk_00[v6], 0xe);
                v7 = (*(struct Unk02048814V *) data_0210f608).mUnk_00[v5 + 0x1d];
                func_0202b014((*(struct Unk02048814V *) data_0210f608).mUnk_00[v6], v7->mUnk_06,
                              (s16) (v7->mUnk_08 - 0x96),
                              (s16) ((*(struct Unk02048814V *) data_0210f608).mUnk_74->mUnk_0a - 2));
            } else {
                v8 = v5 + 0xf;
                func_0202c03c((*(struct Unk02048814V *) data_0210f608).mUnk_00[v8], 0x15);
                v9 = (*(struct Unk02048814V *) data_0210f608).mUnk_00[v5 + 0x1d];
                func_0202b014((*(struct Unk02048814V *) data_0210f608).mUnk_00[v8], v9->mUnk_06, v9->mUnk_08,
                              (s16) ((*(struct Unk02048814V *) data_0210f608).mUnk_74->mUnk_0a - 2));
            }
            v10 = v1->mUnk_34[v5];
            v5++;
            if (v10 != 0) {
                v2 = 1;
            }
        } while (v5 < 0xe);
        func_0202b1a0((struct Unk0206dd7c **) data_0210f60c);
        if (v2 != 1) {
            v1->mUnk_00 = (s32(*)()) func_02048194;
            return;
        }
        func_0202ec14(0x19);
        func_0202ec14(0x19);
        func_0202ec14(0x19);
        v1->mUnk_00 = (s32(*)()) func_02048730;
        return;
    }
    v11 = (*(struct Unk02048814V *) data_0210f608).mUnk_00[v4 + 0x2b];
    func_0202b014((*(struct Unk02048814V *) data_0210f608).mUnk_e4, v11->mUnk_06, v11->mUnk_08, 2);
    v12 = (*(struct Unk02048814V *) data_0210f608).mUnk_e4;
    func_0202b014((*(struct Unk02048814V *) data_0210f608).mUnk_04, v12->mUnk_06, (s16) (v12->mUnk_08 - 0x28), 1);
}

// non-matching: size, frame: 12 bytes smaller (0xd8 vs 0xe4); 21 words differ (first +0x0)
void func_02048730(void) {
    struct Unk02048730Z *v1;
    struct Unk02048730Y *v2;
    s32 v3;
    s32 v4;
    struct Unk02048730W *v5;
    s32 v6;
    s32 v7;
    s32 v8;
    struct Unk0210bc6c *v9;

    v1 = func_0202f368();
    v1->mUnk_28 = v1->mUnk_28 + 1;
    v2 = (*(struct Unk02048730W *) data_0210f608).mUnk_e4;
    v3 = 0;
    v4 = v2->mUnk_06;
    v5 = (struct Unk02048730W *) data_0210f608;
    if (v4 <= 0x12c) {
        v2->mUnk_06 = v4 + 5;
    }
    do {
        if (v1->mUnk_34[v3] != 0) {
            v6 = v1->mUnk_28;
            if (v6 < 0x32) {
                v9 = v5->mUnk_00[v3 + 0xf];
                v9->mUnk_08 = v9->mUnk_08 + 3;
            } else if (v6 == 0x32) {
                v7 = v3 + 0x1d;
                v8 = v3 + 0xf;
                v5->mUnk_00[v8]->mUnk_08 = v5->mUnk_00[v7]->mUnk_08;
                func_0202bfe4(v5->mUnk_00[v8], 0);
                func_0202c03c(v5->mUnk_00[v7], 0x17);
            }
        }
        v3++;
    } while (v3 < 0xe);
    if (v1->mUnk_28 >= 0x42) {
        v1->mUnk_28 = 0;
        v1->mUnk_00 = (s32(*)()) func_02048438;
    }
}

// non-matching: size, frame: 12 bytes smaller (0x2ec vs 0x2f8); 62 words differ (first +0x10)
void func_02048438(void) {
    struct Unk02048438Y *v1;
    s32 v2;
    s32 v3;
    struct Unk021139dc *v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    struct Unk021139dc *v12;
    u16 v13;
    s32 v14;
    struct Unk0210bc6c *v15;
    s32 v16;
    s32 v17;
    s32 v18;
    s32 v19;
    s32 v20;
    struct Unk0210bc6c *v21;
    s32 v22;

    v1 = func_0202f368();
    v2 = 0;
    if (func_02038374() == 2) {
        v1->mUnk_00 = (s32(*)()) func_02048194;
        return;
    }
    v1->mUnk_28 = v1->mUnk_28 + 1;
    v3 = v1->mUnk_28;
    if (v3 % 0x64 == 0 && v1->mUnk_32 < 0xe) {
        v4 = func_0206eab8();
        v5 = 0;
        v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
        v6 = v1->mUnk_32;
        v7 = (u16) (v4->mUnk_00 >> 0x10 >> 0xf) + 1;
        if (v7 + v6 > 0xe) {
            v7 = 0xe - v6;
        }
        if (v7 > 0) {
            v8 = 1;
            v9 = 0;
            v10 = 0;
            v11 = -1;
            while (TRUE) {
                v12 = func_0206eab8();
                v12->mUnk_00 = v12->mUnk_04 * v12->mUnk_00 + v12->mUnk_08;
                v13 = (u32) ((v12->mUnk_00 >> 0x10) * 0xe) >> 0x10;
                if (v1->mUnk_34[v13] != 1) {
                    continue;
                }
                v14 = v13 + 1;
                data_0210f608[v14] = func_0202b024(v8, &data_0210f708, v11, v9, v9);
                v15 = data_0210f608[v13 + 0x2b];
                func_0202b014(data_0210f608[v14], v15->mUnk_06, (s16) (v15->mUnk_08 - 0x14),
                              (s16) (data_0210f608[v13 + 0xf]->mUnk_0a - 1));
                v5++;
                v1->mUnk_34[v13] = 2;
                v1->mUnk_54[v13] = 0;
                if (v5 < v7) {
                    continue;
                }
                break;
            }
        }
        v1->mUnk_32 = v1->mUnk_32 + v7;
    }
    func_020481f0();
    v16 = 0;
    v17 = 0;
    v18 = -1;
    do {
        if (v1->mUnk_34[v16] == 2) {
            v1->mUnk_54[v16] = (s16) v1->mUnk_54[v16] + 1;
            v19 = (s16) v1->mUnk_54[v16];
            if (v19 % 0xc8 == 0) {
                func_0202c03c(data_0210f608[v16 + 0x1d], v19 / 0xc8 + 0x11);
            }
            if ((s16) v1->mUnk_54[v16] >= 0x190) {
                v20 = v16 + 1;
                func_0202b1a0((struct Unk0206dd7c **) (&data_0210f608[v20]));
                data_0210f608[v20] = func_0202b024(1, &data_0210f770, 0x15, v18, 0);
                v21 = data_0210f608[v16 + 0x1d];
                func_0202b014(data_0210f608[v20], v21->mUnk_06, v21->mUnk_08,
                              (s16) ((*(struct Unk02048438Z **) ((u8 *) data_0210f608 + 0x74))->mUnk_0a - 2));
                v1->mUnk_34[v16] = v17;
            }
        }
        v22 = v1->mUnk_34[v16];
        if (v22 == 0 || v22 == 4) {
            v2++;
        }
        v16++;
    } while (v16 < 0xe);
    if (v2 >= 0xe) {
        v1->mUnk_00 = (s32(*)()) func_02048194;
    }
}
