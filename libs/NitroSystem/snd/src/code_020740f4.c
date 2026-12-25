#include "code_020740f4.h"
#include "code_02008ea4.h"
#include "code_020097ac.h"
#include "code_02009990.h"
#include "code_020740bc.h"
#include "code_020751ac.h"
#include "code_02075720.h"
#include "main/code_0202ec14.h"

NNSSndArc *sCurrent;

NNSSndArc *NNS_SndArcGetCurrent(void) {
    return sCurrent;
}

NNSSndArcSeqInfo *NNS_SndArcGetSeqInfo(s32 seqNo) {
    NNSSndArc *v1;
    NNSSndArcInfo *v2;
    s32 v3;
    NNSSndArcOffsetTable *v4;
    s32 v5;
    NNSSndArcInfo *v6;
    NNSSndArcSeqInfo *v7;

    v1 = sCurrent;
    v2 = v1->mInfo;
    v3 = v2->mSeqOffset;
    if (v3 == 0) {
        v4 = 0;
    } else {
        v4 = (NNSSndArcOffsetTable *) ((u8 *) v2 + v3);
    }
    if (!v4) {
        return 0;
    }
    if (seqNo < 0) {
        return 0;
    }
    if ((u32) seqNo >= v4->mCount) {
        return 0;
    }
    v5 = v4->mOffset[seqNo];
    v6 = v1->mInfo;
    if (v5 == 0) {
        v7 = 0;
    } else {
        v7 = (NNSSndArcSeqInfo *) ((u8 *) v6 + v5);
    }
    return v7;
}

NNSSndArcSeqArcInfo *NNS_SndArcGetSeqArcInfo(s32 seqArcNo) {
    NNSSndArc *v1;
    NNSSndArcInfo *v2;
    s32 v3;
    NNSSndArcOffsetTable *v4;
    s32 v5;
    NNSSndArcInfo *v6;
    NNSSndArcSeqArcInfo *v7;

    v1 = sCurrent;
    v2 = v1->mInfo;
    v3 = v2->mSeqArcOffset;
    if (v3 == 0) {
        v4 = 0;
    } else {
        v4 = (NNSSndArcOffsetTable *) ((u8 *) v2 + v3);
    }
    if (!v4) {
        return 0;
    }
    if (seqArcNo < 0) {
        return 0;
    }
    if ((u32) seqArcNo >= v4->mCount) {
        return 0;
    }
    v5 = v4->mOffset[seqArcNo];
    v6 = v1->mInfo;
    if (v5 == 0) {
        v7 = 0;
    } else {
        v7 = (NNSSndArcSeqArcInfo *) ((u8 *) v6 + v5);
    }
    return v7;
}

NNSSndArcBankInfo *NNS_SndArcGetBankInfo(s32 bankNo) {
    NNSSndArc *v1;
    NNSSndArcInfo *v2;
    s32 v3;
    NNSSndArcOffsetTable *v4;
    s32 v5;
    NNSSndArcInfo *v6;
    NNSSndArcBankInfo *v7;

    v1 = sCurrent;
    v2 = v1->mInfo;
    v3 = v2->mBankOffset;
    if (v3 == 0) {
        v4 = 0;
    } else {
        v4 = (NNSSndArcOffsetTable *) ((u8 *) v2 + v3);
    }
    if (!v4) {
        return 0;
    }
    if (bankNo < 0) {
        return 0;
    }
    if ((u32) bankNo >= v4->mCount) {
        return 0;
    }
    v5 = v4->mOffset[bankNo];
    v6 = v1->mInfo;
    if (v5 == 0) {
        v7 = 0;
    } else {
        v7 = (NNSSndArcBankInfo *) ((u8 *) v6 + v5);
    }
    return v7;
}

