#include "main/code_02063be0.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020517bc.h"
#include "main/code_020552c0.h"
#include "main/code_0205b34c.h"
#include "main/code_0205d8ec.h"
#include "main/code_02062f34.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

void func_020646ec(void) {
    struct Unk020646ecX *v1;
    struct Unk020552c0Z *v2;
    struct Unk020552c0Z *v3;
    s32 v4;

    v1 = func_0202f368();
    v1->mUnk_54 = func_0202b024(1, &data_02112994, 0, -1, 0);
    v1->mUnk_54->mUnk_06 = 0x80;
    v1->mUnk_54->mUnk_08 = 0x80;
    v1->mUnk_54->mUnk_0a = 0x16;
    v1->mUnk_54->mUnk_1a = 0;
    v1->mUnk_58 = func_0202b024(1, &data_02112994, 1, -1, 0);
    v1->mUnk_58->mUnk_06 = 0x80;
    v1->mUnk_58->mUnk_08 = 0x80;
    v1->mUnk_58->mUnk_0a = 0x14;
    v1->mUnk_58->mUnk_1a = 0;
    v1->mUnk_5c = func_0202b024(1, &data_02112994, 9, -1, 0);
    v1->mUnk_5c->mUnk_06 = 0x40;
    v1->mUnk_5c->mUnk_08 = 0x30;
    v1->mUnk_5c->mUnk_0a = 0x1e;
    v2 = func_0202b024(1, &data_021129fc, 0, -1, 0);
    v2->mUnk_06 = 0x40;
    v2->mUnk_08 = 0x30;
    v2->mUnk_0a = 0x28;
    v3 = func_0202b024(1, &data_021129fc, 4, -1, 0);
    v3->mUnk_06 = 0xc0;
    v3->mUnk_08 = 0x30;
    v3->mUnk_0a = 0x28;
    for (v4 = 0; v4 < 5; v4++) {
        v1->mUnk_1c[v4] = func_0202f564((s32(*)()) func_02064668, 0x10);
        v1->mUnk_1c[v4]->mUnk_20 = (struct Unk0206c5e8W *) v4;
    }
}

void func_02064668(void) {
    struct Unk02064668Y *v1;

    v1 = func_0202f368();
    v1->mUnk_1c = func_0202b024(1, &data_02112994, 4, -1, 0);
    v1->mUnk_1c->mUnk_06 = (v1->mUnk_20 << 2) + 0xb8;
    v1->mUnk_1c->mUnk_08 = 0x30;
    v1->mUnk_1c->mUnk_0a = v1->mUnk_20 + 0x1e;
    v1->mUnk_14 = (s32(*)()) func_0206462c;
    v1->mUnk_00 = (s32(*)()) func_0206463c;
}

void func_0206463c(void) {
    struct Unk0205df24Y *v1;

    v1 = func_0202f368();
    if (v1->mUnk_24 == 1) {
        v1->mUnk_1c->mUnk_1a = 0;
        v1->mUnk_24 = 0;
    }
}

void func_0206462c(s32 a0) {
    func_0202b1a0((struct Unk0206dd7c **) (a0 + 0x1c));
}

void func_020645fc(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = (s32(*)()) func_0206458c;
}

void func_0206458c(void) {
    struct Unk0206458cZ *v1;

    v1 = func_0202f368();
    data_020bd638[v1->mUnk_64]();
    if (v1->mUnk_64 == 6 || func_02038374() != 2) {
        if (func_020197fc()->mUnk_16 == 4) {
            return;
        }
        if (v1->mUnk_60 != 5) {
            return;
        }
    }
    v1->mUnk_70 = 0;
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_020644e0;
}

void func_020644e0(void) {
    struct Unk020644e0Z *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = func_0202f368();
    v2 = func_020197fc();
    if (v1->mUnk_70 == 0) {
        if (v2->mUnk_16 == 4) {
            v2->mUnk_30.mUnk_02 = v1->mUnk_60;
            v2->mUnk_30.mUnk_04 = 2;
            func_02019818(0);
        } else {
            v3 = v1->mUnk_60;
            if (v3 == 5) {
                func_02019818(0);
            } else if (v3 >= 4) {
                func_02019818(1);
            } else {
                func_02019818(2);
            }
        }
    }
    v1->mUnk_70 = v1->mUnk_70 + 1;
    if (func_02019808() == 3) {
        data_0211298c = (s32(*)()) func_02019c34;
        v1->mUnk_10 = 1;
    }
}

