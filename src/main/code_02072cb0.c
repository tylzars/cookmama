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

void func_02072f10(void) {
    struct Unk02008cf8B *v1;
    struct Unk020d3328 *v2;
    s32 v3;
    struct Unk02072f10X v4;

    v1 = func_0202f368();
    v2 = func_020197fc();
    v3 = v2->mUnk_14;
    v4 = data_02084c24;
    data_02113de0 = 0;
    if (v2->mUnk_16 == 4) {
        v2->mUnk_30.mUnk_01 = 5;
        v3 = v4.mUnk_00[v2->mUnk_30.mUnk_00];
    } else {
        if (v3 >= 0x30) {
            v3 = 0;
        }
        if (data_020c23e8[v3].mUnk_00 == -1) {
            v3 = 0;
        }
    }
    data_02113de8 = &data_020c23e8[v3];
    data_02113de4 = (struct Unk020722b8T *) ((s32 *) data_020c18ac)[data_020c23e8[v3].mUnk_00 - 0xa];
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

void func_02072cb0(void) {
    struct Unk02072cb0Z v1;

    v1 = data_02084c54;
    OS_SPrintf((char *) &v1.mUnk_00[1].mUnk_00.mUnk_08[0x15], (char *) data_020c2aa8, data_02113de8->mUnk_00);
    OS_SPrintf((char *) &v1.mUnk_00[1].mUnk_00.mUnk_0c[0x15], (char *) data_020c2ab4, data_02113de8->mUnk_00);
    OS_SPrintf((char *) &v1.mUnk_00[1].mUnk_00.mUnk_10[0x15], (char *) data_020c2ac0, data_02113de8->mUnk_00);
    OS_SPrintf((char *) &v1.mUnk_00[1].mUnk_00.mUnk_14[0x15], (char *) data_020c2acc, data_02113de8->mUnk_00);
    OS_SPrintf((char *) &v1.mUnk_00[2].mUnk_00.mUnk_04[0x16], (char *) data_020c2ad8, data_02113de8->mUnk_00);
    OS_SPrintf((char *) &v1.mUnk_00[2].mUnk_00.mUnk_0c[0x16], (char *) data_020c2ae4, data_02113de8->mUnk_00);
    OS_SPrintf((char *) &v1.mUnk_00[2].mUnk_00.mUnk_14[0x16], (char *) data_020c2af0, data_02113de8->mUnk_00);
    func_0202e0b8(&v1.mUnk_00[0], (struct Unk020d34c4 *) ((s32) &data_02113dec));
    func_0202e0b8(&v1.mUnk_00[1], (struct Unk020d34c4 *) ((s32) data_02113e54));
    func_0202e0b8(&v1.mUnk_00[2], (struct Unk020d34c4 *) ((s32) data_02113ebc));
    func_0202e0b8(&v1.mUnk_00[3], (struct Unk020d34c4 *) ((s32) data_02113f24));
    func_020383bc(0);
    func_0206ea34(2, (struct Unk020d34c4 *) ((s32) data_02113f8c));
    func_0206ea34(1, (struct Unk020d34c4 *) ((s32) data_02113ff4));
}
