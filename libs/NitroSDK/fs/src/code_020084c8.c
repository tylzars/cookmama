#include "code_020084c8.h"
#include "code_020082e8.h"
#include "code_02008934.h"
#include "code_020091a8.h"
#include "code_02009990.h"

s32 func_02008574(struct Unk02008574 *a0) {
    u32 *v1;
    struct Unk02008574Z e;
    struct Unk02009c90 f;
    u32 b;
    u8 *p;
    u32 g;
    u32 h;
    u32 c;
    u32 i;
    struct Unk02008574C *q;
    u32 j;
    u32 v2;

    v1 = a0->mUnk_08;
    q = &a0->mUnk_30;
    func_02009c90(&f);
    f.mUnk_08 = (struct Unk020082e8Y *) a0->mUnk_08;
    v2 = (a0->mUnk_0c & 0x20) != 0;
    if (v2 != 0) {
        b = a0->mUnk_24;
        c = 0x10000;
    } else if (c = a0->mUnk_20, q->mUnk_08 != 0) {
        b = q->mUnk_0a;
    } else {
        g = 0;
        h = 0;
        b = 0x10000;
        do {
            func_02008d68((struct Unk02008d68 *) &f, g);
            if (g == 0) {
                h = f.mUnk_2c;
            }
            f.mUnk_30 = &e;
            f.mUnk_34 = 1;
            if (func_020082e8((FSFile *) &f, 3) == 0) {
                do {
                    if (e.mUnk_0c == 0 && *(u32 *) &e.mUnk_04 == c) {
                        b = f.mUnk_24;
                        break;
                    }
                } while (func_020082e8((FSFile *) &f, 3) == 0);
            }
            if (b != 0x10000) {
                break;
            }
            g++;
        } while (g < h);
    }
    if (b == 0x10000) {
        q->mUnk_08 = 0;
        return 1;
    }
    if (q->mUnk_08 == 0) {
        u32 n = 0;
        if (*v1 <= 0xff) {
            n = n + 1;
        } else if (*v1 <= 0xff00) {
            n = n + 2;
        } else {
            n = n + 3;
        }
        n = n + 2;
        if (c != 0x10000) {
            n = n + e.mUnk_10;
        }
        j = b;
        if (b != 0) {
            func_02008d68((struct Unk02008d68 *) &f, b);
            do {
                func_02008d68((struct Unk02008d68 *) &f, f.mUnk_2c);
                f.mUnk_30 = &e;
                f.mUnk_34 = 1;
                if (func_020082e8((FSFile *) &f, 3) == 0) {
                    do {
                        if (e.mUnk_0c != 0 && *(u16 *) &e.mUnk_04 == j) {
                            n = n + (e.mUnk_10 + 1);
                            break;
                        }
                    } while (func_020082e8((FSFile *) &f, 3) == 0);
                }
                j = f.mUnk_24;
            } while (j != 0);
        }
        q->mUnk_08 = n + 1;
        q->mUnk_0a = b;
    }
    p = (u8 *) q->mUnk_00;
    if (p == 0) {
        return 0;
    }
    i = q->mUnk_08;
    if (q->mUnk_04 < i) {
        return 1;
    }
    {
        u32 n = 0;
        u32 m;
        if (*v1 <= 0xff) {
            m = 1;
        } else if (*v1 <= 0xff00) {
            m = 2;
        } else {
            m = 3;
        }
        MI_CpuCopy8(v1, p + n, m);
        n += m;
        MI_CpuCopy8(data_02084e9c, p + n, 2);
    }
    func_02008d68((struct Unk02008d68 *) &f, b);
    if (c != 0x10000) {
        f.mUnk_30 = &e;
        f.mUnk_34 = 0;
        if (func_020082e8((FSFile *) &f, 3) == 0) {
            do {
                if (e.mUnk_0c == 0 && *(u32 *) &e.mUnk_04 == c) {
                    break;
                }
            } while (func_020082e8((FSFile *) &f, 3) == 0);
        }
        c = e.mUnk_10 + 1;
        MI_CpuCopy8(e.mUnk_14, p + i - c, c);
        i = i - c;
    } else {
        (p - 1)[i] = 0;
        i = i - 1;
    }
    if (b != 0) {
        do {
            func_02008d68((struct Unk02008d68 *) &f, f.mUnk_2c);
            f.mUnk_30 = &e;
            f.mUnk_34 = 0;
            *(p + i - 1) = 0x2f;
            i = i - 1;
            if (func_020082e8((FSFile *) &f, 3) == 0) {
                do {
                    if (e.mUnk_0c != 0 && *(u16 *) &e.mUnk_04 == b) {
                        u32 k = e.mUnk_10;
                        MI_CpuCopy8(e.mUnk_14, p + i - k, k);
                        i = i - k;
                        break;
                    }
                } while (func_020082e8((FSFile *) &f, 3) == 0);
            }
            b = f.mUnk_24;
        } while (b != 0);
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
