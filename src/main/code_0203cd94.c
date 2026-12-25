#include "main/code_0203cd94.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202ec14.h"
#include "main/code_0203c170.h"
#include "main/code_0206ce88.h"

// non-matching: size, frame: 124 bytes larger (0x258 vs 0x1dc); 114 words differ (first +0x4)
void func_0203cd94(void) {
    struct Unk0203cd94X *v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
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
    struct Unk0203cd94Z *v17;
    s32 v18;
    s32 v19;

    v1 = func_0202f368();
    v2 = 0;
    if (v1->mUnk_2a > 0) {
        v3 = -1;
        v4 = 3;
        v5 = 2;
        v6 = 0;
        v7 = 0;
        v8 = 0;
        v9 = 0;
        v10 = 0;
        v11 = 0x19;
        do {
            v12 = 0;
            v13 = v2 + 0x3c;
            v14 = 1;
            v15 = v13;
            do {
                v16 = v12 + v6;
                ((struct Unk0210bc6c **) &data_0210d540)[v16] =
                    func_0202b024(1, &data_0210d6b8, *(s16 *) ((u8 *) v1 + (v2 << 3) + (v12 << 1) + 0x32) << 1, v3, v7);
                func_0202b014(((struct Unk0210bc6c **) &data_0210d540)[v16],
                              ((struct Unk0210bc6c **) &data_0210d540)[v15]->mUnk_06, (s16) (0x78 - v12 * 0x14), 1);
                v17 = &v1->mUnk_00[v2].mUnk_00[v12];
                ((struct Unk0210bc6c **) &data_0210d540)[v16]->mUnk_1a = 0;
                v12++;
                if (*(s16 *) ((u8 *) v17 + 0x4a) != *(s16 *) ((u8 *) v17 + 0x32)) {
                    v14 = 0;
                }
            } while (v12 < 4);
            if (v14 == 1) {
                v1->mUnk_6a = v1->mUnk_6a + 1;
                v18 = v2 + 0x3f;
                ((struct Unk0210bc6c **) &data_0210d540)[v18] = func_0202b024(1, &data_0210d650, 2, -1, v9);
                func_0206ce88();
            } else {
                v18 = v2 + 0x3f;
                ((struct Unk0210bc6c **) &data_0210d540)[v18] = func_0202b024(1, &data_0210d650, v4, v3, v8);
                v1->mUnk_24 = v1->mUnk_24 | 2;
            }
            func_0202b014(((struct Unk0210bc6c **) &data_0210d540)[v18],
                          ((struct Unk0210bc6c **) &data_0210d540)[v15]->mUnk_06, v11, 1);
            v2++;
            v19 = v6 + 4;
            v6 = v19;
        } while (v2 < v1->mUnk_2a);
    }
    v1->mUnk_68 = v1->mUnk_68 + 1;
    *(s32(**)())((u8 *) v1) = (s32(*)()) func_0203cb6c;
    v1->mUnk_26 = 0;
}
