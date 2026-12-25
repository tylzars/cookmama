#include "main/code_020418e0.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02040d64.h"
#include "main/code_020422b4.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

void func_02041fbc(void) {
    struct Unk02041fbcZ *v1;
    struct Unk0211399c *v2;
    s32 v3;
    struct Unk021139dc *v4;
    u16 v5;
    struct Unk021139dc *v6;
    u16 v7;

    v1 = func_0202f368();
    v2 = func_0206e770();
    data_0210e3a8[v1->mUnk_2a + 6]->mUnk_06 += v1->mUnk_3c;
    data_0210e3a8[v1->mUnk_2a + 6]->mUnk_08 += v1->mUnk_3e;
    data_0210e3a8[v1->mUnk_2a + 6]->mUnk_10 += v1->mUnk_40;
    v1->mUnk_20 = v1->mUnk_20 + 1;
    if (v1->mUnk_20 >= 0xf) {
        data_0210e3a8[v1->mUnk_2a + 6]->mUnk_06 = v1->mUnk_38;
        data_0210e3a8[v1->mUnk_2a + 6]->mUnk_08 = v1->mUnk_3a;
        if ((u16) (s16) (v1->mUnk_2c - 1) <= 2) {
            for (v3 = 0; v3 < 3; v3++) {
                func_0202bfe4(data_0210e3a8[v3 + 0xf], 0);
                v4 = func_0206eab8();
                v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
                v5 = (u32) ((v4->mUnk_00 >> 0x10) * 0x14) >> 0x10;
                v6 = func_0206eab8();
                v6->mUnk_00 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
                v7 = (u32) ((v6->mUnk_00 >> 0x10) * 0x14) >> 0x10;
                func_0202b014(data_0210e3a8[v3 + 0xf], (s16) (data_0210e3a8[v1->mUnk_2a + 6]->mUnk_06 - 0xa + v5),
                              (s16) (data_0210e3a8[v1->mUnk_2a + 6]->mUnk_08 - 0xa + v7), 1);
            }
            if (v1->mUnk_2c == 3) {
                func_0202b1a0((struct Unk0206dd7c **) (&data_0210e3a8[v1->mUnk_2a + 6]));
                data_0210e3a8[v1->mUnk_2a + 6] = func_0202b024(1, &data_0210e480, 5, -1, 0x82);
                func_0202b014(data_0210e3a8[v1->mUnk_2a + 6], 0x3c, 0x37, 1);
            } else if (v2->mUnk_04 != 1) {
                func_0206dc78(1);
            }
        }
        if (v1->mUnk_2c == 4) {
            func_0202ec14(0x32);
        }
        if (v1->mUnk_2c == 0) {
            data_0210e3a8[v1->mUnk_2a + 0xb] = func_0202b024(1, &data_0210e418, 3, -1, 1);
            func_0202b014(data_0210e3a8[v1->mUnk_2a + 0xb], (s16) (data_0210e3a8[v1->mUnk_2a + 6]->mUnk_06 - 0xa),
                          data_0210e3a8[v1->mUnk_2a + 6]->mUnk_08, 0xc);
            data_0210e3a8[v1->mUnk_2a + 0xb]->mUnk_0c = 0x190;
            data_0210e3a8[v1->mUnk_2a + 0xb]->mUnk_0e = 0x190;
            ((struct Unk02041fbcY *) func_0202f564((s32(*)()) func_02041654, 0x15))->mUnk_1c = v1->mUnk_2a;
        }
        v1->mUnk_00 = (s32(*)()) func_020422b4;
    }
    func_020416dc();
}

