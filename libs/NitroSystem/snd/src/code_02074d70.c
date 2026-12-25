#include "code_02074d70.h"
#include "code_02006db8.h"
#include "code_02007b1c.h"
#include "code_020740bc.h"
#include "code_02074a7c.h"
#include "sound_archive_data_loading.h"

void func_02074dac(s32 a0, s32 a1, NNSSndArc *a2, s32 a3) {
    DisposeCallback((void *) a0, a2, a3);
    SND_InvalidateBankData((void *) a0, (void *) (a0 + a1));
    SND_DestroyBank((SNDBankData *) a0);
}

void func_02074d70(s32 a0, s32 a1, NNSSndArc *a2, s32 a3) {
    DisposeCallback((void *) a0, a2, a3);
    SND_InvalidateWaveData((void *) a0, (void *) (a0 + a1));
    SND_DestroyWaveArc((SNDWaveArc *) a0);
}
