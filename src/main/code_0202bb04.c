#include "main/code_0202bb04.h"
#include "animation_data_unpack.h"
#include "cell_data_unpack.h"
#include "code_02000f2c.h"
#include "code_020012c0.h"
#include "code_020015b0.h"
#include "code_020023b4.h"
#include "code_0200c800.h"
#include "code_02077104.h"
#include "code_0207755c.h"
#include "code_020775bc.h"
#include "code_02078964.h"
#include "code_020789d0.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202c648.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"
#include "main/code_0206e6a4.h"
#include "os_reset.h"
#include "sprite_animation_control.h"
#include "registers.h"

s32 func_0202c610(struct Unk0202c610 *a0) {
    if (a0->mUnk_1c == 0) {
        return 0;
    }
    if (a0->mUnk_10 == 0 || a0->mUnk_12 == 0) {
        return 0;
    }
    return 1;
}

void func_0202c5e4(s32 *a0) {
    void *v1;

    v1 = (void *) (*a0);
    if (v1 == 0) {
        return;
    }
    func_020537c4(v1, 0, 0x28);
    *a0 = 0;
}

// non-matching: regs, order: 6 words differ (first +0xc)
void func_0202c59c(void) {
    s32 v1;
    struct Unk0202c610 **v2;
    struct Unk0202c610 *b0;

    v1 = 0;
    v2 = &b0;
    do {
        b0 = &data_020e82a0[v1];
        func_0202c5e4((s32 *) v2);
        v1++;
    } while (v1 < 4);
}

void func_0202c570(void) {
    G3X_Init();
    G3X_InitMtxStack();
    func_0202c4f8();
    func_0202c1e8();
    func_0202e770();
    func_0202c15c();
    func_0202f000();
}

void func_0202c4f8(void) {
    GX_SetBankForLCDC(0x1ff);
    MIi_CpuClearFast(0, (void *) HW_LCDC_VRAM_A, 0xa4000);
    func_02001338();
    MIi_CpuClearFast(0xc0, (void *) HW_OAM, 0x400);
    MIi_CpuClearFast(0, (void *) HW_BG_PLTT, 0x400);
    MIi_CpuClearFast(0xc0, (void *) HW_DB_OAM, 0x400);
    MIi_CpuClearFast(0, (void *) HW_DB_BG_PLTT, 0x400);
}

void func_0202c490(void) {
    func_0200134c();
    func_020013f8();
    func_020013c0();
    func_02001360();
    func_02001338();
    func_020013e4();
    func_0200139c();
    func_02001324();
    func_020012e8();
    func_02001310();
    func_020012c0();
    func_02001388();
    func_02001374();
    func_0202c4f8();
    ((vu16 *) HW_BG_PLTT)[0] = 0x7fff;
    ((vu16 *) HW_DB_BG_PLTT)[0] = 0x7fff;
    func_0206ecb8();
}

void func_0202c3c4(void) {
    GX_SetBankForTex(1);
    GX_SetBankForBG(2);
    GX_SetBankForOBJ(0x50);
    GX_SetBankForTexPltt(0x20);
    GX_SetGraphicsMode(1, 0, 1);
    *(volatile s32 *) 0x4000000 = *(volatile s32 *) 0x4000000 & 0xffcfffef;
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GXS_SetGraphicsMode(0);
    *(volatile s32 *) 0x4001000 = *(volatile s32 *) 0x4001000 & 0xffcfffef;
    func_0202c240();
    func_0206ed08(0, 0xb, 0x20000);
    func_0206ed08(1, 0xb, 0x4000);
    func_0206ed08(2, 7, 0x14000);
    func_0206ed08(3, 7, 0x20000);
}

// non-matching: regs, order: 5 words differ (first +0x108)
void func_0202c240(void) {
    *(volatile s32 *) 0x4000014 = 0;
    *(volatile s32 *) 0x4000018 = 0;
    *(volatile s32 *) 0x400001c = 0;
    *(volatile s32 *) 0x4001010 = 0;
    *(volatile s32 *) 0x4001014 = 0;
    *(volatile s32 *) 0x4001018 = 0;
    *(volatile s32 *) 0x400101c = 0;
    reg_G2_BG0CNT = reg_G2_BG0CNT & ~3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 2;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & ~3) | 3;
    reg_G2S_DB_BG0CNT = reg_G2S_DB_BG0CNT & ~3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 1;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & ~3) | 3;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0, 0, 0);
    G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0, 0, 0, 0);
    *(volatile s32 *) 0x4000000 = *(volatile s32 *) 0x4000000 & ~0xe000;
    reg_G2_WINOUT = reg_G2_WINOUT & ~0x3f00;
    reg_G2_WINOUT = reg_G2_WINOUT & ~0x3f;
}

