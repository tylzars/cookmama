#include "main/code_0203ac18.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02037b8c.h"
#include "main/code_02039f88.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

// non-matching: size: 8 bytes smaller (0x114 vs 0x11c); 19 words differ (first +0xc)
void func_0203af38(s32 a0) {
    struct Unk0203af38Z *v1;
    struct Unk0210bc6c **v2;
    struct Unk021139dc *v3;
    struct Unk021139dc *v4;
    struct Unk0210bc6c *v5;
    s32 v6;
    s16 v7;
    s16 v8;
    struct Unk021139dc *v9;

    v1 = func_0202f368();
    v2 = data_0210d114;
    do {
        v3 = func_0206eab8();
        v3->mUnk_00 = v3->mUnk_04 * v3->mUnk_00 + v3->mUnk_08;
        v2[a0]->mUnk_06 = (u16) ((u32) ((v3->mUnk_00 >> 0x10) * 0x8c) >> 0x10) + 0x3c;
        v4 = func_0206eab8();
        v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
        v2[a0]->mUnk_08 = (u16) ((u32) ((v4->mUnk_00 >> 0x10) * 0x8c) >> 0x10) + 0xa;
        v5 = v2[a0];
        v6 = v1->mUnk_3c;
        v7 = v5->mUnk_08 - 0x50;
        v8 = v5->mUnk_06 - 0x82;
    } while (v8 * v8 + v7 * v7 > v6 * v6);
    v9 = func_0206eab8();
    v9->mUnk_00 = v9->mUnk_04 * v9->mUnk_00 + v9->mUnk_08;
    func_0202bfe4(data_0210d114[a0], (u16) (v9->mUnk_00 >> 0x10 >> 0xf));
    func_0202ec14(0x67);
}

void func_0203af04(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

// non-matching: size: 8 bytes smaller (0x1a0 vs 0x1a8); 34 words differ (first +0x108)
void func_0203ad5c(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;
    struct Unk0203ad5cX *v3;
    s32 v4;
    s32 v5;
    struct Unk021139dc *v6;
    s32 v7;

    v1 = func_0202f368();
    func_0203ac90();
    func_0203ac18();
    v2 = func_020197fc();
    data_0210ceb0 = v2;
    v2->mUnk_30.mUnk_01 = 4;
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    v3 = (struct Unk0203ad5cX *) func_0202f564((s32(*)()) func_0203ad38, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_0203acfc;
    func_02019b4c(data_0210d08c);
    v3->mUnk_30 = 0;
    v3->mUnk_2e = 3;
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038384(1);
    func_02038394(0x7d0);
    func_0206d550(0x21, v3->mUnk_2e);
    v4 = 0;
    v5 = 0;
    do {
        v6 = func_0206eab8();
        v7 = v4 + 0x11;
        v6->mUnk_00 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
        ((s32 *) &data_0210cf34)[v7] =
            (s32) func_0202b024(1, &data_0210cfbc, -1, (u16) (v6->mUnk_00 >> 0x10 >> 0xf), 0);
        func_0202b014((struct Unk0210bc6c *) ((s32 *) &data_0210cf34)[v7], -0x32, 0, 7);
        data_0210ceb4[v4].mUnk_00 = 0;
        v4++;
    } while (v4 < 0x10);
    func_0203ab9c();
    func_0203aa48();
    func_0202c1a0(1);
}

void func_0203ad38(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() == 0) {
        *v1 = (s32(*)()) func_0203aba0;
    }
}

void func_0203acfc(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0x22; v1++) {
        data_0210cf34.mUnk_00[v1] = 0;
    }
    func_0203abe4();
}

s32 func_0203ac90(void) {
    s32 v1;
    struct Unk0203ac90Y b0;

    b0.mUnk_00 = data_02082424.mUnk_00;
    func_0202c490();
    func_0202c3c4();
    func_02038554();
    func_0202e4c4(&b0, 0);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    v1 = *(vu16 *) 0x4000304 & ~0x8000;
    *(vu16 *) 0x4000304 = v1;
    return v1;
}

// non-matching: size, frame: 12 bytes larger (0x84 vs 0x78); 18 words differ (first +0x8)
void func_0203ac18(void) {
    s32 v1;
    s32 v2;
    u8 b0[40];
    u8 b40[40];
    u8 b80[40];

    v1 = (s32) b0;
    for (v2 = 7; v2 != 0; v2--) {
        *(struct Unk0203ac18Z *) ((u8 *) v1) = *(struct Unk0203ac18Z *) ((u8 *) data_02082440);
    }
    *(struct Unk0203ac18Y *) ((u8 *) v1) = *(struct Unk0203ac18Y *) ((u8 *) data_02082440);
    func_0202e0b8((struct Unk020226d0 *) ((s32) b0), (struct Unk020d34c4 *) ((s32) &data_0210cfbc));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b40), (struct Unk020d34c4 *) ((s32) data_0210d024));
    func_0202e0b8((struct Unk020226d0 *) ((s32) b80), (struct Unk020d34c4 *) ((s32) data_0210d08c));
    func_020383bc(0);
    func_0202e38c(3);
}
