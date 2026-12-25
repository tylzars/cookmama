#include "main/code_02034b08.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02033f08.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0206e6a4.h"

// non-matching: pool, regs: 7 words differ (first +0xf8)
void func_02035084(void) {
    struct Unk02035084Z *v1;
    struct Unk0211399c *v2;
    struct Unk021139ac *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    u32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    s32 v17;
    s32 *v18;
    s32 v19;
    struct Unk02035084W *v20;

    v1 = func_0202f368();
    v2 = func_0206e770();
    v3 = func_0206e764();
    v4 = 0;
    v5 = data_0210bcb4.mUnk_d8->mUnk_06;
    v6 = v2->mUnk_00;
    v7 = 0;
    v8 = v5 - 0x18;
    if (v8 <= v6 && v6 <= v5 + 0x18 && (u32) (v9 = v2->mUnk_02) >= 0x6f && v9 <= 0xa7) {
        v4 = 1;
    }
    if (v8 <= v6 && v6 <= v5 + 0x18) {
        v7 = 1;
    }
    v10 = v1->mUnk_24 & 0x10;
    if (v10 == 0 && v2->mUnk_04 == 1 && v4 == 1) {
        v11 = v3->mUnk_02;
        data_0210bc80 = v11;
        data_0210bc7c = v11;
        v12 = v1->mUnk_24;
        if ((v12 & 8) != 0) {
            v1->mUnk_24 = v12 & 0xfff7;
        }
        v1->mUnk_24 = v1->mUnk_24 | 0x10;
        return;
    }
    if (v10 != 0 && (v2->mUnk_04 == 0 || v7 == 0) && v10 != 0) {
        v1->mUnk_24 = v1->mUnk_24 & 0xffef;
    }
    v13 = v2->mUnk_02;
    if (v13 <= data_0210bc80 - 0x96 && (v1->mUnk_24 & 0x10) != 0) {
        data_0210bc78->mUnk_04 = 1;
        func_0203773c(2);
        func_0202b1a0((struct Unk0206dd7c **) data_0210bcc0);
        v1->mUnk_00 = (s32(*)()) func_02034c84;
        v1->mUnk_24 = v1->mUnk_24 | 2;
        return;
    }
    if (v13 < data_0210bc7c) {
        v14 = v1->mUnk_24;
        if ((v14 & 0x10) != 0 && v7 == 1) {
            v1->mUnk_24 = v14 | 8;
            data_0210bc7c = v2->mUnk_02;
        }
    }
    v15 = v1->mUnk_24;
    if ((v15 & 8) == 0) {
        return;
    }
    v16 = data_0210bc7c + 3;
    v17 = v2->mUnk_02;
    if (v17 < v16) {
        return;
    }
    if ((v15 & 0x10) == 0) {
        return;
    }
    if (v7 != 1) {
        return;
    }
    v1->mUnk_24 = v15 | 0x20;
    v18 = &v1->mUnk_24;
    if ((v1->mUnk_24 & 0x10) != 0) {
        *v18 = *v18 & 0xffef;
    }
    v19 = v1->mUnk_24;
    if ((v19 & 8) != 0) {
        v1->mUnk_24 = v19 & 0xfff7;
    }
    data_0210bc7c = v2->mUnk_02;
    v1->mUnk_24 = v1->mUnk_24 | 0x100;
    v1->mUnk_24 = v1->mUnk_24 | 0x200;
    func_0202ebc4(0x2b);
    func_0202ec14(0x2b);
    v20 = (struct Unk02035084W *) func_0202f564((s32(*)()) func_02034d88, 0x15);
    v20->mUnk_24 = &v1->mUnk_24;
    v20->mUnk_2a = v1->mUnk_38;
    v20->mUnk_28 = 0;
}

