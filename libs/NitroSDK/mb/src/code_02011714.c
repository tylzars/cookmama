#include "code_02011714.h"
#include "code_020082e8.h"
#include "code_020084c8.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"
#include "code_020097ac.h"
#include "code_020098f8.h"
#include "code_02009990.h"
#include "code_0200c800.h"
#include "code_02011324.h"
#include "code_02014400.h"
#include "main/code_02000a58.h"

// non-matching: order: 1 word differs (first +0x40)
s32 func_02011b80(struct Unk020098f8 *a0) {
    struct Unk02011b80Z *v1;
    s32 v2;
    s32 v3;
    struct Unk02011b80Z b0;

    v1 = 0;
    v2 = 0;
    if (a0) {
        v3 = a0->mUnk_2c - a0->mUnk_24;
        if (func_02009818(a0, &b0, 0x60) >= 0x60) {
            v1 = &b0;
        }
        func_020097ac(a0, v3, 0);
    } else {
        v1 = (struct Unk02011b80Z *) 0x27ffe00;
    }
    if (v1 && (u32) (v2 = v1->mUnk_2c + 0x268 + v1->mUnk_3c) < 0x10000) {
        v2 = 0x10000;
    }
    return v2;
}

// non-matching: size: 4 bytes larger (0x470 vs 0x46c); 128 words differ (first +0x24)
s32 func_02011714(struct Unk020098f8 *a0, u8 *a1, u32 a2) {
    s32 v1;
    struct Unk020098f8 *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    u32 v8;
    s32 v9;
    s32 v10;
    struct Unk02009c90 *v11;
    u32 v12;
    u32 v13;
    void *v14;
    s32 v15;
    u32 v16;
    s32 v17;
    s32 v18;
    s32 v19;
    u8 *v20;
    s32 v21;
    MBiSegmentHeaderInfo *v22;
    s32 v23;
    u8 b16[16];
    u8 b32[76];

    v1 = a2;
    v2 = a0;
    v3 = 0;
    if (a2 >= 0x164) {
        v4 = 0;
        v5 = 0;
        v6 = 0;
        v7 = (s32) a1 + 0x160;
        v8 = v1 - 0x160;
        if (v2 != 0) {
            v9 = *(s32 *) ((u8 *) v2 + 0x2c) - *(s32 *) ((u8 *) v2 + 0x24);
            v10 = *(s32 *) ((u8 *) a1 + 0x80);
            if (func_02009818(a0, a1, 0x160) < 0x160) {
                v8 = 0;
            }
            if (v10 == 0) {
                v10 = 0x1000000;
            }
        } else {
            v10 = *(volatile s32 *) 0x27ffe80;
            v11 = (struct Unk02009c90 *) ((s32) b32);
            if (v10 == 0) {
                v10 = 0x1000000;
            }
            v4 = 1;
            func_02009c90(v11);
            func_02009a0c((struct Unk020098f8 *) ((s32) b32), FS_FindArchive((char *) ((s32) data_02084eb0), 3), 0,
                          v10 + 0x88, -1);
            v9 = *(s32 *) ((u8 *) b32 + 0x2c) - *(s32 *) ((u8 *) b32 + 0x24);
            v2 = (struct Unk020098f8 *) ((s32) b32);
            MI_CpuCopy8((void *) 0x27ffe00, a1, 0x160);
            *(s32 *) ((u8 *) a1 + 0x60) |= 0x406000;
        }
        if (v8 < 0x88) {
            v12 = 0;
        } else {
            func_020097ac(v2, v9 + v10, 0);
            func_02009818(v2, (void *) v7, 0x88);
            v7 += 0x88;
            v12 = v8 - 0x88;
        }
        if (v12 >= 0x70) {
            v5 = v7;
            MBi_InitCache((void *) v7);
            v7 += 0x70;
            v13 = v12 - 0x70;
            MBi_AttachCacheBuffer((MBiCacheList *) v5, 0, 0x160, a1, 3);
            v14 = (void *) (*(s32 *) ((u8 *) v2 + 8));
            for (v15 = 0; v15 < 3 && *(s8 *) ((u8 *) v14 + v15) != 0; v15++) {
            }
            MI_CpuCopy8(v14, (void *) (v5 + 0x10), v15);
            *(s32 *) ((u8 *) v5 + 0x14) = v15;
        } else {
            v13 = 0;
        }
        if (v13 < 0x10) {
            v16 = 0;
        } else {
            *(s32 *) ((u8 *) v7) = 0;
            *(s32 *) ((u8 *) v7 + 4) = *(s32 *) ((u8 *) a1 + 0x20) + (v9 + *(s32 *) ((u8 *) v2 + 0x24));
            v6 = v7;
            *(s32 *) ((u8 *) v7 + 8) = *(s32 *) ((u8 *) a1 + 0x30) + (v9 + *(s32 *) ((u8 *) v2 + 0x24));
            v7 += 0x10;
            v16 = v13 - 0x10;
        }
        if (v16 >= (u32) (*(s32 *) ((u8 *) a1 + 0x2c) + *(s32 *) ((u8 *) a1 + 0x3c))) {
            v19 = *(s32 *) ((u8 *) v2 + 0x24);
            func_020097ac(v2, *(s32 *) ((u8 *) v6 + 4) - v19, 0);
            func_02009818(v2, (void *) v7, *(s32 *) ((u8 *) a1 + 0x2c));
            MBi_AttachCacheBuffer((MBiCacheList *) v5, *(s32 *) ((u8 *) v6 + 4), *(s32 *) ((u8 *) a1 + 0x2c), (u8 *) v7,
                                  3);
            v20 = (u8 *) (v7 + *(s32 *) ((u8 *) a1 + 0x2c));
            func_020097ac(v2, *(s32 *) ((u8 *) v6 + 8) - v19, 0);
            func_02009818(v2, v20, *(s32 *) ((u8 *) a1 + 0x3c));
            MBi_AttachCacheBuffer((MBiCacheList *) v5, *(s32 *) ((u8 *) v6 + 8), *(s32 *) ((u8 *) a1 + 0x3c), v20, 3);
            v3 = 1;
        } else if (v16 >= 0xcc00) {
            v17 = *(s32 *) ((u8 *) v2 + 0x24);
            v18 = *(s32 *) ((u8 *) v6 + 4);
            func_020097ac(v2, v18 - v17, 0);
            func_02009818(v2, (void *) v7, 0x4400);
            MBi_AttachCacheBuffer((MBiCacheList *) v5, v18, 0x4400, (u8 *) v7, 3);
            func_020097ac(v2, v18 + 0x4400 - v17, 0);
            func_02009818(v2, (void *) (v7 + 0x4400), 0x4400);
            MBi_AttachCacheBuffer((MBiCacheList *) v5, v18 + 0x4400, 0x4400, (u8 *) (v7 + 0x4400), 2);
            func_020097ac(v2, v18 + 0x8800 - v17, 0);
            func_02009818(v2, (void *) (v7 + 0x8800), 0x4400);
            MBi_AttachCacheBuffer((MBiCacheList *) v5, v18 + 0x8800, 0x4400, (u8 *) (v7 + 0x8800), 2);
            v3 = 1;
        }
        func_020097ac(v2, v9, 0);
        if (v4 != 0) {
            FS_CloseFile((FSFile *) ((s32) b32));
            if (v3 != 0) {
                *(s32 *) ((u8 *) b16) = *(s32 *) ((u8 *) a1 + 0x20);
                v21 = *(s32 *) ((u8 *) data_02084eac);
                *(s32 *) ((u8 *) b16 + 4) = *(s32 *) ((u8 *) a1 + 0x28) - *(s32 *) ((u8 *) a1 + 0x20);
                *(s32 *) ((u8 *) b16 + 8) = *(s32 *) ((u8 *) v5 + 0x48) - *(s32 *) ((u8 *) a1 + 0x20);
                *(s32 *) ((u8 *) b16 + 0xc) = v1;
                MBi_ReadSegmentHeader((MBiSegmentHeaderInfo *) ((s32) b16), 0x4000, 0x8000, 1);
                if (*(s32 *) ((u8 *) v21 + 4) != 0) {
                    v22 = (MBiSegmentHeaderInfo *) ((s32) b16);
                    do {
                        v23 = *(s32 *) ((u8 *) v21);
                        MBi_ReadSegmentHeader(v22, v23, v23 + *(s32 *) ((u8 *) v21 + 4), 0);
                        v21 += 8;
                    } while (*(s32 *) ((u8 *) v21 + 4) != 0);
                }
                *(s32 *) ((u8 *) *(s32 *) ((u8 *) v5 + 0x48) + ((s32) AutoloadCallback - *(s32 *) ((u8 *) a1 + 0x28))) =
                    0xe12fff1e;
            }
        }
        if (v3 != 0) {
            DC_FlushRange(a1, v1);
        }
    }
    return v3;
}
