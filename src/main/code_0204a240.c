#include "main/code_0204a240.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02031cc4.h"
#include "main/code_0203285c.h"
#include "main/code_02036f34.h"
#include "main/code_02049618.h"
#include "main/code_0206e6a4.h"

// non-matching: regs: 3 words differ (first +0x158)
void func_0204a5b4(void) {
    struct Unk0204a5b4Z *v1;
    struct Unk0211399c *v2;
    struct Unk021139ac *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    u32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    s32 v17;
    s32 *v18;
    s32 v19;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = func_0206e764();
    v4 = 0;
    v5 = (*(struct Unk0204a5b4V *) data_0210fad8).mUnk_d0->mUnk_06;
    v6 = v2->mUnk_00;
    v7 = 0;
    v8 = v5 - 0x18;
    if (v8 <= v6 && v6 <= v5 + 0x18 && (u32) (v9 = v2->mUnk_02) >= 0x6f && v9 <= 0xa7) {
        v4 = 1;
    }
    if (v8 <= v6 && v6 <= v5 + 0x18) {
        v7 = 1;
    }
    v10 = v1->mUnk_24 & 0x10;
    if (v10 == 0 && v2->mUnk_04 == 1 && v4 == 1) {
        v1->mUnk_3e = v3->mUnk_02;
        data_0210faac = v1->mUnk_3e;
        v11 = v1->mUnk_24;
        if ((v11 & 8) != 0) {
            v1->mUnk_24 = v11 & 0xfff7;
        }
        v1->mUnk_24 = v1->mUnk_24 | 0x10;
        return;
    }
    if (v10 != 0 && (v2->mUnk_04 == 0 || v7 == 0) && v10 != 0) {
        v1->mUnk_24 = v1->mUnk_24 & 0xffef;
    }
    v12 = v2->mUnk_02;
    if (v12 <= data_0210faac - 0x96) {
        v13 = v1->mUnk_24;
        if ((v13 & 0x10) != 0 && (v13 & 0x800) != 0) {
            func_0203773c(2);
            func_0202b1a0((struct Unk0206dd7c **) data_0210fbcc);
            v1->mUnk_00 = (s32(*)()) func_0204a1a0;
            v1->mUnk_24 = v1->mUnk_24 | 4;
            return;
        }
    }
    if (v12 < v1->mUnk_3e) {
        v14 = v1->mUnk_24;
        if ((v14 & 0x10) != 0 && v7 == 1) {
            v1->mUnk_24 = v14 | 8;
            v1->mUnk_3e = v2->mUnk_02;
        }
    }
    v15 = v1->mUnk_24;
    if ((v15 & 8) == 0) {
        return;
    }
    v16 = v1->mUnk_3e + 3;
    v17 = v2->mUnk_02;
    if (v17 < v16) {
        return;
    }
    if ((v15 & 0x10) == 0) {
        return;
    }
    if (v7 != 1) {
        return;
    }
    v1->mUnk_24 = v15 | 0x20;
    v18 = &v1->mUnk_24;
    if ((v1->mUnk_24 & 0x10) != 0) {
        *v18 = *v18 & 0xffef;
    }
    v19 = v1->mUnk_24;
    if ((v19 & 8) != 0) {
        v1->mUnk_24 = v19 & 0xfff7;
    }
    func_0202ebc4(0x2b);
    func_0202ec14(0x2b);
    v1->mUnk_24 = v1->mUnk_24 | 0x100;
    func_0202f564((s32(*)()) func_0204a240, 0x15)->mUnk_24 = (s32) (&v1->mUnk_24);
}

