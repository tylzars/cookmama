#pragma once

#include "types.h"
#include "sound_capture_effect.h"
#include "sound_archive_item_loading.h"
#include "sound_archive_player_setup_and_start.h"

typedef struct NNSSndArcOffsetTable {
    /* 0 */ u32 mCount;
    /* 4 */ s32 mOffset[1];
} NNSSndArcOffsetTable;

extern NNSSndArc *sCurrent;

void InfoDisposeCallback(void *mem, u32 size, void *data1, u32 data2);
void NNS_SndArcSetFileAddress(u32 fileId, void *address);
void *NNS_SndArcGetFileAddress(u32 fileId);
s32 NNS_SndArcReadFile(u32 fileId, void *buffer, u32 size, u32 offset);
u32 NNS_SndArcGetFileSize(u32 fileId);
NNSSndArcGroupInfo *NNS_SndArcGetGroupInfo(s32 groupNo);
NNSSndArcPlayerInfo *NNS_SndArcGetPlayerInfo(s32 playerNo);
NNSSndArcWaveArcInfo *NNS_SndArcGetWaveArcInfo(s32 waveArcNo);
NNSSndArcBankInfo *NNS_SndArcGetBankInfo(s32 bankNo);
NNSSndArcSeqArcInfo *NNS_SndArcGetSeqArcInfo(s32 seqArcNo);
NNSSndArcSeqInfo *NNS_SndArcGetSeqInfo(s32 seqNo);
NNSSndArc *NNS_SndArcGetCurrent(void);