// non-matching: order: 37 words differ (first +0x1ec)
void func_02034d88(void) {
    void *v1;
    s32 v2;
    s32 v3;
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
    s32 v16;
    s32 v17;
    s32 v18;
    s32 v19;
    s32 v20;
    struct Unk021139dc *v21;
    s32 v22;
    s32 v23;
    s32 v24;

    v1 = func_0202f368();
    *(u16 *) ((u8 *) v1 + 0x28) = *(s16 *) ((u8 *) v1 + 0x28) + 1;
    if (*(s16 *) ((u8 *) v1 + 0x28) < 5) {
        v10 = *(s32 *) ((u8 *) &data_0210bcb4);
        *(u16 *) ((u8 *) v10 + 8) = *(s16 *) ((u8 *) v10 + 8) - 5;
        v11 = *(s32 *) ((u8 *) &data_0210bcb4 + 0xd8);
        *(u16 *) ((u8 *) v11 + 8) = *(s16 *) ((u8 *) v11 + 8) - 5;
        v12 = *(s32 *) ((u8 *) &data_0210bcb4 + 8);
        *(u16 *) ((u8 *) v12 + 8) = *(s16 *) ((u8 *) v12 + 8) - 5;
        v13 = *(s32 *) ((u8 *) &data_0210bcb4 + 4);
        *(u16 *) ((u8 *) v13 + 8) = *(s16 *) ((u8 *) v13 + 8) - 5;
        v14 = *(s32 *) ((u8 *) &data_0210bcb4 + 0xc);
        *(u16 *) ((u8 *) v14 + 8) = *(s16 *) ((u8 *) v14 + 8) - 5;
        if ((*(s32 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x24)) & 0x800) != 0) {
            v15 = *(s32 *) ((u8 *) &data_0210bcb4 + 0x10c);
            *(u16 *) ((u8 *) v15 + 8) = *(s16 *) ((u8 *) v15 + 8) - 5;
        }
        if ((*(s32 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x24)) & 0x2000) != 0) {
            v16 = *(s32 *) ((u8 *) &data_0210bcb4 + 0x114);
            *(u16 *) ((u8 *) v16 + 8) = *(s16 *) ((u8 *) v16 + 8) - 5;
        }
        if ((*(s32 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x24)) & 0x4000) != 0) {
            v17 = *(s32 *) ((u8 *) &data_0210bcb4 + 0x118);
            *(u16 *) ((u8 *) v17 + 8) = *(s16 *) ((u8 *) v17 + 8) - 5;
        }
    } else if (*(s16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210bcb4 + 0xd8) + 8) < 0x47) {
        v2 = *(s32 *) ((u8 *) &data_0210bcb4);
        *(u16 *) ((u8 *) v2 + 8) = *(s16 *) ((u8 *) v2 + 8) + 5;
        v3 = *(s32 *) ((u8 *) &data_0210bcb4 + 0xd8);
        *(u16 *) ((u8 *) v3 + 8) = *(s16 *) ((u8 *) v3 + 8) + 5;
        v4 = *(s32 *) ((u8 *) &data_0210bcb4 + 8);
        *(u16 *) ((u8 *) v4 + 8) = *(s16 *) ((u8 *) v4 + 8) + 5;
        v5 = *(s32 *) ((u8 *) &data_0210bcb4 + 4);
        *(u16 *) ((u8 *) v5 + 8) = *(s16 *) ((u8 *) v5 + 8) + 5;
        v6 = *(s32 *) ((u8 *) &data_0210bcb4 + 0xc);
        *(u16 *) ((u8 *) v6 + 8) = *(s16 *) ((u8 *) v6 + 8) + 5;
        if ((*(s32 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x24)) & 0x800) != 0) {
            v7 = *(s32 *) ((u8 *) &data_0210bcb4 + 0x10c);
            *(u16 *) ((u8 *) v7 + 8) = *(s16 *) ((u8 *) v7 + 8) + 5;
        }
        if ((*(s32 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x24)) & 0x2000) != 0) {
            v8 = *(s32 *) ((u8 *) &data_0210bcb4 + 0x114);
            *(u16 *) ((u8 *) v8 + 8) = *(s16 *) ((u8 *) v8 + 8) + 5;
        }
        if ((*(s32 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x24)) & 0x4000) != 0) {
            v9 = *(s32 *) ((u8 *) &data_0210bcb4 + 0x118);
            *(u16 *) ((u8 *) v9 + 8) = *(s16 *) ((u8 *) v9 + 8) + 5;
        }
    }
    v18 = *(s32 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x24));
    if (((v18 & 0x20) == 0 || *(s16 *) ((u8 *) v1 + 0x28) < 8) && *(s16 *) ((u8 *) v1 + 0x28) < 0x22) {
        return;
    }
    if ((v18 & 0x2000) != 0) {
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210bcb4 + 0x114) + 8) = 0x47;
    }
    if ((*(s32 *) ((u8 *) *(s32 *) ((u8 *) v1 + 0x24)) & 0x4000) != 0) {
        if ((u32) (*(s32 *) ((u8 *) &data_0210bc84) - 4) > 1) {
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210bcb4 + 0x118) + 8) = 0x3c;
        } else {
            *(u16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210bcb4 + 0x118) + 8) =
                *(s16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210bcb4 + 0xd8) + 8);
        }
    }
    func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) &data_0210bcb4 + 4)), *(s16 *) ((u8 *) v1 + 0x2a) + 9);
    v19 = 2;
    do {
        v20 = v19 + 0x30;
        func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) &data_0210bcb4 + (v20 << 2))), 6);
        v21 = func_0206eab8();
        v19++;
        *(s32 *) ((u8 *) v21) = *(s32 *) ((u8 *) v21 + 4) * *(s32 *) ((u8 *) v21) + *(s32 *) ((u8 *) v21 + 8);
        *(u16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210bcb4 + (v20 << 2)) + 6) =
            (u16) ((u32) (((u32) * (s32 *) ((u8 *) v21) >> 0x10) * 0x50) >> 0x10) + 0x58;
    } while (v19 < 6);
    func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) &data_0210bcb4 + 0xc)), 2);
    v22 = *(s32 *) ((u8 *) v1 + 0x24);
    v23 = *(s32 *) ((u8 *) v22);
    if ((v23 & 0x20) != 0) {
        *(s32 *) ((u8 *) v22) = v23 & 0xffdf;
    }
    v24 = *(s32 *) ((u8 *) v1 + 0x24);
    *(s32 *) ((u8 *) v24) &= 0xfeff;
    *(s32 *) ((u8 *) v1 + 0x10) = 1;
}