void func_02041d78(void) {
    struct Unk02041d78Z *v1;
    struct Unk0211399c *v2;

    v1 = func_0202f368();
    v2 = func_0206e770();
    if (data_0210e3a8[v1->mUnk_2a + 6]->mUnk_08 != 0x37) {
        return;
    }
    if (func_0202acbc(data_0210e3a8[v1->mUnk_2a + 6], 0) != 0 && (v1->mUnk_1c & 2) == 0) {
        v1->mUnk_20 = 0;
        v1->mUnk_38 = v2->mUnk_00;
        v1->mUnk_1c |= 2;
        func_0206dc78(2);
    }
    if ((v1->mUnk_1c & 2) == 0) {
        return;
    }
    if (v2->mUnk_04 != 1) {
        v1->mUnk_1c &= 0xfffd;
        func_0206dc78(1);
        return;
    }
    if ((v2->mUnk_00 > v1->mUnk_38 - 5 || v1->mUnk_2e != 1) && (v1->mUnk_38 + 5 > v2->mUnk_00 || v1->mUnk_2e != 0)) {
        return;
    }
    v1->mUnk_20 = 0;
    v1->mUnk_1c &= 0xfffd;
    func_0202ec14(0x34);
    if (v1->mUnk_2e == 1) {
        func_0202bfe4(data_0210e3a8[v1->mUnk_2a + 6], (v1->mUnk_1c << 1) + 1);
    } else {
        func_0202bfe4(data_0210e3a8[v1->mUnk_2a + 6], v1->mUnk_1c << 1);
    }
    func_0206dc78(2);
    v1->mUnk_3c = v1->mUnk_2e == 1 ? -2 : 2;
    v1->mUnk_3e = 0;
    v1->mUnk_38 = data_0210e3a8[v1->mUnk_2a + 6]->mUnk_06 + v1->mUnk_3c * 0xf;
    v1->mUnk_3a = data_0210e3a8[v1->mUnk_2a + 6]->mUnk_08;
    v1->mUnk_2e = v1->mUnk_2e == 1 ? 0 : 1;
    v1->mUnk_28 = v1->mUnk_28 + 1;
    if (v1->mUnk_28 >= 4) {
        v1->mUnk_28 = 0;
        v1->mUnk_2c = 3;
        func_0206dc78(2);
        func_0202c03c(data_0210e3a8[0x12], 7);
        func_0202b014(data_0210e3a8[0x12], 0x64, 0x5f, 1);
    }
    v1->mUnk_1c = 1;
    v1->mUnk_00 = (s32(*)()) func_02041fbc;
}

