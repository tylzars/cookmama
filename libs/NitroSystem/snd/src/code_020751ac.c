#include "code_020751ac.h"

NNSSndArcGroupInfo *func_020741f0(s32 groupNo);
void *func_0207411c(u32 fileId);
NNSSndArcSeqInfo *func_020743e4(s32 seqNo);
NNSSndSeqData *func_02075130(u32 a0, NNSSndHeap *a1, BOOL a2);
NNSSndArcSeqArcInfo *func_02074380(s32 seqArcNo);
NNSSndSeqArc *func_020750b4(u32 a0, NNSSndHeap *a1, BOOL a2);
void SND_AssignWaveArc(SNDBankData *bank, s32 index, SNDWaveArc *waveArc);
NNSSndArcBankInfo *func_0207431c(s32 bankNo);
BOOL LoadSingleWaves(SNDWaveArc *waveArc, SNDBankData *bank, s32 waveArcNo, u32 fileId, NNSSndHeap *heap);
NNSSndArcWaveArcInfo *func_020742b8(s32 waveArcNo);
SNDBankData *func_02075038(u32 a0, NNSSndHeap *a1, BOOL a2);
SNDWaveArc *LoadWaveArcTable(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
SNDWaveArc *func_02074fbc(u32 a0, NNSSndHeap *a1, BOOL a2);
u32 func_020741c8(u32 fileId);
void DC_StoreRange(const void *startAddr, u32 nBytes);
void *NNS_SndHeapAlloc(NNSSndHeap *heap, u32 size, NNSSndHeapDisposeCallback callback, void *data1, u32 data2);
s32 func_02074144(u32 fileId, void *buffer, u32 size, u32 offset);

s32 func_020756c4(s32 a0, void *a1) {
    return NNSi_SndArcLoadSeq(a0, 0xff, a1, 1, 0) == 0;
}

NNSSndArcLoadResult NNSi_SndArcLoadGroup(s32 groupNo, NNSSndHeap *heap) {
    NNSSndArcGroupInfo *info;
    u32 itemIndex;
    NNSSndArcGroupItem *item;
    NNSSndArcLoadResult result;

    info = func_020741f0(groupNo);
    if (info == 0) {
        return NNS_SND_ARC_LOAD_ERROR_INVALID_GROUP_NO;
    }
    for (itemIndex = 0; itemIndex < info->mCount; itemIndex++) {
        item = &info->mItem[itemIndex];
        switch (item->mType) {
            case GROUP_ITEM_SEQUENCE:
                result = NNSi_SndArcLoadSeq(item->mIndex, item->mLoadFlag, heap, 1, 0);
                if (result != NNS_SND_ARC_LOAD_SUCESS) {
                    return result;
                }
                break;
            case GROUP_ITEM_SEQUENCE_SET:
                result = NNSi_SndArcLoadSeqArc(item->mIndex, item->mLoadFlag, heap, 1, 0);
                if (result != NNS_SND_ARC_LOAD_SUCESS) {
                    return result;
                }
                break;
            case GROUP_ITEM_SOUND_BANK:
                result = NNSi_SndArcLoadBank(item->mIndex, item->mLoadFlag, heap, 1, 0);
                if (result != NNS_SND_ARC_LOAD_SUCESS) {
                    return result;
                }
                break;
            case GROUP_ITEM_WAVE_SET:
                result = NNSi_SndArcLoadWaveArc(item->mIndex, item->mLoadFlag, heap, 1, 0);
                if (result != NNS_SND_ARC_LOAD_SUCESS) {
                    return result;
                }
                break;
        }
    }
    return NNS_SND_ARC_LOAD_SUCESS;
}

NNSSndArcLoadResult NNSi_SndArcLoadSeq(s32 seqNo, u32 loadFlag, NNSSndHeap *heap, BOOL bSetAddr,
                                       NNSSndSeqData **pData) {
    NNSSndArcSeqInfo *seqEntry;
    NNSSndSeqData *loadedSeq;
    NNSSndArcLoadResult result;

    seqEntry = func_020743e4(seqNo);
    if (seqEntry == 0) {
        return NNS_SND_ARC_LOAD_ERROR_INVALID_SEQ_NO;
    }
    result = NNSi_SndArcLoadBank(seqEntry->mParam.mBankNo, loadFlag, heap, bSetAddr, 0);
    if (result != NNS_SND_ARC_LOAD_SUCESS) {
        return result;
    }
    if (loadFlag & 1) {
        loadedSeq = func_02075130(seqEntry->mFileId, heap, bSetAddr);
        if (loadedSeq == 0) {
            return NNS_SND_ARC_LOAD_ERROR_FAILED_LOAD_SEQ;
        }
    } else {
        loadedSeq = func_0207411c(seqEntry->mFileId);
    }
    if (pData != 0) {
        *pData = loadedSeq;
    }
    return NNS_SND_ARC_LOAD_SUCESS;
}

NNSSndArcLoadResult NNSi_SndArcLoadSeqArc(s32 seqArcNo, u32 loadFlag, NNSSndHeap *heap, BOOL bSetAddr,
                                          NNSSndSeqArc **pData) {
    NNSSndArcSeqArcInfo *arcEntry;
    NNSSndSeqArc *loadedArc;

    arcEntry = func_02074380(seqArcNo);
    if (arcEntry == 0) {
        return NNS_SND_ARC_LOAD_ERROR_INVALID_SEQARC_NO;
    }
    if (loadFlag & 8) {
        loadedArc = func_020750b4(arcEntry->mFileId, heap, bSetAddr);
        if (loadedArc == 0) {
            return NNS_SND_ARC_LOAD_ERROR_FAILED_LOAD_SEQARC;
        }
    } else {
        loadedArc = func_0207411c(arcEntry->mFileId);
    }
    if (pData != 0) {
        *pData = loadedArc;
    }
    return NNS_SND_ARC_LOAD_SUCESS;
}

// Loads the bank and its wave archives, and assigns them to the bank.
NNSSndArcLoadResult NNSi_SndArcLoadBank(s32 bankNo, u32 loadFlag, NNSSndHeap *heap, BOOL bSetAddr,
                                        SNDBankData **pData) {
    NNSSndArcBankInfo *bankEntry;
    NNSSndArcWaveArcInfo *waveEntry;
    SNDWaveArc *loadedWaveArc;
    SNDBankData *bank;
    s32 waveArcIndex;
    u32 loadWave;
    NNSSndArcLoadResult result;

    bankEntry = func_0207431c(bankNo);
    if (bankEntry == 0) {
        return NNS_SND_ARC_LOAD_ERROR_INVALID_BANK_NO;
    }
    if (loadFlag & 2) {
        bank = func_02075038(bankEntry->mFileId, heap, bSetAddr);
        if (bank == 0) {
            return NNS_SND_ARC_LOAD_ERROR_FAILED_LOAD_BANK;
        }
    } else {
        bank = func_0207411c(bankEntry->mFileId);
    }
    loadWave = loadFlag & 4;
    for (waveArcIndex = 0; waveArcIndex < 4; waveArcIndex++) {
        if (bankEntry->mWaveArcNo[waveArcIndex] != 0xffff) {
            waveEntry = func_020742b8(bankEntry->mWaveArcNo[waveArcIndex]);
            if (waveEntry == 0) {
                return NNS_SND_ARC_LOAD_ERROR_INVALID_WAVEARC_NO;
            }
            result =
                NNSi_SndArcLoadWaveArc(bankEntry->mWaveArcNo[waveArcIndex], loadFlag, heap, bSetAddr, &loadedWaveArc);
            if (result != NNS_SND_ARC_LOAD_SUCESS) {
                return result;
            }
            if ((waveEntry->mFlags & 1) && loadWave) {
                if (LoadSingleWaves(loadedWaveArc, bank, waveArcIndex, waveEntry->mFileId, heap) == 0) {
                    return NNS_SND_ARC_LOAD_ERROR_FAILED_LOAD_WAVE;
                }
            }
            if (bank != 0 && loadedWaveArc != 0) {
                SND_AssignWaveArc(bank, waveArcIndex, loadedWaveArc);
            }
        }
    }
    if (pData != 0) {
        *pData = bank;
    }
    return NNS_SND_ARC_LOAD_SUCESS;
}

NNSSndArcLoadResult NNSi_SndArcLoadWaveArc(s32 waveArcNo, u32 loadFlag, NNSSndHeap *heap, BOOL bSetAddr,
                                           SNDWaveArc **pData) {
    NNSSndArcWaveArcInfo *waveEntry;
    SNDWaveArc *loadedWaveArc;

    waveEntry = func_020742b8(waveArcNo);
    if (waveEntry == 0) {
        return NNS_SND_ARC_LOAD_ERROR_INVALID_WAVEARC_NO;
    }
    if (loadFlag & 4) {
        if (waveEntry->mFlags & 1) {
            loadedWaveArc = LoadWaveArcTable(waveEntry->mFileId, heap, bSetAddr);
        } else {
            loadedWaveArc = func_02074fbc(waveEntry->mFileId, heap, bSetAddr);
        }
        if (loadedWaveArc == 0) {
            return NNS_SND_ARC_LOAD_ERROR_FAILED_LOAD_WAVE;
        }
    } else {
        loadedWaveArc = func_0207411c(waveEntry->mFileId);
    }
    if (pData != 0) {
        *pData = loadedWaveArc;
    }
    return NNS_SND_ARC_LOAD_SUCESS;
}

void *NNSi_SndArcLoadFile(u32 fileId, NNSSndHeapDisposeCallback callback, void *data1, u32 data2, NNSSndHeap *heap) {
    u32 size;
    u8 *buffer;

    size = func_020741c8(fileId);
    if (size == 0) {
        return 0;
    }
    if (heap == 0) {
        return 0;
    }
    buffer = NNS_SndHeapAlloc(heap, size + 0x20, callback, data1, data2);
    if (buffer == 0) {
        return 0;
    }
    if (func_02074144(fileId, buffer, size, 0) != size) {
        return 0;
    }
    DC_StoreRange(buffer, size);
    return buffer;
}
