#include "code_020084c8.h"
#include "code_020082e8.h"
#include "code_02008934.h"
#include "code_020091a8.h"
#include "code_02009990.h"

// non-matching: size, frame: 40 bytes larger (0x3e8 vs 0x3c0); 75 words differ (first +0x30)
s32 func_02008574(struct Unk02008574 *a0) {
    struct Unk02008574C *v1;
    u32 *v2;
    s32 v3;
    s32 v4;
    u32 v5;
    u32 v6;
    struct Unk02009c90 *v7;
    s32 v8;
    s32 v9;
    struct Unk02009c90 *v10;
    s32 v11;
    u32 v12;
    s32 v13;
    struct Unk02009c90 *v14;
    s32 v15;
    s32 v16;
    struct Unk02009c90 *v17;
    struct Unk02008574Z *v18;
    s32 v19;
    struct Unk02008574Z b4;
    u8 b24[128];
    struct Unk02009c90 b152;

    v1 = &a0->mUnk_30;
    v2 = a0->mUnk_08;
    func_02009c90(&b152);
    b152.mUnk_08 = (struct Unk020082e8Y *) a0->mUnk_08;
    if (((a0->mUnk_0c & 0x20) != 0) != 0) {
        v3 = a0->mUnk_24;
        v4 = 0x10000;
        if (v3 == 0x10000) {
            v1->mUnk_08 = 0;
            return 1;
        }
    } else {
        v4 = a0->mUnk_20;
        if (v1->mUnk_08 != 0) {
            v3 = v1->mUnk_0a;
            if (v3 == 0x10000) {
                v1->mUnk_08 = 0;
                return 1;
            }
        } else {
            v5 = 0;
            v6 = 0;
            v3 = 0x10000;
            v7 = &b152;
            while (TRUE) {
                func_02008d68((struct Unk02008d68 *) v7, v5);
                if (v5 == 0) {
                    v6 = b152.mUnk_2c;
                }
                b152.mUnk_30 = &b4;
                b152.mUnk_34 = 1;
                while (func_020082e8((FSFile *) v7, 3) == 0) {
                    if (b4.mUnk_0c == 0 && b4.mUnk_04 == v4) {
                        v3 = b152.mUnk_24;
                        break;
                    }
                }
                if (v3 == 0x10000) {
                    v5++;
                    if (v5 < v6) {
                        continue;
                    }
                    if (v3 == 0x10000) {
                        v1->mUnk_08 = 0;
                        return 1;
                    }
                    break;
                }
                break;
            }
        }
    }
    if (v1->mUnk_08 == 0) {
        v8 = (*v2 <= 0xff ? 1 : *v2 <= 0xff00 ? 2 : 3) + 2;
        if (v4 != 0x10000) {
            v8 += b4.mUnk_10;
        }
        v9 = v3;
        if (v3 != 0) {
            func_02008d68((struct Unk02008d68 *) (&b152), v3);
            v10 = &b152;
            do {
                func_02008d68((struct Unk02008d68 *) v10, b152.mUnk_2c);
                b152.mUnk_30 = &b4;
                b152.mUnk_34 = 1;
                while (func_020082e8((FSFile *) v10, 3) == 0) {
                    if (b4.mUnk_0c != 0 && *(u16 *) &b4.mUnk_04 == v9) {
                        v8 += b4.mUnk_10 + 1;
                        break;
                    }
                }
                v9 = b152.mUnk_24;
            } while (v9 != 0);
        }
        v1->mUnk_08 = v8 + 1;
        v1->mUnk_0a = v3;
    }
    v11 = v1->mUnk_00;
    if (v11 == 0) {
        return 0;
    }
    v12 = v1->mUnk_08;
    if (v1->mUnk_04 < v12) {
        return 1;
    }
    v13 = *v2 <= 0xff ? 1 : *v2 <= 0xff00 ? 2 : 3;
    MI_CpuCopy8(v2, (void *) v11, v13);
    MI_CpuCopy8(data_02084e9c, (void *) (v11 + (v13 + 0)), 2);
    func_02008d68((struct Unk02008d68 *) (&b152), v3);
    if (v4 != 0x10000) {
        b152.mUnk_30 = &b4;
        b152.mUnk_34 = 0;
        if (func_020082e8((FSFile *) &b152, 3) == 0) {
            v14 = &b152;
            while ((b4.mUnk_0c != 0 || b4.mUnk_04 != v4) && func_020082e8((FSFile *) v14, 3) == 0) {
            }
        }
        v15 = b4.mUnk_10 + 1;
        MI_CpuCopy8(b24, (void *) (v11 + v12 - v15), v15);
        v16 = v12 - v15;
    } else {
        *(u8 *) ((u8 *) v11 + v12 - 1) = 0;
        v16 = v12 - 1;
    }
    if (v3 != 0) {
        v17 = &b152;
        v18 = &b4;
        do {
            func_02008d68((struct Unk02008d68 *) v17, b152.mUnk_2c);
            b152.mUnk_30 = v18;
            b152.mUnk_34 = 0;
            *(u8 *) ((u8 *) v11 + v16 - 1) = 0x2f;
            v16--;
            while (func_020082e8((FSFile *) v17, 3) == 0) {
                if (b4.mUnk_0c != 0 && *(u16 *) &b4.mUnk_04 == v3) {
                    v19 = b4.mUnk_10;
                    MI_CpuCopy8(b24, (void *) (v11 + v16 - v19), v19);
                    v16 -= v19;
                    break;
                }
            }
            v3 = b152.mUnk_24;
        } while (v3 != 0);
    }
    return 0;
}

s32 func_020084f8(struct Unk02009c90 *a0) {
    struct Unk020082e8Y *v1;
    s32 v2;
    struct Unk020084f8Z b0;
    struct Unk020084f8Y b8;

    v1 = a0->mUnk_08;
    v2 = a0->mUnk_34;
    if ((u32) (v2 << 3) >= v1->mUnk_30) {
        return 1;
    }
    b8.mUnk_00 = v1;
    b8.mUnk_04 = v1->mUnk_2c + (v2 << 3);
    func_02008d9c((struct Unk02008d9c *) (&b8), &b0, 8);
    a0->mUnk_30 = b0.mUnk_00;
    a0->mUnk_34 = b0.mUnk_04;
    a0->mUnk_38 = v2;
    return func_020082e8((FSFile *) a0, 7);
}

s32 func_020084d0(struct Unk020084d0 *a0) {
    a0->mUnk_24 = a0->mUnk_30;
    a0->mUnk_2c = a0->mUnk_30;
    a0->mUnk_28 = a0->mUnk_34;
    a0->mUnk_20 = a0->mUnk_38;
    return 0;
}

s32 func_020084c8(void) {
    return 0;
}