void func_0202c1e8(void) {
    func_0202c3c4();
    G3X_SetClearColor(0, 0, 0x7fff, 0, 0);
    func_0207713c();
    reg_GX_POWCNT = reg_GX_POWCNT & ~0x8000;
    func_0202cc20(-0x10);
    func_0202cc20(0x10);
}

s32 func_0202c1a0(s32 a0) {
    s32 v1;
    s32 v2;

    OS_WaitVBlankIntr();
    if (a0 == 1) {
        GX_DispOn();
        v1 = *(volatile s32 *) 0x4001000 | 0x10000;
        *(volatile s32 *) 0x4001000 = v1;
        return v1;
    }
    GX_DispOff();
    v2 = *(volatile s32 *) 0x4001000 & ~0x10000;
    *(volatile s32 *) 0x4001000 = v2;
    return v2;
}

s32 func_0202c15c(void) {
    s32 v1;

    *(volatile s32 *) 0x40004c0 = 0x4210ffff;
    *(volatile s32 *) 0x40004c4 = 0x4210;
    v1 = (reg_G3X_DISP3DCNT & ~0x3000) | 8;
    reg_G3X_DISP3DCNT = v1;
    return v1;
}

void func_0202c0ac(s32 a0, struct Unk0202b4b8W *a1, void *a2, s32 a3, s32 a4, u16 a5) {
    a1->mUnk_00 = a0;
    a1->mUnk_20 = a2;
    if (a1->mUnk_00 == 2) {
        func_0202b4b8(a1);
    } else if (a4 != -1) {
        func_0202bfe4((struct Unk0210bc6c *) a1, a4);
    } else {
        func_0202c03c((struct Unk0210bc6c *) a1, a3);
    }
    a1->mUnk_0e = 0x1000;
    a1->mUnk_0c = a1->mUnk_0e;
    a1->mUnk_1a = 0x1f;
    func_0202b004((struct Unk0210bc6c *) a1, 0x1f, 0x1f, 0x1f);
    func_0202bc44((struct Unk0210bc6c *) a1, a5);
    if (func_020197fc()->mUnk_1a != 1) {
        return;
    }
    if (a1->mUnk_00 != 4) {
        return;
    }
    func_0202bb50(a1, 1);
}

// non-matching: regs, order: 15 words differ (first +0x20)
s32 func_0202c03c(struct Unk0210bc6c *a0, s32 a1) {
    struct Unk0202bf38 *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;

    a0->mUnk_18 = a1 & 0xff;
    v1 = &((struct Unk02076e58 *) NNS_G2dGetCellDataByIdx((NNSG2dCellDataBank *) a0->mUnk_20->mUnk_20, a0->mUnk_18))
              ->mUnk_08;
    v2 = v1->mUnk_04;
    v3 = v1->mUnk_00;
    if (v2 < 0) {
        v2 = -v2;
    }
    if (v3 < 0) {
        v3 = -v3;
    }
    a0->mUnk_14 = (v3 + v2) & 0xff;
    v4 = v1->mUnk_06;
    v5 = v1->mUnk_02;
    if (v4 < 0) {
        v4 = -v4;
    }
    if (v5 < 0) {
        v5 = -v5;
    }
    v6 = (v5 + v4) & 0xff;
    a0->mUnk_16 = v6;
    return v6;
}

void func_0202bfe4(struct Unk0210bc6c *a0, s32 a1) {
    struct Unk021127ec *v1;

    if (a0->mUnk_28) {
        func_0202b33c(&a0->mUnk_28);
    }
    a0->mUnk_28 = func_0202b364();
    v1 = a0->mUnk_20;
    NNS_G2dInitCellAnimation((NNSG2dCellAnimation *) a0->mUnk_28, v1->mUnk_24->mUnk_04,
                             (NNSG2dCellDataBank *) v1->mUnk_20);
    func_0202bf38(a0, a1);
}

// non-matching: regs, order: 15 words differ (first +0x58)
void func_0202bf38(struct Unk0210bc6c *a0, s32 a1) {
    struct Unk0202bf38 *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;

    func_020789b4((NNSG2dCellAnimation *) (a0->mUnk_28),
                  NNS_G2dGetAnimSequenceByIdx((AnimBank *) a0->mUnk_20->mUnk_24, (u16) a1));
    func_02078964(a0->mUnk_28, 0);
    a0->mUnk_28->mUnk_08 = 1;
    a0->mUnk_18 = a1 & 0xff;
    v1 = &a0->mUnk_28->mUnk_2c->mUnk_08;
    v2 = v1->mUnk_04;
    v3 = v1->mUnk_00;
    if (v2 < 0) {
        v2 = -v2;
    }
    if (v3 < 0) {
        v3 = -v3;
    }
    a0->mUnk_14 = (v3 + v2) & 0xff;
    v4 = v1->mUnk_06;
    v5 = v1->mUnk_02;
    if (v4 < 0) {
        v4 = -v4;
    }
    if (v5 < 0) {
        v5 = -v5;
    }
    a0->mUnk_16 = (v5 + v4) & 0xff;
}

