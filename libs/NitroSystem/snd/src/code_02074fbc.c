#include "code_02074fbc.h"
#include "code_02008ea4.h"
#include "code_02009990.h"
#include "code_020730bc.h"
#include "code_02073b70.h"
#include "code_020740f4.h"
#include "code_02074a7c.h"
#include "code_02074d70.h"
#include "code_020751ac.h"
#include "main/code_0202ec14.h"
#include "sound_archive_data_loading.h"

NNSSndSeqData *LoadSeq(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr) {
    NNSSndSeqData *v1;
    NNSSndArc *v2;

    v1 = NNS_SndArcGetFileAddress(fileId);
    if (!v1) {
        v2 = bSetAddr == 0 ? 0 : NNS_SndArcGetCurrent();
        v1 = NNSi_SndArcLoadFile(fileId, SeqDisposeCallback, v2, fileId, heap);
        if (bSetAddr != 0 && v1) {
            NNS_SndArcSetFileAddress(fileId, v1);
        }
    }
    return v1;
}

NNSSndSeqArc *LoadSeqArc(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr) {
    NNSSndSeqArc *v1;
    NNSSndArc *v2;

    v1 = NNS_SndArcGetFileAddress(fileId);
    if (!v1) {
        v2 = bSetAddr == 0 ? 0 : NNS_SndArcGetCurrent();
        v1 = NNSi_SndArcLoadFile(fileId, SeqDisposeCallback, v2, fileId, heap);
        if (bSetAddr != 0 && v1) {
            NNS_SndArcSetFileAddress(fileId, v1);
        }
    }
    return v1;
}

SNDBankData *LoadBank(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr) {
    SNDBankData *v1;
    NNSSndArc *v2;

    v1 = NNS_SndArcGetFileAddress(fileId);
    if (!v1) {
        v2 = bSetAddr == 0 ? 0 : NNS_SndArcGetCurrent();
        v1 = NNSi_SndArcLoadFile(fileId, BankDisposeCallback, v2, fileId, heap);
        if (bSetAddr != 0 && v1) {
            NNS_SndArcSetFileAddress(fileId, v1);
        }
    }
    return v1;
}

SNDWaveArc *LoadWaveArc(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr) {
    SNDWaveArc *v1;
    NNSSndArc *v2;

    v1 = NNS_SndArcGetFileAddress(fileId);
    if (!v1) {
        v2 = bSetAddr == 0 ? 0 : NNS_SndArcGetCurrent();
        v1 = NNSi_SndArcLoadFile(fileId, WaveArcDisposeCallback, v2, fileId, heap);
        if (bSetAddr != 0 && v1) {
            NNS_SndArcSetFileAddress(fileId, v1);
        }
    }
    return v1;
}
