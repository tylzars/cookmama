#include "main/code_0205bfd4.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_0205b34c.h"
#include "main/code_0206e6a4.h"

// non-matching: size, frame: 8 bytes larger (0xe4 vs 0xdc); 30 words differ (first +0x4)
void func_0205cba8(void) {
    s32 v1;
    void *v2;
    s16 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    u8 b16[44];

    v1 = (s32) b16;
    v2 = func_0202f368();
    *(struct Unk0205cba8Z *) ((u8 *) v1) = *(struct Unk0205cba8Z *) ((u8 *) data_02083fbc);
    v3 = 0;
    v4 = 0x14;
    v5 = 0;
    v6 = 0x1e;
    do {
        *(s32 *) ((u8 *) v2 + (v3 << 2) + 0x1c) =
            (s32) func_0202b024(1, (void *) ((s32) &data_02111e30), *(s32 *) ((u8 *) v1 + (v3 << 2)), -1, 0x80);
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v2 + (v3 << 2) + 0x1c) + 6) = 0x68;
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v2 + (v3 << 2) + 0x1c) + 8) = 0x60;
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) v2 + (v3 << 2) + 0x1c) + 0xa) = v3 == 1 ? 0x1e : 0x14;
        if (v3 >= 4) {
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) v2 + (v3 << 2) + 0x1c) + 0x1a) = v5;
        }
        v3++;
    } while (v3 < 0xb);
}

void func_0205cb64(void) {
    struct Unk0205cb64Z *v1;

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    v1->mUnk_48 = func_0202f564((s32(*)()) func_0205bba8, 0x15);
    v1->mUnk_00 = (s32(*)()) func_0205cb08;
}

void func_0205cb08(void) {
    struct Unk0205cb08Z *v1;

    v1 = func_0202f368();
    data_020bc7c8[v1->mUnk_4c]();
    if ((v1->mUnk_54 == 2 || func_02038374() != 2) && v1->mUnk_4c != 0xa) {
        return;
    }
    func_02038384(0);
    v1->mUnk_00 = (s32(*)()) func_0205ca88;
}

void func_0205ca88(void) {
    struct Unk0205ca88Z *v1;
    s32 v2;

    v1 = func_0202f368();
    if (v1->mUnk_64 == 0) {
        v2 = v1->mUnk_4c;
        if (v2 == 0xa) {
            func_02019818(0);
        } else if (v2 >= 8) {
            func_02019818(1);
        } else {
            func_02019818(2);
        }
    }
    v1->mUnk_64 = v1->mUnk_64 + 1;
    if (func_02019808() == 3) {
        data_02111e2c = (s32(*)()) func_02019c34;
        v1->mUnk_10 = 1;
    }
}

// non-matching: size, frame: 32 bytes smaller (0x130 vs 0x150); 23 words differ (first +0x0)
void func_0205c938(void) {
    struct Unk0205c938X *v1;
    s32 v2;
    struct Unk0211399c *v3;
    struct Unk0205c938Z *v4;
    s32 v5;

    v1 = func_0202f368();
    v2 = v1->mUnk_54;
    v3 = func_0206e770();
    if (v2 == 0) {
        if (func_0202ac30(v1->mUnk_20, 0) == 0) {
            return;
        }
        v1->mUnk_54 = 1;
        v1->mUnk_56 = v3->mUnk_00;
        v1->mUnk_20->mUnk_06 = 0x6c;
        v1->mUnk_48->mUnk_20 = 1;
        return;
    }
    if (v2 == 1) {
        if (v3->mUnk_04 == 1) {
            if (v3->mUnk_00 - v1->mUnk_56 <= 0x18) {
                return;
            }
            func_0202ec14(0x68);
            v1->mUnk_54 = 2;
            return;
        }
        v1->mUnk_20->mUnk_06 = 0x68;
        v1->mUnk_54 = 0;
        v1->mUnk_48->mUnk_20 = 3;
        return;
    }
    v1->mUnk_64 = v1->mUnk_64 + 1;
    v4 = v1->mUnk_20;
    v4->mUnk_06 = v4->mUnk_06 + 2;
    v5 = v1->mUnk_64 * 0x1f;
    v1->mUnk_20->mUnk_1a = 0x1f - v5 / 0x20;
    if (v1->mUnk_64 != 0x20) {
        return;
    }
    v1->mUnk_54 = 0;
    v1->mUnk_64 = 0;
    v1->mUnk_4c = v1->mUnk_4c + 1;
    v1->mUnk_48->mUnk_20 = 4;
}

