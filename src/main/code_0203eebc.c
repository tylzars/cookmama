#include "main/code_0203eebc.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_0203058c.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0203e208.h"
#include "main/code_0206e6a4.h"

// non-matching: size: 180 bytes larger (0x340 vs 0x28c); 105 words differ (first +0x28)
void func_0203f090(void) {
    struct Unk0203f090Z *v1;
    s32 v2;
    struct Unk0210ddc4 *v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;
    s32 v6;
    struct Unk0210bc6c *v7;
    struct Unk0210ddc4 *v8;
    struct Unk0210ddc4 *v9;
    struct Unk0210bc6c *v10;
    struct Unk0210ddc4 *v11;
    struct Unk0210ddc4 *v12;
    struct Unk0210bc6c *v13;
    struct Unk0210bc6c *v14;
    struct Unk0210bc6c *v15;
    struct Unk0210bc6c *v16;
    struct Unk0210ddc4 *v17;
    struct Unk0210bc6c *v18;
    struct Unk0210bc6c *v19;
    struct Unk0210bc6c *v20;
    struct Unk0210ddc4 *v21;

    v1 = func_0202f368();
    v2 = v1->mUnk_24;
    if ((v2 & 0x20) == 0) {
        v3 = (struct Unk0210ddc4 *) data_0210ddc4;
        v4 = v3->mUnk_60;
        v4->mUnk_10 = v4->mUnk_10 - 0x222;
        v5 = v3->mUnk_28;
        v5->mUnk_10 = v5->mUnk_10 - 0x222;
        v6 = v1->mUnk_30;
        if (v6 < 0) {
            v7 = v3->mUnk_28;
            if (v7->mUnk_06 > 0x58) {
                if (v6 > 0) {
                    v7 = (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_28;
                    if (v7->mUnk_06 >= 0x58) {
                        v8 = (struct Unk0210ddc4 *) data_0210ddc4;
                        v7->mUnk_06 = 0x58;
                        v8->mUnk_60->mUnk_06 = v8->mUnk_28->mUnk_06;
                    } else {
                        v9 = (struct Unk0210ddc4 *) data_0210ddc4;
                        v10 = v9->mUnk_60;
                        v10->mUnk_06 = v10->mUnk_06 + v6;
                        v9->mUnk_28->mUnk_06 = v9->mUnk_60->mUnk_06;
                    }
                } else {
                    v9 = (struct Unk0210ddc4 *) data_0210ddc4;
                    v10 = v9->mUnk_60;
                    v10->mUnk_06 = v10->mUnk_06 + v6;
                    v9->mUnk_28->mUnk_06 = v9->mUnk_60->mUnk_06;
                }
            } else {
                v8 = (struct Unk0210ddc4 *) data_0210ddc4;
                v7->mUnk_06 = 0x58;
                v8->mUnk_60->mUnk_06 = v8->mUnk_28->mUnk_06;
            }
        } else if (v6 > 0) {
            v7 = (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_28;
            if (v7->mUnk_06 >= 0x58) {
                v8 = (struct Unk0210ddc4 *) data_0210ddc4;
                v7->mUnk_06 = 0x58;
                v8->mUnk_60->mUnk_06 = v8->mUnk_28->mUnk_06;
            } else {
                v9 = (struct Unk0210ddc4 *) data_0210ddc4;
                v10 = v9->mUnk_60;
                v10->mUnk_06 = v10->mUnk_06 + v6;
                v9->mUnk_28->mUnk_06 = v9->mUnk_60->mUnk_06;
            }
        } else {
            v9 = (struct Unk0210ddc4 *) data_0210ddc4;
            v10 = v9->mUnk_60;
            v10->mUnk_06 = v10->mUnk_06 + v6;
            v9->mUnk_28->mUnk_06 = v9->mUnk_60->mUnk_06;
        }
        v1->mUnk_28 = v1->mUnk_28 + 1;
        if (v1->mUnk_28 < 0xa) {
            return;
        }
        if ((v1->mUnk_24 & 0x100) != 0) {
            v11 = (struct Unk0210ddc4 *) data_0210ddc4;
            v11->mUnk_28->mUnk_06 = 0x58;
            v11->mUnk_60->mUnk_06 = v11->mUnk_28->mUnk_06;
        }
        v1->mUnk_28 = 0;
        v1->mUnk_24 = v1->mUnk_24 | 0x20;
        return;
    }
    if ((v2 & 0x40) == 0) {
        v12 = (struct Unk0210ddc4 *) data_0210ddc4;
        v13 = v12->mUnk_60;
        v13->mUnk_06 = v13->mUnk_06 - 2;
        v14 = v12->mUnk_60;
        v14->mUnk_08 = v14->mUnk_08 + 1;
        v15 = v12->mUnk_28;
        v15->mUnk_06 = v15->mUnk_06 + 4;
        v1->mUnk_28 = v1->mUnk_28 + 1;
        if (v1->mUnk_28 == 0xa && (v1->mUnk_24 & 0x100) != 0) {
            v12->mUnk_60->mUnk_0a = v12->mUnk_84->mUnk_0a - 1;
        }
        if (v1->mUnk_28 >= 0xa && (v1->mUnk_24 & 0x200) != 0) {
            v16 = (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_60;
            v16->mUnk_10 = v16->mUnk_10 - 0x1ff;
        }
        if (v1->mUnk_28 < 0x14) {
            return;
        }
        v1->mUnk_28 = 0;
        v1->mUnk_24 = v1->mUnk_24 | 0x40;
        return;
    }
    if ((v2 & 0x100) != 0) {
        v17 = (struct Unk0210ddc4 *) data_0210ddc4;
        v18 = v17->mUnk_28;
        v18->mUnk_06 = v18->mUnk_06 + 4;
        v19 = v17->mUnk_60;
        v19->mUnk_10 = v19->mUnk_10 + 0x222;
        v20 = v17->mUnk_60;
        v20->mUnk_08 = v20->mUnk_08 + 3;
        func_0202f564((s32(*)()) func_0203edf4, 0x15);
        v21 = (struct Unk0210ddc4 *) data_0210ddc4;
        v21->mUnk_60->mUnk_08 = 0x5c;
        v21->mUnk_60->mUnk_10 = 0;
        func_0203773c(0);
        v1->mUnk_00 = (s32(*)()) func_0203eebc;
        return;
    }
    func_0202f564((s32(*)()) func_0203f020, 0x15);
    func_0203773c(2);
    v1->mUnk_00 = (s32(*)()) func_0203eebc;
}

// non-matching: order: 2 words differ (first +0x54)
void func_0203f020(void) {
    struct Unk0210bc6c *v1;
    s32 v2;
    struct Unk0210bc6c *v3;
    u32 v4;

    v1 = (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_60;
    v2 = v1->mUnk_08;
    if (v2 < 0xf2) {
        v1->mUnk_08 = v2 + 6;
        if ((*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_60->mUnk_08 >= 0xf2) {
            func_0202ec14(0x24);
        }
    }
    v3 = (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_60;
    v4 = v3->mUnk_10;
    if (v4 > 0xbfff) {
        v3->mUnk_10 = v4 - 0x1ff;
    }
}

// non-matching: size: 8 bytes smaller (0x15c vs 0x164); 26 words differ (first +0x44)
void func_0203eebc(void) {
    struct Unk0203058cZ *v1;
    struct Unk0210bc6c *v2;
    s32 v3;
    struct Unk0210ddc4 *v4;
    struct Unk0210bc6c *v5;
    s32 v6;
    u32 v7;
    s32 v8;
    struct Unk021139dc *v9;
    struct Unk021139dc *v10;

    v1 = func_0202f368();
    func_0206e764();
    if ((v1->mUnk_24 & 4) != 0) {
        v2 = (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_28;
        v3 = v2->mUnk_06;
        if (v3 < 0x13c) {
            v2->mUnk_06 = v3 + 2;
        }
    }
    if ((v1->mUnk_24 & 0x800) != 0) {
        v4 = (struct Unk0210ddc4 *) data_0210ddc4;
        v5 = (*(struct Unk0210ddc4 *) data_0210ddc4).mUnk_58;
        v6 = 0;
        v7 = v5->mUnk_1a;
        v5->mUnk_1a = v7 >= 2 ? v7 - 1 : 0;
        do {
            v8 = v6 + 0xb;
            if (func_0202bdf4(v4->mUnk_00[v8]) != 0) {
                v9 = func_0206eab8();
                v9->mUnk_00 = v9->mUnk_04 * v9->mUnk_00 + v9->mUnk_08;
                if ((u16) ((u32) ((v9->mUnk_00 >> 0x10) * 0x1e) >> 0x10) == 0) {
                    v10 = func_0206eab8();
                    v10->mUnk_00 = v10->mUnk_04 * v10->mUnk_00 + v10->mUnk_08;
                    func_0202b014(
                        v4->mUnk_00[v8],
                        (s16) (v4->mUnk_28->mUnk_06 - 0x14 + (u16) ((u32) ((v10->mUnk_00 >> 0x10) * 0x28) >> 0x10)),
                        0x4c, 1);
                    func_0202bfe4(v4->mUnk_00[v8], 7);
                }
            }
            v6++;
        } while (v6 < 0xa);
    }
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}