void func_02064454(void) {
    struct Unk02064454X *v1;

    v1 = func_0202f368();
    if (v1->mUnk_70 == 0) {
        func_0206dd6c(0xc0, 0x30);
        v1->mUnk_70 = 1;
    }
    if (func_0202ac30(v1->mUnk_1c[0]->mUnk_1c, 0) == 0) {
        return;
    }
    func_0202ec14(0xb);
    v1->mUnk_70 = 0;
    if (func_020197fc()->mUnk_16 != 4) {
        v1->mUnk_1c[v1->mUnk_60]->mUnk_24 = 1;
    }
    v1->mUnk_54->mUnk_1a = 0x1f;
    v1->mUnk_64 = 1;
}

void func_020643b8(void) {
    struct Unk020643b8Y *v1;

    v1 = func_0202f368();
    if (v1->mUnk_70 == 0) {
        func_0206dd6c(0x40, 0x30);
        v1->mUnk_70 = 1;
    }
    if (func_0202ac30(v1->mUnk_5c, 0) == 0) {
        return;
    }
    func_0202ec14(0xb);
    v1->mUnk_70 = 0;
    func_0206dc78(4);
    v1->mUnk_58->mUnk_1a = 0x1f;
    v1->mUnk_30 = func_0202f564((s32(*)()) func_02064344, 0x10);
    if (data_02112990 != 2) {
        v1->mUnk_64 = 2;
    } else {
        v1->mUnk_64 = 3;
    }
}

void func_02064344(void) {
    struct Unk0205bba8Y *v1;

    v1 = func_0202f368();
    v1->mUnk_1c = func_0202b024(1, &data_02112994, 8, -1, 0);
    v1->mUnk_1c->mUnk_06 = 0x80;
    v1->mUnk_1c->mUnk_08 = 0x80;
    v1->mUnk_1c->mUnk_1a = 0;
    v1->mUnk_14 = (s32(*)()) func_0206424c;
    v1->mUnk_00 = (s32(*)()) func_0206425c;
}

// non-matching: regs, order: 14 words differ (first +0x8c)
void func_0206425c(void) {
    struct Unk0205ba0cY *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = func_0202f368();
    v2 = v1->mUnk_20;
    if (v2 > 0) {
        if (v2 == 1) {
            v1->mUnk_1c->mUnk_1a = 0;
            v1->mUnk_20 = v1->mUnk_20 + 1;
            return;
        }
        if (v2 == 3) {
            v1->mUnk_24 = 0;
            v1->mUnk_20 = 0;
            return;
        }
        if (v2 != 4) {
            return;
        }
        func_0202c03c(v1->mUnk_1c, 6);
        v1->mUnk_1c->mUnk_06 = 0x80;
        v1->mUnk_1c->mUnk_08 = 0x80;
        v1->mUnk_24 = 0;
        v1->mUnk_20 = 0;
        return;
    }
    v1->mUnk_24 = v1->mUnk_24 + 1;
    if (v1->mUnk_24 >= 0x20) {
        v1->mUnk_24 = 0;
    }
    v3 = v1->mUnk_24 << 0xf;
    v4 = (s16) ((struct Unk0206425cX *) data_0207c53c)[v3 + ((u32) (v3 >> 4) >> 0x1b) >> 9].mUnk_00 * 0x1f;
    v1->mUnk_1c->mUnk_1a = v4 / 0x1000;
}

void func_0206424c(s32 a0) {
    func_0202b1a0((struct Unk0206dd7c **) (a0 + 0x1c));
}

