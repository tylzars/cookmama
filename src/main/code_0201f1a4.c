#include "main/code_0201f1a4.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"
#include "main/code_0201e4c8.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

s32 func_0201f4ec(s32 a0, void *a1) {
    return func_0202d4f8(func_0201f48c(a0), a1);
}

struct Unk0202d4f8 *func_0201f4a0(s32 a0) {
    data_020ad4f0[a0].mUnk_00 = data_020acf38[a0].mUnk_00[func_0202f6d0()];
    return &data_020ad4d8[a0];
}

struct Unk0202d4f8 *func_0201f48c(s32 a0) {
    return &data_020ad4d8[a0];
}

void func_0201f3dc(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    data_020d3aec = 0;
    func_020537c4(func_020197fc(), 0, 0x180);
    func_0201f2b4();
    func_0201f20c();
    func_0201f1a4();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(0);
    func_0202f564((s32(*)()) func_0201f118, 0x10);
    v1->mUnk_00 = (s32(*)()) func_0201f3a8;
    v1->mUnk_14 = (s32(*)()) func_0201f368;
    func_0202c1a0(1);
    func_0202edb0(1);
}

void func_0201f3a8(void) {
    struct Unk0201f3a8Z *v1;
    s32 v2;

    v1 = func_0202f368();
    v2 = data_020d3aec;
    if (v2 != 0) {
        v1->mUnk_1c = v2;
        v1->mUnk_00 = (s32(*)()) func_0202f834;
    }
}

void func_0201f368(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    func_0202dd48();
    func_0202b0f0();
    func_0202c59c();
    v1 = &data_020d3af4;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 0xa);
}

s32 func_0201f2b4(void) {
    s32 v1;

    func_0202c490();
    func_0202c3c4();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 8, 0x20, 0xa, 7);
    *(volatile s32 *) 0x4001000 = (*(volatile s32 *) 0x4001000 & ~0x1f00) | 0x1a00;
    G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0, 8, 0xa, 7);
    G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 0, 8, 0xd, 4);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size: 4 bytes larger (0xac vs 0xa8); 10 words differ (first +0x14)
s32 func_0201f20c(void) {
    struct Unk02080e3c *v1;
    struct Unk0201f20cZ *v2;
    s32 v3;
    struct Unk0201f20cZ b4;
    u8 b32[28];
    u8 b60[28];

    v1 = &data_02080e3c;
    v2 = &b4;
    for (v3 = 5; v3 != 0; v3--) {
        v2->mUnk_00 = v1->mUnk_00;
    }
    v2->mUnk_00.mUnk_00 = v1->mUnk_00.mUnk_00;
    func_0202e4c4(&b4, 0);
    func_0202e4c4(b32, 0);
    func_0202e4c4(b60, 0);
    func_0202e404(0, 2, 0, 1, data_020aa42c);
    *(volatile s32 *) 0x4001014 = 0x40000;
    ((vu16 *) HW_BG_PLTT)[0] = 0x7fff;
    ((vu16 *) HW_DB_BG_PLTT)[0] = 0x7fff;
    return 0x5000400;
}

// non-matching: size, frame: 24 bytes larger (0x80 vs 0x68); 22 words differ (first +0x4)
void func_0201f1a4(void) {
    s32 v5;
    struct Unk020226d0 *v4;
    struct Unk020d34c4 *v3;
    s32 v2;
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;

    v1 = &b0;
    for (v2 = 0x19; v2 != 0; v2--) {
        v1->mUnk_00 = data_02080e90.mUnk_00;
    }
    v3 = &data_020d3af4;
    v4 = &b0;
    v5 = 0;
    do {
        func_0202e0b8(v4, v3);
        v5++;
        v3++;
        v4++;
    } while (v5 < 0xa);
    func_0202e38c(3);
}
