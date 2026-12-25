#include "main/code_0206e6a4.h"
#include "code_02006440.h"
#include "code_0200a46c.h"
#include "code_0200a600.h"
#include "code_0200a714.h"
#include "code_0200a85c.h"
#include "code_0200a908.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"
#include "main/code_020552c0.h"
#include "main/code_0206c3d4.h"
#include "touch_panel_calibration_and_sampling.h"

void func_0206ef28(void) {
    struct Unk0206ef28Z *v1;
    struct Unk020d3328 *v2;
    s32 v3;
    s32 v4;
    s32 v5;

    v1 = func_0202f368();
    v2 = func_020197fc();
    if (func_0206cb6c() == 0) {
        return;
    }
    if (v1->mUnk_4c == 0xa) {
        if (v2->mUnk_16 == 4) {
            v2->mUnk_30.mUnk_02 = v2->mUnk_30.mUnk_00;
            if (v1->mUnk_48 == data_02113a20->mUnk_1c) {
                if (v2->mUnk_30.mUnk_00 == v2->mUnk_30.mUnk_01 - 1) {
                    v2->mUnk_30.mUnk_04 = 2;
                }
                func_02019818(0);
            } else {
                v2->mUnk_30.mUnk_04 = 1;
                func_02019818(2);
            }
        } else {
            v3 = v1->mUnk_48;
            v4 = data_02113a20->mUnk_1c;
            if (v3 == v4) {
                func_02019818(0);
            } else {
                v5 = v4 << 3;
                if (v3 >= v5 / 0xa) {
                    func_02019818(1);
                } else {
                    func_02019818(2);
                }
            }
        }
    }
    v1->mUnk_4c = v1->mUnk_4c + 1;
    if (func_02019808() == 3) {
        data_02113a18 = (s32(*)()) func_02019c34;
        v1->mUnk_10 = 1;
    }
}

// non-matching: order: 28 words differ (first +0x44)
void func_0206ed6c(void) {
    struct Unk0206ed6cZ *v1;
    s32 v2;
    s32 v3;
    struct Unk020553c0Y *v4;
    struct Unk020bf1b4 *v5;
    struct Unk020bf1b4 *v6;
    struct Unk020bf1b4 *v7;
    s32 v8;

    v1 = func_0202f368();
    v1->mUnk_48 = v1->mUnk_48 + 1;
    v2 = data_02113a1c;
    if (v2 == 3) {
        v3 = v1->mUnk_48 - 1;
        func_0202ec14(0x45);
    } else if (v2 != 4 && v2 != 1) {
        if (v2 == 5) {
            v3 = v1->mUnk_48 <= 5 ? v1->mUnk_48 - 1 : 0xa - v1->mUnk_48;
            func_0202ec14(0x44);
        } else if ((u32) (v2 - 7) <= 1) {
            v3 = v1->mUnk_48 <= 3 ? v1->mUnk_48 - 1 : 3;
            func_0202ec14(0x44);
        } else {
            v3 = v1->mUnk_48 != 1;
            func_0202ec14(0x44);
        }
    } else {
        v3 = v1->mUnk_48 - 1;
        func_0202ec14(0x44);
    }
    v4 = func_0202b024(1, &data_02113a8c, 0, v3, 0);
    v5 = data_02113a20;
    v4->mUnk_06 = (v5->mUnk_06 >> 1) + 0x68 - v5->mUnk_14 * (v1->mUnk_48 - 1);
    v4->mUnk_08 = data_02113a20->mUnk_1e + 0x54;
    v4->mUnk_0a = 0x3e - v1->mUnk_48;
    v6 = data_02113a20;
    func_0202b464(v1->mUnk_1c, v6->mUnk_02, v6->mUnk_04, (u16) (v6->mUnk_06 - v6->mUnk_14 * v1->mUnk_48), v6->mUnk_08);
    v7 = data_02113a20;
    v8 = v7->mUnk_0e;
    if (v8 == 0) {
        return;
    }
    func_0202b464(v1->mUnk_20, v7->mUnk_0a, v7->mUnk_0c, (u16) (v8 - v7->mUnk_14 * v1->mUnk_48), v7->mUnk_10);
}

