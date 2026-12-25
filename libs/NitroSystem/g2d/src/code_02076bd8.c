#include "code_02076bd8.h"
#include "cell_data_unpack.h"
#include "code_02076e84.h"
#include "code_02076ee4.h"
#include "code_02076fc8.h"
#include "screen_data_unpack.h"

void func_02076dac(s32 a0) {
    s32 v1;
    u16 v2;
    NNSG2dCellDataWithBR *v3;
    s32 v4;
    s32 v5;
    s32 v6;

    *(s32 *) ((u8 *) a0 + 4) += a0;
    v1 = (s32) GetPtrOamArrayHead_((NNSG2dCellDataBank *) a0);
    for (v2 = 0; v2 < (u32) * (u16 *) ((u8 *) a0); v2++) {
        v3 = NNS_G2dGetCellDataByIdx((NNSG2dCellDataBank *) a0, v2);
        *(s32 *) ((u8 *) v3 + 4) += v1;
    }
    v4 = *(s32 *) ((u8 *) a0 + 0xc);
    if (v4 != 0) {
        *(s32 *) ((u8 *) a0 + 0xc) = v4 + a0;
        v5 = *(s32 *) ((u8 *) a0 + 0xc);
        *(s32 *) ((u8 *) v5 + 4) += v5;
        *(s32 *) ((u8 *) a0 + 0xc) = v5;
    }
    v6 = *(s32 *) ((u8 *) a0 + 0x14);
    if (v6 == 0) {
        return;
    }
    *(s32 *) ((u8 *) a0 + 0x14) = v6 + a0;
    func_02076ed4(*(s32 *) ((u8 *) a0 + 0x14));
}

s32 func_02076d5c(NNSG2dBinaryFileHeader *a0, s32 *a1) {
    s32 v1;

    v1 = (s32) FindPartByTag(a0, 0x41424e4b);
    if (v1 == 0) {
        *a1 = 0;
        return 0;
    }
    func_02076bd8(v1 + 8);
    *a1 = v1 + 8;
    return 1;
}

void func_02076d50(NNSG2dBinaryFileHeader *a0, s32 *a1) {
    func_02076d5c(a0, a1);
}

// non-matching: size, frame: 16 bytes smaller (0x168 vs 0x178); 61 words differ (first +0x0)
void func_02076bd8(s32 a0) {
    u16 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    u16 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    u32 v10;
    s32 v11;
    s32 v12;
    u32 v13;
    s32 v14;
    s32 v15;

    v1 = 0;
    *(s32 *) ((u8 *) a0 + 4) += a0;
    *(s32 *) ((u8 *) a0 + 8) += a0;
    *(s32 *) ((u8 *) a0 + 0xc) += a0;
    v2 = *(s32 *) ((u8 *) a0 + 4);
    v3 = *(s32 *) ((u8 *) a0 + 8);
    v4 = *(s32 *) ((u8 *) a0 + 0xc);
    if ((u32) * (u16 *) ((u8 *) a0) > 0) {
        do {
            v5 = v2 + (v1 << 4);
            *(s32 *) ((u8 *) v5 + 0xc) = v3 + *(s32 *) ((u8 *) v5 + 0xc);
            for (v6 = 0; v6 < (u32) * (u16 *) ((u8 *) v2 + (v1 << 4)); v6++) {
                v7 = *(s32 *) ((u8 *) v5 + 0xc);
                *(s32 *) ((u8 *) v7 + (v6 << 3)) = v4 + *(s32 *) ((u8 *) v7 + (v6 << 3));
            }
            v1++;
        } while (v1 < (u32) * (u16 *) ((u8 *) a0));
    }
    v8 = *(s32 *) ((u8 *) a0 + 0x14);
    if (v8 == 0) {
        return;
    }
    *(s32 *) ((u8 *) a0 + 0x14) = v8 + a0;
    v9 = *(s32 *) ((u8 *) a0 + 0x14);
    v10 = 0;
    v11 = v9 + 8;
    *(s32 *) ((u8 *) v11 + 4) += v11;
    if ((u32) * (u16 *) ((u8 *) v9 + 8) <= 0) {
        return;
    }
    do {
        v12 = *(s32 *) ((u8 *) v11 + 4);
        v13 = 0;
        v14 = v12 + v10 * 0xc;
        *(s32 *) ((u8 *) v14 + 4) += v11;
        *(s32 *) ((u8 *) v14 + 8) += v11;
        if ((u32) * (u16 *) ((u8 *) v12 + v10 * 0xc) > 0) {
            do {
                v15 = *(s32 *) ((u8 *) v14 + 8);
                v13++;
                *(s32 *) ((u8 *) v15 + v13 * 4) += v11;
            } while (v13 < (u32) * (u16 *) ((u8 *) v14));
        }
        v10++;
    } while (v10 < (u32) * (u16 *) ((u8 *) v11));
}
