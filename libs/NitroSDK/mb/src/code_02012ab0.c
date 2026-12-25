#include "code_02012ab0.h"
#include "code_02004b18.h"
#include "code_020066a0.h"
#include "code_02007f70.h"
#include "code_02008ea4.h"
#include "code_0200e04c.h"
#include "code_0200eacc.h"
#include "code_0200efa4.h"
#include "code_020100d4.h"
#include "code_02012298.h"
#include "code_02012770.h"
#include "code_020129bc.h"
#include "main/code_02013aac.h"
#include "multiboot_cache_and_task_info.h"
#include "multiboot_parent_callback_and_block_info.h"
#include "multiboot_request_data_pieces.h"

// non-matching: size: 4 bytes larger (0x104 vs 0x100); 15 words differ (first +0x7c)
s32 func_02012cc4(void) {
    s32 v1;

    p_mbi_param->mUnk_528 = 0;
    p_mbi_param->mUnk_52a = 0;
    p_mbi_param->mUnk_526 = 0;
    p_mbi_param->mUnk_548 = 0;
    MBi_SetMaxScanTime(0xa);
    if (mbc->mUnk_1320 == 0) {
        while (TRUE) {
            v1 = WM_Initialize(data_020c6134, (WirelessMessageCallback) p_mbi_param->mUnk_508, data_020c6130);
            switch (v1) {
                case 4:
                    continue;
                default:
                    return 8;
                case 2:
                    WM_SetIndCallback((void (*)(void *))((void (*)()) p_mbi_param->mUnk_508));
                    p_mbi_param->mUnk_50d = 1;
                    return 0;
            }
        }
        WM_SetIndCallback((void (*)(void *))((void (*)()) p_mbi_param->mUnk_508));
        p_mbi_param->mUnk_50d = 1;
        return 0;
    }
    WM_SetIndCallback((void (*)(void *))((void (*)()) p_mbi_param->mUnk_508));
    p_mbi_param->mUnk_50d = 1;
    MBi_OnInitializeDone();
    return 0;
}

// non-matching: size: 8 bytes larger (0x21c vs 0x214); 31 words differ (first +0xa4)
s32 func_02012ab0(u16 a0) {
    s32 v1;
    s32 v2;
    s32 (*v3)();
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;

    v1 = OS_DisableInterrupts();
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) &p_mbi_param) + 0x32) = a0;
    v2 = *(s32 *) ((u8 *) &mbc);
    *(s32 *) ((u8 *) &data_020c6134) = (v2 + 0x7d1f) & ~0x1f;
    v3 = (s32(*)())(*(s32 *) ((u8 *) v2 + 0x14e4));
    MIi_CpuClear16(0, (void *) (v2 + 0x1340), 0x69c0);
    MB_CommSetParentStateCallback((void (*)()) v3);
    *(s32 *) ((u8 *) *(s32 *) ((u8 *) &mbc) + 0x1318) = *(u16 *) ((u8 *) *(s32 *) ((u8 *) &p_mbi_param) + 0x500) - 6;
    MBi_SetChildMPMaxSize(*(u16 *) ((u8 *) *(s32 *) ((u8 *) &p_mbi_param) + 0x502));
    MBi_SetParentPieceBuffer((MbRequestPieceBuf *) (*(s32 *) ((u8 *) &mbc) + 0x1538));
    v4 = 0;
    do {
        *(s32 *) ((u8 *) *(s32 *) ((u8 *) &mbc) + (v4 << 2) + 0x14e8) = 0;
        v5 = *(s32 *) ((u8 *) &mbc) + v4;
        v4++;
        *(s8 *) ((u8 *) v5 + 0x1526) = -1;
    } while (v4 < 0xf);
    *(u8 *) ((u8 *) *(s32 *) ((u8 *) &mbc) + 0x1524) = 0;
    MIi_CpuClear16(0, (void *) (*(s32 *) ((u8 *) &mbc) + 0x1788), 0x5d40);
    MI_CpuFill8((void *) (*(s32 *) ((u8 *) &mbc) + 0x1754), 0, 0x1e);
    *(u16 *) ((u8 *) *(s32 *) ((u8 *) &p_mbi_param) + 0x524) = 1;
    *(s32 *) ((u8 *) *(s32 *) ((u8 *) &p_mbi_param) + 0x51c) = (s32) MBi_CommParentCallback;
    *(s32 *) ((u8 *) *(s32 *) ((u8 *) &p_mbi_param) + 0x508) = (s32) MBi_ParentCallback;
    v6 = *(s32 *) ((u8 *) &p_mbi_param);
    *(u16 *) ((u8 *) v6 + 0x34) = *(u16 *) ((u8 *) v6 + 0x500);
    v7 = *(s32 *) ((u8 *) &p_mbi_param);
    *(u16 *) ((u8 *) v7 + 0x518) = (*(u16 *) ((u8 *) v7 + 0x34) + 0x23) & ~0x1f;
    v8 = *(s32 *) ((u8 *) &p_mbi_param);
    *(u16 *) ((u8 *) v8 + 0x36) = *(u16 *) ((u8 *) v8 + 0x502);
    v9 = *(s32 *) ((u8 *) &p_mbi_param);
    *(u16 *) ((u8 *) v9 + 0x51a) = ((*(u16 *) ((u8 *) v9 + 0x36) + 0xe) * 0xf + 0x29 & ~0x1f) << 1;
    func_02012298();
    v10 = func_02012cc4();
    OS_RestoreInterrupts(v1);
    *(s32 *) ((u8 *) *(s32 *) ((u8 *) &mbc) + 0x74c8) = PXI_IsCallbackReady(0xf, 1);
    return v10;
}
