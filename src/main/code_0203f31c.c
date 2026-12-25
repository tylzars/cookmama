#include "main/code_0203f31c.h"
#include "main/code_020166d8.h"
#include "main/code_0201a04c.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02036f34.h"
#include "main/code_0203e208.h"
#include "main/code_0203eebc.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

// non-matching: size: 4 bytes smaller (0x7a4 vs 0x7a8); 78 words differ (first +0x10)
void func_0203f31c(void) {
    struct Unk0203f31cV *v1;
    s32 v2;
    struct Unk0211399c *v3;
    struct Unk0203f31cY *v4;
    struct Unk0203f31cY *v5;
    struct Unk0203f31cY *v6;
    struct Unk0210bc6c *v7;
    s32 v8;
    s32 v9;
    struct Unk0210bc6c *v10;
    s32 v11;
    s32 v12;
    s32 v13;
    struct Unk0210bc6c *v14;
    s32 v15;
    s32 v16;
    struct Unk021139dc *v17;
    s32 v18;
    struct Unk021139dc *v19;
    s32 v20;
    struct Unk021139dc *v21;
    s32 v22;
    struct Unk021139dc *v23;
    s16 v24;
    struct Unk021139dc *v25;
    s16 v26;
    s32 v27;
    struct Unk0203f31cY *v28;
    s32 v29;
    s32 *v30;
    s32 v31;
    struct Unk0210bc6c **v32;
    s32 v33;
    s32 v34;
    s32 v35;
    s32 v36;

    v1 = func_0202f368();
    v2 = v1->mUnk_24;
    v3 = func_0206e770();
    if ((v2 & 1) == 0) {
        if (func_0202ac30(*(struct Unk0210bc6c **) ((u8 *) data_0210ddc4 + 0x54), 0) == 0) {
            return;
        }
        v1->mUnk_28 = 0;
        func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) data_0210ddc4 + 0x5c)), 0);
        func_0202bfe4(*(struct Unk0210bc6c **) ((u8 *) data_0210ddc4 + 0x54), 1);
        v1->mUnk_24 = v1->mUnk_24 | 1;
        func_0206dc78(2);
        return;
    }
    if ((v2 & 2) == 0) {
        v1->mUnk_28 = v1->mUnk_28 + 1;
        if (v1->mUnk_28 == 0x10) {
            func_0202ec14(0x29);
        }
        if (v1->mUnk_28 < 0x10) {
            return;
        }
        v4 = *(struct Unk0203f31cY **) ((u8 *) data_0210ddc4 + 0x58);
        v4->mUnk_0c = v4->mUnk_0c + 0x20;
        v5 = *(struct Unk0203f31cY **) ((u8 *) data_0210ddc4 + 0x58);
        v5->mUnk_0e = v5->mUnk_0e + 0x20;
        v6 = *(struct Unk0203f31cY **) ((u8 *) data_0210ddc4 + 0x58);
        if (v6->mUnk_0c < 0x1000) {
            return;
        }
        v6->mUnk_0c = 0x1000;
        (*(struct Unk0203f31cY **) ((u8 *) data_0210ddc4 + 0x58))->mUnk_0e = 0x1000;
        v1->mUnk_28 = 0;
        func_0202c03c(*(struct Unk0210bc6c **) ((u8 *) data_0210ddc4 + 0x60), 2);
        func_0206de68(0xf3, 0x4c, 7, -1);
        v1->mUnk_24 = v1->mUnk_24 | 2;
        return;
    }
    if ((v2 & 4) == 0) {
        v1->mUnk_28 = v1->mUnk_28 + 1;
        v7 = *(struct Unk0210bc6c **) ((u8 *) data_0210ddc4 + 0x54);
        v8 = v7->mUnk_08;
        if (v8 >= -0x32) {
            v7->mUnk_08 = v8 - 5;
        }
        if (func_0202ac30(*(struct Unk0203f31cW **) ((u8 *) data_0210ddc4 + 0x28), 0) != 0) {
            func_0206dc78(2);
            v1->mUnk_24 = v1->mUnk_24 | 0x2000;
        }
        v9 = v1->mUnk_24;
        if ((v9 & 0x2000) != 0) {
            if (v3->mUnk_04 != 1) {
                v1->mUnk_24 = v9 & 0xdfff;
                func_0206dc78(1);
            } else {
                (*(struct Unk0210bc6c **) ((u8 *) data_0210ddc4 + 0x60))->mUnk_08 = v3->mUnk_02;
                (*(struct Unk0203f31cW **) ((u8 *) data_0210ddc4 + 0x28))->mUnk_08 = v3->mUnk_02;
                (*(struct Unk0203f31cY **) ((u8 *) data_0210ddc4 + 0x58))->mUnk_08 = v3->mUnk_02;
                v10 = *(struct Unk0210bc6c **) ((u8 *) data_0210ddc4 + 0x60);
                v11 = v10->mUnk_08;
                if (v11 <= 0x47) {
                    v10->mUnk_08 = 0x47;
                    (*(struct Unk0203f31cW **) ((u8 *) data_0210ddc4 + 0x28))->mUnk_08 = 0x47;
                    (*(struct Unk0203f31cY **) ((u8 *) data_0210ddc4 + 0x58))->mUnk_08 = 0x47;
                    v1->mUnk_24 = v1->mUnk_24 | 0x1000;
                } else if (v11 >= 0x4c) {
                    v10->mUnk_08 = 0x4c;
                    (*(struct Unk0203f31cW **) ((u8 *) data_0210ddc4 + 0x28))->mUnk_08 = 0x4c;
                    (*(struct Unk0203f31cY **) ((u8 *) data_0210ddc4 + 0x58))->mUnk_08 = 0x4c;
                    if ((v1->mUnk_24 & 0x1000) != 0) {
                        func_0202ec14(0x2b);
                        v1->mUnk_2a = v1->mUnk_2a + 1;
                        v1->mUnk_24 = v1->mUnk_24 & 0xefff;
                    }
                }
                v12 = 0;
                if (v1->mUnk_2e > 0) {
                    do {
                        v13 = data_0210ddb0[v12];
                        v14 = data_0210ddc4[v12];
                        v12++;
                        v14->mUnk_08 = (*(struct Unk0203f31cW **) ((u8 *) data_0210ddc4 + 0x28))->mUnk_08 + v13;
                    } while (v12 < v1->mUnk_2e);
                }
            }
        }
        v15 = v1->mUnk_28;
        if (v15 % 0x19 != 0) {
            return;
        }
        if (v1->mUnk_2a == 0) {
            v16 = 0;
            v1->mUnk_2c = v1->mUnk_2c + 1;
            if (v1->mUnk_2c > 0) {
                do {
                    v17 = func_0206eab8();
                    v18 = v16 + 0xb;
                    v17->mUnk_00 = v17->mUnk_04 * v17->mUnk_00 + v17->mUnk_08;
                    func_0202b014(data_0210ddc4[v18],
                                  (s16) ((*(struct Unk0203f31cW **) ((u8 *) data_0210ddc4 + 0x28))->mUnk_06 - 0x14 +
                                         (u16) ((u32) ((v17->mUnk_00 >> 0x10) * 0x28) >> 0x10)),
                                  0x4c, 1);
                    func_0202bfe4(data_0210ddc4[v18], 7);
                    v16++;
                } while (v16 < v1->mUnk_2c);
            }
        } else {
            v19 = func_0206eab8();
            v20 = 0;
            v19->mUnk_00 = v19->mUnk_04 * v19->mUnk_00 + v19->mUnk_08;
            do {
                v21 = func_0206eab8();
                v22 = v20 + 0xb;
                v21->mUnk_00 = v21->mUnk_04 * v21->mUnk_00 + v21->mUnk_08;
                func_0202b014(data_0210ddc4[v22],
                              (s16) ((*(struct Unk0203f31cW **) ((u8 *) data_0210ddc4 + 0x28))->mUnk_06 - 0x14 +
                                     (u16) ((u32) ((v21->mUnk_00 >> 0x10) * 0x28) >> 0x10)),
                              0x4c, 1);
                func_0202bfe4(data_0210ddc4[v22], 6);
                v20++;
            } while (v20 < 0xa);
        }
        func_0202ec14(0x1f);
        if (v1->mUnk_2e < 0xa) {
            do {
                v23 = func_0206eab8();
                v23->mUnk_00 = v23->mUnk_04 * v23->mUnk_00 + v23->mUnk_08;
                v24 = (*(struct Unk0203f31cW **) ((u8 *) data_0210ddc4 + 0x28))->mUnk_06 - 0x30 +
                      (u16) ((u32) ((v23->mUnk_00 >> 0x10) * 0x60) >> 0x10);
                v25 = func_0206eab8();
                v25->mUnk_00 = v25->mUnk_04 * v25->mUnk_00 + v25->mUnk_08;
                v26 = (*(struct Unk0203f31cW **) ((u8 *) data_0210ddc4 + 0x28))->mUnk_08 - 0x18 +
                      (u16) ((u32) ((v25->mUnk_00 >> 0x10) * 0x30) >> 0x10);
            } while (func_0203ed34(v24, v26) == 0);
            data_0210ddc4[v1->mUnk_2e] = func_0202b024(1, data_0210deb8, -1, 2, 0);
            func_0202b014(data_0210ddc4[v1->mUnk_2e], v24, v26, 2);
            v27 = v1->mUnk_2e;
            data_0210ddb0[v27] =
                (*(struct Unk0203f31cW **) ((u8 *) data_0210ddc4 + 0x28))->mUnk_08 - data_0210ddc4[v27]->mUnk_08;
            v1->mUnk_2e = v1->mUnk_2e + 1;
        }
        v1->mUnk_2a = 0;
        if (v1->mUnk_2c >= 9) {
            func_0203773c(2);
            func_0202c03c(*(struct Unk0210bc6c **) ((u8 *) data_0210ddc4 + 0x60), 3);
            v1->mUnk_24 = v1->mUnk_24 | 0x800;
            v1->mUnk_00 = (s32(*)()) func_0203eebc;
            return;
        }
        v28 = *(struct Unk0203f31cY **) ((u8 *) data_0210ddc4 + 0x58);
        v29 = v28->mUnk_1a;
        if (v29 != 0) {
            v28->mUnk_1a = v29 - 1;
            return;
        }
        v30 = &v1->mUnk_24;
        v1->mUnk_24 = v1->mUnk_24 | 4;
        v31 = 0;
        if ((v1->mUnk_24 & 0x2000) != 0) {
            *v30 = *v30 & 0xdfff;
        }
        if (v1->mUnk_2e > 0) {
            v32 = data_0210ddc4;
            do {
                func_0202b1a0((struct Unk0206dd7c **) v32);
                v31++;
                v32++;
            } while (v31 < v1->mUnk_2e);
        }
        for (v33 = 0; v33 < 8; v33++) {
            func_0202b1a0((struct Unk0206dd7c **) (&data_0210ddc4[v33 + 0x19]));
        }
        func_0202ebc4(0x2c);
        func_0206de68(0xc1, 0x4c, 0, 4);
        return;
    }
    if ((v2 & 8) != 0) {
        return;
    }
    if (func_0202ac30(*(struct Unk0203f31cW **) ((u8 *) data_0210ddc4 + 0x28), 0) != 0) {
        func_0206dc78(2);
        v1->mUnk_24 = v1->mUnk_24 | 0x2000;
    }
    if ((v1->mUnk_24 & 0x2000) == 0) {
        return;
    }
    if (v3->mUnk_04 != 1) {
        func_0202ec14(0x19);
        v1->mUnk_24 = v1->mUnk_24 & 0xdfff;
        v34 = (*(struct Unk0203f31cW **) ((u8 *) data_0210ddc4 + 0x28))->mUnk_06;
        v35 = v34 - 0x38;
        if (v35 >= -8 && v35 <= 0x68) {
            if (v34 != 0x58) {
                v36 = v34 < 0x58 ? 5 : -5;
                v1->mUnk_30 = v36;
            } else {
                v1->mUnk_30 = 0;
            }
            v1->mUnk_24 = v1->mUnk_24 | 0x100;
        } else {
            v1->mUnk_30 = 0;
            v1->mUnk_24 = v1->mUnk_24 | 0x200;
        }
        v1->mUnk_28 = 0;
        v1->mUnk_00 = (s32(*)()) func_0203f090;
        return;
    }
    (*(struct Unk0210bc6c **) ((u8 *) data_0210ddc4 + 0x60))->mUnk_06 = v3->mUnk_00;
    (*(struct Unk0203f31cW **) ((u8 *) data_0210ddc4 + 0x28))->mUnk_06 = v3->mUnk_00;
}
