#include "main/code_0202750c.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201c078.h"
#include "main/code_0201f1a4.h"
#include "main/code_02025e9c.h"
#include "main/code_0202692c.h"
#include "main/code_02026d38.h"
#include "main/code_02027b44.h"
#include "main/code_0202ae20.h"
#include "main/code_0202c648.h"
#include "main/code_0202ec14.h"
#include "main/code_0206e6a4.h"

void func_0202750c(void) {
    struct Unk0202750cZ *v1;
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

    func_0206e764();
    v1 = func_0202f368();
    func_020197fc();
    v2 = v1->mUnk_20;
    v3 = v2 + 3;
    switch (v3) {
        case 3:
            data_020d4c70 = 1;
            func_02027bac(2);
            func_02027bac(1);
            *(volatile s32 *) 0x4001000 = (*(volatile s32 *) 0x4001000 & ~0x1f00) | 0x800;
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x800;
            *(volatile s32 *) 0x400101c = 0;
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 4:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            v4 = v1->mUnk_1c;
            if (v4 % 3 != 0) {
                return;
            }
            if (func_0202c950(3) == 0) {
                v1->mUnk_1c = 0;
                v1->mUnk_20 = -3;
            }
            break;
        case 0:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            if (v1->mUnk_1c > 0x3c) {
                v1->mUnk_1c = 0;
                v1->mUnk_20 = -2;
            }
            break;
        case 1:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            v5 = v1->mUnk_1c;
            if (v5 % 4 != 0) {
                return;
            }
            if (func_0202ca14() != 0x10) {
                return;
            }
            v1->mUnk_1c = 0;
            func_02027bac(0);
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x800;
            *(volatile s32 *) 0x400001c = 0;
            v1->mUnk_20 = -1;
            break;
        case 2:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            v6 = v1->mUnk_1c;
            if (v6 % 4 != 0) {
                return;
            }
            if (func_0202c950(1) == 0) {
                v1->mUnk_1c = 0;
                v1->mUnk_20 = 4;
            }
            break;
        case 5:
            v1->mUnk_20 = v2 + 1;
            break;
        case 6:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            v7 = v1->mUnk_1c;
            if (v7 % 3 != 0) {
                return;
            }
            if (func_0202c950(1) != 0) {
                return;
            }
            v1->mUnk_1c = 0;
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 7:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            if (v1->mUnk_1c <= 0x3c) {
                return;
            }
            v1->mUnk_1c = 0;
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 8:
            if (func_0202ca14() != 0x10) {
                return;
            }
            data_020d4c64 = 0x24;
            func_02027bac(3);
            if (data_020d4c6c != 0) {
                func_02027bac(5);
            } else {
                func_02027bac(4);
            }
            func_02027bac(6);
            func_02027bac(7);
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1b00;
            *(volatile s32 *) 0x4000014 = 0x1ff0000 & (data_020d4c64 << 0x10);
            v8 = data_020d4c64;
            *(volatile s32 *) 0x400001c = 0x1ff0000 & (v8 / 2 << 0x10);
            *(volatile s32 *) 0x4001000 = (*(volatile s32 *) 0x4001000 & ~0x1f00) | 0x1800;
            v9 = data_020d4c64;
            *(volatile s32 *) 0x400101c = 0x1ff0000 & (v9 / 2 << 0x10);
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 6;
            func_0202f564((s32(*)()) func_02026d38, 0x10);
            func_0202f564((s32(*)()) func_0202692c, 0x10);
            func_0202edb0(0);
            break;
        case 9:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            v10 = v1->mUnk_1c;
            if (v10 % 3 != 0) {
                return;
            }
            if (func_0202c950(3) != 0) {
                return;
            }
            v1->mUnk_1c = 0;
            data_020d4c70 = 2;
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 0xa:
            if (data_020d4c70 != 3) {
                return;
            }
            v1->mUnk_1c = 0;
            data_020d4c70 = 4;
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 0xb:
            v11 = data_020d4c64 - 1;
            data_020d4c64 = v11;
            *(volatile s32 *) 0x4000014 = 0x1ff0000 & (v11 << 0x10);
            v12 = data_020d4c64;
            *(volatile s32 *) 0x400001c = 0x1ff0000 & (v12 / 2 << 0x10);
            v13 = data_020d4c64;
            *(volatile s32 *) 0x400101c = 0x1ff0000 & (v13 / 2 << 0x10);
            if (data_020d4c64 > 0) {
                return;
            }
            v1->mUnk_1c = 0;
            data_020d4c70 = 5;
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 0xc:
            if (data_020d4c70 != 7) {
                return;
            }
            func_0202ec14(9);
            *(volatile s32 *) 0x4001000 = (*(volatile s32 *) 0x4001000 & ~0x1f00) | 0x1c00;
            *(volatile s32 *) 0x4001018 = 0x40000;
            data_020d4c70 = 8;
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 0xa;
            break;
        case 0xd:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            if (v1->mUnk_1c <= 0x3c) {
                return;
            }
            func_0202f564((s32(*)()) func_020265b8, 0xff01);
            func_0202f564((s32(*)()) func_02026428, 0xff01);
            v1->mUnk_1c = 0;
            v1->mUnk_20 = 0xb;
            break;
        case 0xe:
            v14 = data_020d4c68;
            if (v14 == 0) {
                return;
            }
            if (v14 == 1) {
                data_020d4c68 = 0;
                data_020d4c74 = (s32(*)()) func_0201f3dc;
                v1->mUnk_20 = 0x63;
                return;
            }
            data_020d4c68 = 0;
            v1->mUnk_1c = 0;
            v1->mUnk_20 = v1->mUnk_20 + 1;
            func_0202ed30(0x78);
            break;
        case 0xf:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            if (v1->mUnk_1c <= 0x3c) {
                return;
            }
            if (func_0202ca14() != 0x10) {
                return;
            }
            func_0202b0f0();
            data_020d4c70 = 9;
            v1->mUnk_1c = 0;
            v1->mUnk_20 = v1->mUnk_20 + 1;
            break;
        case 0x10:
            v1->mUnk_1c = v1->mUnk_1c + 1;
            if (v1->mUnk_1c > 0xb4) {
                data_020d4c70 = 9;
                v1->mUnk_20 = 0;
            }
            break;
    }
}
