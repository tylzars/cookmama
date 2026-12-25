#include "main/code_02022cdc.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_020222d8.h"
#include "main/code_02023ab0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"
#include "main/code_0206e6a4.h"

void func_0202304c(s32 a0) {
    s32 v1;
    struct Unk020a7358 *v2;
    s32 v3;

    v1 = func_020194b8();
    v2 = func_02019758(0);
    func_0202f7e0();
    func_020537c4(data_020d45a8, 0, 0xa2);
    switch (a0) {
        case 0:
            data_020d45a0 = 0;
            for (v3 = 0; v3 < v1; v3++) {
                data_020d45a8[data_020d45a0] = func_02019480(v3 + 1);
                data_020d45a0++;
            }
            data_020d459c = data_020d45a0 / 0xa;
            if (data_020d45a0 % 0xa != 0) {
                data_020d459c++;
            }
            break;
        case 1:
            data_020d45a0 = 0;
            for (v3 = 0; v3 < v1; v3++) {
                if (v2[func_02019480(v3 + 1)].mUnk_11 == 1) {
                    data_020d45a8[data_020d45a0] = func_02019480(v3 + 1);
                    data_020d45a0++;
                }
            }
            data_020d459c = data_020d45a0 / 0xa;
            if (data_020d45a0 % 0xa != 0) {
                data_020d459c++;
            }
            data_020d458c = 0;
            break;
        case 2:
            data_020d45a0 = 0;
            for (v3 = 0; v3 < v1; v3++) {
                if (v2[func_02019480(v3 + 1)].mUnk_11 == 2) {
                    data_020d45a8[data_020d45a0] = func_02019480(v3 + 1);
                    data_020d45a0++;
                }
            }
            data_020d459c = data_020d45a0 / 0xa;
            if (data_020d45a0 % 0xa != 0) {
                data_020d459c++;
            }
            break;
    }
}

void func_02022cdc(void) {
    struct Unk021139ac *v1;
    struct Unk02022cdcX *v2;
    s32 v3;

    v1 = func_0206e764();
    v2 = func_0202f368();
    switch (v2->mUnk_20) {
        case 0:
            v2->mUnk_28 = func_0202b024(1, &data_020d471c, 0, -1, 1);
            func_0202b014(v2->mUnk_28, 0x80, 0x6e, 9);
            v2->mUnk_28->mUnk_0c = 0x340;
            v2->mUnk_28->mUnk_0e = 0x100;
            v3 = func_02018f0c();
            v3--;
            v2->mUnk_2c = func_0202b024(1, &(&data_020d471c)[v3 / 0x10 + 1], v3 % 0x10, -1, 1);
            func_0202b014(v2->mUnk_2c, 0x80, 0x5c, 8);
            v2->mUnk_2c->mUnk_0c = v2->mUnk_28->mUnk_0e = 0;
            v2->mUnk_20 = v2->mUnk_20 + 1;
            break;
        case 1:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            if (v2->mUnk_1c <= 9) {
                v2->mUnk_28->mUnk_0c += 0x200;
                v2->mUnk_28->mUnk_0e += 0x200;
                if (v2->mUnk_1c == 6) {
                    func_02023dac();
                    func_0202ec14(0x15);
                }
            } else if (v2->mUnk_1c <= 0xb) {
                v2->mUnk_28->mUnk_0c -= 0x100;
                v2->mUnk_28->mUnk_0e -= 0x100;
            } else {
                v2->mUnk_28->mUnk_0c = 0x1340;
                v2->mUnk_28->mUnk_0e = 0x1100;
                v2->mUnk_1c = 0;
                v2->mUnk_20 = 3;
            }
            v2->mUnk_2c->mUnk_0e = v2->mUnk_28->mUnk_0c - 0x340;
            v2->mUnk_2c->mUnk_0c = v2->mUnk_2c->mUnk_0e;
            break;
        case 2:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            if (v2->mUnk_1c <= 2) {
                v2->mUnk_28->mUnk_0c += 0x100;
                v2->mUnk_28->mUnk_0e = v2->mUnk_28->mUnk_0c;
            } else if (v2->mUnk_1c <= 9) {
                v2->mUnk_28->mUnk_0c -= 0x200;
                v2->mUnk_28->mUnk_0e = v2->mUnk_28->mUnk_0c;
                if (v2->mUnk_1c == 4) {
                    func_0202dd68(3);
                    func_0202ec14(0x16);
                }
            } else {
                v2->mUnk_28->mUnk_0e = 0;
                v2->mUnk_28->mUnk_0c = v2->mUnk_28->mUnk_0e;
                v2->mUnk_1c = 0;
                v2->mUnk_20 = 0x63;
            }
            func_0202bc4c(v2->mUnk_2c, 0x1f - (v2->mUnk_1c << 1));
            v2->mUnk_2c->mUnk_0e = v2->mUnk_28->mUnk_0c;
            v2->mUnk_2c->mUnk_0c = v2->mUnk_2c->mUnk_0e;
            break;
        case 3:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            if (v2->mUnk_1c > 0xf0) {
                v2->mUnk_1c = 0;
                v2->mUnk_20 = 2;
            } else if (v2->mUnk_1c > 0x78 && v1->mUnk_04 == 1) {
                v2->mUnk_1c = 0;
                v2->mUnk_20 = 2;
            }
            break;
        case 0x63:
            v2->mUnk_1c = v2->mUnk_1c + 1;
            if (v2->mUnk_1c > 0xc) {
                data_020d4590 = 3;
                func_0202b1a0((struct Unk0206dd7c **) (&v2->mUnk_28));
                func_0202b1a0((struct Unk0206dd7c **) (&v2->mUnk_2c));
                v2->mUnk_10 = 1;
            }
            break;
    }
}
