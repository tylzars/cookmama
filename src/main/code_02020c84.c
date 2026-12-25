#include "main/code_02020c84.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0201e4c8.h"
#include "main/code_02020884.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_02021890(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    data_020d436c = 0;
    func_020217c0();
    func_02021744();
    func_020216cc();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_02021540, 0x10);
    v1->mUnk_00 = (s32(*)()) func_0202185c;
    v1->mUnk_14 = (s32(*)()) func_0202181c;
    func_0202c1a0(1);
}

void func_0202185c(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_020d436c;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
    }
}

void func_0202181c(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    func_0202dd48();
    func_0202b0f0();
    func_0202c59c();
    v1 = &data_020d4370;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 3);
}

s32 func_020217c0(void) {
    s32 v1;

    func_0202c490();
    func_0202c3c4();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 4, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: regs, order: 12 words differ (first +0x8)
void func_02021744(void) {
    void *v1;
    u8 b4[28];
    u8 b32[32];

    v1 = (void *) ((s32) b4);
    *(struct Unk02021744Z *) ((u8 *) v1) = *(struct Unk02021744Z *) ((u8 *) data_020811e8);
    func_0202e4c4(v1, 0);
    func_0202e4c4((void *) ((s32) b32), 0);
    func_0202e404(0, 1, 5, 8, (void *) ((s32) data_020ae408));
    func_02038554();
}

// non-matching: size: 8 bytes larger (0x80 vs 0x78); 23 words differ (first +0x8)
void func_020216cc(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    u8 b0[120];

    v1 = (s32) b0;
    for (v2 = 7; v2 != 0; v2--) {
        *(struct Unk020216ccZ *) ((u8 *) v1) = *(struct Unk020216ccZ *) ((u8 *) data_02081220);
    }
    *(struct Unk020216ccY *) ((u8 *) v1) = *(struct Unk020216ccY *) ((u8 *) data_02081220);
    func_020383bc(0);
    v3 = (s32) &data_020d4370;
    v4 = (s32) b0;
    v5 = 0;
    do {
        func_0202e0b8((struct Unk020226d0 *) v4, (struct Unk020d34c4 *) v3);
        v5++;
        v3 += 0x68;
        v4 += 0x28;
    } while (v5 < 3);
    func_0202e38c(3);
}

void func_02021540(void) {
    struct Unk0201f118Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;

    func_0206e764();
    v1 = func_0202f368();
    func_020197fc();
    v2 = v1->mUnk_20;
    switch (v2) {
        case 0:
            func_0202153c(v1);
            func_02019b4c(data_020d4440);
            func_020214a4();
            func_0202f564((s32(*)()) func_02038288, 0x15);
            func_02038394(0x438);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 1:
            if (func_0201e140() != 0) {
                return;
            }
            func_02038384(1);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 2:
            if (data_020d4364 != 0 && func_02038374() != 2) {
                return;
            }
            func_02038384(0);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 3:
            func_02038384(0);
            v3 = data_020d4360;
            v4 = data_020d4368;
            v5 = 0;
            v6 = v3 * 0x64 / v4;
            if (v6 < 0x32) {
                v5 = 2;
            } else if (v6 < 0x50) {
                v5 = 1;
            } else if (v3 != v4) {
                v5 = 1;
            }
            func_02019818(v5);
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 4:
            if (func_02019808() == 3) {
                data_020d436c = (s32(*)()) func_02019c34;
                v1->mUnk_20 = 0x63;
            }
            break;
    }
}

void func_0202153c(void) {}

// non-matching: size: 4 bytes larger (0x9c vs 0x98); 6 words differ (first +0x8)
void func_020214a4(void) {
    s32 v1;
    struct Unk020d3328 *v2;
    s32 v3;
    struct Unk0202f35c *v4;

    v1 = 0;
    v2 = func_020197fc();
    data_020d4360 = v1;
    v3 = data_020ae218[v2->mUnk_14];
    data_020d4364 = v3;
    data_020d4368 = v3;
    if (v3 > 0) {
        do {
            v4 = func_0202f564((s32(*)()) func_02020db0, 0x10);
            v4->mUnk_24 = v1;
            v1++;
            v4->mUnk_28 = data_020d4364;
        } while (v1 < data_020d4364);
    }
    func_0202f564((s32(*)()) func_02021280, 0x10);
}

void func_02021280(void) {
    struct Unk0211399c *v1;
    struct Unk02021280X *v2;
    s32 v3;
    s32 v4;
    s32 v5;

    v1 = func_0206e770();
    v2 = func_0202f368();
    v3 = v2->mUnk_20;
    switch (v3) {
        case 0:
            v2->mUnk_54 = func_0202b024(1, data_020d43d8, 0xc, -1, 2);
            func_0202b014(v2->mUnk_54, 0x80, 0x68, 9);
            v2->mUnk_58 = func_0202b024(1, data_020d43d8, 0xd, -1, 0);
            func_0202b014(v2->mUnk_58, 0x80, 0x68, 9);
            v2->mUnk_20 = v2->mUnk_20 + 1;
            break;
        case 1:
            if (v2->mUnk_2c != 0) {
                v2->mUnk_30 = v2->mUnk_30 + 1;
                v4 = v2->mUnk_30;
                v2->mUnk_30 = v4 + 1;
                if (v4 > 0x20) {
                    v2->mUnk_30 = 0x20;
                    v2->mUnk_2c = 0;
                } else {
                    v2->mUnk_48 = v2->mUnk_30 * 0xb6;
                }
            } else {
                v2->mUnk_30 = v2->mUnk_30 - 1;
                v5 = v2->mUnk_30;
                v2->mUnk_30 = v5 - 1;
                if (v5 < -0x20) {
                    v2->mUnk_30 = -0x20;
                    v2->mUnk_2c = 1;
                } else {
                    v2->mUnk_48 = v2->mUnk_30 * 0xb6;
                }
            }
            v2->mUnk_54->mUnk_10 = v2->mUnk_48;
            if (v2->mUnk_3c != 0) {
                v2->mUnk_40 = v2->mUnk_40 + 1;
                if (v2->mUnk_40 > 0x1f) {
                    v2->mUnk_40 = 0x1f;
                    v2->mUnk_3c = 0;
                }
            } else {
                v2->mUnk_40 = v2->mUnk_40 - 1;
                if (v2->mUnk_40 < 0) {
                    v2->mUnk_40 = 0;
                    v2->mUnk_3c = 1;
                }
            }
            if (v1->mUnk_04 == 1 && v2->mUnk_34 == 0) {
                v2->mUnk_1c = 0x1f;
                v2->mUnk_34 = 1;
            }
            if (v2->mUnk_34 != 0) {
                v2->mUnk_1c = v2->mUnk_1c - 1;
                if (v2->mUnk_1c <= 0) {
                    v2->mUnk_20 = v2->mUnk_20 + 1;
                }
                func_0202bc4c(v2->mUnk_54, v2->mUnk_1c);
                func_0202bc4c(v2->mUnk_58, v2->mUnk_1c);
                return;
            }
            func_0202bc4c(v2->mUnk_58, v2->mUnk_40);
            break;
    }
}

// non-matching: size: 8 bytes smaller (0x4c8 vs 0x4d0); 139 words differ (first +0xc)
void func_02020db0(void) {
    struct Unk0210bc6c *v23;
    struct Unk0210bc6c *v22;
    s32 v21;
    s32 v20;
    s32 v19;
    s32 v18;
    s32 v17;
    s32 v16;
    s32 v15;
    struct Unk0210bc6c *v14;
    u16 v13;
    s32 v12;
    s32 v11;
    s32 v10;
    s32 v9;
    s32 v8;
    struct Unk0210bc6c *v7;
    s32 v6;
    u16 v5;
    struct Unk021139dc *v4;
    s32 v3;
    struct Unk02020d60 *v2;
    struct Unk0211399c *v1;

    v1 = func_0206e770();
    func_020197fc();
    v2 = func_0202f368();
    v3 = v2->mUnk_20;
    switch (v3) {
        case 0:
            v4 = func_0206eab8();
            v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
            v5 = (u32) ((v4->mUnk_00 >> 0x10) * 0x64) >> 0x10;
            v6 = v5 % 2 != 0 ? 3 : 8;
            v2->mUnk_48 = func_0202b024(1, data_020d43d8, (u16) v6, -1, 0);
            func_0202b014(v2->mUnk_48, (s16) func_02020d60(v2), 0x60, 0xa);
            v2->mUnk_44 = func_0202b024(1, data_020d43d8, v2->mUnk_48->mUnk_18 + 1, -1, 0x82);
            func_0202b014(v2->mUnk_44, (s16) func_02020d60(v2), 0x60, 0xa);
            v2->mUnk_20 = v2->mUnk_20 + 1;
            break;
        case 1:
            if (func_0201e140() == 0) {
                v2->mUnk_20 = 3;
            }
            break;
        case 2:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            v7 = v2->mUnk_44;
            v7->mUnk_08 = v7->mUnk_08 + v2->mUnk_1c;
            if (v2->mUnk_44->mUnk_08 < 0x6a) {
                return;
            }
            v2->mUnk_20 = 0x63;
            v2->mUnk_1c = 0;
            data_020d4364 = data_020d4364 - 1;
            break;
        case 3:
            if (func_0202ac30(v2->mUnk_44, 0) != 0) {
                v2->mUnk_2c = v2->mUnk_44->mUnk_06;
                v2->mUnk_30 = v2->mUnk_44->mUnk_08;
                v2->mUnk_34 = v1->mUnk_00;
                v2->mUnk_38 = v1->mUnk_02;
                v2->mUnk_3c = 0;
                v2->mUnk_20 = v2->mUnk_20 + 1;
                return;
            }
            if (func_02038374() == 2) {
                v2->mUnk_20 = 0x63;
            }
            break;
        case 4:
            if (func_02038374() != 1) {
                v2->mUnk_20 = 0x63;
                return;
            }
            if (v1->mUnk_04 == 1) {
                v8 = v1->mUnk_00;
                v9 = v8 - v2->mUnk_34;
                if (v9 < 0) {
                    v9 = -v9;
                }
                if (v9 >= 0x14) {
                    return;
                }
                v10 = v1->mUnk_02;
                v11 = v10 - v2->mUnk_38;
                if (v11 < 0) {
                    v11 = -v11;
                }
                if (v11 >= 0x14) {
                    return;
                }
                v12 = v2->mUnk_44->mUnk_10;
                v13 = FX_Atan2Idx(v10 - v2->mUnk_30, v8 - v2->mUnk_2c) - 0x4000;
                if (v1->mUnk_02 - v2->mUnk_38 > 0xe) {
                    v2->mUnk_40 = v2->mUnk_40 + 1;
                }
                if (v13 <= 0x4000 || v13 >= 0xc000) {
                    v14 = v2->mUnk_44;
                    v15 = v14->mUnk_10;
                    v16 = v15 - v13;
                    v17 = v16 < 0 ? -v16 : v16;
                    if (v17 > 0x800) {
                        if (v16 < 0) {
                            v16 = -v16;
                        }
                        if (v16 > 0x8000) {
                            if (v15 < v13) {
                                v18 = 0x10000 - v13;
                                v19 = v18 + v15;
                                if (v19 > 0x1000) {
                                    v14->mUnk_10 = 0x10000 - (v19 - 0x1000);
                                } else {
                                    v14->mUnk_10 = 0x10000 - v18;
                                }
                            } else {
                                v14->mUnk_10 = v13;
                            }
                        } else if (v15 > v13) {
                            v14->mUnk_10 = v14->mUnk_10 - 0x800;
                        } else {
                            v14->mUnk_10 = v14->mUnk_10 + 0x800;
                        }
                    } else {
                        if (v16 < 0) {
                            v16 = -v16;
                        }
                        if (v16 > 0x400) {
                            v14->mUnk_10 = v13;
                        }
                    }
                }
                if (v2->mUnk_44->mUnk_10 != v12 || v2->mUnk_40 != 0) {
                    v2->mUnk_1c = v2->mUnk_1c + 1;
                    if (v2->mUnk_1c > 0xa) {
                        func_0202ec14(0x73);
                        v2->mUnk_1c = 0;
                    }
                    v2->mUnk_3c = v2->mUnk_3c + 1;
                    v20 = v2->mUnk_3c;
                    if (v20 <= 0x3c && ((v21 = v2->mUnk_40) != 1 || v20 <= 0x28)) {
                        if (v21 > 2) {
                            v2->mUnk_20 = 2;
                            v22 = v2->mUnk_48;
                            v22->mUnk_18 = v22->mUnk_18 + 2;
                            v23 = v2->mUnk_44;
                            v23->mUnk_18 = v23->mUnk_18 + 2;
                            v2->mUnk_4c = func_0202b024(1, &data_020d4370, -1, 1, 0x40);
                            func_0202b014(v2->mUnk_4c, v2->mUnk_44->mUnk_06, 0x60, 0xa);
                            func_0202ec14(0x24);
                        }
                    } else {
                        v2->mUnk_20 = 2;
                        v2->mUnk_4c = func_0202b024(1, &data_020d4370, -1, 0, 0x40);
                        func_0202b014(v2->mUnk_4c, v2->mUnk_44->mUnk_06, 0x60, 0xa);
                        func_0202ec14(0x74);
                        data_020d4360 = data_020d4360 + 1;
                    }
                }
                v2->mUnk_34 = v1->mUnk_00;
                v2->mUnk_38 = v1->mUnk_02;
                return;
            }
            v2->mUnk_1c = 0;
            v2->mUnk_20 = 3;
            v2->mUnk_44->mUnk_10 = 0;
            break;
    }
}

s32 func_02020d60(struct Unk02020d60 *a0) {
    s32 v1;
    s32 v2;
    s32 v3;

    v1 = a0->mUnk_28;
    v2 = 0xdc / v1;
    v3 = 0x80 - v1 / 2 * v2;
    if (v1 % 2 == 0) {
        v3 += v2 / 2;
    }
    return v3 + a0->mUnk_24 * v2;
}

void func_02020c84(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    data_020d414c = 1;
    data_020d4154 = 0;
    data_020d4144 = 0x2710;
    data_020d4148 = 0;
    data_020d4150 = 0;
    func_02020bb4();
    func_02020b74();
    func_02020a80();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_02020960, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02020c50;
    v1->mUnk_14 = (s32(*)()) func_02020c10;
    func_0202c1a0(1);
}
