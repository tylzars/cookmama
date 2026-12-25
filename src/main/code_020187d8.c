#include "main/code_020187d8.h"
#include "code_02006440.h"
#include "code_020084c8.h"
#include "code_020100d4.h"
#include "code_02012770.h"
#include "code_0201297c.h"
#include "main/code_02000b44.h"
#include "main/code_020166bc.h"
#include "main/code_020166d8.h"
#include "main/code_02017df0.h"
#include "main/code_02018088.h"
#include "main/code_020194b8.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"
#include "main/code_0206e6a4.h"
#include "multiboot_parent_callback_and_block_info.h"
#include "registers.h"

s32 func_02019480(s32 a0) {
    struct Unk02019480Y *v1;
    s32 v2;

    v1 = (struct Unk02019480Y *) func_0202f7e0();
    for (v2 = 0; v2 < 0x51; v2++) {
        if (a0 == v1->mUnk_0c[v2].mUnk_00) {
            return v2;
        }
    }
    return 0;
}

s32 func_0201943c(void) {
    s32 v5;
    s32 v4;
    s32 v3;
    s32 v2;
    s32 v1;

    v1 = func_020193f4();
    v2 = (s32) func_0202f7e0();
    v3 = 0;
    v4 = 0;
    if (v1 > 0) {
        do {
            v5 = *(u8 *) ((u8 *) v2 + 0xae);
            v4++;
            v2 += 3;
            if (v5 > v3) {
                v3 = v5;
            }
        } while (v4 < v1);
    }
    return v3;
}

s32 func_020193f4(void) {
    struct Unk02018f1cY *v1;
    s32 v2;
    s32 v3;

    v1 = func_0201955c(0);
    v2 = 0;
    v3 = 0;
    if (v1->mUnk_00[0].mUnk_00 != -1) {
        do {
            v2++;
            v3++;
        } while (v1->mUnk_00[v2].mUnk_00 != -1);
    }
    return v3;
}

s32 func_020193bc(s32 a0) {
    s32 v1;
    s32 v2;

    v1 = (s32) func_0202f7e0();
    v2 = 0;
    do {
        if (a0 == *(u8 *) ((u8 *) v1 + 0xae)) {
            return v2;
        }
        v2++;
        v1 += 3;
    } while (v2 < 0x1e);
    return 0;
}

s32 func_02019338(struct Unk02019338 *a0) {
    struct Unk020d37a0 *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = func_020197fc()->mUnk_24;
    if (!v1) {
        return 0;
    }
    v2 = a0->mUnk_00.mUnk_04;
    func_020537dc((void *) (v2 + (func_020537a0((char *) v2) - 9)), v1->mUnk_00, 3);
    v3 = a0->mUnk_00.mUnk_08;
    func_020537dc((void *) (v3 + (func_020537a0((char *) v3) - 9)), v1->mUnk_00, 3);
    v4 = a0->mUnk_00.mUnk_0c;
    func_020537dc((void *) (v4 + (func_020537a0((char *) v4) - 9)), v1->mUnk_00, 3);
    return 1;
}

s32 func_020192e8(s32 a0) {
    struct Unk020d3328 *v1;
    struct Unk020192e8X *v2;
    s32 v3;

    v1 = func_020197fc();
    v2 = (struct Unk020192e8X *) func_0202f7e0();
    v3 = v1->mUnk_16;
    if (v3 == 1) {
        if (v2->mUnk_0d[v1->mUnk_00].mUnk_00 < a0) {
            v2->mUnk_0d[v1->mUnk_00].mUnk_00 = a0;
        }
    } else if (v3 == 3) {
        v1->mUnk_0c = a0;
    }
    return 0;
}

s32 func_02019290(void) {
    s32 v6;
    s32 v5;
    s32 v4;
    s32 v3;
    s32 v2;
    struct Unk020d3328 *v1;

    v1 = func_020197fc();
    v2 = v1->mUnk_3a;
    v3 = 0;
    v4 = 0;
    if (v2 > 0) {
        do {
            v5 = v1->mUnk_40[v4].mUnk_00;
            v4++;
            v3 += 2 - v5;
        } while (v4 < v2);
    }
    v6 = v3 * 0x64 / v2;
    return v6 / 2;
}