// non-matching: size: 4 bytes smaller (0x60 vs 0x64); 10 words differ (first +0x34)
void func_0206ed08(s32 a0, s32 a1, s32 a2) {
    if (data_02113a08[a0]) {
        return;
    }
    data_02113a08[a0] = func_0202e6ac(a1 * 0x14, 0, 0x10);
    data_02113a08[a0]->mUnk_08 = 0;
    data_02113a08[a0]->mUnk_0c = a2;
    data_021139f8[a0] = a1;
}

void func_0206ecd8(s32 a0) {
    struct Unk02113a08B *v1;

    v1 = ((struct Unk02113a08B **) data_02113a08)[a0];
    if (!v1) {
        return;
    }
    func_0202e680(v1);
    ((struct Unk02113a08B **) data_02113a08)[a0] = 0;
}

void func_0206ecb8(void) {
    s32 v1;

    for (v1 = 0; v1 < 4; v1++) {
        func_0206ecd8(v1);
    }
}

// non-matching: regs: 12 words differ (first +0x8)
struct Unk0206eb90 *func_0206eb90(s32 a0) {
    s32 v1;
    struct Unk02113a08B *v2;
    s32 v3;
    struct Unk0206eb90B *v4;

    v1 = data_021139f8[a0];
    v2 = ((struct Unk02113a08B **) data_02113a08)[a0];
    v3 = 1;
    if (v1 > 1) {
        v4 = &v2->mUnk_14;
        do {
            if (v4->mUnk_00 == 0) {
                return &v2->mUnk_00[v3];
            }
            v3++;
            v4++;
        } while (v3 < v1);
    }
    func_02006440();
    return 0;
}

void func_0206eaec(struct Unk0206eaec *a0) {
    struct Unk0206eaecB *v1;
    struct Unk0206eaecB *v2;
    struct Unk0206eaec *v3;
    struct Unk0206eaecB *v4;

    a0->mUnk_10 = 0;
    v1 = a0->mUnk_04;
    if (v1 && v1->mUnk_10 == 0) {
        v1->mUnk_00 = 0;
        a0->mUnk_0c = a0->mUnk_0c + a0->mUnk_04->mUnk_0c;
        a0->mUnk_10 = 0;
        a0->mUnk_04 = a0->mUnk_04->mUnk_04;
        v2 = a0->mUnk_04;
        if (v2) {
            v2->mUnk_00 = a0;
        }
    }
    v3 = a0->mUnk_00;
    if (!v3) {
        return;
    }
    if (v3->mUnk_10 != 0) {
        return;
    }
    v3->mUnk_0c = v3->mUnk_0c + a0->mUnk_0c;
    a0->mUnk_00->mUnk_04 = a0->mUnk_04;
    v4 = a0->mUnk_04;
    if (v4) {
        v4->mUnk_00 = a0->mUnk_00;
    }
    a0->mUnk_00 = 0;
}

s32 func_0206eac4(s32 a0) {
    data_021139dc.mUnk_00 = a0;
    data_021139dc.mUnk_04 = 0x5d588b65;
    data_021139dc.mUnk_08 = 0x269ec3;
    return a0;
}

struct Unk021139dc *func_0206eab8(void) {
    return &data_021139dc;
}

// non-matching: regs, order: 13 words differ (first +0x8)
void func_0206ea34(s32 a0, struct Unk020d34c4 *a1) {
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;

    v1 = &b0;
    v1->mUnk_00 = data_02084a9c.mUnk_00;
    if ((a0 & 1) != 0) {
        b0.mUnk_00.mUnk_00 = 1;
        func_0202e0b8(v1, a1);
    } else if ((a0 & 2) != 0) {
        b0.mUnk_00.mUnk_00 = 2;
        func_0202e0b8(v1, a1);
    }
    func_0202e38c(a0);
}

// non-matching: regs, order: 22 words differ (first +0xc)
void *func_0206e94c(s32 a0, s32 a1) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;

    v1 = a0;
    v2 = 0;
    v3 = 0x2710;
    func_020537c4(data_021139e8, v2, 0x10);
    while (TRUE) {
        v4 = v1 / v3;
        if (v4 == 0) {
            if (v3 != 1 && a1 != 1 && v2 != 1) {
                if (a1 == 2) {
                    func_020537b8(data_021139e8, data_020befd4.mUnk_28);
                }
            } else {
                func_020537b8(data_021139e8, data_020befd4.mUnk_00[0]);
            }
        } else {
            func_020537b8(data_021139e8, data_020befd4.mUnk_00[v4]);
            v2 = 1;
        }
        v1 = v1 % v3;
        if (v3 != 1) {
            v5 = v3;
            v3 = v5 / 0xa;
            continue;
        }
        break;
    }
    return data_021139e8;
}

