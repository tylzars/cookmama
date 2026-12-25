#include "main/code_0202c648.h"
#include "code_02000f2c.h"
#include "code_020023b4.h"
#include "code_0200386c.h"
#include "code_02006440.h"
#include "code_020082e8.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"
#include "code_020097ac.h"
#include "code_020098f8.h"
#include "code_02009990.h"
#include "code_02009cc0.h"
#include "code_02009cfc.h"
#include "code_02076fc8.h"
#include "code_02077104.h"
#include "main/code_02000b44.h"
#include "main/code_0201a04c.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"
#include "registers.h"

// non-matching: size, frame: 16 bytes larger (0x364 vs 0x354); 117 words differ (first +0x4)
void func_0202cfb4(s32 a0, s32 a1, s32 a2, s32 a3, void *a4, void *a5, s32 a6, s32 a7, s32 a8, s32 a9) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s16 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    u32 v14;
    s32 v15;
    s32 v16;
    s32 v17;
    s32 v18;
    s16 v19;
    s32 v20;
    s32 v21;
    s32 v22;
    s32 v23;
    s32 v24;
    s32 v25;
    s32 v26;
    s32 v27;
    s32 v28;
    s32 v29;
    s32 v30;
    s32 v31;
    s32 v32;
    s32 v33;
    s32 v34;
    u8 b52[8];

    v1 = a0;
    v2 = a0 - 3;
    v3 = a7;
    a4 = a4;
    v4 = a6;
    v5 = (s32) a5;
    if (v3 > 8) {
        v3 = 8;
    }
    v6 = a1;
    v7 = a2;
    v8 = a3;
    a6 = v4;
    v9 = 0;
    if (v5 == 0) {
        return;
    }
    func_020537a0((char *) v5);
    v10 = func_020537a0((char *) v5);
    v11 = 0;
    if (*(u8 *) ((u8 *) v5) != 0) {
        do {
            v12 = *(u8 *) ((u8 *) v5 + v11);
            if (v12 == 0x23 || v12 == 0x7e || v12 == 0x25) {
                v10--;
            }
            v11++;
        } while (*(u8 *) ((u8 *) v5 + v11) != 0);
    }
    if (a8 == 1) {
        v13 = v5;
        v14 = *(u16 *) ((u8 *) data_020e8fe6 + a9 * 0x96c + v2 * 0xbc70);
        if (v14 < (u32) (v10 + v14)) {
            v15 = v2 * 0xbc70 + (s32) data_020e8fdc + a9 * 0x96c;
            do {
                v16 = *(s8 *) ((u8 *) v13);
                if (v16 == 0x69 || v16 == 0x20 || v16 == 0x2e || v16 == 0x27) {
                    v9 += 2;
                }
                v13++;
                v14++;
            } while (v14 < (u32) (v10 + *(u16 *) ((u8 *) v15 + 0xa)));
        }
        v6 = (s16) (v9 + (v6 - ((u32) (v3 * v10) >> 1) + v3 / 2));
    }
    v17 = v2 * 0xbc70 + (s32) data_020e8fe6;
    v18 = *(u16 *) ((u8 *) v17 + a9 * 0x96c);
    v19 = 0;
    v20 = v17 + a9 * 0x96c;
    v21 = 0;
    if ((u32) v18 < (u32) (v10 + v18)) {
        v22 = v2 * 0xbc70 + (s32) data_020e8fdc + a9 * 0x96c;
        v23 = 0xa1;
        v24 = 0;
        v25 = 0;
        v26 = 0xa0;
        v27 = 0;
        v28 = -1;
        v29 = 0;
        do {
            if (v18 < 0x78) {
                v30 = *(s8 *) ((u8 *) v5);
                if (v30 != 0x23) {
                    if (v30 != 0x7e && v30 != 0x25) {
                        *(u8 *) ((u8 *) b52) = func_0202cf70((u8 *) v5);
                        func_0202ad48((u8 *) ((s32) b52), v25, v26);
                        *(s32 *) ((u8 *) v22 + v18 * 0x14 + 0x1c) =
                            (s32) func_0202b024(v1, a4, *(u8 *) ((u8 *) b52), v28, v27);
                        v31 = *(s8 *) ((u8 *) v5);
                        if (v31 == 0x69 || v31 == 0x20 || v31 == 0x2e || v31 == 0x27) {
                            v19 += 2;
                        }
                        func_0202b014((struct Unk0210bc6c *) (*(s32 *) ((u8 *) v22 + v18 * 0x14 + 0x1c)),
                                      (s16) ((s16) (v6 + v3 * (v18 - *(u16 *) ((u8 *) v22 + 0xa))) - v19), v7, v8);
                        v32 = *(s8 *) ((u8 *) v5);
                        if (v32 == 0x69 || v32 == 0x20 || v32 == 0x2e || v32 == 0x27) {
                            v19 += 2;
                        }
                        v33 = *(s32 *) ((u8 *) v22 + v18 * 0x14 + 0x1c);
                        v34 = a6;
                        v5++;
                        *(u16 *) ((u8 *) v33 + 0x18) = v21 + *(u16 *) ((u8 *) v33 + 0x18);
                        if (v34 >= 0) {
                            *(u16 *) ((u8 *) *(s32 *) ((u8 *) v22 + v18 * 0x14 + 0x1c) + 0x1a) = v29;
                        }
                    } else {
                        v21 = v30 == 0x23 ? 0 : v30 == 0x7e ? 0x142 : 0xa1;
                        v5++;
                        v18--;
                    }
                } else {
                    v21 = 0;
                    v5++;
                    v18--;
                }
            } else {
                break;
            }
            v18++;
        } while ((u32) v18 < (u32) (v10 + *(u16 *) ((u8 *) v22 + 0xa)));
    }
    *(u16 *) ((u8 *) v20) += (u16) v10;
}