// non-matching: size: 12 bytes larger (0xb8 vs 0xac); 11 words differ (first +0x78)
s32 func_0201906c(s32 a0, s32 a1) {
    s32 v1;
    struct Unk020d3328 *v2;
    struct Unk020a5780 *v3;
    s32 v4;
    s32 v5;

    v1 = 1;
    v2 = func_020197fc();
    v3 = func_020195ac(v2->mUnk_24->mUnk_18[a0]);
    if (a1 == 0) {
        if (v2->mUnk_24->mUnk_18[a0 + 1] != 0) {
            return v1;
        }
    } else {
        v3 = func_020195ac(a1);
    }
    v4 = 0;
    if (data_02089748[0] != -1) {
        v5 = v3->mUnk_04;
        while (v5 != data_02089748[v4]) {
            v4++;
            if (data_02089748[v4] != -1) {
                continue;
            }
            return v1;
        }
        v1 = 0;
    }
    return v1;
}

// non-matching: regs, order: 34 words differ (first +0x14)
void func_02018f1c(void) {
    u16 v1;
    s32 *v2;
    s32 v3;
    struct Unk02018f1cY *v4;
    s32 v5;
    s32 v6;
    s32 v7;
    u16 v8;
    s32 v9;
    struct Unk021139dc *v10;
    u16 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;

    v1 = 0;
    v2 = func_02019674(v1);
    v3 = (s32) func_0202f7e0();
    v4 = func_0201955c(v1);
    func_020537c4((void *) v3, v1, 0x108);
    func_0202f7c4();
    v5 = *v2;
    v6 = 0;
    if (v5 != 0) {
        do {
            v6++;
        } while (v2[v6] != 0);
    }
    v7 = 0;
    if (v5 != 0) {
        v8 = v6;
        v9 = -1;
        while (TRUE) {
            v10 = func_0206eab8();
            v10->mUnk_00 = v10->mUnk_04 * v10->mUnk_00 + v10->mUnk_08;
            if ((u16) v6 == 0) {
                v11 = v10->mUnk_00 >> 0x10;
            } else {
                v11 = (u32) ((v10->mUnk_00 >> 0x10) * v8) >> 0x10;
            }
            v12 = v11 + 1;
            v13 = 1 << v12;
            if ((v1 & v13) != 0) {
                continue;
            }
            *(u8 *) ((u8 *) v3 + (v2[v7] << 1) + 0xc) = v12;
            v14 = v3 + (v2[v7] << 1);
            v7++;
            *(u8 *) ((u8 *) v14 + 0xd) = v9;
            v1 |= v13;
            if (v2[v7] != 0) {
                continue;
            }
            break;
        }
    }
    v15 = 0;
    if (v4->mUnk_00[0].mUnk_00 == -1) {
        return;
    }
    do {
        *(u8 *) ((u8 *) v3 + 0xb0) = 0;
        v15++;
        v3 += 3;
    } while (v4->mUnk_00[v15].mUnk_00 != -1);
}

s32 func_02018f0c(void) {
    return data_020d3314;
}

void func_02018efc(s32 a0) {
    data_020d3314 = a0;
}

s32 func_02018ea0(void) {
    func_0202c490();
    func_0202c3c4();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x800;
    reg_GX_POWCNT = reg_GX_POWCNT & ~0x8000;
    ((vu16 *) HW_BG_PLTT)[0] = 0xffff;
    ((vu16 *) HW_DB_BG_PLTT)[0] = 0xffff;
    return 0x5000400;
}

void func_02018e40(void) {}

void func_02018e28(void) {
    func_02018e44();
    func_02018e40();
}

void func_02018e24(void) {}