NNSSndArcWaveArcInfo *NNS_SndArcGetWaveArcInfo(s32 waveArcNo) {
    NNSSndArc *v1;
    NNSSndArcInfo *v2;
    s32 v3;
    NNSSndArcOffsetTable *v4;
    s32 v5;
    NNSSndArcInfo *v6;
    NNSSndArcWaveArcInfo *v7;

    v1 = sCurrent;
    v2 = v1->mInfo;
    v3 = v2->mWaveArcOffset;
    if (v3 == 0) {
        v4 = 0;
    } else {
        v4 = (NNSSndArcOffsetTable *) ((u8 *) v2 + v3);
    }
    if (!v4) {
        return 0;
    }
    if (waveArcNo < 0) {
        return 0;
    }
    if ((u32) waveArcNo >= v4->mCount) {
        return 0;
    }
    v5 = v4->mOffset[waveArcNo];
    v6 = v1->mInfo;
    if (v5 == 0) {
        v7 = 0;
    } else {
        v7 = (NNSSndArcWaveArcInfo *) ((u8 *) v6 + v5);
    }
    return v7;
}

NNSSndArcPlayerInfo *NNS_SndArcGetPlayerInfo(s32 playerNo) {
    NNSSndArc *v1;
    NNSSndArcInfo *v2;
    s32 v3;
    NNSSndArcOffsetTable *v4;
    s32 v5;
    NNSSndArcInfo *v6;
    NNSSndArcPlayerInfo *v7;

    v1 = sCurrent;
    v2 = v1->mInfo;
    v3 = v2->mPlayerInfoOffset;
    if (v3 == 0) {
        v4 = 0;
    } else {
        v4 = (NNSSndArcOffsetTable *) ((u8 *) v2 + v3);
    }
    if (!v4) {
        return 0;
    }
    if (playerNo < 0) {
        return 0;
    }
    if ((u32) playerNo >= v4->mCount) {
        return 0;
    }
    v5 = v4->mOffset[playerNo];
    v6 = v1->mInfo;
    if (v5 == 0) {
        v7 = 0;
    } else {
        v7 = (NNSSndArcPlayerInfo *) ((u8 *) v6 + v5);
    }
    return v7;
}

NNSSndArcGroupInfo *NNS_SndArcGetGroupInfo(s32 groupNo) {
    NNSSndArc *v1;
    NNSSndArcInfo *v2;
    s32 v3;
    NNSSndArcOffsetTable *v4;
    s32 v5;
    NNSSndArcInfo *v6;
    NNSSndArcGroupInfo *v7;

    v1 = sCurrent;
    v2 = v1->mInfo;
    v3 = v2->mGroupInfoOffset;
    if (v3 == 0) {
        v4 = 0;
    } else {
        v4 = (NNSSndArcOffsetTable *) ((u8 *) v2 + v3);
    }
    if (!v4) {
        return 0;
    }
    if (groupNo < 0) {
        return 0;
    }
    if ((u32) groupNo >= v4->mCount) {
        return 0;
    }
    v5 = v4->mOffset[groupNo];
    v6 = v1->mInfo;
    if (v5 == 0) {
        v7 = 0;
    } else {
        v7 = (NNSSndArcGroupInfo *) ((u8 *) v6 + v5);
    }
    return v7;
}

u32 NNS_SndArcGetFileSize(u32 fileId) {
    NNSSndArcFat *v1;

    v1 = sCurrent->mFat;
    return fileId >= v1->mCount ? 0 : v1->mFiles[fileId].mSize;
}

s32 NNS_SndArcReadFile(u32 fileId, void *buffer, u32 size, u32 offset) {
    u32 v1;
    NNSSndArc *v2;
    NNSSndArcFat *v3;
    NNSSndArcFileInfo *v4;
    u32 v5;

    v1 = size;
    v2 = sCurrent;
    v3 = v2->mFat;
    if (fileId >= v3->mCount) {
        return -1;
    }
    v4 = &v3->mFiles[fileId];
    v5 = v4->mSize - offset;
    if (v1 > v5) {
        v1 = v5;
    }
    if (FS_SeekFile(&v2->mFile, v4->mOffset + offset, 0) == 0) {
        return -1;
    }
    return FS_ReadFile(&v2->mFile, buffer, v1);
}

void *NNS_SndArcGetFileAddress(u32 fileId) {
    NNSSndArcFat *v1;

    v1 = sCurrent->mFat;
    return fileId >= v1->mCount ? 0 : v1->mFiles[fileId].mMem;
}

void NNS_SndArcSetFileAddress(u32 fileId, void *address) {
    sCurrent->mFat->mFiles[fileId].mMem = address;
}

void InfoDisposeCallback(s32 mem, s32 size, NNSSndArc *data1) {
    data1->mInfo = 0;
}