void func_02034c84(void) {
    struct Unk02034c84Z *v1;
    struct Unk0210bc6c *v2;
    s32 v3;
    struct Unk0210bc6c *v4;
    struct Unk0210bc6c *v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    s32 v8;
    struct Unk0210bc6c *v9;
    struct Unk02034d88 *v10;

    v1 = func_0202f368();
    func_0206e764();
    v2 = data_0210bcb4.mUnk_d8;
    v3 = v2->mUnk_08;
    if (v3 > 0x1f) {
        v2->mUnk_08 = v3 - 5;
        v4 = data_0210bcb4.mUnk_04;
        v4->mUnk_08 = v4->mUnk_08 - 5;
        v5 = data_0210bcb4.mUnk_08;
        v5->mUnk_08 = v5->mUnk_08 - 5;
        if ((v1->mUnk_24 & 0x4000) != 0) {
            v6 = data_0210bcb4.mUnk_118;
            v6->mUnk_08 = v6->mUnk_08 - 5;
        }
    }
    v7 = data_0210bcb4.mUnk_00;
    v8 = v7->mUnk_08;
    if (v8 > -0x1e) {
        v7->mUnk_08 = v8 - 0xa;
        if ((v1->mUnk_24 & 0x800) != 0) {
            v9 = data_0210bcb4.mUnk_10c;
            v9->mUnk_08 = v9->mUnk_08 - 0xa;
        }
        if ((v1->mUnk_24 & 0x2000) != 0) {
            v10 = data_0210bcb4.mUnk_114;
            v10->mUnk_08 = v10->mUnk_08 - 0xf;
        }
        if (data_0210bcb4.mUnk_d8->mUnk_08 > -0x1e) {
            return;
        }
        func_0202ec14(0x19);
        return;
    }
    v7->mUnk_08 = -0x64;
    data_0210bcb4.mUnk_00->mUnk_0a = 0;
    v1->mUnk_00 = (s32(*)()) func_02034b08;
}

// non-matching: size: 4 bytes larger (0x180 vs 0x17c); 23 words differ (first +0x20)
void func_02034b08(void) {
    void *v1;
    s32 v2;
    s32 v3;
    struct Unk021139dc *v4;
    struct Unk021139dc *v5;
    s32 v6;
    s32 v7;

    v1 = func_0202f368();
    func_0206e764();
    if ((*(s32 *) ((u8 *) v1 + 0x24) & 2) == 0) {
        for (v2 = 0; v2 <= 1; v2++) {
            v3 = v2 + 0x30;
            if (func_0202bdf4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) &data_0210bcb4 + (v3 << 2)))) != 0) {
                v4 = func_0206eab8();
                *(s32 *) ((u8 *) v4) = *(s32 *) ((u8 *) v4 + 4) * *(s32 *) ((u8 *) v4) + *(s32 *) ((u8 *) v4 + 8);
                if ((u16) ((u32) (((u32) * (s32 *) ((u8 *) v4) >> 0x10) * 0xa) >> 0x10) == 0) {
                    if ((*(s32 *) ((u8 *) v1 + 0x24) & 1) != 0) {
                        func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) &data_0210bcb4 + (v3 << 2))), 6);
                    } else {
                        func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) &data_0210bcb4 + (v3 << 2))), 7);
                    }
                    v5 = func_0206eab8();
                    *(s32 *) ((u8 *) v5) = *(s32 *) ((u8 *) v5 + 4) * *(s32 *) ((u8 *) v5) + *(s32 *) ((u8 *) v5 + 8);
                    *(u16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210bcb4 + (v3 << 2)) + 6) =
                        (u16) ((u32) (((u32) * (s32 *) ((u8 *) v5) >> 0x10) * 0x50) >> 0x10) + 0x58;
                }
            }
        }
        if (func_0202bdf4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) &data_0210bcb4 + 0xc))) != 0) {
            func_0202bfe4((struct Unk0210bc6c *) (*(s32 *) ((u8 *) &data_0210bcb4 + 0xc)), 2);
        }
    } else {
        v6 = *(s32 *) ((u8 *) &data_0210bcb4);
        v7 = *(s16 *) ((u8 *) v6 + 8);
        if (v7 < 0xfa) {
            *(u16 *) ((u8 *) v6 + 8) = v7 + 2;
            if (*(s16 *) ((u8 *) *(s32 *) ((u8 *) &data_0210bcb4) + 8) >= 0xfa) {
                func_0202ec14(0x24);
            }
        }
    }
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0((void (*)())((s32) func_02019c34));
    *(s32 *) ((u8 *) v1 + 0x10) = 1;
}
