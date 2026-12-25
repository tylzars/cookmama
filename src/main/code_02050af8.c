#include "main/code_02050af8.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0204ff68.h"
#include "main/code_020517bc.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_0205168c(void) {
    void *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    s32 v4;
    s32 v5;

    v1 = func_0202f368();
    (*(s32 *) ((u8 *) v1 + 0x28))++;
    if (*(s32 *) ((u8 *) v1 + 0x28) < 0x14) {
        return;
    }
    func_0206dc78(1);
    func_0202b1a0((struct Unk0206dd7c **) ((s32) data_02110b8c));
    v2 = func_0202b024(1, (void *) ((s32) data_02110c04), 1, -1, 0);
    *(s32 *) ((u8 *) &data_02110b7c + 0x10) = (s32) v2;
    func_0202b014(v2, 0xc8, 0x3c, 3);
    func_0202b1a0((struct Unk0206dd7c **) ((s32) data_02110b94));
    v3 = func_0202b024(1, (void *) ((s32) &data_02110b9c), 4, -1, 0);
    *(s32 *) ((u8 *) &data_02110b7c + 0x18) = (s32) v3;
    v4 = *(s32 *) ((u8 *) &data_02110b7c + 0x10);
    func_0202b014(v3, *(s16 *) ((u8 *) v4 + 6), *(s16 *) ((u8 *) v4 + 8), (s16) (*(s16 *) ((u8 *) v4 + 0xa) - 1));
    v5 = *(s32 *) ((u8 *) &data_02110b7c + 0x10);
    func_0202b014((struct Unk0210bc6c *) (*(s32 *) ((u8 *) &data_02110b7c + 0x1c)),
                  (s16) (*(s16 *) ((u8 *) v5 + 6) + 0x58), (s16) (*(s16 *) ((u8 *) v5 + 8) + 0x60),
                  (s16) (*(s16 *) ((u8 *) *(s32 *) ((u8 *) &data_02110b7c) + 0xa) - 1));
    *(s32 *) ((u8 *) v1 + 0x28) = 0;
    *(s32 *) ((u8 *) v1) = (s32) func_02051e14;
}

void func_02051618(void) {
    struct Unk02051618Z *v1;
    s32 v2;
    s32 v3;
    struct Unk020d3328 *v4;

    v1 = func_0202f368();
    v2 = v1->mUnk_2c;
    v3 = (v2 >= 3 && (v1->mUnk_24 & 0x40) == 0) ? 0 : v2 >= 1 ? 1 : 2;
    v4 = data_02110b70;
    if (v4->mUnk_16 == 4) {
        v4->mUnk_30.mUnk_02 = v2;
        data_02110b70->mUnk_30.mUnk_04 = 1;
    }
    func_0203773c(v3);
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_020515d4;
}

void func_020515d4(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    data_02110b6c = 0;
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_02051534(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;

    v1 = func_0202f368();
    v2 = func_020197fc();
    func_02051450();
    func_02051374();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    v2->mUnk_1c = 1;
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_020511f4, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_020514f8;
    func_0202c1a0(1);
}

void func_020514f8(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 2; v1++) {
        ((s32 *) &data_021108bc)[v1] = 0;
    }
    func_02051340();
}

s32 func_02051450(void) {
    s32 v1;
    u8 b4[28];
    u8 b32[28];

    *(struct Unk02051450Z *) ((u8 *) b4) = *(struct Unk02051450Z *) ((u8 *) data_020837e8);
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4((void *) ((s32) b4), 0);
    func_0202e4c4((void *) ((s32) b32), 0);
    func_0202e404(0, 1, 5, 8, (void *) ((s32) data_020baed8));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = *(vu16 *) 0x4000304 & ~0x8000;
    *(vu16 *) 0x4000304 = v1;
    return v1;
}

// non-matching: size, frame: 20 bytes larger (0xf0 vs 0xdc); 38 words differ (first +0x0)
void func_02051374(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    struct Unk020379c8 *v4;
    u8 b4[40];
    u8 b44[40];
    u8 b84[40];
    u8 b124[40];
    u8 b164[44];

    v1 = (s32) b4;
    for (v2 = 0xc; v2 != 0; v2--) {
        *(struct Unk02051374Z *) ((u8 *) v1) = *(struct Unk02051374Z *) ((u8 *) data_02083820);
    }
    *(struct Unk02051374Y *) ((u8 *) v1) = *(struct Unk02051374Y *) ((u8 *) data_02083820);
    v3 = *(s16 *) ((u8 *) func_020197fc() + 0x14);
    v4 = (struct Unk020379c8 *) ((s32) b84);
    if (v3 >= 2) {
        v3 = 1;
    }
    func_020379c8(v4, 0x18, v3 + 0xa);
    func_0202e0b8((struct Unk020226d0 *) ((s32) b4), (struct Unk020d34c4 *) ((s32) &data_02110964));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b84), (struct Unk020d34c4 *) ((s32) data_02110a34));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b44), (struct Unk020d34c4 *) ((s32) data_021109cc));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b124), (struct Unk020d34c4 *) ((s32) data_02110a9c));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b164), (struct Unk020d34c4 *) ((s32) data_02110b04));
    func_020383bc(0);
    func_0202e404(1, 1, 5, 1, (void *) (*(s32 *) ((u8 *) b84 + 0x14)));
    func_02037fd8((u8 *) ((s32) data_02110b04));
    func_0202e38c(3);
}

