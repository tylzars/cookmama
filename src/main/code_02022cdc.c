#include "main/code_02022cdc.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_020222d8.h"
#include "main/code_02023ab0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"
#include "main/code_0206e6a4.h"

// non-matching: size, frame: 44 bytes smaller (0x228 vs 0x254); 115 words differ (first +0x0)
void *func_0202304c(s32 a0) {
    s32 v1;
    struct Unk020a7358 *v2;
    void *v3;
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

    v1 = func_020194b8();
    v2 = func_02019758(0);
    func_0202f7e0();
    v3 = func_020537c4((void *) ((s32) data_020d45a8), 0, 0xa2);
    switch (a0) {
        default:
            return v3;
        case 0:
            v4 = 0;
            *(s32 *) ((u8 *) &data_020d45a0) = v4;
            if (v1 > 0) {
                do {
                    v5 = *(s32 *) ((u8 *) &data_020d45a0);
                    v6 = func_02019480(v4 + 1);
                    v4++;
                    *(u16 *) ((u8 *) data_020d45a8 + (v5 << 1)) = v6;
                    *(s32 *) ((u8 *) &data_020d45a0) = v5 + 1;
                } while (v4 < v1);
            }
            v7 = *(s32 *) ((u8 *) &data_020d45a0);
            v8 = v7 / 0xa;
            v9 = 0xa * v8;
            v10 = v7 / 0xa;
            *(s32 *) ((u8 *) &data_020d459c) = v10;
            if (v7 - v9 != 0) {
                v9 = v10 + 1;
                *(s32 *) ((u8 *) &data_020d459c) = v9;
            }
            return (void *) v9;
        case 1:
            v11 = 0;
            *(s32 *) ((u8 *) &data_020d45a0) = v11;
            if (v1 > 0) {
                do {
                    if (*(s8 *) ((u8 *) v2 + func_02019480(v11 + 1) * 0x68 + 0x11) == 1) {
                        v12 = *(s32 *) ((u8 *) &data_020d45a0);
                        *(u16 *) ((u8 *) data_020d45a8 + (v12 << 1)) = func_02019480(v11 + 1);
                        *(s32 *) ((u8 *) &data_020d45a0) = v12 + 1;
                    }
                    v11++;
                } while (v11 < v1);
            }
            v13 = *(s32 *) ((u8 *) &data_020d45a0);
            v14 = v13 / 0xa;
            *(s32 *) ((u8 *) &data_020d459c) = v14;
            if (v13 % 0xa != 0) {
                *(s32 *) ((u8 *) &data_020d459c) = v14 + 1;
            }
            *(s32 *) ((u8 *) &data_020d458c) = 0;
            return (void *) ((s32) &data_020d458c);
        case 2:
            v15 = 0;
            *(s32 *) ((u8 *) &data_020d45a0) = v15;
            if (v1 > 0) {
                do {
                    if (*(s8 *) ((u8 *) v2 + func_02019480(v15 + 1) * 0x68 + 0x11) == 2) {
                        v16 = *(s32 *) ((u8 *) &data_020d45a0);
                        *(u16 *) ((u8 *) data_020d45a8 + (v16 << 1)) = func_02019480(v15 + 1);
                        *(s32 *) ((u8 *) &data_020d45a0) = v16 + 1;
                    }
                    v15++;
                } while (v15 < v1);
            }
            v17 = *(s32 *) ((u8 *) &data_020d45a0);
            v18 = v17 / 0xa;
            v19 = 0xa * v18;
            v20 = v17 / 0xa;
            *(s32 *) ((u8 *) &data_020d459c) = v20;
            if (v17 - v19 != 0) {
                v19 = v20 + 1;
                *(s32 *) ((u8 *) &data_020d459c) = v19;
            }
            return (void *) v19;
    }
}

