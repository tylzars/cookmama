#include "main/code_02028818.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201f1a4.h"
#include "main/code_02027b44.h"
#include "main/code_02027fac.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_0202f8e4.h"
#include "main/code_02053080.h"

// non-matching: size, frame: 4 bytes larger (0x250 vs 0x24c); 68 words differ (first +0x0)
void func_02028818(void) {
    struct Unk020d3328 *v1;
    s32 v2;
    s32 v3;
    void *v4;
    struct Unk0202d4f8 *v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    u8 b0[44];

    v1 = func_020197fc();
    v2 = (s32) (func_0202f7e0() + 0xae);
    *(struct Unk02028818Z *) ((u8 *) b0) = *(struct Unk02028818Z *) ((u8 *) data_02081774);
    func_0202dd68(4);
    if (*(s32 *) ((u8 *) &data_020d4ef4) == 0) {
        if (*(s32 *) ((u8 *) &data_020d4ef8) != 0) {
            func_0201f4a0(0x2f);
            func_0201f4ec(0x2f, (void *) ((s32) data_020d5228));
            v3 = func_02027ee8(*(s32 *) ((u8 *) v1 + 0x10));
            v4 = func_0201955c(v3);
            func_0201f4a0(*(s32 *) ((u8 *) v4) + 0x30);
            func_0201f4ec(*(s32 *) ((u8 *) v4) + 0x30, (void *) ((s32) data_020d5228));
            v5 = func_0201f4a0(0x32);
            func_02053794((u8 *) (*(s32 *) ((u8 *) v5 + 0x18) + 1), (u8 *) (*(s32 *) ((u8 *) b0 + 0x28)), 1);
            v6 = v2 + 2;
            if (*(s32 *) ((u8 *) v4) != 0) {
                *(u16 *) ((u8 *) v5 + 4) = 0x2c;
            } else {
                *(u16 *) ((u8 *) v5 + 4) = 0x58;
            }
            v7 = *(s8 *) ((u8 *) v6 + v3 * 3);
            v8 = v6 + v3 * 3;
            if (v7 > 9) {
                func_02053794((u8 *) (*(s32 *) ((u8 *) v5 + 0x18) + 1), (u8 *) (*(s32 *) ((u8 *) b0 + (v7 / 0xa << 2))),
                              1);
            }
            v9 = *(s8 *) ((u8 *) v8);
            func_02053794((u8 *) (*(s32 *) ((u8 *) v5 + 0x18) + 2), (u8 *) (*(s32 *) ((u8 *) b0 + (v9 % 0xa << 2))), 1);
            func_0201f4ec(0x32, (void *) ((s32) data_020d5228));
            return;
        }
        func_0201f4a0(0x2c);
        func_0201f4ec(0x2c, (void *) ((s32) data_020d5228));
        return;
    }
    v10 = *(s32 *) ((u8 *) &data_020d4ef8);
    switch (v10) {
        case 0:
            func_0201f4a0(0x27);
            func_0201f4ec(0x27, (void *) ((s32) data_020d5228));
            break;
        case 1:
            if (func_0203047c() != 3) {
                func_0201f4a0(0x28);
                func_0201f4ec(0x28, (void *) ((s32) data_020d5228));
                return;
            }
            func_0201f4a0(0x2b);
            func_0201f4ec(0x2b, (void *) ((s32) data_020d5228));
            break;
        case 2:
            func_0201f4a0(0x29);
            func_0201f4ec(0x29, (void *) ((s32) data_020d5228));
            break;
    }
}