// non-matching: size, frame: 64 bytes smaller (0x2dc vs 0x31c); 64 words differ (first +0x0)
void func_0205c61c(void) {
    struct Unk0205c61cW *v1;
    s32 v2;
    struct Unk0211399c *v3;
    struct Unk0205c61cY *v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    u32 v12;
    s32 v13;
    s32 v14;
    struct Unk0205c61cZ *v15;
    s32 v16;

    v1 = func_0202f368();
    v2 = v1->mUnk_54;
    v3 = func_0206e770();
    if (v2 == 0) {
        if (v3->mUnk_04 != 1) {
            return;
        }
        v4 = v1->mUnk_48->mUnk_1c;
        v5 = v3->mUnk_02 - v4->mUnk_08;
        v6 = v3->mUnk_00 - v4->mUnk_06;
        v7 = v6 * v6 + v5 * v5;
        if (v7 < 0x240) {
            return;
        }
        if (v7 > 0x900) {
            return;
        }
        v8 = FX_Atan2Idx(v5, v6);
        if ((u32) v8 >= 0x6000 && (u32) v8 <= 0x8000) {
            v1->mUnk_54 = 1;
        } else if ((u32) v8 >= 0xe000 && v8 <= 0x10000) {
            v1->mUnk_54 = 3;
        }
        if (v1->mUnk_54 == 0) {
            return;
        }
        v1->mUnk_5a = v3->mUnk_00;
        v1->mUnk_56 = v1->mUnk_5a;
        v1->mUnk_5c = v3->mUnk_02;
        v1->mUnk_58 = v1->mUnk_5c;
        v1->mUnk_48->mUnk_20 = 1;
        return;
    }
    if (v2 == 1) {
        if (v3->mUnk_04 == 1) {
            v9 = FX_Atan2Idx(v3->mUnk_02 - (v1->mUnk_58 + 2), v3->mUnk_00 - (v1->mUnk_56 - 2));
            if ((u32) v9 >= 0xe000 && v9 <= 0x10000) {
                v1->mUnk_56 = v3->mUnk_00;
                v1->mUnk_58 = v3->mUnk_02;
                v10 = v3->mUnk_02 - v1->mUnk_5c;
                v11 = v3->mUnk_00 - v1->mUnk_5a;
                if (v11 * v11 + v10 * v10 < 0x640) {
                    return;
                }
                func_0202ec14(0x55);
                v1->mUnk_54 = 2;
                func_0205bc1c(8);
                return;
            }
            v1->mUnk_54 = 0;
            v1->mUnk_48->mUnk_20 = 4;
            return;
        }
        v1->mUnk_54 = 0;
        v1->mUnk_48->mUnk_20 = 4;
        return;
    }
    if (v2 == 3) {
        if (v3->mUnk_04 == 1) {
            v12 = FX_Atan2Idx(v3->mUnk_02 - (v1->mUnk_58 - 2), v3->mUnk_00 - (v1->mUnk_56 + 2));
            if (v12 >= 0x6000 && v12 <= 0x8000) {
                v1->mUnk_56 = v3->mUnk_00;
                v1->mUnk_58 = v3->mUnk_02;
                v13 = v3->mUnk_02 - v1->mUnk_5c;
                v14 = v3->mUnk_00 - v1->mUnk_5a;
                if (v14 * v14 + v13 * v13 < 0x640) {
                    return;
                }
                func_0202ec14(0x55);
                v1->mUnk_54 = 2;
                func_0205bc1c(8);
                return;
            }
            v1->mUnk_54 = 0;
            v1->mUnk_48->mUnk_20 = 4;
            return;
        }
        v1->mUnk_54 = 0;
        v1->mUnk_48->mUnk_20 = 4;
        return;
    }
    v1->mUnk_64 = v1->mUnk_64 + 1;
    v15 = v1->mUnk_24;
    v15->mUnk_08 = v15->mUnk_08 - 2;
    v16 = v1->mUnk_64 * 0x1f;
    v1->mUnk_24->mUnk_1a = 0x1f - v16 / 0x20;
    if (v1->mUnk_64 != 0x20) {
        return;
    }
    v1->mUnk_54 = 0;
    v1->mUnk_64 = 0;
    v1->mUnk_4c = v1->mUnk_4c + 1;
    v1->mUnk_48->mUnk_20 = 5;
}

