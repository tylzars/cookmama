#include "code_0200dc68.h"
#include "code_02006440.h"
#include "code_020066a0.h"
#include "code_020084c8.h"
#include "code_02008ea4.h"
#include "code_0200ca98.h"
#include "code_0200d360.h"
#include "code_0200dbe4.h"
#include "code_0200e320.h"
#include "wireless_library_init_and_messaging.h"

// non-matching: size: 12 bytes smaller (0x3d8 vs 0x3e4); 81 words differ (first +0x10)
void func_0200dc68(s32 a0, s32 a1, s32 a2) {
    s32 v1;
    u32 v2;
    s32 (*v3)();
    s32 (*v4)();
    s32 v5;
    s32 (*v6)();
    s32 (*v7)();
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    void *v15;
    void *v16;
    s32 v17;
    s32 v18;
    s32 v19;
    u16 v20;

    v1 = *(s32 *) ((u8 *) &wm9buf);
    if (a2 != 0) {
        return;
    }
    DC_InvalidateRange((void *) (*(s32 *) ((u8 *) v1 + 0x10)), 0x100);
    if (*(u16 *) ((u8 *) v1 + 0x16) == 0) {
        DC_InvalidateRange((void *) (*(s32 *) ((u8 *) v1 + 4)), 0x800);
    }
    if (a1 != *(s32 *) ((u8 *) v1 + 0x10)) {
        DC_InvalidateRange((void *) a1, 0x100);
    }
    v2 = *(u16 *) ((u8 *) a1);
    if (v2 >= 0x2c) {
        if (v2 == 0x80) {
            if (*(u16 *) ((u8 *) a1 + 2) == 0x13) {
                func_02006440();
            }
            v4 = *(s32(**)())((u8 *) v1 + 0xc8);
            if (v4 != 0) {
                v4(a1);
            }
        } else if (v2 == 0x82) {
            if (*(s32(**)())((u8 *) v1 + (*(u16 *) ((u8 *) a1 + 6) << 2) + 0xcc) != 0) {
                *(s32(**)())((u8 *) a1 + 0x1c) = *(s32(**)())((u8 *) v1 + (*(u16 *) ((u8 *) a1 + 6) << 2) + 0x10c);
                *(u16 *) ((u8 *) a1 + 0x22) = *(s32 *) ((u8 *) v1 + 0x14c);
                DC_InvalidateRange((void *) (*(s32 *) ((u8 *) a1 + 8)),
                                   *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 4) + 0x72));
                (*(s32(**)())((u8 *) v1 + (*(u16 *) ((u8 *) a1 + 6) << 2) + 0xcc))(a1);
            }
        } else if (v2 == 0x81) {
            *(u16 *) ((u8 *) a1) = 0xf;
            v3 = *(s32(**)())((u8 *) a1 + 0x1c);
            if (v3 != 0) {
                v3(a1);
            }
        }
    } else {
        if (v2 == 0xe && (u16) (*(u16 *) ((u8 *) a1 + 4) + 0xfff5) <= 1 && *(u16 *) ((u8 *) a1 + 2) == 0) {
            DC_InvalidateRange((void *) (*(s32 *) ((u8 *) a1 + 8)), *(u16 *) ((u8 *) *(s32 *) ((u8 *) v1 + 4) + 0x72));
        }
        v5 = *(u16 *) ((u8 *) a1);
        if (v5 == 2 && *(u16 *) ((u8 *) a1 + 2) == 0) {
            v6 = *(s32(**)())((u8 *) v1 + (v5 << 2) + 0x18);
            WM_Finish();
            if (v6 == 0) {
                return;
            }
            v6(a1);
            return;
        }
        v7 = *(s32(**)())((u8 *) v1 + (v5 << 2) + 0x18);
        if (v7 != 0) {
            v7(a1);
            if (*(u16 *) ((u8 *) &wmInitialized) == 0) {
                return;
            }
        }
        v8 = *(u16 *) ((u8 *) a1);
        if (v8 == 8 || v8 == 0xc) {
            if (v8 == 8) {
                v16 = (void *) (a1 + 0xa);
                v15 = (void *) (a1 + 0x14);
                v10 = *(u16 *) ((u8 *) a1 + 8);
                v9 = *(u16 *) ((u8 *) a1 + 0x10);
                v13 = *(u16 *) ((u8 *) a1 + 0x12);
                v11 = *(u16 *) ((u8 *) a1 + 0x2c);
                v14 = *(u16 *) ((u8 *) a1 + 0x2e);
                v12 = 0;
            } else if (v8 == 0xc) {
                v9 = 0;
                v10 = *(u16 *) ((u8 *) a1 + 8);
                v11 = *(u16 *) ((u8 *) a1 + 0x16);
                v12 = *(u16 *) ((u8 *) a1 + 0xa);
                v13 = *(u16 *) ((u8 *) a1 + 0xc);
                v14 = *(u16 *) ((u8 *) a1 + 0x18);
                v15 = 0;
                v16 = (void *) (a1 + 0x10);
            }
            if (v10 == 7 || v10 == 9 || v10 == 0x1a) {
                if (v10 == 7) {
                    v17 = *(s32 *) ((u8 *) v1 + 0x14c);
                    v18 = v17 | (1 << v9);
                    *(s32 *) ((u8 *) v1 + 0x14c) = v18;
                } else {
                    v18 = ~(1 << v9);
                    v17 = *(s32 *) ((u8 *) v1 + 0x14c);
                    *(s32 *) ((u8 *) v1 + 0x14c) = v17 & v18;
                }
                *(u16 *) ((u8 *) v1 + 0x150) = v12;
                MI_CpuFill8(&data_020c55b8, 0, 0x44);
                *(u16 *) ((u8 *) &data_020c55b8) = 0x82;
                *(u16 *) ((u8 *) &data_020c55b8 + 4) = v10;
                *(u16 *) ((u8 *) &data_020c55b8 + 0x12) = v9;
                *(u16 *) ((u8 *) &data_020c55b8 + 0x20) = v12;
                *(u16 *) ((u8 *) &data_020c55b8 + 2) = 0;
                *(s32 *) ((u8 *) &data_020c55b8 + 8) = 0;
                *(s32 *) ((u8 *) &data_020c55b8 + 0xc) = 0;
                *(u16 *) ((u8 *) &data_020c55b8 + 0x10) = 0;
                *(u16 *) ((u8 *) &data_020c55b8 + 0x22) = *(s32 *) ((u8 *) v1 + 0x14c);
                *(u16 *) ((u8 *) &data_020c55b8 + 0x1a) = 0xffff;
                *(u16 *) ((u8 *) &data_020c55b8 + 0x3c) = v13;
                MI_CpuCopy8(v16, data_020c55cc, 6);
                if (v15 != 0) {
                    MIi_CpuCopy16(v15, data_020c55dc, 0x18);
                } else {
                    MIi_CpuClear16(0, data_020c55dc, 0x18);
                }
                if (v12 == 0) {
                    v19 = v11;
                } else {
                    v19 = v14;
                    v14 = v11;
                }
                *(u16 *) ((u8 *) &data_020c55b8 + 0x40) = v19;
                v20 = 0;
                *(u16 *) ((u8 *) &data_020c55b8 + 0x42) = v14;
                do {
                    *(u16 *) ((u8 *) &data_020c55b8 + 6) = v20;
                    if (*(s32(**)())((u8 *) v1 + (v20 << 2) + 0xcc) != 0) {
                        *(s32 *) ((u8 *) &data_020c55b8 + 0x1c) = *(s32 *) ((u8 *) v1 + (v20 << 2) + 0x10c);
                        (*(s32(**)())((u8 *) v1 + (v20 << 2) + 0xcc))(&data_020c55b8);
                    }
                    v20++;
                } while (v20 < 0x10);
            }
        }
    }
    DC_InvalidateRange((void *) (*(s32 *) ((u8 *) v1 + 0x10)), 0x100);
    WmClearFifoRecvFlag();
    if (a1 == *(s32 *) ((u8 *) v1 + 0x10)) {
        return;
    }
    *(u16 *) ((u8 *) a1) |= 0x8000;
    DC_StoreRange((void *) a1, 0x100);
}
