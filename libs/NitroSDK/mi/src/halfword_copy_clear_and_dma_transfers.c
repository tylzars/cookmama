#include "halfword_copy_clear_and_dma_transfers.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 enabled);
void StartDmaTransferAndChannel0DummyWithoutIrqDisable(u32 channelIndex, u32 source, u32 destination, u32 control);
void StartDmaTransferAndChannel0Dummy(u32 channelIndex, u32 source, u32 destination, u32 control);
void MIi_CheckDma0SourceAddress(u32 dmaNo, const void *src, u32 size, u32 dir);
void MI_WaitDma(u32 dmaNo);
void OSi_EnterDmaCallback(u32 dmaNo, void (*callback)(u32), u32 arg);
void StartDmaTransferWithoutIrqDisable(u32 channelIndex, u32 source, u32 destination, u32 control);
void StartDmaTransfer(u32 channelIndex, const void *source, u32 destination, u32 control);

// Copies size bytes from srcp to destp, a halfword at a time.
void MIi_CpuCopy16(const void *srcp, void *destp, s32 size) {
    s32 offset;

    offset = 0;
    do {
        if (offset >= size) {
            break;
        }
        *(u16 *) (destp + offset) = *(const u16 *) (srcp + offset);
        offset += 2;
    } while (1);
}

// Stores data at destp, a halfword at a time, for size bytes.
void MIi_CpuClear16(u16 data, void *destp, s32 size) {
    s32 offset;

    offset = 0;
    do {
        if (offset >= size) {
            break;
        }
        *(u16 *) (destp + offset) = data;
        offset += 2;
    } while (1);
}

void MI_DmaFill32(u32 dmaNo, void *dest, u32 data, u32 size) {
    vu32 *dmaCnt;
    u32 enabled;

    if (size == 0) {
        return;
    }
    dmaCnt = &reg_MI_DMA0SAD + (dmaNo * 3 + 2);
    while (*dmaCnt & 0x80000000) {
    }
    enabled = OS_DisableInterrupts();
    *(&reg_MI_DMA0_CLR_DATA + dmaNo) = data;
    StartDmaTransferAndChannel0DummyWithoutIrqDisable(dmaNo, 0x040000e0 + dmaNo * 4, (u32) dest,
                                                      (size >> 2) | 0x85000000);
    OS_RestoreInterrupts(enabled);
    while (*dmaCnt & 0x80000000) {
    }
}

void MI_DmaCopy32(u32 dmaNo, const void *src, void *dest, u32 size) {
    vu32 *dmaCnt;

    MIi_CheckDma0SourceAddress(dmaNo, src, size, 0);
    if (size == 0) {
        return;
    }
    dmaCnt = &reg_MI_DMA0SAD + (dmaNo * 3 + 2);
    while (*dmaCnt & 0x80000000) {
    }
    StartDmaTransferAndChannel0Dummy(dmaNo, (u32) src, (u32) dest, (size >> 2) | 0x84000000);
    while (*dmaCnt & 0x80000000) {
    }
}

void MI_DmaCopy16(u32 dmaNo, const void *src, void *dest, u32 size) {
    vu32 *dmaCnt;

    if (size == 0) {
        return;
    }
    MIi_CheckDma0SourceAddress(dmaNo, src, size, 0);
    dmaCnt = &reg_MI_DMA0SAD + (dmaNo * 3 + 2);
    while (*dmaCnt & 0x80000000) {
    }
    StartDmaTransferAndChannel0Dummy(dmaNo, (u32) src, (u32) dest, (size >> 1) | 0x80000000);
    while (*dmaCnt & 0x80000000) {
    }
}

void MI_DmaFill32Async(u32 dmaNo, void *dest, u32 data, u32 size, void (*callback)(u32), u32 arg) {
    u32 enabled;

    if (size == 0) {
        if (callback != 0) {
            callback(arg);
        }
        return;
    }
    MI_WaitDma(dmaNo);
    if (callback != 0) {
        OSi_EnterDmaCallback(dmaNo, callback, arg);
        enabled = OS_DisableInterrupts();
        *(vu32 *) ((u32) &reg_MI_DMA0_CLR_DATA + dmaNo * 4) = data;
        StartDmaTransferWithoutIrqDisable(dmaNo, 0x040000e0 + dmaNo * 4, (u32) dest, (size >> 2) | 0xc5000000);
        OS_RestoreInterrupts(enabled);
    } else {
        enabled = OS_DisableInterrupts();
        *(vu32 *) ((u32) &reg_MI_DMA0_CLR_DATA + dmaNo * 4) = data;
        StartDmaTransferWithoutIrqDisable(dmaNo, 0x040000e0 + dmaNo * 4, (u32) dest, (size >> 2) | 0x85000000);
        OS_RestoreInterrupts(enabled);
    }
}

void MI_DmaCopy32Async(u32 dmaNo, const void *src, void *dest, u32 size, void (*callback)(u32), u32 arg) {
    MIi_CheckDma0SourceAddress(dmaNo, src, size, 0);
    if (size == 0) {
        if (callback != 0) {
            callback(arg);
        }
        return;
    }
    MI_WaitDma(dmaNo);
    if (callback != 0) {
        OSi_EnterDmaCallback(dmaNo, callback, arg);
        StartDmaTransfer(dmaNo, src, (u32) dest, (size >> 2) | 0xc4000000);
    } else {
        StartDmaTransfer(dmaNo, src, (u32) dest, (size >> 2) | 0x84000000);
    }
}
