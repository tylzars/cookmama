#include "code_02074470.h"
#include "code_02008ea4.h"
#include "code_020097ac.h"
#include "code_02009990.h"
#include "code_020730bc.h"
#include "code_02073b70.h"
#include "code_02073e2c.h"
#include "code_020740f4.h"
#include "main/code_0202ec14.h"
#include "sound_heap_allocation_and_levels.h"

s32 NNS_SndArcSetup(NNSSndArc *arc, NNSSndHeap *heap, s32 symbolLoadFlag) {
    s32 v1;

    if (FS_SeekFile(&arc->mFile, 0, 0) == 0) {
        return 0;
    }
    if (FS_ReadFile(&arc->mFile, arc, 0x30) != 0x30) {
        return 0;
    }
    if (heap != 0) {
        arc->mInfo =
            NNS_SndHeapAlloc(heap, arc->mHeader.mInfoSize, (NNSSndHeapDisposeCallback) InfoDisposeCallback, arc, 0);
        if (arc->mInfo == 0) {
            return 0;
        }
        if (FS_SeekFile(&arc->mFile, arc->mHeader.mInfoOffset, 0) == 0) {
            return 0;
        }
        v1 = FS_ReadFile(&arc->mFile, arc->mInfo, arc->mHeader.mInfoSize);
        if (v1 != arc->mHeader.mInfoSize) {
            return 0;
        }
        arc->mFat =
            NNS_SndHeapAlloc(heap, arc->mHeader.mFatSize, (NNSSndHeapDisposeCallback) FatDisposeCallback, arc, 0);
        if (arc->mFat == 0) {
            return 0;
        }
        if (FS_SeekFile(&arc->mFile, arc->mHeader.mFatOffset, 0) == 0) {
            return 0;
        }
        v1 = FS_ReadFile(&arc->mFile, arc->mFat, arc->mHeader.mFatSize);
        if (v1 != arc->mHeader.mFatSize) {
            return 0;
        }
        if (symbolLoadFlag != 0 && arc->mHeader.mSymbolDataSize != 0) {
            arc->mSymbol = NNS_SndHeapAlloc(heap, arc->mHeader.mSymbolDataSize,
                                            (NNSSndHeapDisposeCallback) SymbolDisposeCallback, arc, 0);
            if (arc->mSymbol == 0) {
                return 0;
            }
            if (FS_SeekFile(&arc->mFile, arc->mHeader.mSymbolDataOffset, 0) == 0) {
                return 0;
            }
            v1 = FS_ReadFile(&arc->mFile, arc->mSymbol, arc->mHeader.mSymbolDataSize);
            if (v1 != arc->mHeader.mSymbolDataSize) {
                return 0;
            }
        }
    }
    return 1;
}
