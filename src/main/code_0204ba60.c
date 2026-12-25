#include "main/code_0204ba60.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02033f08.h"
#include "main/code_02034b08.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02038748.h"
#include "main/code_02039334.h"
#include "main/code_02049618.h"
#include "main/code_0204a7e4.h"
#include "main/code_0204b3a0.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_0204c70c(void) {
    struct Unk0204c70cZ *v1;

    v1 = func_0202f368();
    v1->mUnk_24 = 0;
    v1->mUnk_28 = 0;
    v1->mUnk_34 = 0;
    v1->mUnk_2c = 0;
    func_0204c548();
    func_0204c3d0();
    v1->mUnk_00 = (s32(*)()) func_0204c6dc;
}

void func_0204c6dc(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = (s32(*)()) func_0204c54c;
}

// non-matching: size: 8 bytes smaller (0x188 vs 0x190); 19 words differ (first +0x134)
void func_0204c54c(void) {
    struct Unk02039d00Z *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    struct Unk020b9ba8 *v9;
    struct Unk0210bc6c *v10;

    v1 = func_0202f368();
    func_0206e764();
    func_02038384(1);
    v2 = 0;
    if (data_0210fec0->mUnk_00 > 0) {
        v3 = 1;
        v4 = 0;
        v5 = 0;
        v6 = 0;
        v7 = -1;
        do {
            func_0202dcb0(3, data_0210fec4);
            v8 = v2 + 7;
            data_0210fed0[v8] = func_0202b024(v3, &data_0210ff28, v7, v4, 8);
            v9 = data_0210fec0;
            func_0202bfe4(data_0210fed0[v8], v9->mUnk_04[v2 % v9->mUnk_00]);
            v10 = data_0210fed0[v1->mUnk_34];
            func_0202b014(data_0210fed0[v8], (s16) (v10->mUnk_06 + data_0210fec0->mUnk_2c[v2].mUnk_00),
                          (s16) (v10->mUnk_08 + data_0210fec0->mUnk_2c[v2].mUnk_02), v5);
            v2++;
            data_0210fed0[v8]->mUnk_1a = v6;
        } while (v2 < data_0210fec0->mUnk_00);
    }
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0xe000) | 0x8000;
    reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f00) | 0x1700 | 0x2000;
    reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0xd | 0x20;
    func_0204bc10(data_0210fec0->mUnk_04[0]);
    v1->mUnk_2c = 0;
    v1->mUnk_00 = (s32(*)()) func_0204bf10;
}

s32 func_0204c548(s32 a0) {
    return a0;
}

// non-matching: size, frame: 28 bytes smaller (0x15c vs 0x178); 49 words differ (first +0x4)
void func_0204c3d0(void) {
    struct Unk02039ad4Z *v1;
    s32 v2;
    struct Unk02039ad4Z *v3;
    s32 v4;
    s32 v5;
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

    v1 = func_0202f368();
    v2 = v1->mUnk_30;
    v3 = v1;
    v4 = v2 == 0 ? 0 : 0x10;
    v5 = 0;
    if (v2 + 1 > 0) {
        v6 = 0x82 - v4;
        v7 = 5;
        v8 = 1;
        v9 = 4;
        v10 = 0;
        v11 = 0;
        v12 = 0;
        v13 = 2;
        do {
            v14 = v5 + 0x11;
            ((s32 *) data_0210fed0)[v14] = (s32) func_0202b024(3, &data_0210ff90, v7, -1, v11);
            v15 = v6 + (v10 << 1);
            func_0202b014((struct Unk0210bc6c *) ((s32 *) data_0210fed0)[v14], (s16) v15, 0x50, v8);
            func_0202bd2c((struct Unk0202bd2cY *) ((s32 *) data_0210fed0)[v14]);
            ((s32 *) data_0210fed0)[v5] = (s32) func_0202b024(3, &data_0210ff90, v9, -1, v12);
            func_0202b014((struct Unk0210bc6c *) ((s32 *) data_0210fed0)[v5], (s16) v15, 0x50, v13);
            v5++;
            v10 += v4;
        } while (v5 < v3->mUnk_30 + 1);
    }
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0xe000) | 0x8000;
    reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f00) | 0x1700 | 0x2000;
    reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0xd | 0x20;
}