// non-matching: regs, order: 79 words differ (first +0x10)
void func_02063f5c(void) {
    struct Unk02063c4cY *v1;
    s32 v2;
    struct Unk0211399c *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    u16 v7;
    struct Unk0202f35c *v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    u16 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    s32 v17;
    s32 v18;
    s32 v19;
    s32 v20;
    s32 v21;
    s32 v22;
    s32 v23;
    s32 v24;
    s32 v25;
    u16 v26;
    u16 v27;
    struct Unk0202f35c *v28;

    v1 = func_0202f368();
    v2 = v1->mUnk_68;
    v3 = func_0206e770();
    if (v2 == 0) {
        if (func_0206e764()->mUnk_04 != 1) {
            return;
        }
        v4 = v3->mUnk_02 - 0x80;
        v5 = v3->mUnk_00 - 0x80;
        v6 = v5 * v5 + v4 * v4;
        if (v6 > 0xe10) {
            return;
        }
        if (v6 < 0x400) {
            return;
        }
        v7 = FX_Atan2Idx(v4, v5) + 0x8000;
        if (v7 > 0x1000) {
            return;
        }
        func_0202ec14(0x1c);
        v8 = func_0202f564((s32(*)()) func_02063be0, 0x10);
        v8->mUnk_28 = v3->mUnk_00;
        v8->mUnk_2c = (s32 *) v3->mUnk_02;
        v1->mUnk_68 = 1;
        v1->mUnk_6a = v7;
        v1->mUnk_6c = v3->mUnk_00;
        v1->mUnk_6e = v3->mUnk_02;
        v1->mUnk_30->mUnk_20 = 1;
        return;
    }
    if (v2 == 1) {
        if (v3->mUnk_04 != 1) {
            v1->mUnk_68 = 0;
            v1->mUnk_30->mUnk_20 = 3;
        } else {
            v9 = v3->mUnk_02 - 0x80;
            v10 = v3->mUnk_00 - 0x80;
            v11 = v10 * v10 + v9 * v9;
            if (v11 <= 0xe10 && v11 >= 0x400) {
                v12 = v1->mUnk_6a;
                v13 = FX_Atan2Idx(v9, v10) + 0x8000;
                if (v13 >= v12 - 0x400 && v13 - v12 <= 0x8000) {
                    if (v13 >= 0x7800 && v13 <= 0x9000) {
                        v1->mUnk_68 = 2;
                    }
                    v1->mUnk_6a = v13;
                    v14 = v3->mUnk_00 - v1->mUnk_6c;
                    v15 = v3->mUnk_02 - v1->mUnk_6e;
                    v16 = v14 * v14 + v15 * v15;
                    v17 = FX_Atan2Idx(v15, v14);
                    v18 = 0;
                    if (v16 > 0) {
                        v19 = ((s16 *) data_0207c53c)[(v17 >> 4 << 1) + 1];
                        v20 = ((s16 *) data_0207c53c)[v17 >> 4 << 1];
                        if (v16 > 0) {
                            v21 = v19 << 2;
                            v22 = v20 << 2;
                            v23 = 0;
                            v24 = 0;
                            v25 = 0x10;
                            do {
                                v26 = v1->mUnk_6c + v23 / 0x1000;
                                v27 = v1->mUnk_6e + v24 / 0x1000;
                                v28 = func_0202f564((s32(*)()) func_02063be0, v25);
                                v18 += 4;
                                v28->mUnk_28 = v26;
                                v28->mUnk_2c = (s32 *) v27;
                                v23 += v21;
                                v24 += v22;
                            } while (v16 > v18 * v18);
                        }
                    }
                    v1->mUnk_6c = v3->mUnk_00;
                    v1->mUnk_6e = v3->mUnk_02;
                } else {
                    v1->mUnk_68 = 0;
                    v1->mUnk_30->mUnk_20 = 3;
                }
            } else {
                v1->mUnk_68 = 0;
                v1->mUnk_30->mUnk_20 = 3;
            }
        }
        if (v1->mUnk_68 == 1) {
            return;
        }
        func_0202ebc4(0x1c);
        return;
    }
    v1->mUnk_70 = v1->mUnk_70 + 1;
    if (v1->mUnk_70 != 0x20) {
        return;
    }
    v1->mUnk_70 = 0;
    v1->mUnk_68 = 0;
    v1->mUnk_30->mUnk_20 = 4;
    v1->mUnk_64 = 4;
}

