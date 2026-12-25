#include "main/code_0201b204.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201b118.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_0206e6a4.h"

void func_0201bdf0(void) {
    s32 v1;

    func_020197fc();
    for (v1 = 0; v1 < 2; v1++) {
        func_0202f564((s32(*)()) func_0201ba0c, 0x10)->mUnk_24 = v1;
    }
}

void func_0201ba0c(void) {
    struct Unk020d3328 *v1;
    struct Unk0201b9cc *v2;
    s32 v3;
    s32 v4;
    struct Unk0210bc6c *v5;
    s32 v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    struct Unk0210bc6c *v10;
    struct Unk0210bc6c *v11;
    s32 v12;
    struct Unk0210bc6c *v13;
    struct Unk0210bc6c *v14;
    struct Unk0210bc6c *v15;
    struct Unk0210bc6c *v16;
    struct Unk0210bc6c *v17;
    s32 v18;
    s32 v19;

    v1 = func_020197fc();
    v2 = func_0202f368();
    v3 = data_020d34c0;
    if (v3 != 0 && (v3 & (1 << v2->mUnk_24)) != 0) {
        data_020d34c0 = 0;
    }
    v4 = v2->mUnk_20;
    switch (v4) {
        case 0:
            data_020d34b4 = 0;
            v2->mUnk_2c = func_0202b024(1, &data_020d34c4, -1, v2->mUnk_24 + 0xa, 1);
            if (v2->mUnk_24 == 0) {
                func_0202b014(v2->mUnk_2c, 0xe, 0x7e, 9);
            } else {
                func_0202b014(v2->mUnk_2c, 0xf2, 0x7e, 9);
            }
            v2->mUnk_2c->mUnk_0e = 0;
            v5 = v2->mUnk_2c;
            v5->mUnk_0c = v5->mUnk_0e;
            if (func_0201b9cc(v2, v1) == 0) {
                v2->mUnk_20 = 3;
            } else {
                v2->mUnk_20 = v2->mUnk_20 + 1;
            }
            break;
        case 1:
            data_020d34b4 = 1;
            v2->mUnk_1c = v2->mUnk_1c + 1;
            v6 = v2->mUnk_1c;
            if (v6 <= 9) {
                v7 = v2->mUnk_2c;
                v7->mUnk_0c = v7->mUnk_0c + 0x200;
                v8 = v2->mUnk_2c;
                v8->mUnk_0e = v8->mUnk_0c;
                return;
            }
            if (v6 <= 0xb) {
                v9 = v2->mUnk_2c;
                v9->mUnk_0c = v9->mUnk_0c - 0x100;
                v10 = v2->mUnk_2c;
                v10->mUnk_0e = v10->mUnk_0c;
                return;
            }
            v2->mUnk_2c->mUnk_0e = 0x1000;
            v11 = v2->mUnk_2c;
            v11->mUnk_0c = v11->mUnk_0e;
            data_020d34b4 = 0;
            v2->mUnk_1c = 0;
            v2->mUnk_20 = 3;
            break;
        case 2:
            data_020d34b4 = 1;
            if (v2->mUnk_2c->mUnk_0c == 0) {
                v2->mUnk_20 = 0x63;
                return;
            }
            v2->mUnk_1c = v2->mUnk_1c + 1;
            v12 = v2->mUnk_1c;
            if (v12 <= 2) {
                v13 = v2->mUnk_2c;
                v13->mUnk_0c = v13->mUnk_0c + 0x100;
                v14 = v2->mUnk_2c;
                v14->mUnk_0e = v14->mUnk_0c;
                return;
            }
            if (v12 <= 9) {
                v15 = v2->mUnk_2c;
                v15->mUnk_0c = v15->mUnk_0c - 0x200;
                v16 = v2->mUnk_2c;
                v16->mUnk_0e = v16->mUnk_0c;
                return;
            }
            v2->mUnk_2c->mUnk_0e = 0;
            v17 = v2->mUnk_2c;
            v17->mUnk_0c = v17->mUnk_0e;
            v2->mUnk_1c = 0;
            if (data_020d34b0 != 0) {
                v2->mUnk_20 = 0x63;
            } else {
                v2->mUnk_20 = 3;
            }
            data_020d34b4 = 0;
            break;
        case 3:
            if (data_020d34b0 != 0) {
                v2->mUnk_20 = 2;
                return;
            }
            if (func_0202ac30(v2->mUnk_2c, data_020d34b4) == 0 && data_020d34c0 == 0) {
                return;
            }
            if (data_020d34c0 == 0) {
                if (v2->mUnk_24 == 0) {
                    v18 = v1->mUnk_38;
                    if (v18 == 0) {
                        return;
                    }
                    v1->mUnk_38 = v18 - 1;
                } else {
                    v19 = v1->mUnk_38;
                    if (v19 == v1->mUnk_3a - 1) {
                        return;
                    }
                    v1->mUnk_38 = v19 + 1;
                }
                data_020d34c0 = 1 << v2->mUnk_24;
                func_02019bc8();
                func_0201b118();
                func_0202ec14(7);
            }
            if (func_0201b9cc(v2, v1) == 0) {
                if (v2->mUnk_2c->mUnk_0c == 0) {
                    return;
                }
                data_020d34b4 = 1;
                func_0202ec14(0x16);
                v2->mUnk_20 = 2;
                return;
            }
            if (v2->mUnk_2c->mUnk_0c != 0) {
                return;
            }
            data_020d34b4 = 1;
            func_0202ec14(0x15);
            v2->mUnk_20 = 1;
            break;
    }
}