u8 *func_0206e908(void) {
    u8 b0[12];

    TP_Init();
    if (TP_GetUserInfo((TPCalibrateParam *) b0) == 0) {
        func_02006440();
    } else {
        TP_SetCalibrateParam((TPCalibrateParam *) b0);
    }
    data_02113994 = 0;
    return &data_02113994;
}

u8 *func_0206e8b4(void) {
    TP_RequestAutoSamplingStartAsync(0, 4, (TPData *) data_021139b4, 5);
    TP_WaitBusy(2);
    if (TP_CheckError(2) != 0) {
        func_02006440();
    }
    data_02113994 = 1;
    return &data_02113994;
}

// non-matching: regs: 13 words differ (first +0xd4)
void func_0206e77c(void) {
    s32 v1;
    s32 v2;
    struct Unk0206e77cZ b0;

    data_0211399c.mUnk_08 = data_0211399c.mUnk_00;
    data_0211399c.mUnk_0a = data_0211399c.mUnk_02;
    data_0211399c.mUnk_0c = data_0211399c.mUnk_04;
    data_0211399c.mUnk_0e = data_0211399c.mUnk_06;
    if (data_02113994 == 0) {
        data_0211399c.mUnk_06 = 0;
        data_0211399c.mUnk_04 = data_0211399c.mUnk_06;
        data_0211399c.mUnk_02 = data_0211399c.mUnk_04;
        data_0211399c.mUnk_00 = data_0211399c.mUnk_02;
        return;
    }
    func_0200a46c(&b0);
    v1 = b0.mUnk_04;
    if (v1 == 0) {
        data_0211399c.mUnk_06 = 0;
        data_0211399c.mUnk_04 = data_0211399c.mUnk_06;
        data_0211399c.mUnk_02 = data_0211399c.mUnk_04;
        data_0211399c.mUnk_00 = data_0211399c.mUnk_02;
    } else {
        v2 = b0.mUnk_06;
        if (v2 != 0) {
            data_0211399c.mUnk_06 = 0;
            data_0211399c.mUnk_04 = data_0211399c.mUnk_06;
            data_0211399c.mUnk_02 = data_0211399c.mUnk_04;
            data_0211399c.mUnk_00 = data_0211399c.mUnk_02;
        } else {
            data_0211399c.mUnk_00 = b0.mUnk_00;
            data_0211399c.mUnk_04 = v1;
            data_0211399c.mUnk_02 = b0.mUnk_02;
            data_0211399c.mUnk_06 = v2;
        }
    }
    data_0211399c.mUnk_14 = data_0211399c.mUnk_04;
    data_0211399c.mUnk_10 = data_0211399c.mUnk_00;
    data_0211399c.mUnk_12 = data_0211399c.mUnk_02;
    data_0211399c.mUnk_16 = data_0211399c.mUnk_06;
    if (data_0211399c.mUnk_0c == 1) {
        data_0211399c.mUnk_14 = 0;
    }
    func_0206e6a4();
}

struct Unk0211399c *func_0206e770(void) {
    return &data_0211399c;
}

struct Unk021139ac *func_0206e764(void) {
    return &data_021139ac;
}

// non-matching: size: 8 bytes smaller (0xb8 vs 0xc0); 6 words differ (first +0x50)
void func_0206e6a4(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;

    v1 = data_0211399c.mUnk_04;
    data_02113998 = 0;
    if (v1 == 0) {
        return;
    }
    if (data_0211399c.mUnk_0c == 0) {
        return;
    }
    if (data_0211399c.mUnk_06 != 0) {
        return;
    }
    if (data_0211399c.mUnk_0e != 0) {
        return;
    }
    v2 = data_0211399c.mUnk_08;
    v3 = data_0211399c.mUnk_00;
    if (v3 > v2 + 1) {
        data_02113998 = data_02113998 | 8;
    } else if (v3 < v2 - 1) {
        data_02113998 = data_02113998 | 4;
    }
    v4 = data_0211399c.mUnk_0a;
    v5 = data_0211399c.mUnk_02;
    if (v5 > v4 + 1) {
        data_02113998 = data_02113998 | 2;
        return;
    }
    if (v5 < v4 - 1) {
        data_02113998 = data_02113998 | 1;
    }
}
