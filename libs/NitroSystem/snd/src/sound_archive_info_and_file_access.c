#include "sound_archive_info_and_file_access.h"
#include "archive_register_load_and_async_end.h"
#include "file_read_and_seek.h"
#include "file_lookup_open_and_read_request.h"
#include "sound_capture_effect.h"
#include "sound_archive_item_loading.h"
#include "sound_archive_player_setup_and_start.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"

NNSSndArc *sCurrent;

NNSSndArc *NNS_SndArcGetCurrent(void) {
    return sCurrent;
}

NNSSndArcSeqInfo *NNS_SndArcGetSeqInfo(s32 seqNo) {
    NNSSndArc *arc;
    NNSSndArcInfo *info;
    s32 offset;
    NNSSndArcOffsetTable *offsetTable;
    s32 entryOffset;
    NNSSndArcInfo *base;
    NNSSndArcSeqInfo *seqInfo;

    arc = sCurrent;
    info = arc->mInfo;
    offset = info->mSeqOffset;
    if (offset == 0) {
        offsetTable = NULL;
    } else {
        offsetTable = (NNSSndArcOffsetTable *) ((u8 *) info + offset);
    }
    if (!offsetTable) {
        return NULL;
    }
    if (seqNo < 0) {
        return NULL;
    }
    if ((u32) seqNo >= offsetTable->mCount) {
        return NULL;
    }
    entryOffset = offsetTable->mOffset[seqNo];
    base = arc->mInfo;
    if (entryOffset == 0) {
        seqInfo = NULL;
    } else {
        seqInfo = (NNSSndArcSeqInfo *) ((u8 *) base + entryOffset);
    }
    return seqInfo;
}

NNSSndArcSeqArcInfo *NNS_SndArcGetSeqArcInfo(s32 seqArcNo) {
    NNSSndArc *arc;
    NNSSndArcInfo *info;
    s32 offset;
    NNSSndArcOffsetTable *offsetTable;
    s32 entryOffset;
    NNSSndArcInfo *base;
    NNSSndArcSeqArcInfo *seqArcInfo;

    arc = sCurrent;
    info = arc->mInfo;
    offset = info->mSeqArcOffset;
    if (offset == 0) {
        offsetTable = NULL;
    } else {
        offsetTable = (NNSSndArcOffsetTable *) ((u8 *) info + offset);
    }
    if (!offsetTable) {
        return NULL;
    }
    if (seqArcNo < 0) {
        return NULL;
    }
    if ((u32) seqArcNo >= offsetTable->mCount) {
        return NULL;
    }
    entryOffset = offsetTable->mOffset[seqArcNo];
    base = arc->mInfo;
    if (entryOffset == 0) {
        seqArcInfo = NULL;
    } else {
        seqArcInfo = (NNSSndArcSeqArcInfo *) ((u8 *) base + entryOffset);
    }
    return seqArcInfo;
}

NNSSndArcBankInfo *NNS_SndArcGetBankInfo(s32 bankNo) {
    NNSSndArc *arc;
    NNSSndArcInfo *info;
    s32 offset;
    NNSSndArcOffsetTable *offsetTable;
    s32 entryOffset;
    NNSSndArcInfo *base;
    NNSSndArcBankInfo *bankInfo;

    arc = sCurrent;
    info = arc->mInfo;
    offset = info->mBankOffset;
    if (offset == 0) {
        offsetTable = NULL;
    } else {
        offsetTable = (NNSSndArcOffsetTable *) ((u8 *) info + offset);
    }
    if (!offsetTable) {
        return NULL;
    }
    if (bankNo < 0) {
        return NULL;
    }
    if ((u32) bankNo >= offsetTable->mCount) {
        return NULL;
    }
    entryOffset = offsetTable->mOffset[bankNo];
    base = arc->mInfo;
    if (entryOffset == 0) {
        bankInfo = NULL;
    } else {
        bankInfo = (NNSSndArcBankInfo *) ((u8 *) base + entryOffset);
    }
    return bankInfo;
}

