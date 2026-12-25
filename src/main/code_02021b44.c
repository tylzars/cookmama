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

// non-matching: size: 8 bytes smaller (0x78c vs 0x794); 204 words differ (first +0xc)
void func_02021b44(void) {
    struct Unk021139ac *v1;
    struct Unk020d3328 *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    struct Unk0210bc6c *v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    s32 v17;
    s32 v18;
    s32 v19;
    s32 v20;

    v1 = func_0206e764();
    v2 = func_020197fc();
    v3 = (s32) func_0202f368();
    v4 = *(s32 *) ((u8 *) v3 + 0x20);
    if (v4 <= 4) {
        switch (v4) {
            case 0:
                v5 = *(s32 *) ((u8 *) v3 + 0x1c);
                if (v5 == 0) {
                    func_02038384(0);
                    *(s32 *) ((u8 *) v3 + 0x14) = (s32) func_02021ae8;
                    func_0202ed64();
                } else if (v5 == 0x1b) {
                    func_0202ebc4(-1);
                } else if (v5 == 0x1c) {
                    func_0202ec14(0x11);
                }
                (*(s32 *) ((u8 *) v3 + 0x1c))++;
                if (*(s32 *) ((u8 *) v3 + 0x1c) <= 0x1e) {
                    return;
                }
                func_0202edb0(8);
                func_0202eb60(*(s32 *) ((u8 *) v3 + 0x34));
                func_0202eb48(1);
                *(s32 *) ((u8 *) v3 + 0x1c) = 0;
                *(s32 *) ((u8 *) v3 + 0x20) = -1;
                func_0202bab0(4, 1);
                break;
            case -1:
                *(s32 *) ((u8 *) v3 + 0x24) = 0xf - *(s32 *) ((u8 *) v3 + 0x1c);
                *(s32 *) ((u8 *) v3 + 0x28) = *(s32 *) ((u8 *) v3 + 0x1c);
                func_0202adb8((s32 *) (v3 + 0x24), 0, 0xf);
                func_0202adb8((s32 *) (v3 + 0x28), 0, 0xf);
                G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0, 0xe, *(s32 *) ((u8 *) v3 + 0x24),
                                   *(s32 *) ((u8 *) v3 + 0x28));
                *(s32 *) ((u8 *) v3 + 0x1c) += 2;
                if (*(s32 *) ((u8 *) v3 + 0x24) != 0) {
                    return;
                }
                if (*(s32 *) ((u8 *) v3 + 0x28) != 0xf) {
                    return;
                }
                func_0202bb04(1);
                func_02037b8c();
                *(s32 *) ((u8 *) v3 + 0x1c) = 0;
                *(s32 *) ((u8 *) v3 + 0x20) = 1;
                break;
            case 1:
                func_020219f4();
                func_02021928((struct Unk02021928Z *) v3);
                (*(s32 *) ((u8 *) v3 + 0x20))++;
                if (*(s16 *) ((u8 *) v2 + 0x16) == 4) {
                    if (*(u16 *) ((u8 *) v2 + 0x34) != 0) {
                        if (*(u16 *) ((u8 *) v2 + 0x36) != 0) {
                            func_0201f4a0(0x16);
                            func_0201f4ec(0x16, func_0202df58(2));
                        } else {
                            func_0201f4a0(*(s32 *) ((u8 *) v2 + (*(s16 *) ((u8 *) v2 + 0x38) << 3) + 0x40) + 0x13);
                            func_0201f4ec(*(s32 *) ((u8 *) v2 + (*(s16 *) ((u8 *) v2 + 0x38) << 3) + 0x40) + 0x13,
                                          func_0202df58(2));
                        }
                    } else {
                        func_0201f4a0(0x12);
                        func_0201f4ec(0x12, func_0202df58(2));
                    }
                } else {
                    func_0201f4a0(*(s32 *) ((u8 *) v2 + (*(s16 *) ((u8 *) v2 + 0x38) << 3) + 0x40) + 0xf);
                    func_0201f4ec(*(s32 *) ((u8 *) v2 + (*(s16 *) ((u8 *) v2 + 0x38) << 3) + 0x40) + 0xf,
                                  func_0202df58(2));
                }
                func_0202ec14(0x14 - *(s32 *) ((u8 *) v2 + (*(s16 *) ((u8 *) v2 + 0x38) << 3) + 0x40));
                break;
            case 2:
                if (func_0202bdcc((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v3 + 0x3c))) < 0xa) {
                    if (*(s16 *) ((u8 *) v2 + 0x16) != 4) {
                        return;
                    }
                    if (*(u16 *) ((u8 *) v2 + 0x34) != 0) {
                        return;
                    }
                }
                *(s32 *) ((u8 *) v3 + 0x44) = (s32) func_0202b024(4, (void *) ((s32) &data_020d44a8), -1, 2, 0);
                func_0202b014((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v3 + 0x44)), 0x80, 0x60, 1);
                if (*(s16 *) ((u8 *) v2 + 0x16) == 4) {
                    if (*(u16 *) ((u8 *) v2 + 0x34) == 0) {
                        v6 = 1;
                        *(s32 *) ((u8 *) v3 + 0x48) =
                            (s32) func_0202b024(4, (void *) ((s32) &data_020d44a8),
                                                *(s32 *) ((u8 *) v2 + (*(s16 *) ((u8 *) v2 + 0x38) << 3) + 0x40) != 0);
                    } else {
                        v7 = *(s32 *) ((u8 *) v2 + (*(s16 *) ((u8 *) v2 + 0x38) << 3) + 0x40);
                        switch (v7) {
                            default:
                                if (v7 == 2) {
                                    v8 = 6;
                                }
                                break;
                            case 0:
                                v8 = *(s32 *) ((u8 *) func_0201955c(func_020194f4(
                                         *(s32 *) ((u8 *) v2 + (*(s16 *) ((u8 *) v2 + 0x38) << 3) + 0x3c)))) == 0
                                         ? 3
                                         : 4;
                                break;
                            case 1:
                                v8 = *(u16 *) ((u8 *) v2 + 0x36) != 0 ? 1 : 5;
                                break;
                        }
                        *(s32 *) ((u8 *) v3 + 0x48) =
                            (s32) func_0202b024(4, (void *) ((s32) &data_020d44a8), v8, -1, 1);
                    }
                } else {
                    *(s32 *) ((u8 *) v3 + 0x48) =
                        (s32) func_0202b024(4, (void *) ((s32) &data_020d44a8),
                                            *(s32 *) ((u8 *) v2 + (*(s16 *) ((u8 *) v2 + 0x38) << 3) + 0x40), -1, 1);
                }
                func_0202b014((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v3 + 0x48)), 0x80, 0x60, 1);
                *(u16 *) ((u8 *) *(s32 *) ((u8 *) v3 + 0x48) + 0xe) = 0;
                *(s32 *) ((u8 *) v3 + 0x20) = 3;
                *(volatile s32 *) 0x4001000 = (*(volatile s32 *) 0x4001000 & ~0x1f00) |
                                              ((u32) (*(volatile s32 *) 0x4001000 & 0x1f00) >> 8 & ~4) << 8;
                reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 2;
                *(s32 *) ((u8 *) v3 + 0x38) = (s32) func_0202b024(4, (void *) ((s32) data_020d4510), -1, 0, 0);
                func_0202b014((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v3 + 0x38)), 0x80, 0x60, 0);
                break;
            case 3:
                (*(s32 *) ((u8 *) v3 + 0x1c))++;
                v9 = *(s32 *) ((u8 *) v3 + 0x1c);
                if (v9 <= 9) {
                    v13 = *(s32 *) ((u8 *) v3 + 0x48);
                    *(u16 *) ((u8 *) v13 + 0xe) += 0x200;
                } else if (v9 <= 0xb) {
                    v10 = *(s32 *) ((u8 *) v3 + 0x48);
                    *(u16 *) ((u8 *) v10 + 0xe) -= 0x100;
                } else {
                    *(u16 *) ((u8 *) *(s32 *) ((u8 *) v3 + 0x48) + 0xe) = 0x1000;
                    v11 = *(s32 *) ((u8 *) v3 + 0x48);
                    *(u16 *) ((u8 *) v11 + 0xc) = *(u16 *) ((u8 *) v11 + 0xe);
                    *(s32 *) ((u8 *) v3 + 0x1c) = 0;
                    *(s32 *) ((u8 *) v3 + 0x20) = 0x63;
                    v12 = (struct Unk0210bc6c *) (*(s32 *) ((u8 *) v3 + 0x40));
                    func_0202bfe4(v12, *(u16 *) ((u8 *) v12 + 0x18) + 3);
                    func_0202eb48(0);
                }
                if (func_0202bdf4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v3 + 0x38))) == 0) {
                    return;
                }
                func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v3 + 0x38)), 1);
                break;
            case 4:
                (*(s32 *) ((u8 *) v3 + 0x1c))++;
                if (*(s32 *) ((u8 *) v3 + 0x1c) >= 9) {
                    *(s32 *) ((u8 *) v3 + 0x1c) = 0;
                    *(s32 *) ((u8 *) v3 + 0x20) = 0x63;
                }
                if (func_0202bdf4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v3 + 0x38))) == 0) {
                    return;
                }
                func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v3 + 0x38)), 1);
                break;
        }
    } else {
        if (v4 != 0x63) {
            return;
        }
        *(s32 *) ((u8 *) v3 + 0x34) += 4;
        func_0202adb8((s32 *) (v3 + 0x34), 0, 0x7f);
        func_0202eb60(*(s32 *) ((u8 *) v3 + 0x34));
        if (*(s32 *) ((u8 *) v3 + 0x1c) == 8) {
            switch (*(s32 *) ((u8 *) v2 + (*(s16 *) ((u8 *) v2 + 0x38) << 3) + 0x40)) {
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
        if (*(s32 *) ((u8 *) v3 + 0x2c) != 0) {
            v14 = *(s32 *) ((u8 *) v3 + 0x48);
            *(u16 *) ((u8 *) v14 + 8) = *(s16 *) ((u8 *) v14 + 8) - 1;
            v15 = *(s32 *) ((u8 *) v3 + 0x48);
            *(u16 *) ((u8 *) v15 + 0xe) -= 0x40;
            v16 = *(s32 *) ((u8 *) v3 + 0x48);
            if ((u32) * (u16 *) ((u8 *) v16 + 0xc) < 0xf40 || (u32) * (u16 *) ((u8 *) v16 + 0xe) < 0xf40) {
                *(s32 *) ((u8 *) v3 + 0x2c) = *(s32 *) ((u8 *) v3 + 0x2c) == 0;
                (*(s32 *) ((u8 *) v3 + 0x30))++;
            }
        } else {
            v17 = *(s32 *) ((u8 *) v3 + 0x48);
            *(u16 *) ((u8 *) v17 + 8) = *(s16 *) ((u8 *) v17 + 8) + 1;
            v18 = *(s32 *) ((u8 *) v3 + 0x48);
            *(u16 *) ((u8 *) v18 + 0xe) += 0x40;
            v19 = *(s32 *) ((u8 *) v3 + 0x48);
            if ((u32) * (u16 *) ((u8 *) v19 + 0xc) > 0x10c0 || (u32) * (u16 *) ((u8 *) v19 + 0xe) > 0x10c0) {
                *(s32 *) ((u8 *) v3 + 0x2c) = *(s32 *) ((u8 *) v3 + 0x2c) == 0;
                (*(s32 *) ((u8 *) v3 + 0x30))++;
            }
        }
        if (func_0202bdf4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v3 + 0x38))) != 0) {
            func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v3 + 0x38)), 1);
        }
        (*(s32 *) ((u8 *) v3 + 0x1c))++;
        if (*(s32 *) ((u8 *) v3 + 0x1c) >= 0x12c) {
            *(u16 *) ((u8 *) v2 + 0x1a) = 3;
        }
        if (*(u16 *) ((u8 *) v1 + 4) == 1 && *(s32 *) ((u8 *) v3 + 0x1c) >= 0x3c) {
            *(u16 *) ((u8 *) v2 + 0x1a) = 3;
        }
        if (*(s16 *) ((u8 *) v2 + 0x1a) != 3) {
            return;
        }
        func_0202eb60(0x7f);
        v20 = *(s16 *) ((u8 *) v2 + 0x16);
        if (v20 != 1 && v20 != 3) {
            func_0202ed64();
        } else if (*(s16 *) ((u8 *) v2 + 0x38) != *(s16 *) ((u8 *) v2 + 0x3a) - 1) {
            func_0202ed64();
        }
        func_0202ec14(2);
        *(s32 *) ((u8 *) v3 + 0x20) = 0xc7;
    }
}
