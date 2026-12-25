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

u16 data_020c6284[4];
u16 data_020c6294[6];

s32 data_020c6278;
u16 data_020c627c[4];
u16 data_020c628c[4];
struct Unk020c6274B data_020c62a0;
u8 data_020c7280[3840];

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

void func_02017e64(void) {
    u16 i;

    data_020c6274 = &data_020c62a0;
    MI_CpuFill8(&data_020c62a0, 0, 0x1c);
    MI_CpuFill8(data_020c6320, 0, 0xa0);
    data_020c6274->mUnk_00 = 0;
    data_020c6274->mUnk_08 = 0;
    data_020c6274->mUnk_18 = 0xffff;
    data_020c6274->mUnk_0c = 0;
    data_020c6274->mUnk_10 = 0xe0;
    data_020c6274->mUnk_14 = 0x240;
    for (i = 0; i < 4; i++) {
        data_020c6284[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        data_020c6294[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        data_020c628c[i] = 0;
        data_020c627c[i] = 0;
    }
    data_020c6274->mUnk_0a = 0;
    if (MI_IsDmaBusy(2) != 0) {
        OS_Terminate();
    }
    WM_Init(data_020c7280, 2);
}

void func_02017df0(void) {
    s32 v1;

    if (!data_020c6274) {
        return;
    }
    WM_SetPortCallback(0xc, 0, 0);
    v1 = data_020c6274->mUnk_00;
    switch (v1) {
        case 1:
        case 4:
            switch (WM_Finish()) {
                case 0:
                    data_020c6274 = 0;
                    return;
            }
            return;
        default:
            return;
    }
}
