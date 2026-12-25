#include "main/code_02021928.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_02053080.h"

void func_02021ae8(s32 a0) {
    s32 v1;
    s32 v2;
    struct Unk020d34c4 *v3;
    s32 v4;

    func_0202dd48();
    v1 = 0;
    v2 = a0 + 0x38;
    do {
        func_0202b1a0((struct Unk0206dd7c **) v2);
        v1++;
        v2 += 4;
    } while (v1 < 0xa);
    v3 = &data_020d44a8;
    v4 = 0;
    do {
        func_0202e5e0(v3);
        v4++;
        v3++;
    } while (v4 < 2);
}

// non-matching: size, frame: 24 bytes larger (0x10c vs 0xf4); 44 words differ (first +0x0)
void func_020219f4(void) {
    struct Unk020226d0 *v1;
    struct Unk020d3328 *v2;
    s32 v3;
    s32 v4;
    char *v5;
    char *v6;
    char *v7;
    struct Unk020d34c4 *v8;
    struct Unk020226d0 *v9;
    s32 v10;
    struct Unk020226d0 b4;

    v1 = &b4;
    v2 = func_020197fc();
    for (v3 = 5; v3 != 0; v3--) {
        v1->mUnk_00 = data_02081298.mUnk_00;
    }
    v4 = v2->mUnk_40[v2->mUnk_38].mUnk_00;
    if (v2->mUnk_16 == 4 && v2->mUnk_30.mUnk_04 == 0) {
        v4 = 1;
    }
    v5 = (char *) (*(s32 *) ((u8 *) &b4 + 0x2c));
    *(u8 *) ((u8 *) v5 + func_020537a0(v5) - 6) = v4 + 0x31;
    v6 = (char *) (*(s32 *) ((u8 *) &b4 + 0x34));
    *(u8 *) ((u8 *) v6 + func_020537a0(v6) - 6) = v4 + 0x31;
    v7 = (char *) (*(s32 *) ((u8 *) &b4 + 0x38));
    *(u8 *) ((u8 *) v7 + func_020537a0(v7) - 6) = v4 + 0x31;
    v8 = &data_020d44a8;
    v9 = &b4;
    v10 = 0;
    do {
        func_0202e0b8(v9, v8);
        v10++;
        v8++;
        v9++;
    } while (v10 < 2);
    func_0202e404(1, 2, 6, 3, data_020ae538);
}

void func_02021928(struct Unk02021928Z *a0) {
    struct Unk020d3328 *v1;

    v1 = func_020197fc();
    a0->mUnk_3c = func_0202b024(4, &data_020d44a8, -1, 1, 0);
    func_0202b014(a0->mUnk_3c, 0x80, 0x60, 2);
    func_0202bea8(a0->mUnk_3c, 0x2000);
    a0->mUnk_40 = func_0202b024(4, &data_020d44a8, -1, v1->mUnk_40[v1->mUnk_38].mUnk_00 + 3, 0);
    func_0202b014(a0->mUnk_40, 0x80, 0x60, 0);
    if (v1->mUnk_16 != 4) {
        return;
    }
    if (v1->mUnk_30.mUnk_04 != 0) {
        return;
    }
    func_0202bc4c(a0->mUnk_40, 0);
}