s32 func_0201b9cc(struct Unk0201b9cc *a0, struct Unk020d3328 *a1) {
    if (a0->mUnk_24 == 0) {
        if (a1->mUnk_38 == 0) {
            return 0;
        }
    } else if (a1->mUnk_38 == a1->mUnk_3a - 1) {
        return 0;
    }
    return 1;
}

void func_0201b96c(s32 a0) {
    s32 v1;
    struct Unk0201b96cY *v2;

    v1 = a0;
    v2 = (struct Unk0201b96cY *) func_020197fc();
    if (v2->mUnk_3c[v1].mUnk_00 == 0) {
        return;
    }
    do {
        func_0202f564((s32(*)()) func_0201b420, 0x10)->mUnk_24 = v1;
        v1++;
    } while (v2->mUnk_3c[v1].mUnk_00 != 0);
}

// non-matching: size: 12 bytes smaller (0x540 vs 0x54c); 118 words differ (first +0xc)
void func_0201b420(void) {
    struct Unk0201b420X *v1;
    struct Unk0201b204 *v2;
    s32 v3;
    s32 v4;
    struct Unk0210bc6c *v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    u16 v11;
    u16 v12;
    s32 v13;
    struct Unk0210bc6c *v14;
    s32 v15;
    struct Unk0210bc6c *v16;
    s32 v17;
    struct Unk0210bc6c *v18;
    struct Unk021139dc *v19;
    s32 v20;
    s16 v21;
    s16 v22;
    s32 v23;
    struct Unk0210bc6c *v24;
    s32 v25;
    struct Unk0210bc6c *v26;
    s32 v27;
    struct Unk0210bc6c *v28;
    struct Unk021139dc *v29;

    v1 = (struct Unk0201b420X *) func_020197fc();
    v2 = func_0202f368();
    v3 = v2->mUnk_20;
    if (v3 <= 0x63) {
        if (v3 < 0x63) {
            if (v3 > 1) {
                return;
            }
            if (v3 < 0) {
                return;
            }
            switch (v3) {
                case 0:
                    v2->mUnk_54 = func_0202b024(1, data_020d352c,
                                                func_020195ac(v1->mUnk_3c[v2->mUnk_24].mUnk_00)->mUnk_04, -1, 1);
                    func_0201b204(v2);
                    v2->mUnk_20 = v2->mUnk_20 + 1;
                    break;
                case 1:
                    v4 = data_020d34b0;
                    if (v4 <= 0) {
                        if (data_020d34c0 != 0) {
                            func_0201b204(v2);
                            v2->mUnk_1c = v2->mUnk_1c + 1;
                        }
                        if (data_020d34bc != 0 && v1->mUnk_38 <= v2->mUnk_24) {
                            v2->mUnk_20 = 0x63;
                        }
                        if (v2->mUnk_24 - v1->mUnk_38 == 0 &&
                            func_0202ac30(v2->mUnk_54, data_020d34a8 | data_020d34b0) != 0) {
                            func_0202ec14(2);
                            func_0202f564((s32(*)()) func_0201a04c, 0x10);
                            v2->mUnk_50 = v1->mUnk_28->mUnk_08;
                            data_020d34b0 = 1;
                        }
                    } else if (v4 == 2 && v2->mUnk_50 != 0) {
                        v2->mUnk_20 = 0xc7;
                    }
                    v5 = v2->mUnk_54;
                    v6 = v2->mUnk_2c;
                    v7 = v5->mUnk_0c;
                    v8 = v5->mUnk_0e;
                    v9 = v5->mUnk_06;
                    v10 = v5->mUnk_08;
                    if (v6 != -1) {
                        if (v2->mUnk_28 != 0) {
                            v11 = v7 - 0x100;
                            v12 = v8 - 0x100;
                        } else {
                            v11 = v7 + 0x100;
                            v12 = v8 + 0x100;
                        }
                        if (v6 == 0) {
                            v5->mUnk_0c = v11;
                            v2->mUnk_54->mUnk_0e = v12;
                        } else if (v6 == 1) {
                            v5->mUnk_0c = v11;
                        } else if (v6 == 2) {
                            v5->mUnk_0e = v12;
                        }
                        v13 = v2->mUnk_28;
                        if (v13 != 0) {
                            v14 = v2->mUnk_54;
                            if (v14->mUnk_0c < 0xc00 || v14->mUnk_0e < 0xc00) {
                                v15 = v13 == 0;
                                v2->mUnk_28 = v15;
                                v2->mUnk_30 = v2->mUnk_30 + 1;
                            }
                        } else {
                            v16 = v2->mUnk_54;
                            if (v16->mUnk_0c > 0x1400 || v16->mUnk_0e > 0x1400) {
                                v17 = v13 == 0;
                                v2->mUnk_28 = v17;
                                v2->mUnk_30 = v2->mUnk_30 + 1;
                            }
                        }
                        if (v2->mUnk_30 >= 2) {
                            v18 = v2->mUnk_54;
                            if (v18->mUnk_0c == 0x1000 && v18->mUnk_0e == 0x1000) {
                                v2->mUnk_30 = 0;
                                v19 = func_0206eab8();
                                v19->mUnk_00 = v19->mUnk_04 * v19->mUnk_00 + v19->mUnk_08;
                                v2->mUnk_2c = (u16) ((u32) ((v19->mUnk_00 >> 0x10) * 3) >> 0x10);
                            }
                        }
                    }
                    if (v2->mUnk_3c == -1) {
                        return;
                    }
                    v2->mUnk_44 = v2->mUnk_44 + 1;
                    v20 = v2->mUnk_44;
                    if (v20 % 3 != 0) {
                        return;
                    }
                    if (v2->mUnk_38 != 0) {
                        v21 = v9 - 1;
                        v22 = v10 - 1;
                    } else {
                        v21 = v9 + 1;
                        v22 = v10 + 1;
                    }
                    if (v2->mUnk_3c == 0) {
                        v2->mUnk_54->mUnk_06 = v21;
                    } else {
                        v2->mUnk_54->mUnk_08 = v22;
                    }
                    v23 = v2->mUnk_38;
                    if (v23 != 0) {
                        v24 = v2->mUnk_54;
                        if (v24->mUnk_06 < v2->mUnk_48 - 1 || v24->mUnk_08 < v2->mUnk_4c - 1) {
                            v25 = v23 == 0;
                            v2->mUnk_38 = v25;
                            v2->mUnk_40 = v2->mUnk_40 + 1;
                        }
                    } else {
                        v26 = v2->mUnk_54;
                        if (v26->mUnk_06 > v2->mUnk_48 + 1 || v26->mUnk_08 > v2->mUnk_4c + 1) {
                            v27 = v23 == 0;
                            v2->mUnk_38 = v27;
                            v2->mUnk_40 = v2->mUnk_40 + 1;
                        }
                    }
                    if (v2->mUnk_40 < 2) {
                        return;
                    }
                    v28 = v2->mUnk_54;
                    if (v28->mUnk_06 != v2->mUnk_48) {
                        return;
                    }
                    if (v28->mUnk_08 != v2->mUnk_4c) {
                        return;
                    }
                    v2->mUnk_40 = 0;
                    v29 = func_0206eab8();
                    v29->mUnk_00 = v29->mUnk_04 * v29->mUnk_00 + v29->mUnk_08;
                    v2->mUnk_3c = (u16) (v29->mUnk_00 >> 0x10 >> 0xf);
                    break;
            }
        } else {
            func_0202b1a0((struct Unk0206dd7c **) (&v2->mUnk_54));
            v2->mUnk_10 = 1;
        }
    } else {
        if (v3 != 0xc7) {
            return;
        }
        v2->mUnk_1c = v2->mUnk_1c + 1;
        if (v2->mUnk_1c <= 0x14) {
            return;
        }
        func_0202b1a0((struct Unk0206dd7c **) (&v2->mUnk_54));
        v2->mUnk_10 = 1;
        v1->mUnk_3c[v1->mUnk_38].mUnk_04 = 2;
        data_020d34b8 = v2->mUnk_50;
        v1->mUnk_1a = 1;
        func_0202ed64();
    }
}

