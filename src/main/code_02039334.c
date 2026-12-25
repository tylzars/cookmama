#include "main/code_02039334.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02038748.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_02039ef0(void) {
    struct Unk020226d0 *v1;
    struct Unk02039ef0Y *v2;
    struct Unk020226d0 b4;

    v1 = &b4;
    v2 = func_0202f368();
    v1->mUnk_00 = data_02082324.mUnk_00;
    func_020379c8((struct Unk020379c8 *) v1, 0x18, data_0210cc2e[v2->mUnk_3a] + 0xc);
    func_0202e0b8(&b4, &data_0210ce48);
    func_0202e404(1, 1, 0, 5, b4.mUnk_00.mUnk_14);
    func_0202e38c(3);
}

void func_02039e84(void) {
    struct Unk02039e84Z *v1;

    v1 = func_0202f368();
    v1->mUnk_24 = 0;
    v1->mUnk_28 = 0;
    v1->mUnk_34 = 0;
    v1->mUnk_2c = 0;
    data_0210cc24 = &data_020b6648[(s16) data_0210cc20->mUnk_04[v1->mUnk_30]];
    func_02039cfc();
    func_02039ad4();
    v1->mUnk_00 = (s32(*)()) func_02039d00;
}

void func_02039d00(void) {
    struct Unk02039d00Z *v1;
    s32 v2;
    s32 v3;
    struct Unk0210bc6c *v4;
    u32 v5;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02038374() == 2) {
        func_02038f70();
        return;
    }
    for (v2 = 0; v2 < data_0210cc24->mUnk_00; v2++) {
        v3 = v2 + 2;
        data_0210cc3c[v3] = func_0202b024(1, &data_0210cca8, -1, 0, 8);
        func_0202bfe4(data_0210cc3c[v3], data_0210cc24->mUnk_04[v2]);
        func_0202b014(data_0210cc3c[v3], data_0210cc3c[v1->mUnk_34]->mUnk_06 + data_0210cc24->mUnk_2c[v2].mUnk_00,
                      data_0210cc3c[v1->mUnk_34]->mUnk_08 + data_0210cc24->mUnk_2c[v2].mUnk_02, 1);
        data_0210cc3c[v3]->mUnk_1a = 0;
    }
    if (data_0210cc28 != 0xe) {
        *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0xe000) | 0x8000;
        v5 = (reg_G2_WINOUT & ~0x3f00) | 0x1700;
        reg_G2_WINOUT = v5 | 0x2000;
        v5 = (reg_G2_WINOUT & ~0x3f) | 0xd;
        reg_G2_WINOUT = v5 | 0x20;
    }
    func_02038e60(data_0210cc24->mUnk_04[0]);
    v1->mUnk_2c = 0;
    v1->mUnk_00 = (s32(*)()) func_02039550;
}

s32 func_02039cfc(s32 a0) {
    return a0;
}

void func_02039ad4(void) {
    struct Unk02039ad4Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    u32 v5;

    v1 = func_0202f368();
    v3 = data_0210cc20->mUnk_0c[v1->mUnk_30] == 1 ? 0 : data_0210cc20->mUnk_10;
    for (v2 = 0; v2 < data_0210cc20->mUnk_0c[v1->mUnk_30]; v2++) {
        if (data_0210cc28 != 0xe) {
            v4 = v2 + 0xc;
            data_0210cc3c[v4] = func_0202b024(3, &data_0210ce48, data_0210cc20->mUnk_08[v1->mUnk_30] + 1, -1, 0);
            func_0202b014(data_0210cc3c[v4], 0x80 - v3 + v2 * v3 * 2, 0x5a, 1);
            func_0202bd2c(data_0210cc3c[v4]);
        }
        data_0210cc3c[v2] = func_0202b024(3, &data_0210ce48, data_0210cc20->mUnk_08[v1->mUnk_30], -1, 0);
        func_0202b014(data_0210cc3c[v2], 0x80 - v3 + v2 * v3 * 2, 0x5a, 2);
    }
    if (data_0210cc28 != 0xe) {
        *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0xe000) | 0x8000;
        v5 = (reg_G2_WINOUT & ~0x3f00) | 0x1700;
        reg_G2_WINOUT = v5 | 0x2000;
        v5 = (reg_G2_WINOUT & ~0x3f) | 0xd;
        reg_G2_WINOUT = v5 | 0x20;
        return;
    }
    for (v2 = 0; v2 < 0xa; v2++) {
        v4 = v2 + 0xe;
        data_0210cc3c[v4] = func_0202b024(3, &data_0210ce48, v2 + 6, -1, 0);
        func_0202b014(data_0210cc3c[v4], 0x80, 0x5a, 2);
    }
}

