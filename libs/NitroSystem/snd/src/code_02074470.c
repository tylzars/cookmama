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

s32 NNS_SndArcSetup(struct Unk02100c04 *arc, NNSSndHeap *heap, s32 symbolLoadFlag) {
    s32 v1;

    if (func_020097ac(&arc->mUnk_34, 0, 0) == 0) {
        return 0;
    }
    if (func_02009818(&arc->mUnk_34, arc, 0x30) != 0x30) {
        return 0;
    }
    if (heap != 0) {
        arc->mUnk_8c = NNS_SndHeapAlloc(heap, arc->mUnk_1c, (NNSSndHeapDisposeCallback) InfoDisposeCallback, arc, 0);
        if (arc->mUnk_8c == 0) {
            return 0;
        }
        if (func_020097ac(&arc->mUnk_34, arc->mUnk_18, 0) == 0) {
            return 0;
        }
        v1 = func_02009818(&arc->mUnk_34, arc->mUnk_8c, arc->mUnk_1c);
        if (v1 != arc->mUnk_1c) {
            return 0;
        }
        arc->mUnk_84 = NNS_SndHeapAlloc(heap, arc->mUnk_24, (NNSSndHeapDisposeCallback) FatDisposeCallback, arc, 0);
        if (arc->mUnk_84 == 0) {
            return 0;
        }
        if (func_020097ac(&arc->mUnk_34, arc->mUnk_20, 0) == 0) {
            return 0;
        }
        v1 = func_02009818(&arc->mUnk_34, arc->mUnk_84, arc->mUnk_24);
        if (v1 != arc->mUnk_24) {
            return 0;
        }
        if (symbolLoadFlag != 0 && arc->mUnk_14 != 0) {
            arc->mUnk_88 =
                NNS_SndHeapAlloc(heap, arc->mUnk_14, (NNSSndHeapDisposeCallback) SymbolDisposeCallback, arc, 0);
            if (arc->mUnk_88 == 0) {
                return 0;
            }
            if (func_020097ac(&arc->mUnk_34, arc->mUnk_10, 0) == 0) {
                return 0;
            }
            v1 = func_02009818(&arc->mUnk_34, arc->mUnk_88, arc->mUnk_14);
            if (v1 != arc->mUnk_14) {
                return 0;
            }
        }
    }
    return 1;
}
