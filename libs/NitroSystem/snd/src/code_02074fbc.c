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

NNSSndSeqData *func_02075130(u32 a0, NNSSndHeap *a1, BOOL a2) {
    struct Unk02074e88 *v1;
    struct Unk02100c04 *v2;

    v1 = ((struct Unk02074e88 *) func_0207411c(a0));
    if (!v1) {
        v2 = a2 == 0 ? 0 : ((struct Unk02100c04 *) func_02074448());
        v1 = NNSi_SndArcLoadFile(a0, (NNSSndHeapDisposeCallback) SeqDisposeCallback, v2, a0, a1);
        if (a2 != 0 && v1) {
            func_02074100(a0, (void *) v1);
        }
    }
    return (NNSSndSeqData *) (v1);
}

NNSSndSeqArc *func_020750b4(u32 a0, NNSSndHeap *a1, BOOL a2) {
    struct Unk02074e88 *v1;
    struct Unk02100c04 *v2;

    v1 = ((struct Unk02074e88 *) func_0207411c(a0));
    if (!v1) {
        v2 = a2 == 0 ? 0 : ((struct Unk02100c04 *) func_02074448());
        v1 = NNSi_SndArcLoadFile(a0, (NNSSndHeapDisposeCallback) SeqDisposeCallback, v2, a0, a1);
        if (a2 != 0 && v1) {
            func_02074100(a0, (void *) v1);
        }
    }
    return (NNSSndSeqArc *) (v1);
}

SNDBankData *func_02075038(u32 a0, NNSSndHeap *a1, BOOL a2) {
    struct Unk02074e88 *v1;
    struct Unk02100c04 *v2;

    v1 = ((struct Unk02074e88 *) func_0207411c(a0));
    if (!v1) {
        v2 = a2 == 0 ? 0 : ((struct Unk02100c04 *) func_02074448());
        v1 = NNSi_SndArcLoadFile(a0, (NNSSndHeapDisposeCallback) func_02074dac, v2, a0, a1);
        if (a2 != 0 && v1) {
            func_02074100(a0, (void *) v1);
        }
    }
    return (SNDBankData *) (v1);
}

SNDWaveArc *func_02074fbc(u32 a0, NNSSndHeap *a1, BOOL a2) {
    struct Unk02074e88 *v1;
    struct Unk02100c04 *v2;

    v1 = ((struct Unk02074e88 *) func_0207411c(a0));
    if (!v1) {
        v2 = a2 == 0 ? 0 : ((struct Unk02100c04 *) func_02074448());
        v1 = NNSi_SndArcLoadFile(a0, (NNSSndHeapDisposeCallback) func_02074d70, v2, a0, a1);
        if (a2 != 0 && v1) {
            func_02074100(a0, (void *) v1);
        }
    }
    return (SNDWaveArc *) (v1);
}
