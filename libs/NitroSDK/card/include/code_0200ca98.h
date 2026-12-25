#pragma once

#include "types.h"
#include "code_0200c754.h"

struct Unk0200d794Z;

struct Unk0200d794Z {
    /* 00 */ void (*mReadFunc)(struct Unk0200d794Z *a0);
    /* 04 */ s32 mCtrl;
    /* 08 */ s32 mCachePage;
    /* 0c */ s32 pad_0c[5];
    /* 20 */ u32 mCacheBuf[128];
};

struct Unk0200cddcZ;
struct Unk0200cddcY;
struct Unk0200d250Z;

struct Unk0200cddcZ {
    /* 0 */ s32 pad_00[1];
};

struct Unk0200cddcY {
    /* 000 */ s32 *mUnk_00;
    /* 004 */ s32 pad_04[6];
    /* 01c */ u16 *mUnk_1c;
    /* 020 */ u16 *mUnk_20;
    /* 024 */ s32 mUnk_24;
    /* 028 */ s32 pad_28[1];
    /* 02c */ s32 mUnk_2c;
    /* 030 */ s32 mUnk_30;
    /* 034 */ s32 mUnk_34;
    /* 038 */ s32 mUnk_38;
    /* 03c */ s32 mUnk_3c;
    /* 040 */ s32 pad_40[49];
    /* 104 */ s32 mUnk_104;
    /* 108 */ s32 pad_108[1];
    /* 10c */ struct Unk0200cddcZ mUnk_10c;
    /* 110 */ s32 pad_110[1];
    /* 114 */ s32 mUnk_114;
};

struct Unk0200d250Z {
    /* 000 */ s32 *mUnk_00;
    /* 004 */ s32 pad_04[13];
    /* 038 */ s32 (*mUnk_38)();
    /* 03c */ s32 mUnk_3c;
    /* 040 */ s32 pad_40[1];
    /* 044 */ u8 mUnk_44[0xc8];
    /* 10c */ u8 mUnk_10c[0x8];
    /* 114 */ s32 mUnk_114;
};

extern struct Unk0200d794Z data_020c5340;
void DC_InvalidateRange(void *, u32);
void DC_WaitWriteBufferEmpty(void);

void CARDi_IdentifyBackupCore(s32 type);
s32 CARD_WaitBackupAsync(void);
s32 CARD_IdentifyBackup(s32 type);
s32 CARDi_RequestStreamCommand(u16 *src, u16 *dst, s32 len, s32 callback, s32 callbackArg, s32 isAsync, s32 reqType,
                               s32 reqRetry, s32 reqMode);
void CARDi_RequestStreamCommandCore(CARDiCommon *common);
s32 CARDi_GetRomAccessor(void);
void CARD_WaitRomAsync(void);
void CARD_Init(void);
void CARDi_ReadRom(u32 dma, u32 src, u8 *dst, u32 len, void (*callback)(void *), void *callbackArg, s32 isAsync);
void CARDi_ReadRomSyncCore(CARDiCommon *taskCommon);