// non-matching: size: 88 bytes larger (0x518 vs 0x4c0); 164 words differ (first +0xc)
void func_0204bf10(void) {
    struct Unk020b9ba8 *v46;
    struct Unk0202f35c *v45;
    struct Unk020b9ba8 *v44;
    s32 v43;
    s32 v42;
    s32 v41;
    s32 v40;
    s32 v39;
    s32 v38;
    s32 v37;
    s32 v36;
    s32 v35;
    s32 v34;
    s32 v33;
    s32 v32;
    s32 v31;
    s32 v30;
    s32 v29;
    s32 v28;
    s32 v27;
    s32 v26;
    struct Unk020b9ba8 *v25;
    s32 v24;
    s32 v23;
    u16 v22;
    s32 v21;
    s32 v20;
    s32 v19;
    s32 v18;
    s32 v17;
    s32 v16;
    s32 v15;
    s32 v14;
    s32 v13;
    s32 v12;
    s32 v11;
    s32 v10;
    s32 v9;
    s32 v8;
    s32 v7;
    struct Unk020b9ba8 *v6;
    s32 v5;
    s32 v4;
    struct Unk021139ac *v3;
    struct Unk0211399c *v2;
    struct Unk02039550Z *v1;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = func_0206e764();
    v4 = 0;
    v5 = v1->mUnk_28 % data_0210fec0->mUnk_00 + 7;
    if (func_02038374() == 2) {
        func_0204bd18();
        return;
    }
    v1->mUnk_2c = v1->mUnk_2c + 1;
    if (v3->mUnk_04 == 1) {
        v1->mUnk_36 = v3->mUnk_00;
        v1->mUnk_38 = v3->mUnk_02;
    }
    v6 = data_0210fec0;
    v7 = v6->mUnk_04[v1->mUnk_28 % v6->mUnk_00];
    if (v7 == 0) {
        if (v2->mUnk_04 == 1) {
            v36 = v2->mUnk_00;
            if (data_0210fec8.mUnk_00 <= v36 && v36 <= data_0210fec8.mUnk_04) {
                v37 = data_0210fec8.mUnk_02 + 0xa;
                v38 = v2->mUnk_02;
                if (v38 < v37) {
                    v1->mUnk_24 = v1->mUnk_24 | 4;
                }
                v39 = data_0210fec8.mUnk_06 - 0xa;
                v40 = v2->mUnk_02;
                if (v40 > v39) {
                    v1->mUnk_24 = v1->mUnk_24 | 8;
                }
            } else {
                v41 = v1->mUnk_24;
                if ((v41 & 4) != 0) {
                    v1->mUnk_24 = v41 & 0xfffb;
                }
                v42 = v1->mUnk_24;
                if ((v42 & 8) != 0) {
                    v1->mUnk_24 = v42 & 0xfff7;
                }
            }
        } else {
            v41 = v1->mUnk_24;
            if ((v41 & 4) != 0) {
                v1->mUnk_24 = v41 & 0xfffb;
            }
            v42 = v1->mUnk_24;
            if ((v42 & 8) != 0) {
                v1->mUnk_24 = v42 & 0xfff7;
            }
        }
    } else if (v7 == 1) {
        if (v2->mUnk_04 == 1) {
            v8 = v2->mUnk_02;
            if (data_0210fec8.mUnk_02 <= v8 && v8 <= data_0210fec8.mUnk_06) {
                v9 = data_0210fec8.mUnk_00 + 0xa;
                v10 = v2->mUnk_00;
                if (v10 < v9) {
                    v1->mUnk_24 = v1->mUnk_24 | 4;
                }
                v11 = data_0210fec8.mUnk_04 - 0xa;
                v12 = v2->mUnk_00;
                if (v12 > v11) {
                    v1->mUnk_24 = v1->mUnk_24 | 8;
                }
            } else {
                v13 = v1->mUnk_24;
                if ((v13 & 4) != 0) {
                    v1->mUnk_24 = v13 & 0xfffb;
                }
                v14 = v1->mUnk_24;
                if ((v14 & 8) != 0) {
                    v1->mUnk_24 = v14 & 0xfff7;
                }
            }
        } else {
            v13 = v1->mUnk_24;
            if ((v13 & 4) != 0) {
                v1->mUnk_24 = v13 & 0xfffb;
            }
            v14 = v1->mUnk_24;
            if ((v14 & 8) != 0) {
                v1->mUnk_24 = v14 & 0xfff7;
            }
        }
    } else {
        if (v2->mUnk_04 == 1) {
            v15 = v2->mUnk_02;
            if (data_0210fec8.mUnk_02 <= v15 && v15 <= data_0210fec8.mUnk_06) {
                v16 = v2->mUnk_00;
                if (data_0210fec8.mUnk_00 <= v16 && v16 <= data_0210fec8.mUnk_04) {
                    v17 = v1->mUnk_36;
                    if (v16 == v17 && v15 == v1->mUnk_38) {
                        v4 = 1;
                    } else {
                        v18 = v1->mUnk_38;
                        if (v7 != 2) {
                            v19 = 1;
                        }
                        v20 = v16 - v17;
                        v21 = v15 - v18;
                        if (v7 == 2) {
                            v19 = 0;
                        }
                        v22 = v19;
                        v23 = FX_Atan2Idx((s16) v20, (s16) v21);
                        v24 = v22 * 0xffff;
                        if (v24 / 4 <= v23 && v23 <= (v22 + 1) * 0xffff / 4) {
                            v4 = 1;
                        } else {
                            v25 = data_0210fec0;
                            v26 = v25->mUnk_04[v1->mUnk_28 % v25->mUnk_00];
                            if (v26 == 2) {
                                v27 = 2;
                            } else {
                                v27 = 3;
                            }
                            v28 = v27 * 0xffff;
                            if (v28 / 4 <= v23) {
                                v29 = (v27 + 1) * 0xffff;
                                if (v23 <= v29 / 4) {
                                    v4 = 1;
                                }
                            }
                        }
                    }
                    v1->mUnk_36 = v2->mUnk_00;
                    v1->mUnk_38 = v2->mUnk_02;
                }
            }
        }
        if (v4 == 0) {
            v30 = v1->mUnk_24;
            if ((v30 & 4) != 0) {
                v1->mUnk_24 = v30 & 0xfffb;
            }
            v31 = v1->mUnk_24;
            if ((v31 & 8) != 0) {
                v1->mUnk_24 = v31 & 0xfff7;
            }
        } else {
            v32 = data_0210fec8.mUnk_02 + 0xa;
            v33 = v2->mUnk_02;
            if (v33 < v32) {
                v1->mUnk_24 = v1->mUnk_24 | 4;
            }
            v34 = data_0210fec8.mUnk_06 - 0xa;
            v35 = v2->mUnk_02;
            if (v35 > v34) {
                v1->mUnk_24 = v1->mUnk_24 | 8;
            }
        }
    }
    v43 = v1->mUnk_24;
    if ((v43 & 4) == 0) {
        return;
    }
    if ((v43 & 8) == 0) {
        return;
    }
    func_0202ec14(0x57);
    data_0210fed0[v5]->mUnk_1a = 0x1f;
    v44 = data_0210fec0;
    func_0202bfe4(data_0210fed0[v5], v44->mUnk_04[v1->mUnk_28 % v44->mUnk_00] + 5);
    v1->mUnk_28 = v1->mUnk_28 + 1;
    v1->mUnk_24 = v1->mUnk_24 & 0xfffb;
    v1->mUnk_24 = v1->mUnk_24 & 0xfff7;
    v1->mUnk_2c = 0;
    if (v1->mUnk_28 % data_0210fec0->mUnk_00 == 0) {
        v1->mUnk_24 = v1->mUnk_24 | 0x80;
        v1->mUnk_00 = (s32(*)()) func_0204bd80;
        return;
    }
    v45 = func_0202f564((s32(*)()) func_0204be00, 0x15);
    v45->mUnk_1c = &v1->mUnk_24;
    v45->mUnk_20 = (struct Unk0206c5e8W *) v1->mUnk_28;
    v45->mUnk_24 = 0;
    v46 = data_0210fec0;
    func_0204bc10(v46->mUnk_04[v1->mUnk_28 % v46->mUnk_00]);
}