// non-matching: size: 8 bytes smaller (0x368 vs 0x370); 30 words differ (first +0x24)
void func_02022cdc(void) {
    struct Unk021139ac *v1;
    struct Unk02022cdcX *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    struct Unk0210bc6c *v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    struct Unk0210bc6c *v10;
    s32 v11;
    struct Unk0210bc6c *v12;
    struct Unk0210bc6c *v13;
    struct Unk0210bc6c *v14;
    struct Unk0210bc6c *v15;
    struct Unk0210bc6c *v16;
    struct Unk0210bc6c *v17;
    s32 v18;

    v1 = func_0206e764();
    v2 = func_0202f368();
    v3 = v2->mUnk_20;
    if (v3 <= 3) {
        switch (v3) {
            case 0:
                v2->mUnk_28 = func_0202b024(1, &data_020d471c, 0, -1, 1);
                func_0202b014(v2->mUnk_28, 0x80, 0x6e, 9);
                v2->mUnk_28->mUnk_0c = 0x340;
                v2->mUnk_28->mUnk_0e = 0x100;
                v4 = func_02018f0c() - 1;
                v2->mUnk_2c = func_0202b024(1, &((u8 *) &data_020d471c)[v4 / 0x10 + 1], v4 % 0x10, -1, 1);
                func_0202b014(v2->mUnk_2c, 0x80, 0x5c, 8);
                v2->mUnk_28->mUnk_0e = 0;
                v2->mUnk_2c->mUnk_0c = v2->mUnk_28->mUnk_0e;
                v2->mUnk_20 = v2->mUnk_20 + 1;
                break;
            case 1:
                v2->mUnk_1c = v2->mUnk_1c + 1;
                v5 = v2->mUnk_1c;
                if (v5 <= 9) {
                    v8 = v2->mUnk_28;
                    v8->mUnk_0c = v8->mUnk_0c + 0x200;
                    v9 = v2->mUnk_28;
                    v9->mUnk_0e = v9->mUnk_0e + 0x200;
                    if (v2->mUnk_1c == 6) {
                        func_02023dac();
                        func_0202ec14(0x15);
                    }
                } else if (v5 <= 0xb) {
                    v6 = v2->mUnk_28;
                    v6->mUnk_0c = v6->mUnk_0c - 0x100;
                    v7 = v2->mUnk_28;
                    v7->mUnk_0e = v7->mUnk_0e - 0x100;
                } else {
                    v2->mUnk_28->mUnk_0c = 0x1340;
                    v2->mUnk_28->mUnk_0e = 0x1100;
                    v2->mUnk_1c = 0;
                    v2->mUnk_20 = 3;
                }
                v2->mUnk_2c->mUnk_0e = v2->mUnk_28->mUnk_0c - 0x340;
                v10 = v2->mUnk_2c;
                v10->mUnk_0c = v10->mUnk_0e;
                break;
            case 2:
                v2->mUnk_1c = v2->mUnk_1c + 1;
                v11 = v2->mUnk_1c;
                if (v11 <= 2) {
                    v15 = v2->mUnk_28;
                    v15->mUnk_0c = v15->mUnk_0c + 0x100;
                    v16 = v2->mUnk_28;
                    v16->mUnk_0e = v16->mUnk_0c;
                } else if (v11 <= 9) {
                    v12 = v2->mUnk_28;
                    v12->mUnk_0c = v12->mUnk_0c - 0x200;
                    v13 = v2->mUnk_28;
                    v13->mUnk_0e = v13->mUnk_0c;
                    if (v2->mUnk_1c == 4) {
                        func_0202dd68(3);
                        func_0202ec14(0x16);
                    }
                } else {
                    v2->mUnk_28->mUnk_0e = 0;
                    v14 = v2->mUnk_28;
                    v14->mUnk_0c = v14->mUnk_0e;
                    v2->mUnk_1c = 0;
                    v2->mUnk_20 = 0x63;
                }
                func_0202bc4c(v2->mUnk_2c, 0x1f - (v2->mUnk_1c << 1));
                v2->mUnk_2c->mUnk_0e = v2->mUnk_28->mUnk_0c;
                v17 = v2->mUnk_2c;
                v17->mUnk_0c = v17->mUnk_0e;
                break;
            case 3:
                v2->mUnk_1c = v2->mUnk_1c + 1;
                v18 = v2->mUnk_1c;
                if (v18 > 0xf0) {
                    v2->mUnk_1c = 0;
                    v2->mUnk_20 = 2;
                    return;
                }
                if (v18 <= 0x78) {
                    return;
                }
                if (v1->mUnk_04 == 1) {
                    v2->mUnk_1c = 0;
                    v2->mUnk_20 = 2;
                }
                break;
        }
    } else {
        if (v3 != 0x63) {
            return;
        }
        v2->mUnk_1c = v2->mUnk_1c + 1;
        if (v2->mUnk_1c <= 0xc) {
            return;
        }
        data_020d4590 = 3;
        func_0202b1a0((struct Unk0206dd7c **) (&v2->mUnk_28));
        func_0202b1a0((struct Unk0206dd7c **) (&v2->mUnk_2c));
        v2->mUnk_10 = 1;
    }
}
