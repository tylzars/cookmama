#include "code_02012ed8.h"
#include "code_02004b18.h"
#include "code_020066a0.h"
#include "code_020084c8.h"
#include "code_0200e5a0.h"
#include "code_020129bc.h"
#include "code_02012ab0.h"
#include "code_020130c0.h"
#include "frame_heap_alloc_and_archive_files.h"

// non-matching: size: 8 bytes larger (0x1f0 vs 0x1e8); 31 words differ (first +0xac)
s32 func_02012ed8(s32 a0, struct Unk02012ed8 *a1, s32 a2, s32 a3, s32 a4) {
    s32 v1;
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
    u32 v12;

    v1 = *(s32 *) ((u8 *) &mbc);
    v2 = a3;
    if (v1 != 0 && *(u16 *) ((u8 *) v1 + 0x1316) != 0) {
        return 2;
    }
    v3 = (a0 + 0x1f) & ~0x1f;
    v4 = (v3 + 0x1e1f) & ~0x1f;
    if (v2 == 0x10000) {
        v2 = WM_GetNextTgid();
    }
    v5 = OS_DisableInterrupts();
    *(u16 *) ((u8 *) &data_020c6130) = a4;
    *(s32 *) ((u8 *) &p_mbi_param) = v3;
    *(s32 *) ((u8 *) &mbc) = v4;
    func_020069d8(0, (void *) v3, 0x1e00);
    MIi_CpuClear16(0, (void *) v4, 0x1340);
    v6 = v3 + 0x530;
    v7 = 0;
    if (*(u8 *) ((u8 *) a1 + 1) > 0) {
        do {
            v8 = *(u16 *) ((u8 *) a1 + (v7 << 1) + 2);
            v7++;
            *(u16 *) ((u8 *) v6) = v8;
            v6 += 2;
        } while (v7 < *(u8 *) ((u8 *) a1 + 1));
    }
    v9 = 0;
    v10 = v3 + 0x538;
    do {
        v11 = *(s32 *) ((u8 *) &data_02084ec4);
        if (*(u16 *) ((u8 *) v11) == 0) {
            break;
        }
        *(s32 *) ((u8 *) &data_02084ec4) = v11 + 2;
        v9++;
        *(u16 *) ((u8 *) v10) = *(u16 *) ((u8 *) v11);
        v10 += 2;
    } while (v9 < 0x10);
    MI_CpuCopy8(a1, (void *) (v4 + 0x1300), 0x16);
    v12 = *(u8 *) ((u8 *) a1 + 1);
    if (v12 < 0xa) {
        *(u16 *) ((u8 *) v4 + (v12 << 1) + 0x1302) = 0;
    }
    *(u16 *) ((u8 *) v3 + 0x500) = 0x100;
    *(u16 *) ((u8 *) v3 + 0x502) = 8;
    *(u16 *) ((u8 *) v3 + 0x518) = 0;
    *(u16 *) ((u8 *) v3 + 0x51a) = 0;
    *(u16 *) ((u8 *) v3 + 0x52c) = 1;
    *(s32 *) ((u8 *) v3 + 0x504) = v4 + 0x400;
    *(u16 *) ((u8 *) v3 + 0xe) = 0;
    *(u16 *) ((u8 *) v3 + 0x12) = 0;
    *(u16 *) ((u8 *) v3 + 0x16) = 1;
    *(u16 *) ((u8 *) v3 + 0x14) = 0;
    *(s32 *) ((u8 *) v3 + 8) = a2;
    *(u16 *) ((u8 *) v3 + 0xc) = v2;
    *(u16 *) ((u8 *) v3 + 0x18) = MBi_GetBeaconPeriodDispersion() + 0xc8;
    *(u16 *) ((u8 *) v3 + 0x10) = 0xf;
    *(u8 *) ((u8 *) v3 + 0x50c) = 0;
    *(u8 *) ((u8 *) v3 + 0x50d) = 0;
    *(u16 *) ((u8 *) v4 + 0x1316) = 1;
    *(s32 *) ((u8 *) v4 + 0x131c) = 0;
    OS_RestoreInterrupts(v5);
    return 0;
}