// non-matching: regs, order: 8 words differ (first +0x88)
void func_0204be00(void) {
    struct Unk02039430Z *v1;
    s32 v2;
    s32 v3;
    struct Unk0210bc6c *v4;
    s32 v5;
    s32 v6;
    struct Unk020b9ba8 *v7;

    v1 = func_0202f368();
    func_0206e764();
    v2 = (v1->mUnk_20 - 1) % data_0210fec0->mUnk_00 + 7;
    if ((*v1->mUnk_1c & 0x80) != 0) {
        v1->mUnk_10 = 1;
        return;
    }
    v3 = v1->mUnk_24;
    if (v3 < 0x14) {
        v1->mUnk_24 = v3 + 1;
        if (v1->mUnk_24 != 0x14) {
            return;
        }
        v4 = data_0210fed0[v2];
        v5 = v4->mUnk_06;
        v6 = v4->mUnk_08;
        func_0202b1a0((struct Unk0206dd7c **) (&data_0210fed0[v2]));
        v7 = data_0210fec0;
        data_0210fed0[v2] = func_0202b024(3, &data_0210ff90, 0, -1, 0);
        func_0202c03c(data_0210fed0[v2], v7->mUnk_04[(v1->mUnk_20 - 1) % v7->mUnk_00]);
        func_0202b014(data_0210fed0[v2], v5, v6, 1);
        return;
    }
    v1->mUnk_10 = 1;
}