// non-matching: size, frame: 64 bytes smaller (0x2cc vs 0x30c); 64 words differ (first +0x0)
void func_0205c310(void) {
    struct Unk0205c310W *v1;
    s32 v2;
    struct Unk0211399c *v3;
    struct Unk0205c310Y *v4;
    s32 v5;
    s32 v6;
    s32 v7;
    u32 v8;
    s32 v9;
    s32 v10;
    u32 v11;
    s32 v12;
    s32 v13;
    struct Unk0205c310Z *v14;
    s32 v15;

    v1 = func_0202f368();
    v2 = v1->mUnk_54;
    v3 = func_0206e770();
    if (v2 == 0) {
        if (v3->mUnk_04 != 1) {
            return;
        }
        v4 = v1->mUnk_48->mUnk_1c;
        v5 = v3->mUnk_02 - v4->mUnk_08;
        v6 = v3->mUnk_00 - v4->mUnk_06;
        v7 = v6 * v6 + v5 * v5;
        if (v7 < 0x240) {
            return;
        }
        if (v7 > 0x900) {
            return;
        }
        v8 = FX_Atan2Idx(v5, v6);
        if (v8 >= 0x8000 && v8 <= 0xa000) {
            v1->mUnk_54 = 1;
        } else if (v8 <= 0x2000) {
            v1->mUnk_54 = 3;
        }
        if (v1->mUnk_54 == 0) {
            return;
        }
        v1->mUnk_5a = v3->mUnk_00;
        v1->mUnk_56 = v1->mUnk_5a;
        v1->mUnk_5c = v3->mUnk_02;
        v1->mUnk_58 = v1->mUnk_5c;
        v1->mUnk_48->mUnk_20 = 1;
        return;
    }
    if (v2 == 1) {
        if (v3->mUnk_04 == 1) {
            if (FX_Atan2Idx(v3->mUnk_02 - (v1->mUnk_58 - 2), v3->mUnk_00 - (v1->mUnk_56 - 2)) <= 0x2000) {
                v1->mUnk_56 = v3->mUnk_00;
                v1->mUnk_58 = v3->mUnk_02;
                v9 = v3->mUnk_02 - v1->mUnk_5c;
                v10 = v3->mUnk_00 - v1->mUnk_5a;
                if (v10 * v10 + v9 * v9 < 0x640) {
                    return;
                }
                func_0202ec14(0x55);
                v1->mUnk_54 = 2;
                func_0205bc1c(7);
                return;
            }
            v1->mUnk_54 = 0;
            v1->mUnk_48->mUnk_20 = 5;
            return;
        }
        v1->mUnk_54 = 0;
        v1->mUnk_48->mUnk_20 = 5;
        return;
    }
    if (v2 == 3) {
        if (v3->mUnk_04 == 1) {
            v11 = FX_Atan2Idx(v3->mUnk_02 - (v1->mUnk_58 + 2), v3->mUnk_00 - (v1->mUnk_56 + 2));
            if (v11 >= 0x8000 && v11 <= 0xa000) {
                v1->mUnk_56 = v3->mUnk_00;
                v1->mUnk_58 = v3->mUnk_02;
                v12 = v3->mUnk_02 - v1->mUnk_5c;
                v13 = v3->mUnk_00 - v1->mUnk_5a;
                if (v13 * v13 + v12 * v12 < 0x640) {
                    return;
                }
                func_0202ec14(0x55);
                v1->mUnk_54 = 2;
                func_0205bc1c(7);
                return;
            }
            v1->mUnk_54 = 0;
            v1->mUnk_48->mUnk_20 = 5;
            return;
        }
        v1->mUnk_54 = 0;
        v1->mUnk_48->mUnk_20 = 5;
        return;
    }
    v1->mUnk_64 = v1->mUnk_64 + 1;
    v14 = v1->mUnk_28;
    v14->mUnk_08 = v14->mUnk_08 + 2;
    v15 = v1->mUnk_64 * 0x1f;
    v1->mUnk_28->mUnk_1a = 0x1f - v15 / 0x20;
    if (v1->mUnk_64 != 0x20) {
        return;
    }
    v1->mUnk_54 = 0;
    v1->mUnk_64 = 0;
    v1->mUnk_4c = v1->mUnk_4c + 1;
    v1->mUnk_48->mUnk_20 = 6;
}