// non-matching: size, frame: 36 bytes larger (0x210 vs 0x1ec); 47 words differ (first +0x0)
void func_0204a3c8(void) {
    struct Unk0203285cZ *v1;
    struct Unk0211399c *v2;
    s32 v3;
    struct Unk021139ac *v4;
    struct Unk0210bc6c *v5;
    s32 v6;
    s32 v7;
    struct Unk0210bc6c *v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = v1->mUnk_24;
    v4 = func_0206e764();
    if ((v3 & 0x8000) != 0) {
        return;
    }
    if ((v3 & 0x4000) != 0 && func_0202bdf4((*(struct Unk0210fad8 *) data_0210fad8).mUnk_00) != 0) {
        v5 = (*(struct Unk0210fad8 *) data_0210fad8).mUnk_00;
        func_0202b014((*(struct Unk0210fad8 *) data_0210fad8).mUnk_104, 0x80, (s16) (v5->mUnk_08 + 0x14),
                      (s16) (v5->mUnk_0a - 1));
    }
    if (v2->mUnk_04 != 1) {
        v6 = v1->mUnk_24;
        if ((v6 & 0x200) != 0) {
            v1->mUnk_24 = v6 & 0xfdff;
        }
        return;
    }
    if (v4->mUnk_04 == 1) {
        v7 = v2->mUnk_00;
        v8 = (*(struct Unk0210fad8 *) data_0210fad8).mUnk_104;
        v9 = v8->mUnk_06;
        if (v9 - 0x32 <= v7 && v7 <= v9 + 0x32) {
            v10 = v8->mUnk_08;
            v11 = v2->mUnk_02;
            if (v10 - 0x32 <= v11 && v11 <= v10 + 0x32) {
                v1->mUnk_3e = v4->mUnk_02;
                v1->mUnk_24 = v1->mUnk_24 | 0x200;
            }
        }
    }
    v12 = v1->mUnk_24;
    if ((v12 & 0x4000) == 0) {
        v13 = v2->mUnk_02;
        v14 = v1->mUnk_3e + 3;
        if (v14 >= v13) {
            return;
        }
        if ((v12 & 0x200) == 0) {
            return;
        }
        func_0202bfe4((*(struct Unk0210fad8 *) data_0210fad8).mUnk_00, 0);
        func_0202ec14(0x21);
        v1->mUnk_24 = v1->mUnk_24 | 0x4000;
        (*(struct Unk0210fad8 *) data_0210fad8).mUnk_104->mUnk_08 = -0x32;
        (*(struct Unk0210fad8 *) data_0210fad8).mUnk_104->mUnk_10 = 0x7fff;
        v1->mUnk_24 = v1->mUnk_24 & 0xfdff;
        return;
    }
    v15 = v2->mUnk_02;
    v16 = v1->mUnk_3e - 3;
    if (v16 <= v15) {
        return;
    }
    if ((v12 & 0x200) == 0) {
        return;
    }
    func_0202bfe4((*(struct Unk0210fad8 *) data_0210fad8).mUnk_00, 1);
    func_0202ec14(0x22);
    v1->mUnk_24 = v1->mUnk_24 | 0x8000;
    (*(struct Unk0210fad8 *) data_0210fad8).mUnk_104->mUnk_08 = -0x32;
    v1->mUnk_24 = v1->mUnk_24 & 0xfdff;
}

void func_0204a240(void) {
    struct Unk0203270cZ *v1;
    s32 v2;
    struct Unk0204a240Y *v3;
    struct Unk0204a240X *v4;
    struct Unk0210bc6c *v5;
    struct Unk0204a240Y *v6;
    s32 v7;
    struct Unk0204a240X *v8;
    struct Unk0210bc6c *v9;
    s32 v10;
    s32 v11;
    s32 v12;
    struct Unk021139dc *v13;
    s32 *v14;
    s32 v15;
    s32 *v16;

    v1 = func_0202f368();
    v2 = data_0210faa8 + 1;
    data_0210faa8 = v2;
    if (v2 < 5) {
        v3 = (*(struct Unk0204a240U *) data_0210fad8).mUnk_d0;
        v3->mUnk_08 = v3->mUnk_08 - 5;
        v4 = (*(struct Unk0204a240U *) data_0210fad8).mUnk_04;
        v4->mUnk_08 = v4->mUnk_08 - 5;
        v5 = (*(struct Unk0204a240U *) data_0210fad8).mUnk_00[0];
        v5->mUnk_08 = v5->mUnk_08 - 5;
    } else {
        v6 = (*(struct Unk0204a240U *) data_0210fad8).mUnk_d0;
        v7 = v6->mUnk_08;
        if (v7 < 0x47) {
            v6->mUnk_08 = v7 + 5;
            v8 = (*(struct Unk0204a240U *) data_0210fad8).mUnk_04;
            v8->mUnk_08 = v8->mUnk_08 + 5;
            v9 = (*(struct Unk0204a240U *) data_0210fad8).mUnk_00[0];
            v9->mUnk_08 = v9->mUnk_08 + 5;
        }
    }
    v10 = *v1->mUnk_24;
    if (((v10 & 0x20) == 0 || v2 < 8) && v2 < 0x22) {
        return;
    }
    if ((v10 & 0x800) != 0) {
        v11 = 2;
        do {
            v12 = v11 + 0x2e;
            func_0202bfe4((*(struct Unk0204a240U *) data_0210fad8).mUnk_00[v12], 6);
            v13 = func_0206eab8();
            v11++;
            v13->mUnk_00 = v13->mUnk_04 * v13->mUnk_00 + v13->mUnk_08;
            (*(struct Unk0204a240U *) data_0210fad8).mUnk_00[v12]->mUnk_06 =
                (u16) ((u32) ((v13->mUnk_00 >> 0x10) * 0x50) >> 0x10) + 0x58;
        } while (v11 < 6);
    }
    data_0210faa8 = 0;
    v14 = v1->mUnk_24;
    v15 = *v14;
    if ((v15 & 0x20) != 0) {
        *v14 = v15 & 0xffdf;
    }
    v16 = v1->mUnk_24;
    *v16 = *v16 & 0xfeff;
    v1->mUnk_10 = 1;
}
