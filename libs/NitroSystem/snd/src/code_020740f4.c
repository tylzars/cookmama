#include "code_020740f4.h"
#include "code_02008ea4.h"
#include "code_020097ac.h"
#include "code_02009990.h"
#include "code_020740bc.h"
#include "code_020751ac.h"
#include "code_02075720.h"
#include "main/code_0202ec14.h"

struct Unk02100c04 *sCurrent;

NNSSndArc *NNS_SndArcGetCurrent(void) {
    return (NNSSndArc *) sCurrent;
}

NNSSndArcSeqInfo *NNS_SndArcGetSeqInfo(s32 seqNo) {
    struct Unk02100c04 *v1;
    struct Unk020741f0B *v2;
    s32 v3;
    struct Unk020743e4Z *v4;
    s32 v5;
    struct Unk020741f0B *v6;
    NNSSndArcSeqInfo *v7;

    v1 = sCurrent;
    v2 = v1->mUnk_8c;
    v3 = v2->mUnk_08;
    if (v3 == 0) {
        v4 = 0;
    } else {
        v4 = (struct Unk020743e4Z *) ((u8 *) v2 + v3);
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
    v6 = v1->mUnk_8c;
    if (v5 == 0) {
        v7 = 0;
    } else {
        v7 = (NNSSndArcSeqInfo *) ((u8 *) v6 + v5);
    }
    return v7;
}

NNSSndArcSeqArcInfo *NNS_SndArcGetSeqArcInfo(s32 seqArcNo) {
    struct Unk02100c04 *v1;
    struct Unk020741f0B *v2;
    s32 v3;
    struct Unk02074380Z *v4;
    s32 v5;
    struct Unk020741f0B *v6;
    NNSSndArcSeqArcInfo *v7;

    v1 = sCurrent;
    v2 = v1->mUnk_8c;
    v3 = v2->mUnk_0c;
    if (v3 == 0) {
        v4 = 0;
    } else {
        v4 = (struct Unk02074380Z *) ((u8 *) v2 + v3);
    }
    if (!v4) {
        return 0;
    }
    if (seqArcNo < 0) {
        return 0;
    }
    if ((u32) seqArcNo >= v4->mUnk_00) {
        return 0;
    }
    v5 = v4->mUnk_04[seqArcNo];
    v6 = v1->mUnk_8c;
    if (v5 == 0) {
        v7 = 0;
    } else {
        v7 = (NNSSndArcSeqArcInfo *) ((u8 *) v6 + v5);
    }
    return v7;
}

NNSSndArcBankInfo *NNS_SndArcGetBankInfo(s32 bankNo) {
    struct Unk02100c04 *v1;
    struct Unk020741f0B *v2;
    s32 v3;
    struct Unk0207431cZ *v4;
    s32 v5;
    struct Unk020741f0B *v6;
    NNSSndArcBankInfo *v7;

    v1 = sCurrent;
    v2 = v1->mUnk_8c;
    v3 = v2->mUnk_10;
    if (v3 == 0) {
        v4 = 0;
    } else {
        v4 = (struct Unk0207431cZ *) ((u8 *) v2 + v3);
    }
    if (!v4) {
        return 0;
    }
    if (bankNo < 0) {
        return 0;
    }
    if ((u32) bankNo >= v4->mUnk_00) {
        return 0;
    }
    v5 = v4->mUnk_04[bankNo];
    v6 = v1->mUnk_8c;
    if (v5 == 0) {
        v7 = 0;
    } else {
        v7 = (NNSSndArcBankInfo *) ((u8 *) v6 + v5);
    }
    return v7;
}

NNSSndArcWaveArcInfo *NNS_SndArcGetWaveArcInfo(s32 waveArcNo) {
    struct Unk02100c04 *v1;
    struct Unk020741f0B *v2;
    s32 v3;
    struct Unk020742b8Z *v4;
    s32 v5;
    struct Unk020741f0B *v6;
    NNSSndArcWaveArcInfo *v7;

    v1 = sCurrent;
    v2 = v1->mUnk_8c;
    v3 = v2->mUnk_14;
    if (v3 == 0) {
        v4 = 0;
    } else {
        v4 = (struct Unk020742b8Z *) ((u8 *) v2 + v3);
    }
    if (!v4) {
        return 0;
    }
    if (waveArcNo < 0) {
        return 0;
    }
    if ((u32) waveArcNo >= v4->mUnk_00) {
        return 0;
    }
    v5 = v4->mUnk_04[waveArcNo];
    v6 = v1->mUnk_8c;
    if (v5 == 0) {
        v7 = 0;
    } else {
        v7 = (NNSSndArcWaveArcInfo *) ((u8 *) v6 + v5);
    }
    return v7;
}

NNSSndArcPlayerInfo *NNS_SndArcGetPlayerInfo(s32 playerNo) {
    struct Unk02100c04 *v1;
    struct Unk020741f0B *v2;
    s32 v3;
    struct Unk02074254Z *v4;
    s32 v5;
    struct Unk020741f0B *v6;
    NNSSndArcPlayerInfo *v7;

    v1 = sCurrent;
    v2 = v1->mUnk_8c;
    v3 = v2->mUnk_18;
    if (v3 == 0) {
        v4 = 0;
    } else {
        v4 = (struct Unk02074254Z *) ((u8 *) v2 + v3);
    }
    if (!v4) {
        return 0;
    }
    if (playerNo < 0) {
        return 0;
    }
    if ((u32) playerNo >= v4->mUnk_00) {
        return 0;
    }
    v5 = v4->mUnk_04[playerNo];
    v6 = v1->mUnk_8c;
    if (v5 == 0) {
        v7 = 0;
    } else {
        v7 = (NNSSndArcPlayerInfo *) ((u8 *) v6 + v5);
    }
    return v7;
}

NNSSndArcGroupInfo *NNS_SndArcGetGroupInfo(s32 groupNo) {
    struct Unk02100c04 *v1;
    struct Unk020741f0B *v2;
    s32 v3;
    struct Unk020741f0Z *v4;
    s32 v5;
    struct Unk020741f0B *v6;
    NNSSndArcGroupInfo *v7;

    v1 = sCurrent;
    v2 = v1->mUnk_8c;
    v3 = v2->mUnk_1c;
    if (v3 == 0) {
        v4 = 0;
    } else {
        v4 = (struct Unk020741f0Z *) ((u8 *) v2 + v3);
    }
    if (!v4) {
        return 0;
    }
    if (groupNo < 0) {
        return 0;
    }
    if ((u32) groupNo >= v4->mUnk_00) {
        return 0;
    }
    v5 = v4->mUnk_04[groupNo];
    v6 = v1->mUnk_8c;
    if (v5 == 0) {
        v7 = 0;
    } else {
        v7 = (NNSSndArcGroupInfo *) ((u8 *) v6 + v5);
    }
    return v7;
}

u32 NNS_SndArcGetFileSize(u32 fileId) {
    struct Unk02074144Y *v1;

    v1 = sCurrent->mUnk_84;
    return fileId >= v1->mUnk_08 ? 0 : v1->mUnk_0c[fileId].mUnk_04;
}

s32 NNS_SndArcReadFile(u32 fileId, void *buffer, u32 size, u32 offset) {
    u32 v1;
    struct Unk02100c04 *v2;
    struct Unk02074144Y *v3;
    struct Unk02074144Z *v4;
    u32 v5;

    v1 = size;
    v2 = sCurrent;
    v3 = v2->mUnk_84;
    if (fileId >= v3->mUnk_08) {
        return -1;
    }
    v4 = &v3->mUnk_0c[fileId];
    v5 = v4->mUnk_04 - offset;
    if (v1 > v5) {
        v1 = v5;
    }
    if (func_020097ac(&v2->mUnk_34, v4->mUnk_00 + offset, 0) == 0) {
        return -1;
    }
    return func_02009818(&v2->mUnk_34, buffer, v1);
}

void *NNS_SndArcGetFileAddress(u32 fileId) {
    struct Unk02074144Y *v1;

    v1 = sCurrent->mUnk_84;
    return fileId >= v1->mUnk_08 ? 0 : v1->mUnk_0c[fileId].mUnk_08;
}

void NNS_SndArcSetFileAddress(u32 fileId, void *address) {
    sCurrent->mUnk_84->mUnk_0c[fileId].mUnk_08 = address;
}

void InfoDisposeCallback(s32 mem, s32 size, struct Unk020740f4 *data1) {
    data1->mUnk_8c = 0;
}