// non-matching: size, frame: 64 bytes smaller (0x2fc vs 0x33c); 71 words differ (first +0x0)
void func_0205bfd4(void) {
    struct Unk0205bfd4W *v1;
    s32 v2;
    struct Unk0211399c *v3;
    struct Unk0205bfd4Y *v4;
    s32 v5;
    s32 v6;
    s32 v7;
    u16 v8;
    u16 v9;
    s32 v10;
    s32 v11;
    u16 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    struct Unk0210bc6c *v16;

    v1 = func_0202f368();
    v2 = v1->mUnk_54;
    v3 = func_0206e770();
    if (v2 == 0) {
        if (v3->mUnk_04 != 1) {
            return;
        }
        v4 = v1->mUnk_48->mUnk_1c;
        v5 = v3->mUnk_02 - v4->mUnk_08;
        v6 = v3->mUnk_00 - v4->mUnk_06;
        v7 = v6 * v6 + v5 * v5;
        if (v7 < 0x400) {
            return;
        }
        if (v7 > 0x1000) {
            return;
        }
        v8 = FX_Atan2Idx(v5, v6) + 0x4000;
        if (v8 >= 0x3000 && v8 <= 0x5000) {
            v1->mUnk_54 = 1;
        } else if (v8 >= 0xb000 && v8 <= 0xd000) {
            v1->mUnk_54 = 3;
        }
        if (v1->mUnk_54 == 0) {
            return;
        }
        v1->mUnk_5a = v3->mUnk_00;
        v1->mUnk_56 = v1->mUnk_5a;
        v1->mUnk_5c = v3->mUnk_02;
        v1->mUnk_58 = v1->mUnk_5c;
        v1->mUnk_48->mUnk_20 = 1;
        return;
    }
    if (v2 == 1) {
        if (v3->mUnk_04 == 1) {
            v9 = FX_Atan2Idx(v3->mUnk_02 - v1->mUnk_58, v3->mUnk_00 - (v1->mUnk_56 + 2)) + 0x4000;
            if (v9 >= 0xb000 && v9 <= 0xd000) {
                v1->mUnk_56 = v3->mUnk_00;
                v1->mUnk_58 = v3->mUnk_02;
                v10 = v3->mUnk_02 - v1->mUnk_5c;
                v11 = v3->mUnk_00 - v1->mUnk_5a;
                if (v11 * v11 + v10 * v10 < 0x1000) {
                    return;
                }
                func_0202ec14(0x55);
                v1->mUnk_54 = 2;
                func_0202bfe4(v1->mUnk_1c[0], 0);
                func_0205bc1c(5);
                return;
            }
            v1->mUnk_54 = 0;
            v1->mUnk_48->mUnk_20 = 6;
            return;
        }
        v1->mUnk_54 = 0;
        v1->mUnk_48->mUnk_20 = 6;
        return;
    }
    if (v2 == 3) {
        if (v3->mUnk_04 == 1) {
            v12 = FX_Atan2Idx(v3->mUnk_02 - v1->mUnk_58, v3->mUnk_00 - (v1->mUnk_56 - 2)) + 0x4000;
            if (v12 >= 0x3000 && v12 <= 0x5000) {
                v1->mUnk_56 = v3->mUnk_00;
                v1->mUnk_58 = v3->mUnk_02;
                v13 = v3->mUnk_02 - v1->mUnk_5c;
                v14 = v3->mUnk_00 - v1->mUnk_5a;
                if (v14 * v14 + v13 * v13 < 0x1000) {
                    return;
                }
                func_0202ec14(0x55);
                v1->mUnk_54 = 2;
                func_0202bfe4(v1->mUnk_1c[0], 0);
                func_0205bc1c(5);
                return;
            }
            v1->mUnk_54 = 0;
            v1->mUnk_48->mUnk_20 = 6;
            return;
        }
        v1->mUnk_54 = 0;
        v1->mUnk_48->mUnk_20 = 6;
        return;
    }
    if (func_0202bdf4(v1->mUnk_1c[0]) == 0) {
        return;
    }
    v1->mUnk_1c[0]->mUnk_1a = 0;
    v15 = 4;
    do {
        v16 = v1->mUnk_1c[v15];
        v15++;
        v16->mUnk_1a = 0x1f;
    } while (v15 <= 0xa);
    v1->mUnk_54 = 0;
    v1->mUnk_4c = v1->mUnk_4c + 1;
    v1->mUnk_48->mUnk_20 = 7;
}