s32 func_0202cf70(u8 *a0) {
    u32 v1;

    v1 = *a0;
    if (v1 >= 0x20 && v1 <= 0x7f) {
        return (v1 - 0x20) & 0xff;
    }
    if (v1 >= 0xbf && v1 <= 0xfc) {
        return ((v1 - 0xbf) & 0xff) + 0x60 & 0xff;
    }
    return 0x60;
}

s32 func_0202cf28(void) {
    s32 v1;
    struct Unk0202e6ac *v2;

    OS_EnableIrqMask(0x40000);
    FS_Init(3);
    v1 = func_02009cfc(0, 0);
    v2 = func_0202e6ac(v1, 0, 0x10);
    data_020e8358 = v2;
    return func_02009cfc(v2, v1);
}

NNSG2dBinaryFileHeader *func_0202cefc(u8 *a0, s32 a1) {
    NNSG2dBinaryFileHeader *v1;

    v1 = func_0202cdc0(a0, a1);
    if (v1 == 0) {
        return 0;
    }
    while (func_0202cd5c(v1) == 0) {
    }
    return v1;
}

// non-matching: size: 8 bytes larger (0x144 vs 0x13c); 51 words differ (first +0xc)
NNSG2dBinaryFileHeader *func_0202cdc0(u8 *a0, s32 a1) {
    u8 *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    u8 b0[260];

    func_0202cc6c();
    func_020537c4((void *) ((s32) b0), 0, 0x100);
    func_020537ac((u8 *) ((s32) b0), a0);
    v1 = func_02053788((u8 *) ((s32) b0), (u8 *) ((s32) data_020afa4c));
    if (v1 != 0) {
        *(u8 *) (v1) = func_0202f6d0() + 0x30;
    }
    v2 = func_0202cc6c();
    if (v2 == -1) {
        func_02006440();
    }
    v3 = v2 * 0x50 + (s32) data_020e835c;
    func_020537c4((void *) v3, 0, 0x50);
    func_02009c90((struct Unk02009c90 *) (v3 + 8));
    if (FS_OpenFile((FSFile *) (v3 + 8), (char *) ((s32) b0)) != 0) {
        v4 = *(s32 *) ((u8 *) data_020e838c + v2 * 0x50) - *(s32 *) ((u8 *) data_020e8388 + v2 * 0x50);
        if (a1 == 0) {
            v5 = v2 * 0x50 + (s32) data_020e8360;
            *(s32 *) ((u8 *) data_020e8360 + v2 * 0x50) = (s32) func_0202e6ac(v4, 0, 0x10);
        } else {
            v5 = v2 * 0x50 + (s32) data_020e8360;
            *(s32 *) ((u8 *) data_020e8360 + v2 * 0x50) = (s32) func_0202e6ac(v4, 0, -0x10);
        }
        func_02009818((void *) (v2 * 0x50 + (s32) data_020e835c + 8), (void *) (*(s32 *) ((u8 *) v5)), v4);
        *(s32 *) ((u8 *) data_020e835c + v2 * 0x50) = 1;
    }
    return (NNSG2dBinaryFileHeader *) (*(s32 *) ((u8 *) data_020e8360 + v2 * 0x50));
}

// non-matching: size: 12 bytes smaller (0x58 vs 0x64); 6 words differ (first +0x2c)
NNSG2dBinaryFileHeader *func_0202cd5c(NNSG2dBinaryFileHeader *a0) {
    s32 v1;
    s32 v2;

    v1 = func_0202cc38(a0);
    if (v1 != -1) {
        v2 = (*(s32 *) ((u8 *) data_020e8370 + v1 * 0x50) & 1) != 0;
        if (v2 == 0) {
            FS_CloseFile((FSFile *) (v1 * 0x50 + (s32) data_020e835c + 8));
            return a0;
        }
    }
    return 0;
}

