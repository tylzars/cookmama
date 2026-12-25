#include "main/code_0204de70.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202ec14.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0204d404.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

static inline u16 func_0204de70_inline(u16 a0) {
    struct Unk021139dc *v1;

    v1 = func_0206eab8();
    v1->mUnk_00 = v1->mUnk_04 * v1->mUnk_00 + v1->mUnk_08;
    if (a0 == 0) {
        return v1->mUnk_00 >> 0x10;
    }
    return ((v1->mUnk_00 >> 0x10) * a0) >> 0x10;
}

void func_0204de70(void) {
    struct Unk0204de70S *v1;
    struct Unk0211399c *v2;
    s32 v3;
    s32 v4;
    s16 v5;
    s32 v6;
    s16 v7;
    s16 v8;
    s32 v9;
    struct Unk0204ddb8Z *v10;
    struct Unk0204dba4Z *v11;
    s16 v12;
    s16 v13;
    s16 v14;

    v1 = func_0202f368();
    v2 = func_0206e770();
    if (func_02038374() == 2) {
        v3 = data_0211031c.mUnk_74->mUnk_06;
        if (v3 >= 0xc8 && v3 <= 0xe0) {
            v4 = 0;
        } else if (v3 >= 0x70 && v3 <= 0xc8) {
            v4 = 1;
        } else {
            v4 = 2;
        }
        func_0203773c(v4);
        if ((v1->mUnk_36 & 4) != 0) {
            func_0202b1a0((struct Unk0206dd7c **) &data_0211031c.mUnk_18);
        }
        func_02038384(0);
        v1->mUnk_00 = (s32(*)()) func_0204d9e8;
        return;
    }
    if (v1->mUnk_30 == 0) {
        func_0204da2c();
    }
    if (func_0202ac30(data_0211031c.mUnk_00[0], 0) != 0) {
        v3 = FX_Atan2Idx(v2->mUnk_00 - 0x80, v2->mUnk_02 - 0x60);
        for (v5 = 0; v5 < 0x20; v5++) {
            if (v5 * 0xffff / 0x20 <= v3 && v3 <= (v5 + 1) * 0xffff / 0x20) {
                v1->mUnk_24 = v5;
                v1->mUnk_26 = 0x10;
                break;
            }
        }
        v1->mUnk_38 = v2->mUnk_00;
        v1->mUnk_3a = v2->mUnk_02;
        func_0206dc78(2);
        v1->mUnk_44 = 1;
    }
    if (v2->mUnk_04 == 1 && v1->mUnk_44 == 1) {
        if (v1->mUnk_30 == 0) {
            if ((v1->mUnk_36 & 4) == 0 && (v1->mUnk_38 != v2->mUnk_00 || v1->mUnk_3a != v2->mUnk_02)) {
                v1->mUnk_36 |= 4;
                data_0211031c.mUnk_18 = func_0202b024(1, &data_021103e0, 1, -1, 2);
                func_0202b014(data_0211031c.mUnk_18, 0x80, 0x60, 1);
            }
            if ((v1->mUnk_36 & 4) != 0 && v1->mUnk_38 == v2->mUnk_00 && v1->mUnk_3a == v2->mUnk_02) {
                func_0202b1a0((struct Unk0206dd7c **) &data_0211031c.mUnk_18);
                v1->mUnk_36 &= 0xfffb;
            }
            if ((v1->mUnk_36 & 4) != 0) {
                data_0211031c.mUnk_18->mUnk_06 = v2->mUnk_00;
                data_0211031c.mUnk_18->mUnk_08 = v2->mUnk_02;
                data_0211031c.mUnk_18->mUnk_10 =
                    0xffff - FX_Atan2Idx(v1->mUnk_38 - v2->mUnk_00, v1->mUnk_3a - v2->mUnk_02);
                v1->mUnk_38 = v2->mUnk_00;
                v1->mUnk_3a = v2->mUnk_02;
            }
        }
        v3 = FX_Atan2Idx(v2->mUnk_00 - 0x80, v2->mUnk_02 - 0x60);
        for (v5 = 0; v5 < 0x20; v5++) {
            if (v5 * 0xffff / 0x20 <= v3 && v3 <= (v5 + 1) * 0xffff / 0x20) {
                v6 = v5;
                break;
            }
        }
        if (v1->mUnk_28 == -1) {
            if ((v6 < 8 && v1->mUnk_24 > 0x18) || v1->mUnk_24 < v6) {
                v1->mUnk_28 = 0;
            } else if ((v6 > 0x18 && v1->mUnk_24 < 8) || v1->mUnk_24 > v6) {
                v1->mUnk_28 = 1;
            }
        } else if (v1->mUnk_28 == 0) {
            if ((v6 < 8 && v1->mUnk_24 > 0x18) || v1->mUnk_24 < v6) {
                if (v1->mUnk_3c == 0) {
                    v1->mUnk_3c = 1;
                }
                if (v6 < 8 && v1->mUnk_24 > 0x18) {
                    v1->mUnk_48 = 1;
                }
                if (v1->mUnk_48 == 1 && v1->mUnk_26 < v6) {
                    if (v1->mUnk_3c < 0) {
                        v1->mUnk_3c = v1->mUnk_3c + 5 < 0 ? (s16) (v1->mUnk_3c + 5) : (s16) 0;
                    }
                    v1->mUnk_3c++;
                    v1->mUnk_48 = 0;
                    v1->mUnk_36 |= 8;
                    func_0202ec14(data_020ba808[data_021102c8].mUnk_02);
                }
            } else if ((v6 > 0x18 && v1->mUnk_24 < 8) || v1->mUnk_24 > v6) {
                v1->mUnk_28 = -1;
                v1->mUnk_48 = 0;
            }
        } else if ((v6 > 0x18 && v1->mUnk_24 < 8) || v1->mUnk_24 > v6) {
            if (v1->mUnk_3c == 0) {
                v1->mUnk_3c = -1;
            }
            if (v6 > 0x18 && v1->mUnk_24 < 8) {
                v1->mUnk_48 = 1;
            }
            if (v1->mUnk_48 == 1 && v1->mUnk_26 > v6) {
                if (v1->mUnk_3c > 0) {
                    v1->mUnk_3c = v1->mUnk_3c - 5 > 0 ? (s16) (v1->mUnk_3c - 5) : (s16) 0;
                }
                v1->mUnk_3c--;
                v1->mUnk_48 = 0;
                v1->mUnk_36 |= 8;
                func_0202ec14(data_020ba808[data_021102c8].mUnk_02);
            }
        } else if ((v6 < 8 && v1->mUnk_24 > 0x18) || v1->mUnk_24 < v6) {
            v1->mUnk_28 = -1;
            v1->mUnk_48 = 0;
        }
        v1->mUnk_24 = v6;
    } else {
        if (v1->mUnk_44 == 1) {
            func_0206dc78(1);
        }
        v1->mUnk_28 = -1;
        v1->mUnk_44 = 0;
    }
    if (v1->mUnk_3c > 0) {
        v1->mUnk_2a = 0;
    } else {
        v1->mUnk_2a = 1;
    }
    if (ABS(v1->mUnk_3c) > 0) {
        v7 = (ABS(v1->mUnk_3c) + 1) * 0x64;
        if (v1->mUnk_2a == 0) {
            for (v5 = 0; v5 < 3; v5++) {
                data_0211031c.mUnk_00[v5]->mUnk_10 = data_0211031c.mUnk_00[v5]->mUnk_10 - v7 >= 0
                                                         ? (u16) (data_0211031c.mUnk_00[v5]->mUnk_10 - v7)
                                                         : (u16) (0xffff - data_0211031c.mUnk_00[v5]->mUnk_10);
                if (data_020ba808[data_021102c8].mUnk_00 == 1) {
                    data_0211031c.mUnk_00[v5 + 3]->mUnk_10 =
                        data_0211031c.mUnk_00[v5 + 3]->mUnk_10 - v7 >= 0
                            ? (u16) (data_0211031c.mUnk_00[v5 + 3]->mUnk_10 - v7)
                            : (u16) (0xffff - data_0211031c.mUnk_00[v5 + 3]->mUnk_10);
                }
            }
            v8 = (ABS(v1->mUnk_3c) + 1) * 0xc8;
            if (v1->mUnk_30 == 0) {
                for (v5 = 0; v5 < 0xa; v5++) {
                    data_021102cc.mUnk_00[v5].mUnk_04 = data_021102cc.mUnk_00[v5].mUnk_04 - v8 >= 0
                                                            ? (u16) (data_021102cc.mUnk_00[v5].mUnk_04 - v8)
                                                            : (u16) (0xffff - data_021102cc.mUnk_00[v5].mUnk_04);
                    data_021102cc.mUnk_00[v5].mUnk_00->mUnk_06 =
                        (s16) data_021102cc.mUnk_00[v5].mUnk_06 *
                            (s16) data_0207c53c->mUnk_00[(data_021102cc.mUnk_00[v5].mUnk_04 >> 4) * 2 + 1] / 0x1000 +
                        0x80;
                    data_021102cc.mUnk_00[v5].mUnk_00->mUnk_08 =
                        (s16) data_021102cc.mUnk_00[v5].mUnk_06 *
                            (s16) data_0207c53c->mUnk_00[(data_021102cc.mUnk_00[v5].mUnk_04 >> 4) * 2] / 0x1000 +
                        0x60;
                }
            }
        } else {
            for (v5 = 0; v5 < 3; v5++) {
                data_0211031c.mUnk_00[v5]->mUnk_10 = v7 + data_0211031c.mUnk_00[v5]->mUnk_10 <= 0xffff
                                                         ? (u16) (v7 + data_0211031c.mUnk_00[v5]->mUnk_10)
                                                         : (u16) (v7 + data_0211031c.mUnk_00[v5]->mUnk_10 - 0xffff);
                if (data_020ba808[data_021102c8].mUnk_00 == 1) {
                    data_0211031c.mUnk_00[v5 + 3]->mUnk_10 =
                        v7 + data_0211031c.mUnk_00[v5 + 3]->mUnk_10 <= 0xffff
                            ? (u16) (v7 + data_0211031c.mUnk_00[v5 + 3]->mUnk_10)
                            : (u16) (v7 + data_0211031c.mUnk_00[v5 + 3]->mUnk_10 - 0xffff);
                }
            }
            v8 = (ABS(v1->mUnk_3c) + 1) * 0xc8;
            if (v1->mUnk_30 == 0) {
                for (v5 = 0; v5 < 0xa; v5++) {
                    data_021102cc.mUnk_00[v5].mUnk_04 = v8 + data_021102cc.mUnk_00[v5].mUnk_04 <= 0xffff
                                                            ? (u16) (v8 + data_021102cc.mUnk_00[v5].mUnk_04)
                                                            : (u16) (v8 + data_021102cc.mUnk_00[v5].mUnk_04 - 0xffff);
                    data_021102cc.mUnk_00[v5].mUnk_00->mUnk_06 =
                        (s16) data_021102cc.mUnk_00[v5].mUnk_06 *
                            (s16) data_0207c53c->mUnk_00[(data_021102cc.mUnk_00[v5].mUnk_04 >> 4) * 2 + 1] / 0x1000 +
                        0x80;
                    data_021102cc.mUnk_00[v5].mUnk_00->mUnk_08 =
                        (s16) data_021102cc.mUnk_00[v5].mUnk_06 *
                            (s16) data_0207c53c->mUnk_00[(data_021102cc.mUnk_00[v5].mUnk_04 >> 4) * 2] / 0x1000 +
                        0x60;
                }
            }
        }
    }
    if ((v1->mUnk_2e == 0 && data_0211031c.mUnk_74->mUnk_06 >= 0x70) ||
        (v1->mUnk_2e == 1 && data_0211031c.mUnk_74->mUnk_06 >= 0xc8)) {
        v10 = (struct Unk0204ddb8Z *) func_0202f564((s32(*)()) func_0204ddb8, 0x15);
        v10->mUnk_1e = v1->mUnk_2e;
        v10->mUnk_1c = 0;
        v1->mUnk_2e++;
    }
    v12 = 4 - ABS(v1->mUnk_3c) / 0xc;
    if (v12 == 0) {
        v12 = 1;
    }
    if (v1->mUnk_2c % v12 == 0) {
        v9 = 0;
        if (ABS(v1->mUnk_3c) > 5) {
            v9 = 1;
        } else if (ABS(v1->mUnk_3c) > 0) {
            if (v1->mUnk_2c % 8 == 0) {
                v9 = 1;
            }
        } else {
            data_0211031c.mUnk_74->mUnk_06 =
                data_0211031c.mUnk_74->mUnk_06 - 1 > 0x10 ? (s16) (data_0211031c.mUnk_74->mUnk_06 - 1) : (s16) 0x10;
        }
        data_0211031c.mUnk_74->mUnk_06 += v9;
        if (data_0211031c.mUnk_74->mUnk_06 > 0xf0) {
            data_0211031c.mUnk_74->mUnk_06 = 0xf0;
        }
        if (data_0211031c.mUnk_74->mUnk_06 < 0x10) {
            data_0211031c.mUnk_74->mUnk_06 = 0x10;
        }
        if (data_0211031c.mUnk_74->mUnk_06 == 0xf0) {
            if (data_0211031c.mUnk_74->mUnk_06 == 0xf0) {
                v11 = (struct Unk0204dba4Z *) func_0202f564((s32(*)()) func_0204dba4, 0x15);
                v11->mUnk_28 = 0;
                v11->mUnk_24 = v1->mUnk_2a;
                v11->mUnk_26 = v1->mUnk_3c;
                v11->mUnk_2c = v1->mUnk_30;
                if (v1->mUnk_30 == 0) {
                    for (v5 = 0; v5 < 0xa; v5++) {
                        data_0211031c.mUnk_00[v5 + 0x12] = func_0202b024(1, &data_021103e0, -1, 2, 2);
                        func_0202b014(data_0211031c.mUnk_00[v5 + 0x12], data_021102cc.mUnk_00[v5].mUnk_00->mUnk_06,
                                      data_021102cc.mUnk_00[v5].mUnk_00->mUnk_08,
                                      (s16) (data_021102cc.mUnk_00[v5].mUnk_00->mUnk_0a + 1));
                    }
                } else {
                    for (v5 = 0; v5 < 0xa; v5++) {
                        data_021102cc.mUnk_00[v5].mUnk_00 =
                            func_0202b024(1, &data_021103e0, -1, func_0204de70_inline(2) + 1, 2);
                        data_021102cc.mUnk_00[v5].mUnk_00->mUnk_06 =
                            (s16) data_021102cc.mUnk_00[v5].mUnk_06 *
                                (s16) data_0207c53c->mUnk_00[(data_021102cc.mUnk_00[v5].mUnk_04 >> 4) * 2 + 1] /
                                0x1000 +
                            0x80;
                    }
                }
            }
            func_0202ec14(data_020ba808[data_021102c8].mUnk_04);
            func_0203773c(2);
            if ((v1->mUnk_36 & 4) != 0) {
                func_0202b1a0((struct Unk0206dd7c **) &data_0211031c.mUnk_18);
            }
            func_02038384(0);
            v1->mUnk_00 = (s32(*)()) func_0204d9e8;
        }
    }
    v1->mUnk_2c++;
    if (v1->mUnk_2c % (v1->mUnk_34 / 8) == 0 && v1->mUnk_32 < 0xa && v1->mUnk_30 == 0) {
        do {
            data_0211031c.mUnk_00[v1->mUnk_32 + 7]->mUnk_06 = func_0204de70_inline(0x8c) + 0x3a;
            data_0211031c.mUnk_00[v1->mUnk_32 + 7]->mUnk_08 = func_0204de70_inline(0x8c) + 0x1a;
            v13 = data_0211031c.mUnk_00[v1->mUnk_32 + 7]->mUnk_06 - 0x80;
            v14 = data_0211031c.mUnk_00[v1->mUnk_32 + 7]->mUnk_08 - 0x60;
        } while (v13 * v13 + v14 * v14 > 0x1081);
        v1->mUnk_32++;
    }
    if (v1->mUnk_2c % 0x19 != 0) {
        return;
    }
    if ((v1->mUnk_36 & 8) == 0) {
        if (v1->mUnk_3c < 0) {
            v1->mUnk_3c = v1->mUnk_3c + 5 < 0 ? (s16) (v1->mUnk_3c + 5) : (s16) 0;
        }
        if (v1->mUnk_3c > 0) {
            v1->mUnk_3c = v1->mUnk_3c - 5 > 0 ? (s16) (v1->mUnk_3c - 5) : (s16) 0;
        }
    } else {
        v1->mUnk_36 &= 0xfff7;
    }
    if (v1->mUnk_3e == 0 && v1->mUnk_3c == 0 && v2->mUnk_04 != 1) {
        v1->mUnk_44 = 0;
    }
    v1->mUnk_3e = v1->mUnk_3c;
}