void func_0202beb4(struct Unk0210bc6c *a0) {
    struct Unk0207754c *v1;
    s32 v2;
    struct Unk021139dc *v3;
    u16 v4;

    v1 = a0->mUnk_28;
    if (!v1) {
        return;
    }
    v2 = v1->mUnk_18->mUnk_0c->mUnk_04;
    v3 = func_0206eab8();
    v3->mUnk_00 = v3->mUnk_04 * v3->mUnk_00 + v3->mUnk_08;
    if (v2 == 0) {
        v4 = v3->mUnk_00 >> 0x10;
    } else {
        v4 = (u32) ((v3->mUnk_00 >> 0x10) * v2) >> 0x10;
    }
    NNS_G2dTickAnimCtrl((NNSG2dCellAnimation *) a0->mUnk_28, v4 << 0xc);
}

struct Unk0207754c *func_0202bea8(struct Unk0210bc6c *a0, s32 a1) {
    struct Unk0207754c *v1;

    v1 = a0->mUnk_28;
    v1->mUnk_10 = a1;
    return v1;
}

void func_0202be24(s32 a0, struct Unk0210bc6c *a1) {
    s32 v1;

    v1 = a1->mUnk_28->mUnk_10;
    if (a0 == 1) {
        if (v1 < 0) {
            func_0202bea8(a1, -v1);
        }
        a1->mUnk_28->mUnk_04 = 0;
        a1->mUnk_28->mUnk_14 = 0;
    } else {
        if (v1 > 0) {
            func_0202bea8(a1, -v1);
        }
        a1->mUnk_28->mUnk_14 = a0;
    }
    func_0207755c((NNSG2dCellAnimation *) ((struct Unk0207755cY *) a1->mUnk_28));
    a1->mUnk_28->mUnk_08 = 1;
}

s32 func_0202bdf4(struct Unk0210bc6c *a0) {
    struct Unk0207754c *v1;
    s32 v2;

    if (!a0) {
        return 1;
    }
    v1 = a0->mUnk_28;
    if (!v1) {
        return 1;
    }
    if (v1->mUnk_08 == 0) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}

s32 func_0202bdcc(struct Unk0210bc6c *a0) {
    struct Unk0207754c *v1;

    v1 = a0->mUnk_28;
    if (!v1) {
        return 0;
    }
    return NNS_G2dGetAnimCtrlCurrentFrame((NNSG2dCellAnimation *) v1);
}

void func_0202bda4(struct Unk0210bc6c *a0) {
    if (!a0->mUnk_28) {
        return;
    }
    func_0202b33c(&a0->mUnk_28);
}

void func_0202bd2c(struct Unk0202bd2cY *a0) {
    s32 v4;
    s32 v3;
    struct Unk0202bd2cX *v2;
    struct Unk0202bd2cW *v1;

    if (a0->mUnk_00 == 1) {
        return;
    }
    if (a0->mUnk_28 != 0) {
        return;
    }
    v1 = (struct Unk0202bd2cW *) NNS_G2dGetCellDataByIdx(a0->mUnk_20->mUnk_20, a0->mUnk_18);
    v2 = v1->mUnk_04;
    v3 = 0;
    v4 = v1->mUnk_00;
    if (v4 <= 0) {
        return;
    }
    do {
        v3++;
        v2->mUnk_00 = (v2->mUnk_00 & ~0xc00) | 0x800;
        v2++;
    } while (v3 < v1->mUnk_00);
}