// non-matching: size, frame: 12 bytes larger (0x60 vs 0x54); 16 words differ (first +0x0)
void func_0202cd08(void *a0) {
    s32 v1;
    void *v2;

    v1 = func_0202cc38(a0);
    if (v1 == -1) {
        return;
    }
    v2 = data_020e8360[v1].mUnk_00;
    if (v2 != 0) {
        func_0202e680(v2);
        data_020e8360[v1].mUnk_00 = 0;
    }
    data_020e835c[v1].mUnk_00 = 0;
}

// non-matching: size, frame: 12 bytes smaller (0x60 vs 0x6c); 16 words differ (first +0x0)
void func_0202cc9c(s32 *a0) {
    s32 v1;
    void *v2;

    v1 = func_0202cc38((NNSG2dBinaryFileHeader *) (*a0));
    if (v1 == -1) {
        return;
    }
    v2 = data_020e8360[v1].mUnk_00;
    if (v2 != 0) {
        func_0202e680(v2);
        data_020e8360[v1].mUnk_00 = 0;
    }
    *a0 = 0;
    data_020e835c[v1].mUnk_00 = 0;
}

s32 func_0202cc6c(void) {
    struct Unk020e835c *v1;
    s32 v2;

    v1 = data_020e835c;
    v2 = 0;
    do {
        if (v1->mUnk_00 == 0) {
            return v2;
        }
        v2++;
        v1++;
    } while (v2 < 0x28);
    return -1;
}

s32 func_0202cc38(NNSG2dBinaryFileHeader *a0) {
    s32 v2;
    struct Unk020e835c *v1;

    v1 = data_020e835c;
    v2 = 0;
    do {
        if (v1->mUnk_04 == a0) {
            return v2;
        }
        v2++;
        v1++;
    } while (v2 < 0x28);
    return -1;
}

void func_0202cc20(s32 a0) {
    func_0202cbfc(a0);
    func_0202cbd8(a0);
}

void func_0202cbfc(s32 a0) {
    data_020e834c = a0;
    GXx_SetMasterBrightness_((vu16 *) 0x400006c, a0);
}

void func_0202cbd8(s32 a0) {
    data_020e8350 = a0;
    GXx_SetMasterBrightness_((vu16 *) 0x400106c, a0);
}

void func_0202caf0(void) {
    struct Unk0202caf0Z *v1;
    s32 v2;

    v1 = func_0202f368();
    if (v1->mUnk_1c == 0) {
        data_020e8354 = 1;
        v1->mUnk_1c = 1;
        v1->mUnk_14 = (s32(*)()) func_0202cac4;
    }
    if (v1->mUnk_22 != 0) {
        v1->mUnk_1c = v1->mUnk_1c + 1;
        if (v1->mUnk_1c % v1->mUnk_22 != 0) {
            return;
        }
    }
    v2 = data_020e8350 - 1;
    data_020e834c = data_020e834c - 1;
    data_020e8350 = v2;
    func_0202ad64(&data_020e834c, -0x10, 0x10);
    func_0202ad64(&data_020e8350, -0x10, 0x10);
    GXx_SetMasterBrightness_((vu16 *) 0x400006c, data_020e834c);
    GXx_SetMasterBrightness_((vu16 *) 0x400106c, data_020e8350);
    if (data_020e834c <= 0) {
        v1->mUnk_10 = 1;
    }
}

void func_0202cac4(void) {
    data_020e8354 = 0;
    data_020e834c = 0;
    data_020e8350 = 0;
}

s32 func_0202cab4(void) {
    return data_020e8354;
}

s32 func_0202ca14(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = data_020e834c;
    if (v1 < 0x10) {
        data_020e834c = v1 + 1;
    }
    v2 = data_020e8350;
    if (v2 < 0x10) {
        data_020e8350 = v2 + 1;
    }
    func_0202ad64(&data_020e834c, -0x10, 0x10);
    func_0202ad64(&data_020e8350, -0x10, 0x10);
    GXx_SetMasterBrightness_((vu16 *) 0x400006c, data_020e834c);
    GXx_SetMasterBrightness_((vu16 *) 0x400106c, data_020e8350);
    v3 = data_020e8350;
    v4 = data_020e834c;
    if (v4 >= v3) {
        v4 = v3;
    }
    return v4;
}

