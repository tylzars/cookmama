#pragma once

#include "types.h"
#include "code_020740bc.h"
#include "code_020751ac.h"
#include "code_02075720.h"

struct Unk02074e88;
struct Unk020740f4;
struct Unk02074144Y;
struct Unk02074144Z;
struct Unk020741f0Z;
struct Unk02074254Z;
struct Unk020742b8Z;
struct Unk0207431cZ;
struct Unk02074380Z;
struct Unk020743e4Z;
struct Unk02100c04;

struct Unk020740f4 {
    /* 00 */ u8 pad_00[0x8c];
    /* 8c */ s32 mUnk_8c;
};

struct Unk02074144Z {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ struct Unk02074e88 *mUnk_08;
    /* c */ s32 pad_0c[1];
};

struct Unk02074144Y {
    /* 0 */ s32 pad_00[2];
    /* 8 */ u32 mUnk_08;
    /* c */ struct Unk02074144Z mUnk_0c[1];
};

struct Unk020741f0Z {
    /* 0 */ u32 mUnk_00;
    /* 4 */ s32 mUnk_04[1];
};

struct Unk02074254Z {
    /* 0 */ u32 mUnk_00;
    /* 4 */ s32 mUnk_04[1];
};

struct Unk020742b8Z {
    /* 0 */ u32 mUnk_00;
    /* 4 */ s32 mUnk_04[1];
};

struct Unk0207431cZ {
    /* 0 */ u32 mUnk_00;
    /* 4 */ s32 mUnk_04[1];
};

struct Unk02074380Z {
    /* 0 */ u32 mUnk_00;
    /* 4 */ s32 mUnk_04[1];
};

struct Unk020743e4Z {
    /* 0 */ u32 mCount;
    /* 4 */ s32 mOffset[1];
};

extern struct Unk02100c04 *sCurrent;

void InfoDisposeCallback(s32 mem, s32 size, struct Unk020740f4 *data1);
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
