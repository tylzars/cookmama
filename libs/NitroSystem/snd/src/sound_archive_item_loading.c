#include "sound_archive_item_loading.h"

NNSSndArcGroupInfo *NNS_SndArcGetGroupInfo(s32 groupNo);
void *NNS_SndArcGetFileAddress(u32 fileId);
NNSSndArcSeqInfo *NNS_SndArcGetSeqInfo(s32 seqNo);
NNSSndSeqData *LoadSeq(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
NNSSndArcSeqArcInfo *NNS_SndArcGetSeqArcInfo(s32 seqArcNo);
NNSSndSeqArc *LoadSeqArc(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
void SND_AssignWaveArc(SNDBankData *bank, s32 index, SNDWaveArc *waveArc);
NNSSndArcBankInfo *NNS_SndArcGetBankInfo(s32 bankNo);
BOOL LoadSingleWaves(SNDWaveArc *waveArc, SNDBankData *bank, s32 waveArcNo, u32 fileId, NNSSndHeap *heap);
NNSSndArcWaveArcInfo *NNS_SndArcGetWaveArcInfo(s32 waveArcNo);
SNDBankData *LoadBank(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
SNDWaveArc *LoadWaveArcTable(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
SNDWaveArc *LoadWaveArc(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
u32 NNS_SndArcGetFileSize(u32 fileId);
void DC_StoreRange(const void *startAddr, u32 nBytes);
void *NNS_SndHeapAlloc(NNSSndHeap *heap, u32 size, NNSSndHeapDisposeCallback callback, void *data1, u32 data2);
s32 NNS_SndArcReadFile(u32 fileId, void *buffer, u32 size, u32 offset);

BOOL NNS_SndArcLoadSeq(s32 seqNo, void *heap) {
    return NNSi_SndArcLoadSeq(seqNo, 0xff, heap, TRUE, NULL) == 0;
}

NNSSndArcLoadResult NNSi_SndArcLoadGroup(s32 groupNo, NNSSndHeap *heap) {
    NNSSndArcGroupInfo *info;
    u32 itemIndex;
    NNSSndArcGroupItem *item;
    NNSSndArcLoadResult result;

    info = NNS_SndArcGetGroupInfo(groupNo);
    if (info == NULL) {
        return NNS_SND_ARC_LOAD_ERROR_INVALID_GROUP_NO;
    }
    for (itemIndex = 0; itemIndex < info->mCount; itemIndex++) {
        item = &info->mItem[itemIndex];
        switch (item->mType) {
            case GROUP_ITEM_SEQUENCE:
                result = NNSi_SndArcLoadSeq(item->mIndex, item->mLoadFlag, heap, TRUE, NULL);
                if (result != NNS_SND_ARC_LOAD_SUCESS) {
                    return result;
                }
                break;
            case GROUP_ITEM_SEQUENCE_SET:
                result = NNSi_SndArcLoadSeqArc(item->mIndex, item->mLoadFlag, heap, TRUE, NULL);
                if (result != NNS_SND_ARC_LOAD_SUCESS) {
                    return result;
                }
                break;
            case GROUP_ITEM_SOUND_BANK:
                result = NNSi_SndArcLoadBank(item->mIndex, item->mLoadFlag, heap, TRUE, NULL);
                if (result != NNS_SND_ARC_LOAD_SUCESS) {
                    return result;
                }
                break;
            case GROUP_ITEM_WAVE_SET:
                result = NNSi_SndArcLoadWaveArc(item->mIndex, item->mLoadFlag, heap, TRUE, NULL);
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

    seqEntry = NNS_SndArcGetSeqInfo(seqNo);
    if (seqEntry == NULL) {
        return NNS_SND_ARC_LOAD_ERROR_INVALID_SEQ_NO;
    }
    result = NNSi_SndArcLoadBank(seqEntry->mParam.mBankNo, loadFlag, heap, bSetAddr, NULL);
    if (result != NNS_SND_ARC_LOAD_SUCESS) {
        return result;
    }
    if (loadFlag & 1) {
        loadedSeq = LoadSeq(seqEntry->mFileId, heap, bSetAddr);
        if (loadedSeq == NULL) {
            return NNS_SND_ARC_LOAD_ERROR_FAILED_LOAD_SEQ;
        }
    } else {
        loadedSeq = NNS_SndArcGetFileAddress(seqEntry->mFileId);
    }
    if (pData != NULL) {
        *pData = loadedSeq;
    }
    return NNS_SND_ARC_LOAD_SUCESS;
}

NNSSndArcLoadResult NNSi_SndArcLoadSeqArc(s32 seqArcNo, u32 loadFlag, NNSSndHeap *heap, BOOL bSetAddr,
                                          NNSSndSeqArc **pData) {
    NNSSndArcSeqArcInfo *arcEntry;
    NNSSndSeqArc *loadedArc;

    arcEntry = NNS_SndArcGetSeqArcInfo(seqArcNo);
    if (arcEntry == NULL) {
        return NNS_SND_ARC_LOAD_ERROR_INVALID_SEQARC_NO;
    }
    if (loadFlag & 8) {
        loadedArc = LoadSeqArc(arcEntry->mFileId, heap, bSetAddr);
        if (loadedArc == NULL) {
            return NNS_SND_ARC_LOAD_ERROR_FAILED_LOAD_SEQARC;
        }
    } else {
        loadedArc = NNS_SndArcGetFileAddress(arcEntry->mFileId);
    }
    if (pData != NULL) {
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

    bankEntry = NNS_SndArcGetBankInfo(bankNo);
    if (bankEntry == NULL) {
        return NNS_SND_ARC_LOAD_ERROR_INVALID_BANK_NO;
    }
    if (loadFlag & 2) {
        bank = LoadBank(bankEntry->mFileId, heap, bSetAddr);
        if (bank == NULL) {
            return NNS_SND_ARC_LOAD_ERROR_FAILED_LOAD_BANK;
        }
    } else {
        bank = NNS_SndArcGetFileAddress(bankEntry->mFileId);
    }
    loadWave = loadFlag & 4;
    for (waveArcIndex = 0; waveArcIndex < 4; waveArcIndex++) {
        if (bankEntry->mWaveArcNo[waveArcIndex] != 0xffff) {
            waveEntry = NNS_SndArcGetWaveArcInfo(bankEntry->mWaveArcNo[waveArcIndex]);
            if (waveEntry == NULL) {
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
            if (bank != NULL && loadedWaveArc != NULL) {
                SND_AssignWaveArc(bank, waveArcIndex, loadedWaveArc);
            }
        }
    }
    if (pData != NULL) {
        *pData = bank;
    }
    return NNS_SND_ARC_LOAD_SUCESS;
}

NNSSndArcLoadResult NNSi_SndArcLoadWaveArc(s32 waveArcNo, u32 loadFlag, NNSSndHeap *heap, BOOL bSetAddr,
                                           SNDWaveArc **pData) {
    NNSSndArcWaveArcInfo *waveEntry;
    SNDWaveArc *loadedWaveArc;

    waveEntry = NNS_SndArcGetWaveArcInfo(waveArcNo);
    if (waveEntry == NULL) {
        return NNS_SND_ARC_LOAD_ERROR_INVALID_WAVEARC_NO;
    }
    if (loadFlag & 4) {
        if (waveEntry->mFlags & 1) {
            loadedWaveArc = LoadWaveArcTable(waveEntry->mFileId, heap, bSetAddr);
        } else {
            loadedWaveArc = LoadWaveArc(waveEntry->mFileId, heap, bSetAddr);
        }
        if (loadedWaveArc == NULL) {
            return NNS_SND_ARC_LOAD_ERROR_FAILED_LOAD_WAVE;
        }
    } else {
        loadedWaveArc = NNS_SndArcGetFileAddress(waveEntry->mFileId);
    }
    if (pData != NULL) {
        *pData = loadedWaveArc;
    }
    return NNS_SND_ARC_LOAD_SUCESS;
}

void *NNSi_SndArcLoadFile(u32 fileId, NNSSndHeapDisposeCallback callback, void *data1, u32 data2, NNSSndHeap *heap) {
    u32 size;
    u8 *buffer;

    size = NNS_SndArcGetFileSize(fileId);
    if (size == 0) {
        return NULL;
    }
    if (heap == NULL) {
        return NULL;
    }
    buffer = NNS_SndHeapAlloc(heap, size + 0x20, callback, data1, data2);
    if (buffer == NULL) {
        return NULL;
    }
    if (NNS_SndArcReadFile(fileId, buffer, size, 0) != size) {
        return NULL;
    }
    DC_StoreRange(buffer, size);
    return buffer;
}