s32 func_0202c950(s32 a0) {
    s32 v1;
    s32 v2;
    s32 v3;

    v1 = data_020e834c;
    if (func_0202cab4() == 0) {
        if ((a0 & 1) != 0) {
            v2 = data_020e834c;
            if (v2 > 0) {
                data_020e834c = v2 - 1;
            }
            func_0202ad64(&data_020e834c, -0x10, 0x10);
            GXx_SetMasterBrightness_((vu16 *) 0x400006c, data_020e834c);
            v1 = data_020e834c;
        }
        if ((a0 & 2) != 0) {
            v3 = data_020e8350;
            if (v3 > 0) {
                data_020e8350 = v3 - 1;
            }
            func_0202ad64(&data_020e8350, -0x10, 0x10);
            GXx_SetMasterBrightness_((vu16 *) 0x400106c, data_020e8350);
            v1 = data_020e8350;
        }
    }
    return v1;
}

void func_0202c918(void) {
    data_020e82a4 = &data_020e82ac;
    data_020e82a0 = &data_020e82ac;
    data_020e82a8 = &data_020e834c;
}

void func_0202c890(void) {
    s32 v1;
    struct Unk0202c610 *v2;

    G3X_Reset();
    v1 = 0;
    *(volatile s32 *) 0x4000440 = v1;
    *(volatile s32 *) 0x4000454 = v1;
    *(volatile s32 *) 0x4000440 = 2;
    *(volatile s32 *) 0x4000454 = v1;
    v2 = &data_020e82ac;
    *(volatile s32 *) 0x4000444 = v1;
    do {
        if (v2->mUnk_00 != 0) {
            func_0202c648(v2);
        }
        v1++;
        v2++;
    } while (v1 < 4);
    *(volatile s32 *) 0x4000448 = 1;
    func_0207713c();
}

// non-matching: regs, order: 65 words differ (first +0x1c)
void func_0202c648(struct Unk0202c610 *a0) {
    struct Unk0202c610 *v1;
    struct Unk0202c610 *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s16 v9;
    s32 v10;
    s16 v11;
    s32 v12;
    u16 v13;
    u16 v14;
    u16 v15;
    u16 v16;

    if (func_0202c610(a0) != 0) {
        v1 = a0;
        *(volatile s32 *) 0x40004a4 = (v1->mUnk_0e << 0x18) | 0xc0 | (v1->mUnk_1c << 0x10);
        v2 = a0;
        v3 = 0x60 - v2->mUnk_08 << 0xc;
        v4 = 0x60 - v2->mUnk_0c << 0xc;
        v5 = v2->mUnk_06 - 0x80 << 0xc;
        v6 = v2->mUnk_0a - 0x80 << 0xc;
        v7 = v2->mUnk_00;
        v8 = v5 + ((u32) (v5 >> 6) >> 0x19) << 9 >> 0x10;
        v9 = v3 / 0x60;
        v10 = v6 + ((u32) (v6 >> 6) >> 0x19) << 9 >> 0x10;
        v11 = v4 / 0x60;
        switch (v7) {
            case 1:
                *(volatile s32 *) 0x4000500 = 0;
                *(volatile s32 *) 0x4000480 = a0->mUnk_1e;
                v12 = (u16) v8 | (u16) v9 << 0x10;
                *(volatile s32 *) 0x400048c = v12;
                *(volatile s32 *) 0x400048c = 0;
                *(volatile s32 *) 0x4000480 = a0->mUnk_20;
                *(volatile s32 *) 0x400048c = (u16) v10 | (u16) v11 << 0x10;
                *(volatile s32 *) 0x400048c = 0;
                *(volatile s32 *) 0x4000480 = 0;
                *(volatile s32 *) 0x400048c = v12;
                *(volatile s32 *) 0x400048c = 1;
                *(volatile s32 *) 0x4000504 = 0;
                break;
            case 2:
                *(volatile s32 *) 0x4000500 = 1;
                v13 = v8;
                *(volatile s32 *) 0x4000480 = a0->mUnk_1e;
                v14 = v9;
                *(volatile s32 *) 0x400048c = v13 | (v14 << 0x10);
                *(volatile s32 *) 0x400048c = 0;
                v15 = v10;
                *(volatile s32 *) 0x4000480 = a0->mUnk_20;
                *(volatile s32 *) 0x400048c = v15 | (v14 << 0x10);
                *(volatile s32 *) 0x400048c = 0;
                v16 = v11;
                *(volatile s32 *) 0x4000480 = a0->mUnk_22;
                *(volatile s32 *) 0x400048c = v15 | (v16 << 0x10);
                *(volatile s32 *) 0x400048c = 0;
                *(volatile s32 *) 0x4000480 = a0->mUnk_24;
                *(volatile s32 *) 0x400048c = v13 | (v16 << 0x10);
                *(volatile s32 *) 0x400048c = 0;
                *(volatile s32 *) 0x4000504 = 0;
                break;
        }
    }
    if ((a0->mUnk_04 & 4) == 0) {
        return;
    }
    func_0202c5e4((s32 *) (&a0));
}
