#include "code_020740bc.h"

extern s32 sCaptureClearedWord;
extern CaptureParam sCapParam;

void FatDisposeCallback(void *mem, u32 size, void *data1, u32 data2) {
    NNSSndArc *arc = data1;

    arc->mFat = 0;
}

void SymbolDisposeCallback(void *mem, u32 size, void *data1, u32 data2) {
    NNSSndArc *arc = data1;

    arc->mSymbol = 0;
}

void InitCaptureState(void) {
    sCaptureClearedWord = 0;
    sCapParam.mActiveFlag = 0;
}
