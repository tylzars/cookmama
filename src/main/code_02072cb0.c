#include "main/code_02072cb0.h"
#include "code_020015b0.h"
#include "code_02003d08.h"
#include "code_020084c8.h"
#include "code_02073e2c.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02033f08.h"
#include "main/code_02037b8c.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "main/code_020717b0.h"
#include "main/code_02072074.h"
#include "registers.h"

void func_02073068(void) {
    func_02073e2c();
}

// non-matching: size, frame: 16 bytes larger (0x168 vs 0x158); 50 words differ (first +0x0)
void func_02072f10(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;
    struct Unk02072f10X *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 *v8;
    struct Unk02072f10W *v9;
    s32 v10;
    struct Unk02072f10W *v11;
    s32 *v12;
    struct Unk02072f10W b0;

    v1 = func_0202f368();
    v2 = func_020197fc();
    v3 = &data_02084c24;
    v4 = v3->mUnk_00;
    v5 = v3->mUnk_04;
    v6 = v3->mUnk_08;
    v7 = v3->mUnk_0c;
    v8 = &v3->mUnk_10;
    v9 = &b0;
    v10 = v2->mUnk_14;
    v11 = v9;
    v11->mUnk_00[0] = v4;
    v11->mUnk_04 = v5;
    v11->mUnk_08 = v6;
    v11->mUnk_0c = v7;
    v12 = &v11->mUnk_10;
    *v12 = *v8;
    data_02113de0 = 0;
    if (v2->mUnk_16 == 4) {
        v2->mUnk_30.mUnk_01 = 5;
        v10 = v9->mUnk_00[v2->mUnk_30.mUnk_00];
    } else {
        if (v10 >= 0x30) {
            v10 = 0;
        }
        if (data_020c23e8[v10].mUnk_00 == -1) {
            v10 = 0;
        }
    }
    data_02113de8 = &data_020c23e8[v10];
    data_02113de4 = (struct Unk020722b8T *) ((s32 *) data_020c18ac)[data_020c23e8[v10].mUnk_00 - 0xa];
    data_02113ddc = 0;
    func_02072e2c();
    func_02072cb0();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_0202f564((s32(*)()) func_02072ac8, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02072ed4;
    v1->mUnk_14 = (s32(*)()) func_02072eb4;
    func_0202c1a0(1);
}

void func_02072ed4(void) {
    struct Unk02008cf8B *v1;
    s32 (*v2)();

    v1 = func_0202f368();
    v2 = data_02113de0;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
        data_02113de0 = 0;
    }
}

void func_02072eb4(void) {
    func_02034174();
    func_0202dd48();
    func_0202b0f0();
    func_02072c7c();
}

s32 func_02072e2c(void) {
    s32 v1;
    struct Unk02072e2cY b4;

    b4.mUnk_00 = data_02084c38.mUnk_00;
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4(&b4, 0);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size: 4 bytes larger (0x180 vs 0x17c); 23 words differ (first +0x8)
void func_02072cb0(void) {
    s32 v1;
    s32 v2;
    u8 b0[40];
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];

    v1 = (s32) b0;
    for (v2 = 0xa; v2 != 0; v2--) {
        *(struct Unk02072cb0Z *) ((u8 *) v1) = *(struct Unk02072cb0Z *) ((u8 *) data_02084c54);
    }
    OS_SPrintf((char *) (*(s32 *) ((u8 *) b40 + 8) + 0x15), (char *) ((s32) data_020c2aa8),
               *(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_02113de8)));
    OS_SPrintf((char *) (*(s32 *) ((u8 *) b40 + 0xc) + 0x15), (char *) ((s32) data_020c2ab4),
               *(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_02113de8)));
    OS_SPrintf((char *) (*(s32 *) ((u8 *) b40 + 0x10) + 0x15), (char *) ((s32) data_020c2ac0),
               *(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_02113de8)));
    OS_SPrintf((char *) (*(s32 *) ((u8 *) b40 + 0x14) + 0x15), (char *) ((s32) data_020c2acc),
               *(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_02113de8)));
    OS_SPrintf((char *) (*(s32 *) ((u8 *) b80 + 4) + 0x16), (char *) ((s32) data_020c2ad8),
               *(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_02113de8)));
    OS_SPrintf((char *) (*(s32 *) ((u8 *) b80 + 0xc) + 0x16), (char *) ((s32) data_020c2ae4),
               *(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_02113de8)));
    OS_SPrintf((char *) (*(s32 *) ((u8 *) b80 + 0x14) + 0x16), (char *) ((s32) data_020c2af0),
               *(s32 *) ((u8 *) *(s32 *) ((u8 *) &data_02113de8)));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b0), (struct Unk020d34c4 *) ((s32) &data_02113dec));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b40), (struct Unk020d34c4 *) ((s32) data_02113e54));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b80), (struct Unk020d34c4 *) ((s32) data_02113ebc));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b120), (struct Unk020d34c4 *) ((s32) data_02113f24));
    func_020383bc(0);
    func_0206ea34(2, (struct Unk020d34c4 *) ((s32) data_02113f8c));
    func_0206ea34(1, (struct Unk020d34c4 *) ((s32) data_02113ff4));
}
