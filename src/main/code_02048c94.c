#include "main/code_02048c94.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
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
#include "main/code_02047844.h"
#include "main/code_02048438.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void func_02049594(void) {
    struct Unk02049594Z *v1;
    struct Unk0210bc6c *v2;
    s16 *v3;
    s32 *v4;

    v1 = func_0202f368();
    v2 = data_0210f8a8.mUnk_00[v1->mUnk_1c];
    v2->mUnk_08 = v2->mUnk_08 + 3;
    if (data_0210f8a8.mUnk_00[v1->mUnk_1c]->mUnk_08 < v1->mUnk_1e) {
        return;
    }
    v3 = v1->mUnk_20;
    *v3 = *v3 - 1;
    v4 = v1->mUnk_24;
    *v4 = *v4 | 4;
    data_0210f8a8.mUnk_00[v1->mUnk_1c]->mUnk_08 = v1->mUnk_1e;
    v1->mUnk_10 = 1;
}

void func_02049560(void) {
    struct Unk02031a8cZ *v1;

    v1 = func_0202f368();
    func_0206e764();
    if (func_02019808() != 3) {
        return;
    }
    func_020380f0(func_02019c34);
    v1->mUnk_10 = 1;
}

void func_0204953c(void) {
    func_0202b284(0x2000);
    func_0202e5e0(&data_0210f968);
}

void func_020494b0(void) {
    struct Unk02008cf8B *v1;

    v1 = func_0202f368();
    func_02049408();
    func_02049388();
    func_0202f564((s32(*)()) func_0202caf0, 0xff01);
    func_0202f564((s32(*)()) func_0206e77c, 5);
    func_0202f564((s32(*)()) func_0206e494, 5);
    func_0202f224(1);
    func_020380f0(0);
    func_0202f564((s32(*)()) func_020492e4, 0x10);
    v1->mUnk_00 = (s32(*)()) func_02038100;
    v1->mUnk_14 = (s32(*)()) func_02049474;
    func_0202c1a0(1);
}

void func_02049474(void) {
    s32 v1;

    func_0202dd48();
    func_0202b0f0();
    for (v1 = 0; v1 < 0x40; v1++) {
        ((s32 *) data_0210f608)[v1] = 0;
    }
    func_02049354();
}