void func_02051340(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02110964;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 5);
}

// non-matching: size: 4 bytes smaller (0x148 vs 0x14c); 20 words differ (first +0x70)
void func_020511f4(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    struct Unk021139dc *v4;
    s32 v5;
    s32 v6;
    u8 b0[24];

    v1 = (s32) func_0202f368();
    *(struct Unk020511f4Z *) ((u8 *) b0) = *(struct Unk020511f4Z *) ((u8 *) data_020837d4);
    v2 = (s32) func_020197fc();
    v3 = v2 + 0x30;
    *(s32 *) ((u8 *) &data_021108b8) = v3;
    *(u8 *) ((u8 *) v3 + 1) = 3;
    if (*(s16 *) ((u8 *) v2 + 0x16) != 4) {
        *(u16 *) ((u8 *) v1 + 0x44) = 0x12c;
        v4 = func_0206eab8();
        *(s32 *) ((u8 *) v4) = *(s32 *) ((u8 *) v4 + 4) * *(s32 *) ((u8 *) v4) + *(s32 *) ((u8 *) v4 + 8);
        *(s32 *) ((u8 *) v1 + 0x2c) = (s16) ((u16) ((u32) * (s32 *) ((u8 *) v4) >> 0x10 >> 0xf) + 2);
    } else {
        *(u16 *) ((u8 *) v1 + 0x44) =
            *(s16 *) ((u8 *) data_020bac24 + *(u8 *) ((u8 *) *(s32 *) ((u8 *) &data_021108b8)) * 6);
        *(s32 *) ((u8 *) v1 + 0x2c) =
            *(s16 *) ((u8 *) data_020bac28 + *(u8 *) ((u8 *) *(s32 *) ((u8 *) &data_021108b8)) * 6);
    }
    v5 = 0;
    *(s32 *) ((u8 *) v1 + 0x30) = v5;
    *(s32 *) ((u8 *) v1 + 0x24) = v5;
    do {
        v6 = v1 + (v5 << 1);
        v5++;
        *(u16 *) ((u8 *) v6 + 0x34) = 0;
    } while (v5 < 8);
    func_02051090();
    func_02050d6c();
    func_0202f564((s32(*)())((s32) func_02038288), 0x15);
    func_02038384(1);
    func_02038394(*(s16 *) ((u8 *) v1 + 0x44));
    func_02037f5c((u8 *) (*(s32 *) ((u8 *) b0 + (func_0202f6d0() << 2))));
    *(s32 *) ((u8 *) v1) = (s32) func_020510d8;
}

// non-matching: regs: 11 words differ (first +0x7c)
void func_020510d8(void) {
    struct Unk020510d8Z *v1;
    struct Unk021139ac *v2;
    struct Unk020d3328 *v3;
    s32 v4;
    s32 v5;
    struct Unk021108c4 *v6;

    v1 = func_0202f368();
    v2 = func_0206e764();
    v3 = func_020197fc();
    v1->mUnk_28 = v1->mUnk_28 + 1;
    if ((v2->mUnk_04 != 1 || v1->mUnk_28 < 6) && v1->mUnk_28 < v1->mUnk_44) {
        return;
    }
    func_0202ebc4(0xe);
    func_0202ebc4(0xf);
    func_0202ebc4(0x10);
    v1->mUnk_28 = 0;
    func_02038384(0);
    func_0203830c(0);
    v4 = v1->mUnk_2c;
    v5 = 0;
    if (v4 > 0) {
        v6 = data_021108c4;
        do {
            v5++;
            v6->mUnk_00->mUnk_1a = 0;
            v4 = v1->mUnk_2c;
            v6++;
        } while (v5 < v4);
    }
    if (v3->mUnk_16 != 4) {
        func_02038394((s16) (v4 * 0x5a));
    } else {
        func_02038394(data_020bac26[data_021108b8->mUnk_00].mUnk_00);
    }
    func_020197fc()->mUnk_1c = 0;
    v1->mUnk_00 = (s32(*)()) func_020510a4;
}

