#include "code_02008934.h"
#include "code_02004b18.h"
#include "code_020082e8.h"
#include "code_020084c8.h"
#include "code_02008e40.h"
#include "code_020091a8.h"

void func_02008d9c(struct Unk02008d9c *a0, void *a1, s32 a2) {
    struct Unk020082e8Y *v1;
    s32 v2;
    s32 v3;
    struct Unk020082e8Z *v4;

    v1 = a0->mUnk_00;
    v1->mUnk_1c = v1->mUnk_1c | 0x200;
    v2 = v1->mUnk_50(v1, a1, a0->mUnk_04, a2);
    switch (v2) {
        case 0:
        case 1:
            v1->mUnk_1c = v1->mUnk_1c & ~0x200;
            break;
        case 6:
            v3 = OS_DisableInterrupts();
            if ((v1->mUnk_1c & 0x200) != 0) {
                v4 = &v1->mUnk_0c;
                do {
                    OS_SleepThread((OSThreadQueue *) v4);
                } while ((v1->mUnk_1c & 0x200) != 0);
            }
            OS_RestoreInterrupts(v3);
            break;
    }
    a0->mUnk_04 = a0->mUnk_04 + a2;
}

void func_02008d68(struct Unk02008d68 *a0, s32 a1) {
    a0->mUnk_0c = a0->mUnk_0c | 4;
    a0->mUnk_30 = a0->mUnk_08;
    a0->mUnk_38 = 0;
    a0->mUnk_36 = 0;
    a0->mUnk_34 = a1;
    func_020082e8((FSFile *) ((struct Unk02009c90 *) a0), 2);
}

void func_02008d30(struct Unk020084d0 *a0) {
    s32 v1;
    s32 v2;
    struct Unk02008cf8B *v3;
    s32 v4;

    v1 = a0->mUnk_2c;
    v2 = a0->mUnk_38;
    v3 = a0->mUnk_08;
    v4 = a0->mUnk_30;
    a0->mUnk_2c = v1 + v2;
    v3->mUnk_48(v3, v4, v1, v2);
}

void func_02008cf8(struct Unk020084d0 *a0) {
    s32 v1;
    s32 v2;
    struct Unk02008cf8B *v3;
    s32 v4;

    v1 = a0->mUnk_2c;
    v2 = a0->mUnk_38;
    v3 = a0->mUnk_08;
    v4 = a0->mUnk_30;
    a0->mUnk_2c = v1 + v2;
    v3->mUnk_4c(v3, v4, v1, v2);
}

s32 func_02008c60(struct Unk02008c60 *a0) {
    struct Unk020082e8Y *v1;
    struct Unk02008c60C *v2;
    struct Unk02008c60Z b0;
    struct Unk02008d9c b8;

    v1 = a0->mUnk_08;
    v2 = &a0->mUnk_30;
    b8.mUnk_00 = v1;
    b8.mUnk_04 = v1->mUnk_34 + (v2->mUnk_00.mUnk_04 << 3);
    func_02008d9c(&b8, &b0, 8);
    a0->mUnk_20 = v2->mUnk_00;
    if (v2->mUnk_00.mUnk_06 == 0 && v2->mUnk_00.mUnk_08 == 0) {
        a0->mUnk_20.mUnk_06 = b0.mUnk_04;
        a0->mUnk_20.mUnk_08 = v1->mUnk_34 + b0.mUnk_00;
    }
    a0->mUnk_2c = b0.mUnk_06 & 0xfff;
    return 0;
}

s32 func_02008b50(struct Unk02009c90 *a0) {
    struct Unk02008b50Z *v1;
    s32 v2;
    s32 v3;
    u8 b0;
    u16 b2;
    struct Unk02008d9c b4;

    v1 = (struct Unk02008b50Z *) a0->mUnk_30;
    b4.mUnk_00 = a0->mUnk_08;
    b4.mUnk_04 = a0->mUnk_28;
    func_02008d9c(&b4, &b0, 1);
    v2 = b0;
    v1->mUnk_10 = v2 & 0x7f;
    v1->mUnk_0c = (v2 >> 7) & 1;
    v3 = v1->mUnk_10;
    if (v3 == 0) {
        return 1;
    }
    if (a0->mUnk_34 != 0) {
        b4.mUnk_04 = b4.mUnk_04 + v3;
    } else {
        func_02008d9c(&b4, v1->mUnk_14, v3);
        v1->mUnk_14[v1->mUnk_10] = 0;
    }
    if (v1->mUnk_0c != 0) {
        func_02008d9c(&b4, &b2, 2);
        v1->mUnk_00 = a0->mUnk_08;
        *(u16 *) &v1->mUnk_04 = b2 & 0xfff;
        *(u16 *) ((u8 *) v1 + 6) = 0;
        v1->mUnk_08 = 0;
    } else {
        v1->mUnk_00 = a0->mUnk_08;
        v1->mUnk_04 = a0->mUnk_26;
        a0->mUnk_26 = a0->mUnk_26 + 1;
    }
    a0->mUnk_28 = b4.mUnk_04;
    return 0;
}

