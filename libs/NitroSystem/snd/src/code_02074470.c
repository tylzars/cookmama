#include "code_02074470.h"
#include "code_02008ea4.h"
#include "code_020097ac.h"
#include "code_02009990.h"
#include "code_020730bc.h"
#include "code_02073b70.h"
#include "code_020740bc.h"
#include "code_020740f4.h"
#include "main/code_0202ec14.h"
#include "sound_heap_allocation_and_levels.h"

s32 func_02074470(struct Unk02100c04 *a0, NNSSndHeap *a1, s32 a2) {
    s32 v1;

    if (func_020097ac(&a0->mUnk_34, 0, 0) == 0) {
        return 0;
    }
    if (func_02009818(&a0->mUnk_34, a0, 0x30) != 0x30) {
        return 0;
    }
    if (a1 != 0) {
        a0->mUnk_8c = NNS_SndHeapAlloc(a1, a0->mUnk_1c, (NNSSndHeapDisposeCallback) func_020740f4, a0, 0);
        if (a0->mUnk_8c == 0) {
            return 0;
        }
        if (func_020097ac(&a0->mUnk_34, a0->mUnk_18, 0) == 0) {
            return 0;
        }
        v1 = func_02009818(&a0->mUnk_34, a0->mUnk_8c, a0->mUnk_1c);
        if (v1 != a0->mUnk_1c) {
            return 0;
        }
        a0->mUnk_84 = NNS_SndHeapAlloc(a1, a0->mUnk_24, (NNSSndHeapDisposeCallback) FatDisposeCallback, a0, 0);
        if (a0->mUnk_84 == 0) {
            return 0;
        }
        if (func_020097ac(&a0->mUnk_34, a0->mUnk_20, 0) == 0) {
            return 0;
        }
        v1 = func_02009818(&a0->mUnk_34, a0->mUnk_84, a0->mUnk_24);
        if (v1 != a0->mUnk_24) {
            return 0;
        }
        if (a2 != 0 && a0->mUnk_14 != 0) {
            a0->mUnk_88 = NNS_SndHeapAlloc(a1, a0->mUnk_14, (NNSSndHeapDisposeCallback) SymbolDisposeCallback, a0, 0);
            if (a0->mUnk_88 == 0) {
                return 0;
            }
            if (func_020097ac(&a0->mUnk_34, a0->mUnk_10, 0) == 0) {
                return 0;
            }
            v1 = func_02009818(&a0->mUnk_34, a0->mUnk_88, a0->mUnk_14);
            if (v1 != a0->mUnk_14) {
                return 0;
            }
        }
    }
    return 1;
}
