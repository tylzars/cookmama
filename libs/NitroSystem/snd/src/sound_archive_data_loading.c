#include "sound_archive_data_loading.h"
#include "sound_stream_and_sequence_player_setup.h"

SNDWaveArc sWaveArcHeader;
void MI_CpuCopy8(const void *srcp, void *dstp, u32 size);
void *NNS_SndArcGetFileAddress(u32 fileId);
s32 NNS_SndArcReadFile(u32 fileId, void *buffer, u32 size, u32 offset);
void NNS_SndArcSetFileAddress(u32 fileId, void *address);
void MI_CpuFill8(void *dstp, u32 data, u32 size);
void WaveArcTableDisposeCallback(void *mem, u32 size, void *data1, u32 data2);
void DC_StoreRange(const void *startAddr, u32 nBytes);
void *NNS_SndHeapAlloc(NNSSndHeap *heap, u32 size, NNSSndHeapDisposeCallback callback, void *data1, u32 data2);
NNSSndArc *NNS_SndArcGetCurrent(void);
u32 OS_DisableInterrupts(void);
NNSSndArc *NNS_SndArcSetCurrent(NNSSndArc *arc);
u32 OS_RestoreInterrupts(u32 enabled);
void SND_InvalidateSeqData(const void *start, const void *end);

// Loads the wave archive header and tables; the waves load one by one.
SNDWaveArc *LoadWaveArcTable(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr) {
    SNDWaveArc *tableArc;
    u32 len;
    u32 offsetBytes;
    s32 bytesRead;

    tableArc = NNS_SndArcGetFileAddress(fileId);
    if (tableArc == 0) {
        if (NNS_SndArcReadFile(fileId, &sWaveArcHeader, 0x3c, 0) != 0x3c) {
            return 0;
        }
        offsetBytes = sWaveArcHeader.mWaveCount * 4;
        len = offsetBytes * 2 + 0x3c;
        if (heap == 0) {
            return 0;
        }
        tableArc = NNS_SndHeapAlloc(heap, len + 0x20, WaveArcTableDisposeCallback,
                                    bSetAddr ? NNS_SndArcGetCurrent() : 0, fileId);
        if (tableArc == 0) {
            return 0;
        }
        bytesRead = NNS_SndArcReadFile(fileId, tableArc, offsetBytes + 0x3c, 0);
        if (bytesRead != offsetBytes + 0x3c) {
            return 0;
        }
        MI_CpuCopy8(tableArc->mWaveOffset, tableArc->mWaveOffset + tableArc->mWaveCount, offsetBytes);
        MI_CpuFill8(tableArc->mWaveOffset, 0, offsetBytes);
        DC_StoreRange(tableArc, len);
        if (bSetAddr != 0) {
            NNS_SndArcSetFileAddress(fileId, tableArc);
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
    if (mem == NNS_SndArcGetFileAddress(fileId)) {
        NNS_SndArcSetFileAddress(fileId, 0);
    }
    NNS_SndArcSetCurrent(previousArc);
    OS_RestoreInterrupts(enabled);
}

void SeqDisposeCallback(void *mem, u32 size, void *data1, u32 data2) {
    u8 *seq = mem;

    DisposeCallback(seq, data1, data2);
    SND_InvalidateSeqData(seq, seq + size);
}
