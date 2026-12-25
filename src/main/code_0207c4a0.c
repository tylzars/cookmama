#include "main/code_0207c4a0.h"
#include "main/code_0207aba8.h"
#include "registers.h"

u16 *const data_02084e5c[8] = {
    (u16 *) 0x4000008, (u16 *) 0x400000a, (u16 *) 0x400000c, (u16 *) 0x400000e,
    (u16 *) 0x4001008, (u16 *) 0x400100a, (u16 *) 0x400100c, (u16 *) 0x400100e,
};

void func_0207c4a0(s32 *a0, s32 *a1, s32 a2) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;

    v1 = a2 & 3;
    v2 = (*data_02084e5c[a2] & 0xc000) >> 0xe;
    v3 = a2 <= 3 ? reg_GX_DISPCNT & 7 : reg_GXS_DB_DISPCNT & 7;
    if ((v1 == 2 && (v3 == 2 || v3 >= 4)) || (v1 == 3 && v3 >= 1)) {
        v4 = 0x10 << v2;
        *a0 = v4;
        *a1 = v4;
        return;
    }
    v5 = (v2 & 1) != 0 ? 0x40 : 0x20;
    *a0 = v5;
    v6 = (v2 & 2) != 0 ? 0x40 : 0x20;
    *a1 = v6;
}
