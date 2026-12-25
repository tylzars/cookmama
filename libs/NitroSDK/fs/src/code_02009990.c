#include "code_02009990.h"
#include "code_02004850.h"
#include "code_020082e8.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"
#include "code_020091f8.h"
#include "code_020097ac.h"
#include "file_open_read_and_seek.h"

void func_02009c90(struct Unk02009c90 *a0) {
    a0->mUnk_00 = 0;
    a0->mUnk_04 = a0->mUnk_00;
    a0->mUnk_1c = 0;
    a0->mUnk_18 = a0->mUnk_1c;
    a0->mUnk_08 = 0;
    a0->mUnk_10 = 0xe;
    a0->mUnk_0c = 0;
}

// non-matching: size: 12 bytes smaller (0x154 vs 0x160); 16 words differ (first +0x28)
s32 func_02009b30(struct Unk02009b30 *a0, u8 *a1, struct Unk0207468c *a2, struct Unk0207468c *a3) {
    u8 *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    struct Unk020c4b28 *v5;
    s32 v6;
    s32 v7;
    struct Unk02009b30Z b0;

    v1 = a1;
    v2 = *v1;
    if (v2 != 0x2f && v2 != 0x5c) {
        b0.mUnk_00 = data_020c4b2c.mUnk_00;
        for (v3 = 0; v3 <= 3; v3++) {
            v4 = v1[v3];
            if (v4 == 0 || v4 == 0x2f || v4 == 0x5c) {
                break;
            }
            if (v4 == 0x3a) {
                v5 = (struct Unk020c4b28 *) FS_FindArchive((char *) v1, v3);
                if (!v5) {
                    return 0;
                }
                if ((v5->mUnk_1c & 2) == 0) {
                    v6 = 0;
                    if (v6 == 0) {
                        return 0;
                    }
                    b0.mUnk_00.mUnk_00 = v5;
                    b0.mUnk_00.mUnk_08 = 0;
                    b0.mUnk_00.mUnk_06 = 0;
                    b0.mUnk_00.mUnk_04 = 0;
                    v1 = (u8 *) ((u8 *) v1 + (v3 + 1));
                    v7 = *v1;
                    if (v7 == 0x2f || v7 == 0x5c) {
                        v1++;
                        break;
                    }
                    break;
                }
                v6 = 1;
                if (v6 == 0) {
                    return 0;
                }
                b0.mUnk_00.mUnk_00 = v5;
                b0.mUnk_00.mUnk_08 = 0;
                b0.mUnk_00.mUnk_06 = 0;
                b0.mUnk_00.mUnk_04 = 0;
                v1 = (u8 *) ((u8 *) v1 + (v3 + 1));
                v7 = *v1;
                if (v7 == 0x2f || v7 == 0x5c) {
                    v1++;
                    break;
                }
                break;
            }
        }
    } else {
        b0.mUnk_00.mUnk_04 = 0;
        b0.mUnk_00.mUnk_00 = data_020c4b2c.mUnk_00.mUnk_00;
        b0.mUnk_00.mUnk_08 = 0;
        b0.mUnk_00.mUnk_06 = 0;
        v1++;
    }
    a0->mUnk_08 = b0.mUnk_00.mUnk_00;
    a0->mUnk_3c = v1;
    a0->mUnk_30 = b0.mUnk_00;
    if (a3 != 0) {
        a0->mUnk_40 = 1;
        a0->mUnk_44 = a3;
    } else {
        a0->mUnk_40 = 0;
        a0->mUnk_44 = a2;
    }
    return func_02009230((FSFile *) ((struct Unk02009828 *) a0), 4);
}

// non-matching: regs: 19 words differ (first +0x8)
s32 func_02009aa8(struct Unk02009aa8Z *a0, void *a1, s32 a2, s32 a3) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;

    v1 = a0->mUnk_2c;
    v2 = a2;
    v3 = a0->mUnk_28;
    a0->mUnk_30 = a1;
    v4 = v3 - v1;
    if (v2 > v4) {
        v2 = v4;
    }
    if (v2 < 0) {
        v2 = 0;
    }
    a0->mUnk_34 = a2;
    a0->mUnk_38 = v2;
    if (a3 == 0) {
        v5 = a0->mUnk_0c;
        a0->mUnk_0c = v5 | 4;
    }
    func_02009230((FSFile *) ((struct Unk02009828 *) a0), 0);
    if (a3 == 0) {
        v2 = FS_WaitAsync((FSFile *) a0) != 0 ? a0->mUnk_2c - v1 : -1;
    }
    return v2;
}

u32 func_02009a64(FSFileID *a0, const char *a1) {
    u8 b0[76];

    func_02009c90((struct Unk02009c90 *) b0);
    return func_02009b30((struct Unk02009b30 *) b0, ((u8 *) a1), ((struct Unk0207468c *) a0), 0) != 0;
}

s32 func_02009a0c(struct Unk020098f8 *a0, void *a1, s32 a2, s32 a3, s32 a4) {
    a0->mUnk_08 = a1;
    a0->mUnk_38 = a4;
    a0->mUnk_30 = a2;
    a0->mUnk_34 = a3;
    if (func_02009230((FSFile *) ((struct Unk02009828 *) a0), 7) == 0) {
        return 0;
    }
    a0->mUnk_0c = a0->mUnk_0c | 0x10;
    a0->mUnk_0c = a0->mUnk_0c & ~0x20;
    return 1;
}
