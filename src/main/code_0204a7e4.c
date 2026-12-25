#include "main/code_0204a7e4.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02033f08.h"
#include "main/code_02036f34.h"
#include "main/code_02049618.h"
#include "main/code_0204a240.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

s16 data_0210faa0;
struct Unk020b9878 *data_0210faa4;

s16 data_0210fab0[20];

s16 data_020b94c4[8] = {0xb, 0xc, 0xd, 0x10, 0x10, 0x13, 0xf, 0xe};

void func_0204a7e4(void) {
    struct Unk0204a7e4Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    struct Unk021139dc *v11;
    struct Unk021139dc *v12;
    s32 v13;
    s32 v14;
    struct Unk0210bc6c *v15;
    s32 v16;
    s32 v17;
    s32 v18;
    s32 v19;
    s32 v20;
    s32 v21;
    u32 v22;
    s32 v23;
    s32 v24;
    struct Unk0210bc6c *v25;
    struct Unk02049f80Z *v26;
    s32 v27;

    v1 = func_0202f368();
    func_0206e770();
    func_0206e764();
    v5 = v1->mUnk_32;
    v6 = 0;
    v7 = 0;
    v8 = 0;
    {
        char *b116[5] = {"Egg", "Egg", "Egg", "Egg", "Egg"};
        char *b136[5] = {"Ingredients", "Ingredients", "Ingredients", "Ingredients", "Ingredients"};
        char *b156[5] = {"Chicken Rice", "Chicken Rice", "Chicken Rice", "Chicken Rice", "Chicken Rice"};
        v9 = v1->mUnk_30;
        if (v9 > 0) {
            if (v9 == 0xf) {
                func_0202ebc4(0x29);
            }
            v1->mUnk_30 = v1->mUnk_30 - 1;
        }
        if (v1->mUnk_30 == 0 && func_0202ac30(data_0210fad8.mUnk_00[0], 0) != 0) {
            func_0202ebc4(0x29);
            func_0202ec14(0x29);
            v1->mUnk_30 = 0x28;
        }
        if ((v1->mUnk_24 & 0x800) != 0) {
            v10 = func_0202acbc(data_0210fad8.mUnk_00[0], 0) != 0 ? 6 : 2;
            for (v13 = 0; v13 < v10; v13++) {
                v14 = v13 + 0x2e;
                if (func_0202bdf4(data_0210fad8.mUnk_00[v14]) != 0) {
                    v11 = func_0206eab8();
                    v11->mUnk_00 = v11->mUnk_04 * v11->mUnk_00 + v11->mUnk_08;
                    if ((u16) ((u32) ((v11->mUnk_00 >> 0x10) * 0xa) >> 0x10) == 0) {
                        func_0202bfe4(data_0210fad8.mUnk_00[v14], 6);
                        v12 = func_0206eab8();
                        v12->mUnk_00 = v12->mUnk_04 * v12->mUnk_00 + v12->mUnk_08;
                        data_0210fad8.mUnk_00[v14]->mUnk_06 =
                            (u16) ((u32) ((v12->mUnk_00 >> 0x10) * 0x50) >> 0x10) + 0x58;
                    }
                }
            }
        }
        if (func_02034438(data_0210fad8.mUnk_00, &v1->mUnk_32, v5, 0x35, 0x3e, 0x3f) == 1 &&
            (v1->mUnk_24 & 0x800) != 0) {
            if (v5 == 0) {
                func_0202ebc4(0x26);
            } else if (v5 == 1) {
                func_0202ebc4(0x27);
            } else {
                func_0202ebc4(0x28);
            }
            v16 = v1->mUnk_32;
            if (v16 == 0) {
                func_0202ec14(0x26);
            } else if (v16 == 1) {
                func_0202ec14(0x27);
            } else {
                func_0202ec14(0x28);
            }
        }
        if ((v1->mUnk_24 & 0x100) == 0 && data_0210fad8.mUnk_00[0]->mUnk_0c == 0x1000) {
            func_0204a5b4();
        }
        if ((v1->mUnk_24 & 0x2000) != 0) {
            func_0204a3c8();
        }
        if ((v1->mUnk_24 & 0x100) == 0 && func_0202ac30(data_0210fad8.mUnk_00[0], 0) != 0) {
            v1->mUnk_28 |= 2;
        }
        if ((v1->mUnk_24 & 0x80) != 0 && func_0206d7c8() == 0) {
            v1->mUnk_28 |= 1;
        }
        v17 = v1->mUnk_24;
        if ((v17 & 0x800) != 0 && (v17 & 0x100) == 0) {
            if (data_0210fad8.mUnk_00[0]->mUnk_0c < 0x1000) {
                data_0210fad8.mUnk_00[0]->mUnk_0c += 0xc8;
            }
            if (data_0210fad8.mUnk_00[0]->mUnk_0c > 0x1000) {
                data_0210fad8.mUnk_00[0]->mUnk_0c = 0x1000;
            }
            v18 = v1->mUnk_2e;
            if (v18 < 0xc8) {
                v1->mUnk_2e = v18 + 1;
                if (v1->mUnk_2e == 0x64) {
                    func_0202c03c(data_0210fad8.mUnk_00[0], 2);
                }
                if (v1->mUnk_2e == 0xc8) {
                    func_0202c03c(data_0210fad8.mUnk_00[0], 3);
                }
            }
        }
        v1->mUnk_2c = v1->mUnk_2c + 1;
        v19 = v1->mUnk_36;
        if (v19 < v1->mUnk_38 && v1->mUnk_2c >= data_0210faa4->mUnk_00[(s16) v19].mUnk_02) {
            data_0210fad8.mUnk_00[v1->mUnk_36 + 4] =
                func_0202b024(4, &data_0210fd88, data_020b94c4[data_0210faa4->mUnk_00[(s16) v19].mUnk_00], -1, 0);
            func_0202b014(data_0210fad8.mUnk_00[v1->mUnk_36 + 4], 0xfa, 0xb4, 1);
            data_0210fad8.mUnk_00[v1->mUnk_36 + 0x18] = func_0202b024(4, &data_0210fd88, 9, -1, 1);
            func_0202b014(data_0210fad8.mUnk_00[v1->mUnk_36 + 0x18], 0xfa, 0xb4, 1);
            v20 = v1->mUnk_36;
            data_0210fad8.mUnk_00[v20 + 0x18]->mUnk_0c = data_0210faa4->mUnk_00[(s16) v20].mUnk_04;
            if (data_0210faa4->mUnk_00[v1->mUnk_36].mUnk_00 == 3) {
                func_0206d8ac(0, &data_0210fd20, 0xdc, 0x14, 0);
            }
            if (data_0210faa4->mUnk_00[v1->mUnk_36].mUnk_00 == 4) {
                func_0206d8ac(0, &data_0210fd20, 0xdc, 0x14, 1);
            }
            v1->mUnk_36 = v1->mUnk_36 + 1;
            v1->mUnk_2c = 0;
        }
        v3 = func_020340d0(v1->mUnk_3c, v1->mUnk_2c);
        for (v2 = 0; v2 < v3; v2++) {
            for (v4 = v1->mUnk_3a; v4 < v1->mUnk_36; v4++) {
                v21 = v4 + 4;
                v23 = v4 + 0x18;
                v24 = data_0210fad8.mUnk_00[v23]->mUnk_0c;
                data_0210fad8.mUnk_00[v21]->mUnk_06--;
                v22 = v24 << 8;
                v27 = v22 >> 0x10;
                data_0210fad8.mUnk_00[v23]->mUnk_06--;
                if (data_0210fad8.mUnk_00[v23]->mUnk_06 - (v22 >> 0x10) - 2 == 0x28) {
                    func_0202c03c(data_0210fad8.mUnk_00[v23], 0xa);
                    if ((u16) (s16) (data_0210faa4->mUnk_00[v4].mUnk_00 - 3) <= 1) {
                        func_0206d76c(0);
                        v1->mUnk_24 |= 0x80;
                    }
                    if (data_0210faa4->mUnk_00[v4].mUnk_00 == 6) {
                        func_0202b014(data_0210fad8.mUnk_f4, 0x94, 0x8f, 1);
                    }
                    if (data_0210faa4->mUnk_00[v4].mUnk_00 == 7) {
                        func_0206dd6c(0x80, 0x47);
                    }
                }
                if (data_0210fab0[v4] == 0) {
                    if (data_0210fad8.mUnk_00[v23]->mUnk_06 - v27 - 2 <= 0x28 &&
                        v27 + data_0210fad8.mUnk_00[v23]->mUnk_06 >= 0x28) {
                        switch (data_0210faa4->mUnk_00[v4].mUnk_00) {
                            case 7:
                                if ((v1->mUnk_28 & 2) != 0) {
                                    func_0206dc78(2);
                                    v6 = 1;
                                }
                                break;
                            case 6:
                                if ((v1->mUnk_24 & 0x100) != 0) {
                                    func_0202bfe4(data_0210fad8.mUnk_00[0], 2);
                                    v6 = 1;
                                    v1->mUnk_24 ^= 0x20;
                                    data_0210fad8.mUnk_f4->mUnk_06 = -0x32;
                                }
                                break;
                            case 3:
                                if ((v1->mUnk_28 & 1) != 0) {
                                    func_0202c03c(data_0210fad8.mUnk_100, 3);
                                    v15 = func_0202b024(1, &data_0210fd20, -1, 1, 0);
                                    data_0210fad8.mUnk_108 = v15;
                                    func_0202b014(v15, 0x94, 0, 0xb);
                                    v26 = (struct Unk02049f80Z *) func_0202f564(func_02049f80, 0x15);
                                    v26->mUnk_24 = &v1->mUnk_24;
                                    v26->mUnk_28 = 0;
                                    v26->mUnk_2c = 0;
                                    v26->mUnk_30 = &v1->mUnk_32;
                                    func_02034384((u8 *) b116[func_0202f6d0()]);
                                    v6 = 1;
                                }
                                break;
                            case 4:
                                if ((v1->mUnk_28 & 1) != 0) {
                                    func_0202c03c(data_0210fad8.mUnk_100, 0xd);
                                    v25 = func_0202b024(1, &data_0210fd20, -1, 1, 0);
                                    data_0210fad8.mUnk_108 = v25;
                                    func_0202b014(v25, 0x94, 0, 0xb);
                                    v26 = (struct Unk02049f80Z *) func_0202f564(func_02049f80, 0x15);
                                    v26->mUnk_24 = &v1->mUnk_24;
                                    v26->mUnk_28 = 0;
                                    v26->mUnk_2c = 1;
                                    if (data_0210faa0 == 0) {
                                        func_02034384((u8 *) b136[func_0202f6d0()]);
                                    } else {
                                        func_02034384((u8 *) b156[func_0202f6d0()]);
                                    }
                                    v6 = 1;
                                }
                                break;
                            case 5:
                                if ((v1->mUnk_24 & 0x2000) == 0) {
                                    func_0202b014(data_0210fad8.mUnk_104, data_0210fad8.mUnk_00[0]->mUnk_06,
                                                  (s16) (data_0210fad8.mUnk_00[0]->mUnk_08 - 0x1e),
                                                  (s16) (data_0210fad8.mUnk_00[0]->mUnk_0a - 1));
                                    v1->mUnk_24 |= 0x2000;
                                }
                                if ((v1->mUnk_24 & 0x8000) != 0) {
                                    v6 = 1;
                                }
                                break;
                            case 2:
                                if (v1->mUnk_32 == 0) {
                                    v6 = 1;
                                }
                                v1->mUnk_34 = 0;
                                break;
                            case 1:
                                if (v1->mUnk_32 == 1) {
                                    v6 = 1;
                                }
                                v1->mUnk_34 = 1;
                                break;
                            case 0:
                                if (v1->mUnk_32 == 2) {
                                    v6 = 1;
                                }
                                v1->mUnk_34 = 2;
                                break;
                        }
                        if (v6 == 1) {
                            data_0210fab0[v4] = 1;
                            func_0202bfe4(data_0210fad8.mUnk_08, 1);
                            func_0202ec14(8);
                        }
                        if ((u16) data_0210faa4->mUnk_00[v4].mUnk_00 <= 2) {
                            v7 = 1;
                        }
                    }
                }
                if (v27 + data_0210fad8.mUnk_00[v23]->mUnk_06 == 0x28) {
                    func_0202c03c(data_0210fad8.mUnk_00[v23], 9);
                    if (data_0210faa4->mUnk_00[v4].mUnk_00 == 7) {
                        func_0206dc78(2);
                    }
                    if ((v1->mUnk_24 & 0x80) != 0) {
                        v1->mUnk_24 &= 0xff7f;
                    }
                }
                if (data_0210fab0[v4] == 0 && v27 + data_0210fad8.mUnk_00[v23]->mUnk_06 < 0x28) {
                    v8 = 1;
                    data_0210fab0[v4] = 2;
                    v1->mUnk_24 |= 2;
                    func_0202bfe4(data_0210fad8.mUnk_08, 2);
                    func_0202ec14(0xa);
                    if ((u16) (s16) (data_0210faa4->mUnk_00[v4].mUnk_00 - 3) <= 3) {
                        func_0203773c(2);
                        v1->mUnk_00 = func_02049e3c;
                        return;
                    }
                }
                if (v27 + data_0210fad8.mUnk_00[v23]->mUnk_06 <= -0x50) {
                    func_0202b1a0((struct Unk0210bc6c **) &data_0210fad8.mUnk_00[v21]);
                    func_0202b1a0((struct Unk0210bc6c **) &data_0210fad8.mUnk_00[v23]);
                    v1->mUnk_3a = v1->mUnk_3a + 1;
                    if (v1->mUnk_3a >= v1->mUnk_38) {
                        func_0203773c((v1->mUnk_24 & 2) != 0 ? 1 : 0);
                        v1->mUnk_24 |= 1;
                        v1->mUnk_00 = func_02049e3c;
                        return;
                    }
                }
            }
        }
        if (v3 <= 0) {
            return;
        }
        if (v7 == 0 && v1->mUnk_34 != v1->mUnk_32) {
            v1->mUnk_24 |= 2;
            if (data_0210fad8.mUnk_10c->mUnk_06 == -0x32 && v8 == 0) {
                func_0202ebc4(0xa);
                func_0202ec14(0xa);
            }
            data_0210fad8.mUnk_10c->mUnk_06 = 0xb4;
        } else {
            data_0210fad8.mUnk_10c->mUnk_06 = -0x32;
        }
        v1->mUnk_28 = 0;
    }
}
