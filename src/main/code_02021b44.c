#include "main/code_02021b44.h"
#include "code_020015b0.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201f1a4.h"
#include "main/code_02021928.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

// non-matching: size: 12 bytes smaller (0x788 vs 0x794); 81 words differ (first +0x20)
void func_02021b44(void) {
    struct Unk021139ac *v1;
    struct Unk020d3328 *v2;
    struct Unk02021928Z *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    struct Unk0210bc6c *v10;
    struct Unk0210bc6c *v11;
    struct Unk0210bc6c *v12;
    struct Unk0210bc6c *v13;
    struct Unk0210bc6c *v14;
    struct Unk0210bc6c *v15;
    struct Unk0210bc6c *v16;
    struct Unk0210bc6c *v17;
    struct Unk0210bc6c *v18;
    struct Unk0210bc6c *v19;
    s32 v20;

    v1 = func_0206e764();
    v2 = func_020197fc();
    v3 = func_0202f368();
    v4 = v3->mUnk_20;
    if (v4 <= 4) {
        switch (v4) {
            case 0:
                v5 = v3->mUnk_1c;
                if (v5 == 0) {
                    func_02038384(0);
                    v3->mUnk_14 = (s32(*)()) func_02021ae8;
                    func_0202ed64();
                } else if (v5 == 0x1b) {
                    func_0202ebc4(-1);
                } else if (v5 == 0x1c) {
                    func_0202ec14(0x11);
                }
                v3->mUnk_1c++;
                if (v3->mUnk_1c <= 0x1e) {
                    return;
                }
                func_0202edb0(8);
                func_0202eb60(v3->mUnk_34);
                func_0202eb48(1);
                v3->mUnk_1c = 0;
                v3->mUnk_20 = -1;
                func_0202bab0(4, 1);
                break;
            case -1:
                v3->mUnk_24 = 0xf - v3->mUnk_1c;
                v3->mUnk_28 = v3->mUnk_1c;
                func_0202adb8(&v3->mUnk_24, 0, 0xf);
                func_0202adb8(&v3->mUnk_28, 0, 0xf);
                G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0, 0xe, v3->mUnk_24, v3->mUnk_28);
                v3->mUnk_1c += 2;
                if (v3->mUnk_24 != 0) {
                    return;
                }
                if (v3->mUnk_28 != 0xf) {
                    return;
                }
                func_0202bb04(1);
                func_02037b8c();
                v3->mUnk_1c = 0;
                v3->mUnk_20 = 1;
                break;
            case 1:
                func_020219f4();
                func_02021928(v3);
                v3->mUnk_20++;
                if (v2->mUnk_16 == 4) {
                    if (v2->mUnk_30.mUnk_04 != 0) {
                        if (v2->mUnk_36 != 0) {
                            func_0201f4a0(0x16);
                            func_0201f4ec(0x16, func_0202df58(2));
                        } else {
                            func_0201f4a0(v2->mUnk_40[v2->mUnk_38].mUnk_00 + 0x13);
                            func_0201f4ec(v2->mUnk_40[v2->mUnk_38].mUnk_00 + 0x13, func_0202df58(2));
                        }
                    } else {
                        func_0201f4a0(0x12);
                        func_0201f4ec(0x12, func_0202df58(2));
                    }
                } else {
                    func_0201f4a0(v2->mUnk_40[v2->mUnk_38].mUnk_00 + 0xf);
                    func_0201f4ec(v2->mUnk_40[v2->mUnk_38].mUnk_00 + 0xf, func_0202df58(2));
                }
                func_0202ec14(0x14 - v2->mUnk_40[v2->mUnk_38].mUnk_00);
                break;
            case 2:
                if (func_0202bdcc(v3->mUnk_3c) < 0xa) {
                    if (v2->mUnk_16 != 4) {
                        return;
                    }
                    if (v2->mUnk_30.mUnk_04 != 0) {
                        return;
                    }
                }
                v3->mUnk_44 = func_0202b024(4, &data_020d44a8, -1, 2, 0);
                func_0202b014(v3->mUnk_44, 0x80, 0x60, 1);
                if (v2->mUnk_16 == 4) {
                    if (v2->mUnk_30.mUnk_04 == 0) {
                        v6 = 1;
                        v3->mUnk_48 = func_0202b024(4, &data_020d44a8, v2->mUnk_40[v2->mUnk_38].mUnk_00 != 0);
                    } else {
                        v7 = v2->mUnk_40[v2->mUnk_38].mUnk_00;
                        switch (v7) {
                            default:
                                if (v7 == 2) {
                                    v8 = 6;
                                }
                                break;
                            case 0:
                                v8 = *(s32 *) (func_0201955c(
                                         func_020194f4(*(s32 *) ((u8 *) v2 + (v2->mUnk_38 << 3) + 0x3c)))) == 0
                                         ? 3
                                         : 4;
                                break;
                            case 1:
                                v8 = v2->mUnk_36 != 0 ? 1 : 5;
                                break;
                        }
                        v3->mUnk_48 = func_0202b024(4, &data_020d44a8, v8, -1, 1);
                    }
                } else {
                    v3->mUnk_48 = func_0202b024(4, &data_020d44a8, v2->mUnk_40[v2->mUnk_38].mUnk_00, -1, 1);
                }
                func_0202b014(v3->mUnk_48, 0x80, 0x60, 1);
                v3->mUnk_48->mUnk_0e = 0;
                v3->mUnk_20 = 3;
                *(volatile s32 *) 0x4001000 = (*(volatile s32 *) 0x4001000 & ~0x1f00) |
                                              ((u32) (*(volatile s32 *) 0x4001000 & 0x1f00) >> 8 & ~4) << 8;
                reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 2;
                v3->mUnk_38 = func_0202b024(4, data_020d4510, -1, 0, 0);
                func_0202b014(v3->mUnk_38, 0x80, 0x60, 0);
                break;
            case 3:
                v3->mUnk_1c++;
                v9 = v3->mUnk_1c;
                if (v9 <= 9) {
                    v13 = v3->mUnk_48;
                    v13->mUnk_0e += 0x200;
                } else if (v9 <= 0xb) {
                    v10 = v3->mUnk_48;
                    v10->mUnk_0e -= 0x100;
                } else {
                    v3->mUnk_48->mUnk_0e = 0x1000;
                    v11 = v3->mUnk_48;
                    v11->mUnk_0c = v11->mUnk_0e;
                    v3->mUnk_1c = 0;
                    v3->mUnk_20 = 0x63;
                    v12 = v3->mUnk_40;
                    func_0202bfe4(v12, v12->mUnk_18 + 3);
                    func_0202eb48(0);
                }
                if (func_0202bdf4(v3->mUnk_38) == 0) {
                    return;
                }
                func_0202bfe4(v3->mUnk_38, 1);
                break;
            case 4:
                v3->mUnk_1c++;
                if (v3->mUnk_1c >= 9) {
                    v3->mUnk_1c = 0;
                    v3->mUnk_20 = 0x63;
                }
                if (func_0202bdf4(v3->mUnk_38) == 0) {
                    return;
                }
                func_0202bfe4(v3->mUnk_38, 1);
                break;
        }
    } else {
        if (v4 != 0x63) {
            return;
        }
        v3->mUnk_34 += 4;
        func_0202adb8(&v3->mUnk_34, 0, 0x7f);
        func_0202eb60(v3->mUnk_34);
        if (v3->mUnk_1c == 8) {
            switch (v2->mUnk_40[v2->mUnk_38].mUnk_00) {
                case 0:
                    func_0202ed98(0x100);
                    break;
                case 1:
                    func_0202ed98(0xc0);
                    break;
                case 2:
                    func_0202ed98(0x80);
                    break;
            }
        }
        if (v3->mUnk_2c != 0) {
            v14 = v3->mUnk_48;
            v14->mUnk_08 = v14->mUnk_08 - 1;
            v15 = v3->mUnk_48;
            v15->mUnk_0e -= 0x40;
            v16 = v3->mUnk_48;
            if ((u32) v16->mUnk_0c < 0xf40 || (u32) v16->mUnk_0e < 0xf40) {
                v3->mUnk_2c = v3->mUnk_2c == 0;
                v3->mUnk_30++;
            }
        } else {
            v17 = v3->mUnk_48;
            v17->mUnk_08 = v17->mUnk_08 + 1;
            v18 = v3->mUnk_48;
            v18->mUnk_0e += 0x40;
            v19 = v3->mUnk_48;
            if ((u32) v19->mUnk_0c > 0x10c0 || (u32) v19->mUnk_0e > 0x10c0) {
                v3->mUnk_2c = v3->mUnk_2c == 0;
                v3->mUnk_30++;
            }
        }
        if (func_0202bdf4(v3->mUnk_38) != 0) {
            func_0202bfe4(v3->mUnk_38, 1);
        }
        v3->mUnk_1c++;
        if (v3->mUnk_1c >= 0x12c) {
            v2->mUnk_1a = 3;
        }
        if (v1->mUnk_04 == 1 && v3->mUnk_1c >= 0x3c) {
            v2->mUnk_1a = 3;
        }
        if (v2->mUnk_1a != 3) {
            return;
        }
        func_0202eb60(0x7f);
        v20 = v2->mUnk_16;
        if (v20 != 1 && v20 != 3) {
            func_0202ed64();
        } else if (v2->mUnk_38 != v2->mUnk_3a - 1) {
            func_0202ed64();
        }
        func_0202ec14(2);
        v3->mUnk_20 = 0xc7;
    }
}
