#include "sound_archive_data_loading.h"
#include "code_02073b70.h"

extern SNDWaveArc sWaveArcHeader;
void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);
void *func_0207411c(u32 fileId);
s32 func_02074144(u32 fileId, void *buffer, u32 size, u32 offset);
void func_02074100(u32 fileId, void *address);
void MI_CpuFill8(void *dstp, u32 data, u32 size);
void WaveArcTableDisposeCallback(void *mem, u32 size, void *data1, u32 data2);
void DC_StoreRange(const void *startAddr, u32 nBytes);
void *NNS_SndHeapAlloc(NNSSndHeap *heap, u32 size, NNSSndHeapDisposeCallback callback, void *data1, u32 data2);
NNSSndArc *func_02074448(void);
u32 OS_DisableInterrupts(void);
NNSSndArc *NNS_SndArcSetCurrent(NNSSndArc *arc);
u32 OS_RestoreInterrupts(u32 a);
void SND_InvalidateSeqData(const void *start, const void *end);

// Loads the wave archive header and tables; the waves load one by one.
SNDWaveArc *LoadWaveArcTable(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr) {
    SNDWaveArc *tableArc;
    u32 len;
    u32 offsetBytes;
    s32 bytesRead;

    tableArc = func_0207411c(fileId);
    if (tableArc == 0) {
        if (func_02074144(fileId, &sWaveArcHeader, 0x3c, 0) != 0x3c) {
            return 0;
        }
        offsetBytes = sWaveArcHeader.mWaveCount * 4;
        len = offsetBytes * 2 + 0x3c;
        if (heap == 0) {
            return 0;
        }
        tableArc =
            NNS_SndHeapAlloc(heap, len + 0x20, WaveArcTableDisposeCallback, bSetAddr ? func_02074448() : 0, fileId);
        if (tableArc == 0) {
            return 0;
        }
        bytesRead = func_02074144(fileId, tableArc, offsetBytes + 0x3c, 0);
        if (bytesRead != offsetBytes + 0x3c) {
            return 0;
        }
        MI_CpuCopy8(tableArc->mWaveOffset, tableArc->mWaveOffset + tableArc->mWaveCount, offsetBytes);
        MI_CpuFill8(tableArc->mWaveOffset, 0, offsetBytes);
        DC_StoreRange(tableArc, len);
        if (bSetAddr != 0) {
            func_02074100(fileId, tableArc);
        }
    }
    return tableArc;
}

// Clears the file address when mem is still the loaded copy.
void DisposeCallback(void *mem, NNSSndArc *arc, u32 fileId) {
    NNSSndArc *previousArc;
    u32 enabled;

    if (arc == 0) {
        return;
    }
    enabled = OS_DisableInterrupts();
    previousArc = NNS_SndArcSetCurrent(arc);
    if (mem == func_0207411c(fileId)) {
        func_02074100(fileId, 0);
    }
    NNS_SndArcSetCurrent(previousArc);
    OS_RestoreInterrupts(enabled);
}

void SeqDisposeCallback(void *mem, u32 size, void *data1, u32 data2) {
    u8 *seq = mem;

    DisposeCallback(seq, data1, data2);
    SND_InvalidateSeqData(seq, seq + size);
}
