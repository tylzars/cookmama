#include "main/code_02017df0.h"
#include "code_02004b18.h"
#include "code_02006440.h"
#include "code_020084c8.h"
#include "code_02008ea4.h"
#include "code_0200e320.h"
#include "code_0200e5a0.h"
#include "code_0200eacc.h"
#include "dma_busy_and_transfer_wait.h"
#include "main/code_0201662c.h"
#include "main/code_020166d8.h"
#include "main/code_0202dfd8.h"

struct Unk020c8184 *func_0201803c(void) {
    struct Unk020c8184 *v1;

    v1 = data_020c8184.mUnk_00;
    if (!v1) {
        return v1;
    }
    func_0202e680(v1);
    data_020c8184.mUnk_00 = 0;
    return &data_020c8184;
}

void func_0201801c(void) {
    data_020c6278 = OS_DisableInterrupts();
}

void func_02018004(void) {
    OS_RestoreInterrupts(data_020c6278);
}

void func_02017fec(void *a0, u8 *a1, s32 a2) {
    MI_CpuCopy8(a1, a0, a2);
}

s32 func_02017fa4(u8 *a0, u8 *a1, s32 a2) {
    u32 v1;
    u32 v2;

    while (a2 != 0) {
        v1 = *a1;
        v2 = *a0;
        if (v2 > v1) {
            return 1;
        }
        if (v2 < v1) {
            return -1;
        }
        a2 = (u16) (a2 - 1);
        a0++;
        a1++;
    }
    return 0;
}

// non-matching: size: 4 bytes larger (0x144 vs 0x140); 50 words differ (first +0x30)
void func_02017e64(void) {
    u16 v1;
    u16 v2;
    s32 v3;
    u16 v4;
    s32 v5;
    s32 v6;

    data_020c6274 = &data_020c62a0;
    MI_CpuFill8(&data_020c62a0, 0, 0x1c);
    MI_CpuFill8(data_020c6320, 0, 0xa0);
    v1 = 0;
    data_020c6274->mUnk_00 = v1;
    data_020c6274->mUnk_08 = v1;
    data_020c6274->mUnk_18 = 0xffff;
    data_020c6274->mUnk_0c = v1;
    data_020c6274->mUnk_10 = 0xe0;
    data_020c6274->mUnk_14 = 0x240;
    v2 = 0;
    do {
        v3 = v1 << 1;
        v1++;
        *(u16 *) ((u8 *) data_020c6284 + v3) = v2;
    } while (v1 < 4);
    v4 = 0;
    do {
        v5 = v2 << 1;
        v2++;
        *(u16 *) ((u8 *) data_020c6294 + v5) = v4;
    } while (v2 < 5);
    do {
        v6 = v4 << 1;
        v4++;
        *(u16 *) ((u8 *) data_020c628c + v6) = 0;
        *(u16 *) ((u8 *) data_020c627c + v6) = 0;
    } while (v4 < 4);
    data_020c6274->mUnk_0a = 0;
    if (MI_IsDmaBusy(2) != 0) {
        func_02006440();
    }
    WM_Init(data_020c7280, 2);
}

// non-matching: size: 8 bytes smaller (0x6c vs 0x74); 9 words differ (first +0x54)
void func_02017df0(void) {
    s32 v1;

    if (!data_020c6274) {
        return;
    }
    func_0200eacc(0xc, 0, 0);
    v1 = data_020c6274->mUnk_00;
    if (v1 != 1 && v1 != 4) {
        return;
    }
    if (WM_Finish() != 0) {
        return;
    }
    data_020c6274 = 0;
}