void func_0204bd80(void) {
    s32 (**v1)();
    struct Unk0210bc6c *v2;

    v1 = func_0202f368();
    *(volatile s32 *) 0x4000000 = *(volatile s32 *) 0x4000000 & ~0xe000;
    func_0202b1a0((struct Unk0206dd7c **) data_0210feec);
    func_0202b1a0((struct Unk0206dd7c **) data_0210fed0);
    v2 = func_0202b024(3, &data_0210ff90, -1, 0, 0);
    (*(struct Unk0204bd80Z *) data_0210fed0).mUnk_10 = v2;
    func_0202b014(v2, 0x82, 0x50, 1);
    *v1 = (s32(*)()) func_0204bd18;
}

void func_0204bd50(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_0204bd18(void) {
    struct Unk02034c84Z *v1;
    s32 v2;

    v1 = func_0202f368();
    v2 = (v1->mUnk_24 & 0x80) != 0 ? 0 : 2;
    func_0203773c(v2);
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_0204bd50;
}

void func_0204bc10(s32 a0) {
    s32 v1;
    struct Unk0210bc6c *v2;

    v1 = ((struct Unk02038e60Z *) func_0202f368())->mUnk_28 % data_0210fec0->mUnk_00 + 7;
    if (a0 == 1) {
        v2 = (*(struct Unk0210fed0 *) data_0210fed0).mUnk_00[v1];
        data_0210fec8.mUnk_02 = v2->mUnk_08 - 8;
        data_0210fec8.mUnk_06 = v2->mUnk_08 + 8;
        data_0210fec8.mUnk_00 = v2->mUnk_06 - 0x20;
        data_0210fec8.mUnk_04 = v2->mUnk_06 + 0x20;
    } else if (a0 == 0) {
        v2 = (*(struct Unk0210fed0 *) data_0210fed0).mUnk_00[v1];
        data_0210fec8.mUnk_02 = v2->mUnk_08 - 0x20;
        data_0210fec8.mUnk_06 = v2->mUnk_08 + 0x20;
        data_0210fec8.mUnk_00 = v2->mUnk_06 - 8;
        data_0210fec8.mUnk_04 = v2->mUnk_06 + 8;
    } else {
        v2 = (*(struct Unk0210fed0 *) data_0210fed0).mUnk_00[v1];
        data_0210fec8.mUnk_02 = v2->mUnk_08 - 0x28;
        data_0210fec8.mUnk_06 = v2->mUnk_08 + 0x28;
        data_0210fec8.mUnk_00 = v2->mUnk_06 - 0x20;
        data_0210fec8.mUnk_04 = v2->mUnk_06 + 0x20;
    }
    v2->mUnk_1a = 0x1f;
}

void func_0204bb48(void) {
    struct Unk02008cf8B *v1;
    s32 v2;

    v1 = func_0202f368();
    v2 = func_020197fc()->mUnk_14;
    if (v2 >= 2) {
        v2 = 1;
    }
    data_0210faa0 = v2;
    data_0210faa4 = &data_020b9878[(s16) v2];
    func_0204ba60();
    func_0204b978();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0206df2c();
    func_020380f0(0);
    func_0202f564((s32(*)()) func_0204b8b4, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_0204bb08;
    func_0202c1a0(1);
}

void func_0204bb08(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0x44; v1++) {
        ((s32 *) data_0210fad8)[v1] = 0;
    }
    func_02034174();
    func_0204b944();
}

s32 func_0204ba60(void) {
    s32 v1;
    u8 b4[28];
    u8 b32[28];

    *(struct Unk0204ba60Z *) ((u8 *) b4) = *(struct Unk0204ba60Z *) ((u8 *) data_02083290);
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4((void *) ((s32) b4), 0);
    func_0202e4c4((void *) ((s32) b32), 0);
    func_0202e404(0, 1, 5, 8, (void *) ((s32) data_020b9968));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}