void func_02018dc0(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    data_020d3310 = 0;
    func_02018ea0();
    func_02018e28();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f224(0);
    v1->mUnk_00 = (s32(*)()) func_02018d50;
    v1->mUnk_14 = (s32(*)()) func_02018e24;
    func_0202c1a0(1);
}

void func_02018d5c(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    data_020d3310 = 1;
    func_02018ea0();
    func_02018e28();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f224(0);
    v1->mUnk_00 = (s32(*)()) func_02018d50;
    v1->mUnk_14 = (s32(*)()) func_02018e24;
    func_0202c1a0(1);
}

void func_02018d50(void) {
    func_0202f368();
}

// non-matching: regs, order: 22 words differ (first +0x1c)
void func_02018cc8(s32 a0) {
    u32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;

    if (MB_CommResponseRequest(a0, 1) != 0) {
        return;
    }
    v1 = ~(1 << a0) << 0x10;
    func_0201801c();
    v2 = data_020c8188.mUnk_04 & (v1 >> 0x10);
    v3 = data_020c8188.mUnk_06 & (v1 >> 0x10);
    v4 = data_020c8188.mUnk_08 & (v1 >> 0x10);
    v5 = data_020c8188.mUnk_0a & (v1 >> 0x10);
    v6 = data_020c8188.mUnk_0c & (v1 >> 0x10);
    data_020c8188.mUnk_02 = data_020c8188.mUnk_02 & (v1 >> 0x10);
    data_020c8188.mUnk_04 = v2;
    data_020c8188.mUnk_06 = v3;
    data_020c8188.mUnk_08 = v4;
    data_020c8188.mUnk_0a = v5;
    data_020c8188.mUnk_0c = v6;
    func_02018004();
    MB_DisconnectChild(a0);
}

s32 func_02018c0c(s32 a0) {
    u16 v1;
    struct Unk02018c0cZ b0;

    func_0201801c();
    v1 = 1 << a0;
    if ((data_020c8188.mUnk_02 & v1) == 0) {
        func_02018004();
        return 0;
    }
    MI_CpuCopy8(&data_020c8188, &b0, 0xe);
    func_02018004();
    if ((b0.mUnk_04 & v1) != 0) {
        return 2;
    }
    if ((b0.mUnk_06 & v1) != 0) {
        return 3;
    }
    if ((b0.mUnk_08 & v1) != 0) {
        return 4;
    }
    if ((b0.mUnk_0a & v1) != 0) {
        return 5;
    }
    return (b0.mUnk_0c & v1) != 0 ? 6 : 1;
}