// non-matching: size: 8 bytes larger (0x224 vs 0x21c); 53 words differ (first +0x20)
s32 func_02008934(void *a0) {
    s32 v1;
    s32 v2;
    s32 v3;
    u8 *v4;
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
    u8 b8[20];
    u8 b28[128];

    v1 = *(s32 *) ((u8 *) a0 + 0x3c);
    v2 = *(s32 *) ((u8 *) a0 + 0x40);
    func_020082e8((FSFile *) a0, 2);
    v3 = *(u8 *) ((u8 *) v1);
    if (v3 != 0) {
        v4 = (u8 *) ((s32) b28);
        v5 = 2;
        do {
            v6 = 0;
            while (TRUE) {
                v7 = *(u8 *) ((u8 *) v1 + v6);
                v8 = 0;
                if (v7 != 0 && v7 != 0x2f && v7 != 0x5c) {
                    v8 = 1;
                }
                if (v8 != 0) {
                    v6++;
                    continue;
                }
                break;
            }
            if (v7 != 0 || v2 != 0) {
                v7 = 1;
            }
            if (v6 == 0) {
                return 1;
            }
            if (v3 == 0x2e) {
                if (v6 == 1) {
                    v9 = v1 + 1;
                } else {
                    v10 = *(u8 *) ((u8 *) v1 + 1);
                    v11 = v6 == 2;
                    v12 = v10 == 0x2e;
                    if ((v11 & v12) != 0) {
                        if (*(u16 *) ((u8 *) a0 + 0x24) != 0) {
                            func_02008d68(a0, *(s32 *) ((u8 *) a0 + 0x2c));
                        }
                        v9 = v1 + 2;
                    } else {
                        goto l69;
                    }
                }
            } else {
            l69:;
                if (v6 > 0x7f) {
                    return 1;
                }
                *(s32 *) ((u8 *) a0 + 0x30) = (s32) b8;
                *(s32 *) ((u8 *) a0 + 0x34) = 0;
                do {
                    if (func_020082e8((FSFile *) a0, 3) != 0) {
                        return 1;
                    }
                } while (v7 != *(s32 *) ((u8 *) b8 + 0xc) || v6 != *(s32 *) ((u8 *) b8 + 0x10) ||
                         FSi_StrNICmp((u8 *) v1, v4, v6) != 0);
                if (v7 != 0) {
                    *(struct Unk02008934Z *) ((u8 *) a0 + 0x30) = *(struct Unk02008934Z *) ((u8 *) b8);
                    v9 = v1 + v6;
                    func_020082e8((FSFile *) a0, v5);
                } else {
                    if (v2 != 0) {
                        return 1;
                    }
                    v13 = *(s32 *) ((u8 *) a0 + 0x44);
                    v14 = *(s32 *) ((u8 *) b8 + 4);
                    *(s32 *) ((u8 *) v13) = *(s32 *) ((u8 *) b8);
                    *(s32 *) ((u8 *) v13 + 4) = v14;
                    return 0;
                }
            }
            v15 = *(u8 *) ((u8 *) v9) != 0;
            v1 = v9 + v15;
            v3 = *(u8 *) ((u8 *) v1);
        } while (v3 != 0);
    }
    if (v2 == 0) {
        v16 = 1;
    } else {
        *(struct Unk02008934Z *) ((u8 *) *(s32 *) ((u8 *) a0 + 0x44)) = *(struct Unk02008934Z *) ((u8 *) a0 + 0x20);
        v16 = 0;
    }
    return v16;
}