void func_020418e0(void) {
    struct Unk020418e0Z *v1;
    struct Unk0211399c *v2;
    s32 v3;
    s16 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s16 v8;
    s32 v9;
    s16 v10;
    s32 v11;
    s16 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    s16 v17;
    s32 v18;
    s32 v19;
    s16 v20;
    s32 v21;

    v1 = func_0202f368();
    v2 = func_0206e770();
    if (func_0202ac30((*(struct Unk020418e0X *) data_0210e3a8).mUnk_28, 0) != 0) {
        v3 = FX_Atan2Idx(v2->mUnk_00 - 0xbe, v2->mUnk_02 - 0xbe);
        for (v4 = 0; v4 < 0x20; v4++) {
            if (v4 * 0xffff / 0x20 <= v3 && v3 <= (v4 + 1) * 0xffff / 0x20) {
                v1->mUnk_42 = v4;
                v1->mUnk_44 = 0x10;
                break;
            }
        }
        v1->mUnk_38 = v2->mUnk_00;
        v1->mUnk_3a = v2->mUnk_02;
        v1->mUnk_1c = v1->mUnk_1c | 2;
        func_0206dc78(2);
        return;
    }
    v5 = v1->mUnk_1c;
    v6 = v5 & 2;
    if (v6 == 0) {
        return;
    }
    if (v2->mUnk_04 != 1) {
        v1->mUnk_1c = v5 & 0xfffd;
        func_0206dc78(1);
        return;
    }
    v7 = v2->mUnk_02 - 0x87;
    v8 = v7;
    v9 = v2->mUnk_00 - 0xbe;
    v10 = v9;
    if (v10 * v10 + v8 * v8 >= 0x510) {
        return;
    }
    v11 = FX_Atan2Idx(v9, v7);
    for (v12 = 0; v12 < 0x20; v12++) {
        if (v12 * 0xffff / 0x20 <= v11 && v11 <= (v12 + 1) * 0xffff / 0x20) {
            v13 = v12;
            break;
        }
    }
    v14 = v1->mUnk_2e;
    if (v14 == -1) {
        if ((v13 < 8 && v1->mUnk_42 > 0x18) || (v15 = v1->mUnk_42) < v13) {
            v15 = 0;
            v1->mUnk_2e = v15;
        } else if ((v13 > 0x18 && v15 < 8) || v15 > v13) {
            v15 = 1;
            v1->mUnk_2e = v15;
        }
    } else if (v14 == 0) {
        if ((v13 < 8 && v1->mUnk_42 > 0x18) || (v15 = v1->mUnk_42) < v13) {
            if (v1->mUnk_48 == 0) {
                v1->mUnk_48 = 1;
            }
            if (v13 < 8 && v1->mUnk_42 > 0x18) {
                v1->mUnk_50 = 1;
            }
            v15 = v1->mUnk_50;
            if (v15 == 1 && (v15 = v1->mUnk_44) < v13) {
                func_0202ec14(0x3c);
                v1->mUnk_48 = v1->mUnk_48 + 1;
                v1->mUnk_28 = v1->mUnk_28 + 1;
                v21 = v1->mUnk_28;
                if (v21 % 2 == 0) {
                    func_0202c03c((*(struct Unk020418e0X *) data_0210e3a8).mUnk_00[v1->mUnk_2a + 6], v21 / 2 + 1);
                }
                if (v1->mUnk_28 >= 6) {
                    v1->mUnk_28 = 0;
                    v1->mUnk_2c = 6;
                    func_0206dc78(2);
                    func_0202c03c((*(struct Unk020418e0X *) data_0210e3a8).mUnk_48, 8);
                    func_0202b014((*(struct Unk020418e0X *) data_0210e3a8).mUnk_48, 0xbe, 0x50, 1);
                }
                v15 = 0;
                v1->mUnk_50 = v15;
            }
        } else if ((v13 > 0x18 && v15 < 8) || v15 > v13) {
            v19 = v1->mUnk_48 - 2;
            if (v19 >= 0) {
                v20 = v19;
            } else {
                v20 = 0;
            }
            v1->mUnk_48 = v20;
            v1->mUnk_2e = -1;
            v15 = 0;
            v1->mUnk_50 = v15;
        }
    } else if ((v13 > 0x18 && v1->mUnk_42 < 8) || (v15 = v1->mUnk_42) > v13) {
        if (v1->mUnk_48 == 0) {
            v1->mUnk_48 = -1;
        }
        if (v13 > 0x18 && v1->mUnk_42 < 8) {
            v1->mUnk_50 = 1;
        }
        v15 = v1->mUnk_50;
        if (v15 == 1 && (v15 = v1->mUnk_44) > v13) {
            func_0202ec14(0x3c);
            v1->mUnk_48 = v1->mUnk_48 - 1;
            v1->mUnk_28 = v1->mUnk_28 + 1;
            v18 = v1->mUnk_28;
            if (v18 % 2 == 0) {
                func_0202c03c((*(struct Unk020418e0X *) data_0210e3a8).mUnk_00[v1->mUnk_2a + 6], v18 / 2 + 1);
            }
            if (v1->mUnk_28 >= 6) {
                v1->mUnk_28 = 0;
                v1->mUnk_2c = 6;
                func_0206dc78(2);
                func_0202c03c((*(struct Unk020418e0X *) data_0210e3a8).mUnk_48, 8);
                func_0202b014((*(struct Unk020418e0X *) data_0210e3a8).mUnk_48, 0xbe, 0x50, 1);
            }
            v15 = 0;
            v1->mUnk_50 = v15;
        }
    } else if ((v13 < 8 && v15 > 0x18) || v15 < v13) {
        v16 = v1->mUnk_48 + 2;
        if (v16 <= 0) {
            v17 = v16;
        } else {
            v17 = 0;
        }
        v1->mUnk_48 = v17;
        v1->mUnk_2e = -1;
        v15 = 0;
        v1->mUnk_50 = v15;
    }
    v1->mUnk_42 = v13;
}