// non-matching: size: 8 bytes smaller (0x42c vs 0x434); 87 words differ (first +0xf4)
void func_020187d8(s32 a0, s32 a1, struct Unk020187d8 *a2) {
    u32 v1;
    u8 *v2;
    s32 v3;
    s32 v4;
    u32 v5;

    switch (a1) {
        case 2:
            if (func_020166bc() != 9) {
                return;
            }
            data_020c8188.mUnk_02 = data_020c8188.mUnk_02 | (1 << a0);
            data_020c81ae[a0 - 1].mUnk_00 = a2->mUnk_0a;
            data_020c81af[a0 - 1].mUnk_00 = a2->mUnk_0b;
            data_020c81b0[a0 - 1].mUnk_00 = a2->mUnk_0c;
            data_020c81b1[a0 - 1].mUnk_00 = a2->mUnk_0d;
            data_020c81b2[a0 - 1].mUnk_00 = a2->mUnk_0e;
            data_020c81b3[a0 - 1].mUnk_00 = a2->mUnk_0f;
            data_020c81b4[a0 - 1].mUnk_00 = a0;
            return;
        case 3:
            if (func_02018c0c(a0) == 6) {
                return;
            }
            v1 = ~(1 << a0) << 0x10;
            func_0201801c();
            data_020c8188.mUnk_02 = data_020c8188.mUnk_02 & (v1 >> 0x10);
            data_020c8188.mUnk_04 = data_020c8188.mUnk_04 & (v1 >> 0x10);
            data_020c8188.mUnk_06 = data_020c8188.mUnk_06 & (v1 >> 0x10);
            data_020c8188.mUnk_08 = data_020c8188.mUnk_08 & (v1 >> 0x10);
            data_020c8188.mUnk_0a = data_020c8188.mUnk_0a & (v1 >> 0x10);
            data_020c8188.mUnk_0c = data_020c8188.mUnk_0c & (v1 >> 0x10);
            func_02018004();
            return;
        case 0xa:
            if (func_020166bc() != 9 && func_020166bc() != 0xa) {
                func_020184d4(a0);
                return;
            }
            data_020c8188.mUnk_02 = data_020c8188.mUnk_02 & ~(1 << a0);
            data_020c8188.mUnk_04 = data_020c8188.mUnk_04 | (1 << a0);
            func_02018cc8(a0);
            v2 = MB_CommGetChildUser(a0);
            if (v2 == 0) {
                return;
            }
            MI_CpuCopy8(v2, &data_020c8198[a0 - 1], 0x16);
            return;
        case 0xe:
            data_020c8188.mUnk_04 = data_020c8188.mUnk_04 & ~(1 << a0);
            data_020c8188.mUnk_06 = data_020c8188.mUnk_06 | (1 << a0);
            if (data_020c8180 != 0) {
                func_02018398(a0);
                return;
            }
            if (func_020166bc() != 0xa) {
                return;
            }
            func_02018398(a0);
            return;
        case 6:
            data_020c8188.mUnk_06 = data_020c8188.mUnk_06 & ~(1 << a0);
            data_020c8188.mUnk_08 = data_020c8188.mUnk_08 | (1 << a0);
            return;
        case 7:
            data_020c8188.mUnk_08 = data_020c8188.mUnk_08 & ~(1 << a0);
            data_020c8188.mUnk_0a = data_020c8188.mUnk_0a | (1 << a0);
            func_0201678c(9);
            return;
        case 9:
            data_020c8188.mUnk_0a = data_020c8188.mUnk_0a & ~(1 << a0);
            v3 = data_020c8188.mUnk_0a;
            data_020c8188.mUnk_0c = data_020c8188.mUnk_0c | (1 << a0);
            if (v3 != 0) {
                return;
            }
            if (func_020166bc() != 0xb) {
                return;
            }
            MB_EndToIdle();
            return;
        case 0xc:
            func_0201803c();
            if (func_020166bc() == 0xb) {
                func_0201678c(0xc);
                return;
            }
            func_0201678c(0);
            return;
        case 0xd:
            v4 = a2->mUnk_00;
            if (v4 <= 8) {
                if (v4 < 8) {
                    if (v4 > 2) {
                        return;
                    }
                    if (v4 < 1) {
                        return;
                    }
                    if (v4 != 1 && v4 != 2) {
                        return;
                    }
                } else {
                    if (func_020166bc() == 0xa) {
                        func_0201678c(9);
                    }
                    v5 = ~(1 << a0) << 0x10;
                    func_0201801c();
                    data_020c8188.mUnk_02 = data_020c8188.mUnk_02 & (v5 >> 0x10);
                    data_020c8188.mUnk_04 = data_020c8188.mUnk_04 & (v5 >> 0x10);
                    data_020c8188.mUnk_06 = data_020c8188.mUnk_06 & (v5 >> 0x10);
                    data_020c8188.mUnk_08 = data_020c8188.mUnk_08 & (v5 >> 0x10);
                    data_020c8188.mUnk_0a = data_020c8188.mUnk_0a & (v5 >> 0x10);
                    data_020c8188.mUnk_0c = data_020c8188.mUnk_0c & (v5 >> 0x10);
                    func_02018004();
                    return;
                }
            } else if (v4 != 9) {
                return;
            }
            func_0201678c(4);
            return;
        case 1:
        case 4:
        case 5:
        case 8:
        case 0xb:
            return;
    }
    func_02006440();
}