NNSSndArcWaveArcInfo *NNS_SndArcGetWaveArcInfo(s32 waveArcNo) {
    NNSSndArc *arc;
    NNSSndArcInfo *info;
    s32 offset;
    NNSSndArcOffsetTable *offsetTable;
    s32 entryOffset;
    NNSSndArcInfo *base;
    NNSSndArcWaveArcInfo *waveArcInfo;

    arc = sCurrent;
    info = arc->mInfo;
    offset = info->mWaveArcOffset;
    if (offset == 0) {
        offsetTable = NULL;
    } else {
        offsetTable = (NNSSndArcOffsetTable *) ((u8 *) info + offset);
    }
    if (!offsetTable) {
        return NULL;
    }
    if (waveArcNo < 0) {
        return NULL;
    }
    if ((u32) waveArcNo >= offsetTable->mCount) {
        return NULL;
    }
    entryOffset = offsetTable->mOffset[waveArcNo];
    base = arc->mInfo;
    if (entryOffset == 0) {
        waveArcInfo = NULL;
    } else {
        waveArcInfo = (NNSSndArcWaveArcInfo *) ((u8 *) base + entryOffset);
    }
    return waveArcInfo;
}

NNSSndArcPlayerInfo *NNS_SndArcGetPlayerInfo(s32 playerNo) {
    NNSSndArc *arc;
    NNSSndArcInfo *info;
    s32 offset;
    NNSSndArcOffsetTable *offsetTable;
    s32 entryOffset;
    NNSSndArcInfo *base;
    NNSSndArcPlayerInfo *playerEntry;

    arc = sCurrent;
    info = arc->mInfo;
    offset = info->mPlayerInfoOffset;
    if (offset == 0) {
        offsetTable = NULL;
    } else {
        offsetTable = (NNSSndArcOffsetTable *) ((u8 *) info + offset);
    }
    if (!offsetTable) {
        return NULL;
    }
    if (playerNo < 0) {
        return NULL;
    }
    if ((u32) playerNo >= offsetTable->mCount) {
        return NULL;
    }
    entryOffset = offsetTable->mOffset[playerNo];
    base = arc->mInfo;
    if (entryOffset == 0) {
        playerEntry = NULL;
    } else {
        playerEntry = (NNSSndArcPlayerInfo *) ((u8 *) base + entryOffset);
    }
    return playerEntry;
}

NNSSndArcGroupInfo *NNS_SndArcGetGroupInfo(s32 groupNo) {
    NNSSndArc *arc;
    NNSSndArcInfo *info;
    s32 offset;
    NNSSndArcOffsetTable *offsetTable;
    s32 entryOffset;
    NNSSndArcInfo *base;
    NNSSndArcGroupInfo *groupInfo;

    arc = sCurrent;
    info = arc->mInfo;
    offset = info->mGroupInfoOffset;
    if (offset == 0) {
        offsetTable = NULL;
    } else {
        offsetTable = (NNSSndArcOffsetTable *) ((u8 *) info + offset);
    }
    if (!offsetTable) {
        return NULL;
    }
    if (groupNo < 0) {
        return NULL;
    }
    if ((u32) groupNo >= offsetTable->mCount) {
        return NULL;
    }
    entryOffset = offsetTable->mOffset[groupNo];
    base = arc->mInfo;
    if (entryOffset == 0) {
        groupInfo = NULL;
    } else {
        groupInfo = (NNSSndArcGroupInfo *) ((u8 *) base + entryOffset);
    }
    return groupInfo;
}

u32 NNS_SndArcGetFileSize(u32 fileId) {
    NNSSndArcFat *fat;

    fat = sCurrent->mFat;
    return fileId >= fat->mCount ? 0 : fat->mFiles[fileId].mSize;
}

s32 NNS_SndArcReadFile(u32 fileId, void *buffer, u32 size, u32 offset) {
    u32 readSize;
    NNSSndArc *arc;
    NNSSndArcFat *fat;
    NNSSndArcFileInfo *file;
    u32 left;

    readSize = size;
    arc = sCurrent;
    fat = arc->mFat;
    if (fileId >= fat->mCount) {
        return -1;
    }
    file = &fat->mFiles[fileId];
    left = file->mSize - offset;
    if (readSize > left) {
        readSize = left;
    }
    if (FS_SeekFile(&arc->mFile, file->mOffset + offset, 0) == 0) {
        return -1;
    }
    return FS_ReadFile(&arc->mFile, buffer, readSize);
}

void *NNS_SndArcGetFileAddress(u32 fileId) {
    NNSSndArcFat *fat;

    fat = sCurrent->mFat;
    return fileId >= fat->mCount ? NULL : fat->mFiles[fileId].mMem;
}

void NNS_SndArcSetFileAddress(u32 fileId, void *address) {
    sCurrent->mFat->mFiles[fileId].mMem = address;
}

void InfoDisposeCallback(void *mem, u32 size, void *data1, u32 data2) {
    NNSSndArc *arc = data1;

    arc->mInfo = NULL;
}