s32 func_02049408(void) {
    s32 v1;
    struct Unk02049408Y b0;

    b0.mUnk_00 = data_020830dc.mUnk_00;
    func_0202c490();
    func_0202c3c4();
    func_0202e4c4(&b0, 0);
    func_02038554();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

// non-matching: size, frame: 24 bytes larger (0x98 vs 0x80); 23 words differ (first +0x0)
void func_02049388(void) {
    s32 v2;
    struct Unk020226d0 *v1;
    struct Unk020226d0 b0;
    u8 b40[40];
    u8 b80[40];
    u8 b120[40];

    v1 = &b0;
    for (v2 = 0xa; v2 != 0; v2--) {
        v1->mUnk_00 = data_020830f8.mUnk_00;
    }
    func_0202e0b8(&b0, &data_0210f708);
    func_0202e0b8((struct Unk020226d0 *) b40, &data_0210f770);
    func_0202e0b8((struct Unk020226d0 *) b80, &data_0210f7d8);
    func_0202e0b8((struct Unk020226d0 *) b120, (struct Unk020d34c4 *) data_0210f840);
    func_020383bc(0);
    func_0202e38c(3);
}

void func_02049354(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_0210f708;
    v2 = 0;
    do {
        func_0202e5e0(v1);
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_020492e4(void) {
    struct Unk020492e4Z *v1;

    v1 = func_0202f368();
    v1->mUnk_24 = 0;
    v1->mUnk_28 = 0;
    v1->mUnk_2c = 0;
    v1->mUnk_30 = 0;
    v1->mUnk_32 = 0;
    v1->mUnk_52 = 0;
    func_02049288();
    func_02048c94();
    func_0202f564((s32(*)()) func_02038288, 0x15);
    func_02038384(0);
    func_02038394(0xa8c);
    func_0206d550(0x3e, 0xe);
    v1->mUnk_00 = (s32(*)()) func_0204929c;
}

void func_0204929c(void) {
    s32 (**v1)();

    v1 = func_0202f368();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    func_0202ec14(0x27);
    func_0202f564((s32(*)()) func_02048044, 0x15);
    *v1 = (s32(*)()) func_02048bd4;
}

s32 func_02049288(void) {
    return func_02019b4c(data_0210f840);
}

// non-matching: size, frame: 32 bytes smaller (0x5d4 vs 0x5f4); 180 words differ (first +0x110)
void func_02048c94(void) {
    struct Unk0210bc6c *v1;
    s32 v2;
    s32 v3;
    struct Unk021139dc *v4;
    u16 v5;
    struct Unk021139dc *v6;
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
    s32 v17;
    s32 v18;
    s32 v19;
    s32 v20;
    s32 v21;
    s32 v22;
    s32 v23;
    s32 v24;
    s32 v25;
    s32 v26;
    s32 v27;
    s32 v28;
    s32 v29;
    s32 v30;
    s32 v31;
    s32 v32;
    s32 v33;
    s32 v34;
    struct Unk0210bc6c *v35;
    s32 v36;
    s32 v37;
    s32 v38;
    s32 v39;
    s32 v40;
    struct Unk0210bc6c *v41;
    s32 v42;
    struct Unk0210bc6c *v43;
    struct Unk0210bc6c *v44;

    func_0202f368();
    v1 = func_0202b024(1, &data_0210f708, 0, -1, 0);
    (*(struct Unk02048c94W *) data_0210f608).mUnk_00[0] = v1;
    func_0202b014(v1, 0x80, 0x60, 0x14);
    for (v2 = 0; v2 < 6; v2++) {
        v3 = v2 + 0x3a;
        (*(struct Unk02048c94W *) data_0210f608).mUnk_00[v3] = func_0202b024(1, &data_0210f708, -1, 1, 0);
        v4 = func_0206eab8();
        v4->mUnk_00 = v4->mUnk_04 * v4->mUnk_00 + v4->mUnk_08;
        v5 = (u32) ((v4->mUnk_00 >> 0x10) * 0xa0) >> 0x10;
        v6 = func_0206eab8();
        v6->mUnk_00 = v6->mUnk_04 * v6->mUnk_00 + v6->mUnk_08;
        func_0202b014((*(struct Unk02048c94W *) data_0210f608).mUnk_00[v3], (s16) (v5 + 0x30),
                      (s16) ((u16) ((u32) ((v6->mUnk_00 >> 0x10) * 0x28) >> 0x10) + 0x4c), 0xa);
    }
    v7 = 0;
    v8 = 0;
    v9 = 0;
    v10 = 2;
    do {
        v11 = v7 + 0x2b;
        (*(struct Unk02048c94W *) data_0210f608).mUnk_00[v11] = func_0202b024(1, &data_0210f770, 1, -1, v8);
        v12 = 0xa3 - v7 * 0x23;
        func_0202b014((*(struct Unk02048c94W *) data_0210f608).mUnk_00[v11], (s16) v12, 0x38,
                      (s16) ((*(struct Unk02048c94W *) data_0210f608).mUnk_00[0]->mUnk_0a - 2));
        v13 = v7 + 0x1d;
        (*(struct Unk02048c94W *) data_0210f608).mUnk_00[v13] = func_0202b024(1, &data_0210f770, v10, -1, v9);
        func_0202b014((*(struct Unk02048c94W *) data_0210f608).mUnk_00[v13], (s16) v12, 0x38,
                      (s16) ((*(struct Unk02048c94W *) data_0210f608).mUnk_00[v11]->mUnk_0a - 2));
        v7++;
    } while (v7 < 3);
    v14 = 3;
    v15 = 0x69;
    v16 = 1;
    v17 = 2;
    do {
        v18 = v14 + 0x2b;
        (*(struct Unk02048c94W *) data_0210f608).mUnk_00[v18] = func_0202b024(1, &data_0210f770, 1, -1, 0);
        v19 = 0xb4 - (v15 - 0x69);
        func_0202b014((*(struct Unk02048c94W *) data_0210f608).mUnk_00[v18], (s16) v19, 0x48,
                      (s16) ((*(struct Unk02048c94W *) data_0210f608).mUnk_00[0]->mUnk_0a - 2));
        v20 = v14 + 0x1d;
        (*(struct Unk02048c94W *) data_0210f608).mUnk_00[v20] = func_0202b024(v16, &data_0210f770, v17, -1, 0);
        func_0202b014((*(struct Unk02048c94W *) data_0210f608).mUnk_00[v20], (s16) v19, 0x48,
                      (s16) ((*(struct Unk02048c94W *) data_0210f608).mUnk_00[v18]->mUnk_0a - 2));
        v14++;
        v15 += 0x23;
    } while (v14 < 7);
    v21 = 7;
    v22 = 0xf5;
    v23 = 1;
    v24 = 2;
    do {
        v25 = v21 + 0x2b;
        (*(struct Unk02048c94W *) data_0210f608).mUnk_00[v25] = func_0202b024(1, &data_0210f770, 1, -1, 0);
        v26 = 0xb4 - (v22 - 0xf5);
        func_0202b014((*(struct Unk02048c94W *) data_0210f608).mUnk_00[v25], (s16) v26, 0x60,
                      (s16) ((*(struct Unk02048c94W *) data_0210f608).mUnk_00[0]->mUnk_0a - 2));
        v27 = v21 + 0x1d;
        (*(struct Unk02048c94W *) data_0210f608).mUnk_00[v27] = func_0202b024(v23, &data_0210f770, v24, -1, 0);
        func_0202b014((*(struct Unk02048c94W *) data_0210f608).mUnk_00[v27], (s16) v26, 0x60,
                      (s16) ((*(struct Unk02048c94W *) data_0210f608).mUnk_00[v25]->mUnk_0a - 2));
        v21++;
        v22 += 0x23;
    } while (v21 < 0xb);
    v28 = 0x181;
    v29 = 0xb;
    v30 = 1;
    v31 = 2;
    do {
        v32 = v29 + 0x2b;
        (*(struct Unk02048c94W *) data_0210f608).mUnk_00[v32] = func_0202b024(1, &data_0210f770, 1, -1, 0);
        v33 = 0xa3 - (v28 - 0x181);
        func_0202b014((*(struct Unk02048c94W *) data_0210f608).mUnk_00[v32], (s16) v33, 0x70,
                      (s16) ((*(struct Unk02048c94W *) data_0210f608).mUnk_00[0]->mUnk_0a - 2));
        v34 = v29 + 0x1d;
        (*(struct Unk02048c94W *) data_0210f608).mUnk_00[v34] = func_0202b024(v30, &data_0210f770, v31, -1, 0);
        func_0202b014((*(struct Unk02048c94W *) data_0210f608).mUnk_00[v34], (s16) v33, 0x70,
                      (s16) ((*(struct Unk02048c94W *) data_0210f608).mUnk_00[v32]->mUnk_0a - 2));
        v29++;
        v28 += 0x23;
    } while (v29 < 0xe);
    v35 = func_0202b024(1, &data_0210f770, 8, -1, 0x80);
    (*(struct Unk02048c94W *) data_0210f608).mUnk_e4 = v35;
    func_0202b014(v35, 0xbc, 0x51, 2);
    v36 = 0;
    v37 = 0;
    v38 = 0xe;
    v39 = -0x32;
    do {
        v40 = v36 + 0x1d;
        (*(struct Unk02048c94W *) data_0210f608).mUnk_00[v40] = func_0202b024(1, &data_0210f770, 2, -1, 0);
        v41 = (*(struct Unk02048c94W *) data_0210f608).mUnk_00[v36 + 0x2b];
        func_0202b014((*(struct Unk02048c94W *) data_0210f608).mUnk_00[v40], v41->mUnk_06, v41->mUnk_08,
                      (s16) (v41->mUnk_0a - 2));
        v42 = v36 + 0xf;
        (*(struct Unk02048c94W *) data_0210f608).mUnk_00[v42] = func_0202b024(1, &data_0210f770, v38, -1, v37);
        func_0202b014((*(struct Unk02048c94W *) data_0210f608).mUnk_00[v42],
                      (*(struct Unk02048c94W *) data_0210f608).mUnk_00[v40]->mUnk_06, v39,
                      (s16) ((*(struct Unk02048c94W *) data_0210f608).mUnk_74->mUnk_0a - 2));
        v36++;
    } while (v36 < 0xe);
    v43 = func_0202b024(1, &data_0210f708, -1, 0, 2);
    v44 = (*(struct Unk02048c94W *) data_0210f608).mUnk_e4;
    (*(struct Unk02048c94W *) data_0210f608).mUnk_04 = v43;
    func_0202b014(v43, v44->mUnk_06, (s16) (v44->mUnk_08 - 0x28), 1);
    (*(struct Unk02048c94W *) data_0210f608).mUnk_04->mUnk_10 = 0xbfff;
}