// non-matching: size: 24 bytes smaller (0x204 vs 0x21c); 17 words differ (first +0x84)
void func_0201b204(struct Unk0201b204 *a0) {
    s32 v1;
    s32 v2;
    struct Unk021139dc *v3;
    struct Unk021139dc *v4;
    struct Unk021139dc *v5;
    struct Unk021139dc *v6;
    s32 v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    struct Unk0210bc6c *v10;
    s32 v11;

    v1 = a0->mUnk_24 - func_020197fc()->mUnk_38;
    v2 = v1 < 0 ? -v1 : v1;
    if (v1 == 0) {
        v3 = func_0206eab8();
        v3->mUnk_00 = v3->mUnk_04 * v3->mUnk_00 + v3->mUnk_08;
        a0->mUnk_2c = (u16) ((u32) ((v3->mUnk_00 >> 0x10) * 3) >> 0x10);
        v4 = func_0206eab8();
        v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
        a0->mUnk_28 = (u16) (v4->mUnk_00 >> 0x10 >> 0xf);
        a0->mUnk_3c = -1;
        a0->mUnk_54->mUnk_0c = 0x1000;
        a0->mUnk_54->mUnk_0e = 0x1000;
        func_0202b014(a0->mUnk_54, (s16) (v1 * 0x30 + 0x80), 0x96, 0x28);
    } else {
        a0->mUnk_2c = -1;
        v5 = func_0206eab8();
        v5->mUnk_00 = v5->mUnk_04 * v5->mUnk_00 + v5->mUnk_08;
        a0->mUnk_3c = (u16) (v5->mUnk_00 >> 0x10 >> 0xf);
        v6 = func_0206eab8();
        v7 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
        v6->mUnk_00 = v7;
        a0->mUnk_38 = (u16) (v6->mUnk_00 >> 0x10 >> 0xf);
        v7 = v2 > 4 ? 0x12c : (s16) (v1 * (0x30 - (v2 << 2)) + 0x80);
        func_0202b014(a0->mUnk_54, v7, 0x90, 0x28);
        a0->mUnk_54->mUnk_0c = 0x1000 - v2 * 0x300;
        v8 = a0->mUnk_54;
        if (v8->mUnk_0c > 0x1000) {
            v8->mUnk_0c = 0x1000;
        }
        v9 = a0->mUnk_54;
        v9->mUnk_0e = v9->mUnk_0c;
    }
    a0->mUnk_34 = 0;
    a0->mUnk_30 = a0->mUnk_34;
    a0->mUnk_44 = 0;
    a0->mUnk_40 = a0->mUnk_44;
    v10 = a0->mUnk_54;
    v11 = 0x80 - v10->mUnk_06;
    if (v11 < 0) {
        v11 = -v11;
    }
    func_0202bc4c(v10, 0x1f - v11 / 7);
    a0->mUnk_48 = a0->mUnk_54->mUnk_06;
    a0->mUnk_4c = a0->mUnk_54->mUnk_08;
}