void func_02039550(void) {
    struct Unk02039550Z *v1;
    struct Unk0211399c *v2;
    struct Unk021139ac *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    struct Unk0202f35c *v8;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = func_0206e764();
    v4 = 0;
    v5 = v1->mUnk_28 % data_0210cc24->mUnk_00 + 2;
    if (func_02038374() == 2) {
        func_02038f70();
        return;
    }
    if ((v1->mUnk_24 & 0x80) == 0 && v2->mUnk_04 == 1 && data_0210cc34.mUnk_02 <= v2->mUnk_02 &&
        v2->mUnk_02 <= data_0210cc34.mUnk_06 && data_0210cc34.mUnk_00 <= v2->mUnk_00 &&
        v2->mUnk_00 <= data_0210cc34.mUnk_04) {
        v1->mUnk_24 |= 0x80;
        v1->mUnk_36 = v3->mUnk_00;
        v1->mUnk_38 = v3->mUnk_02;
    }
    if (v2->mUnk_04 != 1) {
        if ((v1->mUnk_24 & 0x80) != 0) {
            v1->mUnk_24 &= 0xff7f;
        }
        if ((v1->mUnk_24 & 4) != 0) {
            v1->mUnk_24 &= 0xfffb;
        }
        if ((v1->mUnk_24 & 8) != 0) {
            v1->mUnk_24 &= 0xfff7;
        }
    } else {
        v6 = data_0210cc24->mUnk_04[v1->mUnk_28 % data_0210cc24->mUnk_00];
        if (v6 == 0) {
            if (v2->mUnk_04 == 1 && data_0210cc34.mUnk_00 <= v2->mUnk_00 && v2->mUnk_00 <= data_0210cc34.mUnk_04) {
                if (v2->mUnk_02 < data_0210cc34.mUnk_02 + 0xa) {
                    v1->mUnk_24 |= 4;
                }
                if (v2->mUnk_02 > data_0210cc34.mUnk_06 - 0xa) {
                    v1->mUnk_24 |= 8;
                }
            } else {
                if ((v1->mUnk_24 & 4) != 0) {
                    v1->mUnk_24 &= 0xfffb;
                }
                if ((v1->mUnk_24 & 8) != 0) {
                    v1->mUnk_24 &= 0xfff7;
                }
            }
        } else if (v6 == 1 || v6 == 4) {
            if (v2->mUnk_04 == 1 && data_0210cc34.mUnk_02 <= v2->mUnk_02 && v2->mUnk_02 <= data_0210cc34.mUnk_06) {
                if (v2->mUnk_00 < data_0210cc34.mUnk_00 + 0xa) {
                    v1->mUnk_24 |= 4;
                }
                if (v2->mUnk_00 > data_0210cc34.mUnk_04 - 0xa) {
                    v1->mUnk_24 |= 8;
                }
            } else {
                if ((v1->mUnk_24 & 4) != 0) {
                    v1->mUnk_24 &= 0xfffb;
                }
                if ((v1->mUnk_24 & 8) != 0) {
                    v1->mUnk_24 &= 0xfff7;
                }
            }
        } else {
            if (v2->mUnk_04 == 1 && data_0210cc34.mUnk_00 <= v2->mUnk_00 && v2->mUnk_00 <= data_0210cc34.mUnk_04) {
                if (v2->mUnk_00 == v1->mUnk_36 && v2->mUnk_02 == v1->mUnk_38) {
                    v4 = 1;
                } else {
                    v6 = v6 == 2 ? 0 : 3;
                    v7 = FX_Atan2Idx((s16) (v2->mUnk_00 - v1->mUnk_36), (s16) (v2->mUnk_02 - v1->mUnk_38));
                    if ((v6 - 1) * 0xffff / 8 <= v7 && v7 <= (v6 + 1) * 0xffff / 8) {
                        v4 = 1;
                    } else {
                        v6 = data_0210cc24->mUnk_04[v1->mUnk_28 % data_0210cc24->mUnk_00] == 2 ? 4 : 7;
                        if ((v6 - 1) * 0xffff / 8 <= v7 && v7 <= (v6 + 1) * 0xffff / 8) {
                            v4 = 1;
                        }
                    }
                }
                v1->mUnk_36 = v2->mUnk_00;
                v1->mUnk_38 = v2->mUnk_02;
            }
            if (v4 == 0) {
                if ((v1->mUnk_24 & 4) != 0) {
                    v1->mUnk_24 &= 0xfffb;
                }
                if ((v1->mUnk_24 & 8) != 0) {
                    v1->mUnk_24 &= 0xfff7;
                }
            } else {
                if (v2->mUnk_02 < data_0210cc34.mUnk_02 + 0xa) {
                    v1->mUnk_24 |= 4;
                }
                if (v2->mUnk_02 > data_0210cc34.mUnk_06 - 0xa) {
                    v1->mUnk_24 |= 8;
                }
            }
        }
    }
    if ((v1->mUnk_24 & 4) == 0 || (v1->mUnk_24 & 8) == 0) {
        return;
    }
    func_0202ec14(data_0210cc20->mUnk_14);
    data_0210cc3c[v5]->mUnk_1a = 0x1f;
    v6 = data_0210cc24->mUnk_04[v1->mUnk_28 % data_0210cc24->mUnk_00];
    func_0202bfe4(data_0210cc3c[v5], v6 != 4 ? v6 + 5 : 6);
    v1->mUnk_28++;
    v1->mUnk_24 &= 0xfffb;
    v1->mUnk_24 &= 0xfff7;
    v1->mUnk_24 &= 0xff7f;
    v1->mUnk_2c = 0;
    if (v1->mUnk_28 % data_0210cc24->mUnk_00 == 0) {
        v1->mUnk_00 = (s32(*)()) func_02039334;
        return;
    }
    if (data_0210cc28 != 0xe) {
        v8 = func_0202f564((s32(*)()) func_02039430, 0x15);
        v8->mUnk_1c = &v1->mUnk_28;
        v8->mUnk_20 = (struct Unk0206c5e8W *) v1->mUnk_28;
        v8->mUnk_24 = 0;
    } else {
        func_0202bfe4(data_0210cc3c[v1->mUnk_28 + 0xd], v1->mUnk_28 - 1);
    }
    func_02038e60(data_0210cc24->mUnk_04[v1->mUnk_28 % data_0210cc24->mUnk_00]);
}