void func_020510a4(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02037f40();
    func_02038384(1);
    *v1 = (s32(*)()) func_02050af8;
}

s32 func_02051090(void) {
    return func_02019b4c(data_02110b04);
}

// non-matching: size: 40 bytes smaller (0x2fc vs 0x324); 41 words differ (first +0x80)
void func_02050d6c(void) {
    struct Unk02050d6cZ *v1;
    struct Unk0210bc6c *v2;
    struct Unk0210bc6c *v3;
    s32 v4;
    struct Unk021108c4 *v5;
    s32 v6;
    struct Unk021139dc *v7;
    u16 v8;
    struct Unk021139dc *v9;
    struct Unk021139dc *v10;
    struct Unk0210bc6c *v11;
    struct Unk021139dc *v12;
    struct Unk0210bc6c *v13;

    v1 = func_0202f368();
    v2 = func_0202b024(3, data_02110a34, 0, -1, 0);
    data_021108bc.mUnk_00 = v2;
    func_0202b014(v2, 0x80, 0x60, 2);
    v3 = func_0202b024(3, data_02110a34, 1, -1, 0);
    data_021108bc.mUnk_04 = v3;
    func_0202b014(v3, 0x80, 0x60, 0);
    func_0202bd2c((struct Unk0202bd2cY *) data_021108bc.mUnk_04);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0xe000) | 0x8000;
    v4 = 0;
    *(vu16 *) 0x400004a = (*(vu16 *) 0x400004a & ~0x3f00) | 0x1700 | 0x2000;
    *(vu16 *) 0x400004a = (*(vu16 *) 0x400004a & ~0x3f) | 0xd | 0x20;
    if (v1->mUnk_2c <= 0) {
        return;
    }
    v5 = data_021108c4;
    v6 = 0;
    while (TRUE) {
        v7 = func_0206eab8();
        v7->mUnk_00 = v7->mUnk_04 * v7->mUnk_00 + v7->mUnk_08;
        v8 = (u16) (v7->mUnk_00 >> 0x10 >> 0xd);
        if (v1->mUnk_34[v8] == 1) {
            continue;
        }
        v1->mUnk_34[v8] = 1;
        v9 = func_0206eab8();
        v9->mUnk_00 = v9->mUnk_04 * v9->mUnk_00 + v9->mUnk_08;
        v5->mUnk_0c = (u16) (v9->mUnk_00 >> 0x10 >> 0xf);
        v5->mUnk_00 = func_0202b024(1, &data_02110964, v6, v5->mUnk_0c + 4, 8);
        v5->mUnk_00->mUnk_06 = data_021108bc.mUnk_00->mUnk_06 + data_020baeb8[v8].mUnk_00;
        v10 = func_0206eab8();
        v10->mUnk_00 = v10->mUnk_04 * v10->mUnk_00 + v10->mUnk_08;
        v11 = v5->mUnk_00;
        v11->mUnk_06 = v11->mUnk_06 + (s16) (u16) (v10->mUnk_00 >> 0x10 >> 0xd);
        v5->mUnk_00->mUnk_08 = data_021108bc.mUnk_00->mUnk_08 + data_020baeb8[v8].mUnk_02;
        v12 = func_0206eab8();
        v12->mUnk_00 = v12->mUnk_04 * v12->mUnk_00 + v12->mUnk_08;
        v13 = v5->mUnk_00;
        v13->mUnk_08 = v13->mUnk_08 + (s16) (u16) (v12->mUnk_00 >> 0x10 >> 0xd);
        v5->mUnk_00->mUnk_0a = 2;
        if (v5->mUnk_0c == 1) {
            v5->mUnk_06 = v5->mUnk_00->mUnk_08 - 0x14;
            v5->mUnk_0a = v5->mUnk_00->mUnk_08 + 0x14;
            v5->mUnk_04 = v5->mUnk_00->mUnk_06 - 0x20;
            v5->mUnk_08 = v5->mUnk_00->mUnk_06 + 0x20;
        } else {
            v5->mUnk_06 = v5->mUnk_00->mUnk_08 - 0x20;
            v5->mUnk_0a = v5->mUnk_00->mUnk_08 + 0x20;
            v5->mUnk_04 = v5->mUnk_00->mUnk_06 - 0x14;
            v5->mUnk_08 = v5->mUnk_00->mUnk_06 + 0x14;
        }
        v5->mUnk_10 = 0;
        v4++;
        v5++;
        if (v4 >= v1->mUnk_2c) {
            break;
        }
    }
}

