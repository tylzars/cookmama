#include "main/code_0201aac4.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201f1a4.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"

struct Unk020d34c4 data_020d3594;

void func_0201aac4(void) {
    s32 v4;
    s32 v26;
    struct Unk020d3328 *v1;
    struct Unk0201aac4_109 *v2;
    s32 v5;
    s32 v3;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v14;
    s32 v24;
    s32 v25;
    struct Unk0202d4f8 *v27;
    struct Unk0202d4f8 *v28;
    s32 v29;
    struct Unk0210bc6c *v30;
    struct Unk0210bc6c *v31;
    struct Unk0210bc6c *v32;
    struct Unk0210bc6c *v33;
    struct Unk0210bc6c *v34;
    s32 v43;
    s32 v44;
    s32 v45;
    struct Unk0210bc6c *v46;
    struct Unk0210bc6c *v47;
    struct Unk0210bc6c *v48;
    struct Unk0210bc6c *v49;
    struct Unk0210bc6c *v50;

    v1 = func_020197fc();
    v2 = GetCurrentTask();
    v1->mUnk_2c = func_02019598(v1->mUnk_1e);
    v3 = v2->mUnk_20;
    v4 = v1->mUnk_2c->mUnk_00;
    switch (v3) {
        case 0:
            data_020d34a8 = -1;
            v2->mUnk_50[v4] = func_0202b024(1, &data_020d34c4, 2, -1, 1);
            func_0202b014(v2->mUnk_50[v4], 0x80, 0x20, 6);
            v2->mUnk_50[v4]->mUnk_0e = 0;
            v6 = v2->mUnk_50[v4];
            v6->mUnk_0c = v6->mUnk_0e;
            for (v5 = 0; v5 < v1->mUnk_2c->mUnk_00; v5++) {
                v2->mUnk_50[v5] = func_0202b024(1, &data_020d34c4, -1, 2, 1);
                func_0202b014(v2->mUnk_50[v5], 0x80, (s16) (v5 * 0x1e + 0x4e), 5);
                func_0202beb4(v2->mUnk_50[v5]);
                v2->mUnk_28[v5] = v5 * 2 + 2;
                v2->mUnk_50[v5]->mUnk_0e = 0;
                v14 = v2->mUnk_50[v5];
                v14->mUnk_0c = v14->mUnk_0e;
            }
            v2->mUnk_1c = 0;
            func_0202ddc4(3, 0);
            v2->mUnk_20 = v2->mUnk_20 + 1;
            break;
        case 1:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            for (v5 = 0; v5 < v1->mUnk_2c->mUnk_00 + 1; v5++) {
                v24 = v2->mUnk_28[v5];
                v25 = v2->mUnk_1c;
                if (v25 >= v24) {
                    if (v25 - v24 == 8) {
                        if (v5 != v4) {
                            v26 = 2;
                            if (((struct Unk02019480Y *) GetSaveData())
                                    ->mUnk_0c[v1->mUnk_2c->mUnk_08[v5].mUnk_00]
                                    .mUnk_00 != 0) {
                                v26 = 1;
                            }
                            v27 = func_0201f4a0(v26 + 8);
                            v28 = v27;
                            v27->mUnk_04 = 0x80;
                            v27->mUnk_06 = v5 * 0x1e + 0x4e;
                            func_020537ac(v28->mUnk_18 + 1, v1->mUnk_2c->mUnk_08[v5].mUnk_04[GetLanguage()]);
                            v2->mUnk_3c[v5] = func_0201f4ec(v26 + 8, &data_020d3594);
                        } else {
                            PlaySoundEffect(0x15);
                            func_0201f4a0(8);
                            v2->mUnk_3c[v5] = func_0201f4ec(8, &data_020d3594);
                        }
                    }
                    v29 = v2->mUnk_1c - v2->mUnk_28[v5];
                    if (v29 <= 9) {
                        v33 = v2->mUnk_50[v5];
                        v33->mUnk_0c = v33->mUnk_0c + 0x200;
                        v34 = v2->mUnk_50[v5];
                        v34->mUnk_0e = v34->mUnk_0c;
                    } else if (v29 <= 0xb) {
                        v30 = v2->mUnk_50[v5];
                        v30->mUnk_0c = v30->mUnk_0c - 0x100;
                        v31 = v2->mUnk_50[v5];
                        v31->mUnk_0e = v31->mUnk_0c;
                    } else {
                        (v2->mUnk_50[v5])->mUnk_0e = 0x1000;
                        v32 = v2->mUnk_50[v5];
                        v32->mUnk_0c = v32->mUnk_0e;
                        if (v5 == v1->mUnk_2c->mUnk_00 - 1) {
                            v2->mUnk_1c = 0;
                            v2->mUnk_20 = 3;
                        }
                    }
                }
            }
            break;
        case 3:
            for (v5 = 0; v5 < v1->mUnk_2c->mUnk_00; v5++) {
                if (func_0202ac30(v2->mUnk_50[v5], 0) != 0) {
                    v2->mUnk_24 = v5;
                    func_0202bda4(v2->mUnk_50[v5]);
                    func_0202c03c(v2->mUnk_50[v5], 5);
                    v2->mUnk_1c = 0;
                    v2->mUnk_20 = v2->mUnk_20 + 1;
                    if (v5 == v1->mUnk_2c->mUnk_00 - 1) {
                        PlaySoundEffect(3);
                    } else {
                        PlaySoundEffect(7);
                    }
                }
            }
            break;
        case 4:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            if (v2->mUnk_1c <= 4) {
                return;
            }
            for (v5 = v1->mUnk_2c->mUnk_00; v5 > 0; v5--) {
                v2->mUnk_28[v5] = v5 * 2 + 2;
            }
            v2->mUnk_1c = 0;
            v2->mUnk_20 = v2->mUnk_20 + 1;
            break;
        case 5:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            for (v5 = 0; v5 < v1->mUnk_2c->mUnk_00 + 1; v5++) {
                v43 = v2->mUnk_28[v5];
                v44 = v2->mUnk_1c;
                if (v44 >= v43) {
                    if (v44 - v43 == 4) {
                        if (v5 != v4) {
                            func_0202dcb0(func_0201f4a0(9)->mUnk_00, v2->mUnk_3c[v5]);
                        } else {
                            func_0202dcb0(func_0201f4a0(8)->mUnk_00, v2->mUnk_3c[v5]);
                            data_020d34a8 = v2->mUnk_24;
                            PlaySoundEffect(0x16);
                        }
                    }
                    v45 = v2->mUnk_1c - v2->mUnk_28[v5];
                    if (v45 <= 2) {
                        v49 = v2->mUnk_50[v5];
                        v49->mUnk_0c = v49->mUnk_0c + 0x100;
                        v50 = v2->mUnk_50[v5];
                        v50->mUnk_0e = v50->mUnk_0c;
                    } else if (v45 <= 9) {
                        v46 = v2->mUnk_50[v5];
                        v46->mUnk_0c = v46->mUnk_0c - 0x200;
                        v47 = v2->mUnk_50[v5];
                        v47->mUnk_0e = v47->mUnk_0c;
                    } else {
                        (v2->mUnk_50[v5])->mUnk_0e = 0;
                        v48 = v2->mUnk_50[v5];
                        v48->mUnk_0c = v48->mUnk_0e;
                        if (v5 == v1->mUnk_2c->mUnk_00) {
                            v2->mUnk_1c = 0;
                            v2->mUnk_20 = 0x63;
                        }
                    }
                }
            }
            break;
        case 0x63:
            for (v5 = 0; v5 < 5; v5++) {
                func_0202b1a0(&v2->mUnk_50[v5]);
            }
            func_0202ddc4(3, 1);
            v2->mUnk_20 = v2->mUnk_20 + 1;
            v2->mUnk_10 = 1;
            break;
    }
}