// non-matching: regs, order: 15 words differ (first +0x10)
void func_02063c4c(void) {
    struct Unk02063c4cY *v1;
    s32 v2;
    struct Unk0211399c *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    u16 v9;
    struct Unk0202f35c *v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    u16 v16;
    s32 v17;
    s32 v18;
    s32 v19;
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
    u16 v31;
    u16 v32;
    struct Unk0202f35c *v33;

    v1 = func_0202f368();
    v2 = v1->mUnk_68;
    v3 = func_0206e770();
    if (v2 == 0) {
        if (func_0206e764()->mUnk_04 != 1) {
            return;
        }
        v4 = v3->mUnk_02;
        v5 = v3->mUnk_00 - 0x80;
        v6 = v4 - 0x80;
        v7 = v5 < 0 ? -v5 : v5;
        v8 = v7 - 0x40;
        if (v6 > 0) {
            return;
        }
        if (v6 <= v8) {
            return;
        }
        if (v5 * v5 + v6 * v6 < 0x240) {
            return;
        }
        v9 = FX_Atan2Idx(v6, v5) + 0x8000;
        if (v9 > 0x1000) {
            return;
        }
        func_0202ec14(0x1c);
        v10 = func_0202f564((s32(*)()) func_02063be0, 0x10);
        v10->mUnk_28 = v3->mUnk_00;
        v10->mUnk_2c = (s32 *) v3->mUnk_02;
        v1->mUnk_68 = 1;
        v1->mUnk_6a = v9;
        v1->mUnk_6c = v3->mUnk_00;
        v1->mUnk_6e = v3->mUnk_02;
        v1->mUnk_30->mUnk_20 = 1;
        return;
    }
    if (v2 == 1) {
        if (v3->mUnk_04 != 1) {
            v1->mUnk_68 = 0;
            v1->mUnk_30->mUnk_20 = 3;
        } else {
            v11 = v3->mUnk_02;
            v12 = v3->mUnk_00 - 0x80;
            v13 = v12 < 0 ? -v12 : v12;
            v14 = v11 - 0x80;
            v15 = v13 - 0x40;
            if (v14 <= 0 && v14 > v15 && v12 * v12 + v14 * v14 >= 0x240) {
                v16 = FX_Atan2Idx(v14, v12) + 0x8000;
                v17 = v1->mUnk_6c - 2;
                v18 = v3->mUnk_00;
                if (v18 < v17) {
                    v1->mUnk_68 = 0;
                    v1->mUnk_30->mUnk_20 = 3;
                } else {
                    if (v12 >= 0x28) {
                        v1->mUnk_68 = 2;
                    }
                    v1->mUnk_6a = v16;
                    v19 = v3->mUnk_02 - v1->mUnk_6e;
                    v20 = v3->mUnk_00 - v1->mUnk_6c;
                    v21 = v20 * v20 + v19 * v19;
                    v22 = FX_Atan2Idx(v19, v20);
                    v23 = 0;
                    if (v21 > 0) {
                        v24 = ((s16 *) data_0207c53c)[(v22 >> 4 << 1) + 1];
                        v25 = ((s16 *) data_0207c53c)[v22 >> 4 << 1];
                        if (v21 > 0) {
                            v26 = v24 << 2;
                            v27 = v25 << 2;
                            v28 = 0;
                            v29 = 0;
                            v30 = 0x10;
                            do {
                                v31 = v1->mUnk_6c + v28 / 0x1000;
                                v32 = v1->mUnk_6e + v29 / 0x1000;
                                v33 = func_0202f564((s32(*)()) func_02063be0, v30);
                                v23 += 4;
                                v33->mUnk_28 = v31;
                                v33->mUnk_2c = (s32 *) v32;
                                v28 += v26;
                                v29 += v27;
                            } while (v21 > v23 * v23);
                        }
                    }
                    v1->mUnk_6c = v3->mUnk_00;
                    v1->mUnk_6e = v3->mUnk_02;
                }
            } else {
                v1->mUnk_68 = 0;
                v1->mUnk_30->mUnk_20 = 3;
            }
        }
        if (v1->mUnk_68 == 1) {
            return;
        }
        func_0202ebc4(0x1c);
        return;
    }
    v1->mUnk_70 = v1->mUnk_70 + 1;
    if (v1->mUnk_70 != 0x20) {
        return;
    }
    v1->mUnk_70 = 0;
    v1->mUnk_68 = 0;
    v1->mUnk_30->mUnk_20 = 4;
    v1->mUnk_64 = 4;
}

void func_02063be0(void) {
    struct Unk02063be0Y *v1;

    v1 = func_0202f368();
    v1->mUnk_1c = func_0202b024(1, &data_02112994, 7, -1, 0);
    v1->mUnk_1c->mUnk_06 = v1->mUnk_28;
    v1->mUnk_1c->mUnk_08 = v1->mUnk_2c;
    v1->mUnk_1c->mUnk_0a = 0xb;
    v1->mUnk_00 = (s32(*)()) func_02063b84;
}
