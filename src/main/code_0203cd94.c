#include "main/code_0203cd94.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202ec14.h"
#include "main/code_0203c170.h"
#include "main/code_0206ce88.h"

void func_0203cd94(void) {
    struct Unk0203cd94X *p;
    s32 j;
    s32 i;
    s32 f;

    p = func_0202f368();
    for (i = 0; i < p->mUnk_2a; i++) {
        f = 1;
        for (j = 0; j < 4; j++) {
            ((struct Unk0210bc6c **) &data_0210d540)[i * 4 + j] =
                func_0202b024(1, &data_0210d6b8, p->mUnk_32[i][j] * 2, -1, 0);
            func_0202b014(((struct Unk0210bc6c **) &data_0210d540)[i * 4 + j],
                          ((struct Unk0210bc6c **) &data_0210d540)[i + 0x3c]->mUnk_06, (s16) (0x78 - j * 0x14), 1);
            ((struct Unk0210bc6c **) &data_0210d540)[i * 4 + j]->mUnk_1a = 0;
            if (p->mUnk_4a[i][j] != p->mUnk_32[i][j]) {
                f = 0;
            }
        }
        if (f == 1) {
            p->mUnk_6a++;
            ((struct Unk0210bc6c **) &data_0210d540)[i + 0x3f] = func_0202b024(1, &data_0210d650, 2, -1, 0);
            func_0206ce88();
        } else {
            ((struct Unk0210bc6c **) &data_0210d540)[i + 0x3f] = func_0202b024(1, &data_0210d650, 3, -1, 0);
            p->mUnk_24 |= 2;
        }
        func_0202b014(((struct Unk0210bc6c **) &data_0210d540)[i + 0x3f],
                      ((struct Unk0210bc6c **) &data_0210d540)[i + 0x3c]->mUnk_06, 0x19, 1);
    }
    p->mUnk_68++;
    p->mUnk_00 = (s32(*)()) func_0203cb6c;
    p->mUnk_26 = 0;
}
