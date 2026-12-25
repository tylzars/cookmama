#include "code_02014400.h"
#include "wireless_link_level_and_channels.h"

void MI_CpuFill8(void *dstp, u32 data, u32 size);
void func_02006440(void);
u32 OS_RestoreInterrupts(u32 a);
u32 OS_DisableInterrupts(void);
void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);

void MBi_InitCache(void *a) {
    MI_CpuFill8(a, 0, 0x70);
}

void MBi_AttachCacheBuffer(MBiCacheList *table, u32 offset, u32 size, u8 *data, u32 value) {
    u32 f;
    Unk02014400 *g;
    Unk02014400 *h;

    f = OS_DisableInterrupts();
    g = table->mList;
    h = table->mList + 4;
    for (;; g++) {
        if (g >= h) {
            func_02006440();
        }
        if (g->mUnk_0c == 0) {
            g->mUnk_00 = offset;
            g->mUnk_04 = size;
            g->mUnk_08 = data;
            g->mUnk_0c = value;
            break;
        }
    }
    OS_RestoreInterrupts(f);
}

u32 MBi_ReadFromCache(MBiCacheList *table, s32 offset, void *destination, u32 byteCount) {
    u32 f;
    u32 e;
    s32 g;
    Unk02014400 *h;
    Unk02014400 *i;

    f = 0;
    e = OS_DisableInterrupts();
    h = table->mList;
    i = table->mList + 4;
    for (; h < i; h++) {
        if (h->mUnk_0c >= 2 && (g = offset - h->mUnk_00) >= 0 && g + byteCount <= h->mUnk_04) {
            MI_CpuCopy8(h->mUnk_08 + g, destination, byteCount);
            table->mLifetime = 0;
            f = 1;
            break;
        }
    }
    OS_RestoreInterrupts(e);
    return f;
}

u32 changeScanChannel(WMscanParam *scanParams) {
    u16 b;
    u16 e;
    u16 d;
    u16 c;

    b = WM_GetAllowedChannel();
    if (b == 0) {
        return 0;
    }
    c = scanParams->mChannel;
    e = c;
    d = 0;
    do {
        if (b & (1 << (e - 1))) {
            if (c != e) {
                scanParams->mChannel = e;
                break;
            }
        }
        d++;
        e = e == 16 ? 1 : e + 1;
    } while (d < 16);
    return 1;
}