void func_02039430(void) {
    struct Unk02039430Z *v1;
    s16 v6;
    s16 v7;
    s32 v3;
    s32 v9;

    v1 = func_0202f368();
    v3 = (v1->mUnk_20 - 1) % data_0210cc24->mUnk_00 + 2;
    if (*v1->mUnk_1c % data_0210cc24->mUnk_00 == 0) {
        v1->mUnk_10 = 1;
        return;
    }
    if (v1->mUnk_24 < 0x14) {
        v1->mUnk_24++;
        if (v1->mUnk_24 != 0x14) {
            return;
        }
        v6 = data_0210cc3c[v3]->mUnk_06;
        v7 = data_0210cc3c[v3]->mUnk_08;
        func_0202b1a0((struct Unk0206dd7c **) (&data_0210cc3c[v3]));
        data_0210cc3c[v3] = func_0202b024(3, &data_0210ce48, 0, -1, 0);
        v9 = data_0210cc24->mUnk_04[(v1->mUnk_20 - 1) % data_0210cc24->mUnk_00];
        if (v9 == 4) {
            v9 = 1;
        }
        func_0202c03c(data_0210cc3c[v3], v9);
        func_0202b014(data_0210cc3c[v3], v6, v7, 1);
        return;
    }
    v1->mUnk_10 = 1;
}

void func_02039334(void) {
    s32 v2;
    struct Unk02039284Z *v1;
    s32 v4;
    s32 v6;
    s32 v3;
    s32 v5;

    v1 = func_0202f368();
    if (data_0210cc28 != 0xe) {
        *(volatile s32 *) 0x4000000 = *(volatile s32 *) 0x4000000 & ~0xe000;
        v2 = data_0210cc24->mUnk_00;
        v3 = (v1->mUnk_28 - 1) / v2;
        v4 = 0;
        if (v2 - 1 > 0) {
            do {
                v5 = v4 + 2;
                if (data_0210cc3c[v5]) {
                    func_0202b1a0((struct Unk0206dd7c **) (&data_0210cc3c[v5]));
                }
                v4++;
            } while (v4 < data_0210cc24->mUnk_00 - 1);
        }
        func_0202bfe4(data_0210cc3c[v3], v1->mUnk_30);
        func_0202b1a0((struct Unk0206dd7c **) (&data_0210cc3c[v3 + 0xc]));
    } else {
        v6 = v1->mUnk_28;
        func_0202bfe4(data_0210cc3c[v6 + 0xd], v6 - 1);
    }
    v1->mUnk_2c = 0;
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_02039284;
}