// non-matching: regs: 22 words differ (first +0x8)
void func_0202bc6c(struct Unk0202bc6cY *a0, s32 a1, s32 a2) {
    s32 v6;
    s32 v5;
    s32 v4;
    struct Unk0202bc6cX *v3;
    struct Unk0202bc6cW *v2;
    s32 v1;

    v1 = 1;
    if (a0->mUnk_00 == 1) {
        return;
    }
    if (a0->mUnk_28 != 0) {
        return;
    }
    if (a1 == 0 && a2 == 0) {
        v1 = 0;
    }
    v2 = (struct Unk0202bc6cW *) NNS_G2dGetCellDataByIdx(a0->mUnk_20->mUnk_20, a0->mUnk_18);
    v3 = v2->mUnk_04;
    v4 = 0;
    v5 = v2->mUnk_00;
    if (v5 > 0) {
        v6 = v1 << 0xc;
        do {
            v4++;
            v3->mUnk_00 = (v3->mUnk_00 & ~0x1000) | v6;
            v3++;
        } while (v4 < v2->mUnk_00);
    }
    if (a0->mUnk_00 == 3) {
        ((vu8 *) &reg_G2_MOSAIC)[1] = a1 | (a2 << 4);
    } else {
        ((vu8 *) &reg_G2S_DB_MOSAIC)[1] = a1 | (a2 << 4);
    }
}

void func_0202bc4c(struct Unk0210bc6c *a0, s32 a1) {
    a0->mUnk_1a = a1 & 0xff;
    func_0202ad64((s8 *) (&a0->mUnk_1a), 0, 0x1f);
}

struct Unk0210bc6c *func_0202bc44(struct Unk0210bc6c *a0, s32 a1) {
    a0->mUnk_04 = a1;
    return a0;
}

// non-matching: regs: 7 words differ (first +0x48)
NNSG2dCellDataWithBR *func_0202bbc0(struct Unk0210bc6c *a0) {
    s32 v1;
    s32 v2;
    NNSG2dCellDataWithBR *v3;
    s32 v4;
    s32 v5;
    s32 v6;

    v1 = *(s32 *) ((u8 *) a0);
    if (v1 == 1) {
        return (NNSG2dCellDataWithBR *) v1;
    }
    func_0202ad9c((s16 *) ((s32) a0 + 0xa), 0, 3);
    v2 = *(s32 *) ((u8 *) a0 + 0x28);
    v3 = v2 != 0
             ? *(s32 *) ((u8 *) v2 + 0x2c)
             : NNS_G2dGetCellDataByIdx((NNSG2dCellDataBank *) (*(s32 *) ((u8 *) *(s32 *) ((u8 *) a0 + 0x20) + 0x20)),
                                       *(u16 *) ((u8 *) a0 + 0x18));
    v4 = *(s32 *) ((u8 *) v3 + 4);
    v5 = 0;
    v6 = *(u16 *) ((u8 *) v3);
    if (v6 <= 0) {
        return v3;
    }
    do {
        v5++;
        *(u16 *) ((u8 *) v4 + 4) = (*(u16 *) ((u8 *) v4 + 4) & ~0xc00) | (*(s16 *) ((u8 *) a0 + 0xa) << 0xa);
        v4 += 6;
    } while (v5 < *(u16 *) ((u8 *) v3));
    return v3;
}

// non-matching: regs: 6 words differ (first +0x38)
void func_0202bb50(void *a0, s32 a1) {
    s32 v1;
    NNSG2dCellDataWithBR *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;

    if ((*(u16 *) ((u8 *) a0 + 4) & 0x800) != 0) {
        return;
    }
    v1 = *(s32 *) ((u8 *) a0 + 0x28);
    v2 = v1 != 0
             ? *(s32 *) ((u8 *) v1 + 0x2c)
             : NNS_G2dGetCellDataByIdx((NNSG2dCellDataBank *) (*(s32 *) ((u8 *) *(s32 *) ((u8 *) a0 + 0x20) + 0x20)),
                                       *(u16 *) ((u8 *) a0 + 0x18));
    v3 = *(s32 *) ((u8 *) v2 + 4);
    v4 = 0;
    v5 = *(u16 *) ((u8 *) v2);
    if (v5 <= 0) {
        return;
    }
    v6 = a1 << 0xa;
    do {
        v4++;
        *(u16 *) ((u8 *) v3) = (*(u16 *) ((u8 *) v3) & ~0xc00) | v6;
        v3 += 6;
    } while (v4 < *(u16 *) ((u8 *) v2));
}

// non-matching: size: 4 bytes smaller (0x48 vs 0x4c); 7 words differ (first +0x14)
s32 func_0202bb04(s32 a0) {
    s32 v3;
    s32 v2;
    struct Unk0206dd7c *v1;

    v1 = data_020db2a0;
    v2 = 0;
    do {
        if (v1->mUnk_00 == 4) {
            v3 = v1->mUnk_04;
            if ((v3 & 0x800) == 0) {
                v1->mUnk_04 = a0 != 0 ? v3 | 0x200 : v3 & ~0x200;
            }
        }
        v2++;
        v1++;
    } while (v2 < 0x200);
    return a0;
}