// non-matching: size: 124 bytes larger (0x2f0 vs 0x274); 91 words differ (first +0x14)
void func_02050af8(void) {
    struct Unk02050af8Z *v1;
    struct Unk0211399c *v2;
    s32 v3;
    s32 v4;
    struct Unk021108c4 *v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    s32 v17;
    s32 v18;
    s32 v19;
    struct Unk021108c4 *v20;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = v1->mUnk_24;
    if ((v3 & 2) == 0) {
        v4 = 0;
        if (v1->mUnk_2c > 0) {
            v5 = data_021108c4;
            do {
                v6 = v5->mUnk_10;
                if ((v6 & 1) == 0) {
                    if (v5->mUnk_0c == 0) {
                        if (v2->mUnk_04 == 1) {
                            v13 = v2->mUnk_00;
                            if (v5->mUnk_04 <= v13 && v13 <= v5->mUnk_08) {
                                v14 = v5->mUnk_06 + 0xa;
                                v15 = v2->mUnk_02;
                                if (v15 < v14) {
                                    v5->mUnk_10 = v6 | 4;
                                }
                                v16 = v5->mUnk_0a - 0xa;
                                v17 = v2->mUnk_02;
                                if (v17 > v16) {
                                    v5->mUnk_10 = v5->mUnk_10 | 8;
                                }
                            } else {
                                if ((v6 & 4) != 0) {
                                    v5->mUnk_10 = v5->mUnk_10 & 0xfffb;
                                }
                                v18 = v5->mUnk_10;
                                if ((v18 & 8) != 0) {
                                    v5->mUnk_10 = v18 & 0xfff7;
                                }
                            }
                        } else {
                            if ((v6 & 4) != 0) {
                                v5->mUnk_10 = v5->mUnk_10 & 0xfffb;
                            }
                            v18 = v5->mUnk_10;
                            if ((v18 & 8) != 0) {
                                v5->mUnk_10 = v18 & 0xfff7;
                            }
                        }
                    } else if (v2->mUnk_04 == 1) {
                        v7 = v2->mUnk_02;
                        if (v5->mUnk_06 <= v7 && v7 <= v5->mUnk_0a) {
                            v8 = v5->mUnk_04 + 0xa;
                            v9 = v2->mUnk_00;
                            if (v9 < v8) {
                                v5->mUnk_10 = v6 | 4;
                            }
                            v10 = v5->mUnk_08 - 0xa;
                            v11 = v2->mUnk_00;
                            if (v11 > v10) {
                                v5->mUnk_10 = v5->mUnk_10 | 8;
                            }
                        } else {
                            if ((v6 & 4) != 0) {
                                v5->mUnk_10 = v5->mUnk_10 & 0xfffb;
                            }
                            v12 = v5->mUnk_10;
                            if ((v12 & 8) != 0) {
                                v5->mUnk_10 = v12 & 0xfff7;
                            }
                        }
                    } else {
                        if ((v6 & 4) != 0) {
                            v5->mUnk_10 = v5->mUnk_10 & 0xfffb;
                        }
                        v12 = v5->mUnk_10;
                        if ((v12 & 8) != 0) {
                            v5->mUnk_10 = v12 & 0xfff7;
                        }
                    }
                    v19 = v5->mUnk_10;
                    if ((v19 & 4) != 0 && (v19 & 8) != 0) {
                        func_0202ec14(0x75);
                        if (((struct Unk02050af8V *) data_021108d0)[v4].mUnk_00 == 0) {
                            v20 = &data_021108c4[v4];
                            func_0202bfe4(data_021108c4[v4].mUnk_00, 6);
                            v20->mUnk_00->mUnk_1a = 0x1f;
                            data_021108d4[v4].mUnk_00 = data_021108d4[v4].mUnk_00 | 1;
                            v1->mUnk_24 = v1->mUnk_24 | 2;
                            v1->mUnk_30 = v1->mUnk_30 + 1;
                            func_0202f564((s32(*)()) func_02050a1c, 0x15)->mUnk_24 = v4;
                            break;
                        }
                        v20 = &data_021108c4[v4];
                        func_0202bfe4(data_021108c4[v4].mUnk_00, 7);
                        v20->mUnk_00->mUnk_1a = 0x1f;
                        data_021108d4[v4].mUnk_00 = data_021108d4[v4].mUnk_00 | 1;
                        v1->mUnk_24 = v1->mUnk_24 | 2;
                        v1->mUnk_30 = v1->mUnk_30 + 1;
                        func_0202f564((s32(*)()) func_02050a1c, 0x15)->mUnk_24 = v4;
                        break;
                    }
                }
                v4++;
                v5++;
            } while (v4 < v1->mUnk_2c);
        }
    } else if (v2->mUnk_04 != 1) {
        v1->mUnk_24 = v3 & 0xfffd;
    }
    if (v1->mUnk_30 != v1->mUnk_2c && func_02038374() != 2) {
        return;
    }
    func_0205094c();
}
