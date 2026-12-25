#include "code_02074d70.h"
#include "code_02006db8.h"
#include "code_02007b1c.h"
#include "code_020740bc.h"
#include "code_02074a7c.h"
#include "sound_archive_data_loading.h"

void func_02074dac(void *v1, u32 v2, void *v3, u32 v4) {
    DisposeCallback(v1, v3, v4);
    SND_InvalidateBankData(v1, (u8 *) v1 + v2);
    SND_DestroyBank(v1);
}

void func_02074d70(void *v1, u32 v2, void *v3, u32 v4) {
    DisposeCallback(v1, v3, v4);
    SND_InvalidateWaveData(v1, (u8 *) v1 + v2);
    SND_DestroyWaveArc(v1);
}
