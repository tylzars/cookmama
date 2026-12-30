#include "multiboot_beacon_and_game_info.h"
#include "halfword_copy_clear_and_dma_transfers.h"

extern GameInfoList mbss;
void MBi_SendVolatBeacon(u32 ggid, u16 tgid, u32 attr);
s32 MBi_GetGgid(void);
extern GameInfoBlock gGameInfoBlock;
u16 MBi_GetTgid(void);
s32 WM_SetGameInfo(void (*callback)(void *), void *userGameInfo, u32 userGameInfoSize, u32 ggid, u16 tgid, u8 attr);
u16 MBi_calc_cksum(const u16 *data, s32 byteCount);

void MBi_ClearSendStatus(void) {
    mbss.mUnk_0d = 0;
    mbss.mUnk_0e = 0;
    mbss.mFlagmentNo = 0;
    mbss.mFlagmentMaxNum = 0;
    mbss.mNextSequence = 0;
}

void MB_SendGameInfoBeacon(s32 ggid, u16 tgid, s32 attr) {
    while (1) {
        switch (mbss.mState) {
            case 0:
            case 1:
                if (MBi_ReadyBeaconSendStatus() == 0) {
                    return;
                }
                break;
            case 2:
                MBi_InitSendFixedBeacon();
                break;
            case 3:
                MBi_SendFixedBeacon(ggid, tgid, attr);
                return;
            case 4:
                MBi_InitSendVolatBeacon();
                break;
            case 5:
                MBi_SendVolatBeacon(ggid, tgid, attr);
                return;
            case 6:
                continue;
            default:
                break;
        }
    }
}

u32 MBi_ReadyBeaconSendStatus(void) {
    GameInfoEntry *firstEntry;
    GameInfoEntry *entry;
    u32 ggid;

    firstEntry = mbss.mFirst;
    if (firstEntry == NULL) {
        ggid = MBi_GetGgid();
        WM_SetGameInfo(NULL, &gGameInfoBlock, 0x70, ggid, MBi_GetTgid(), 8);
        return FALSE;
    }
    entry = mbss.mCurrent;
    if (entry == NULL || entry->mNext == NULL) {
        entry = firstEntry;
    } else {
        entry = entry->mNext;
    }
    mbss.mCurrent = entry;
    MBi_ClearSendStatus();
    mbss.mUnk_0e = mbss.mCurrent->mSeqNoVolat;
    mbss.mState = 2;
    return TRUE;
}

void MBi_InitSendFixedBeacon(void) {
    GameInfoEntry *entry;

    if (mbss.mState != 2) {
        return;
    }
    entry = mbss.mCurrent;
    if (entry->mDataAttr == 0) {
        mbss.mFlagmentMaxNum = 9;
        mbss.mSrcp = (u8 *) entry;
    } else {
        mbss.mFlagmentMaxNum = 4;
        mbss.mSrcp = entry->mParent;
    }
    mbss.mState = 3;
}

void MBi_SendFixedBeacon(u32 ggid, u16 tgid, u32 attr) {
    u8 *dataEnd;
    u8 *source;

    dataEnd = &mbss.mCurrent->mNowPlayerNum;
    source = mbss.mSrcp;
    if (source + 0x62 <= dataEnd) {
        gGameInfoBlock.mSizeOrPlayerFlag.mB = 0x62;
    } else {
        gGameInfoBlock.mSizeOrPlayerFlag.mB = dataEnd - source;
        MIi_CpuClear16(0, (u8 *) &gGameInfoBlock.mDataOrChangeFlag + gGameInfoBlock.mSizeOrPlayerFlag.mB,
                       0x62 - gGameInfoBlock.mSizeOrPlayerFlag.mB);
    }
    MIi_CpuCopy16(mbss.mSrcp, &gGameInfoBlock.mDataOrChangeFlag, gGameInfoBlock.mSizeOrPlayerFlag.mB);
    gGameInfoBlock.mFlagmentNoOrPlayerNum = mbss.mFlagmentNo;
    gGameInfoBlock.mFlagmentMaxNum = mbss.mFlagmentMaxNum;
    gGameInfoBlock.mDataAttr = mbss.mCurrent->mDataAttr;
    gGameInfoBlock.mSeqNoFixed = mbss.mCurrent->mSeqNoFixed;
    gGameInfoBlock.mSeqNoVolat = mbss.mUnk_0e;
    gGameInfoBlock.mGgid = mbss.mCurrent->mGgid;
    gGameInfoBlock.mFileNo = mbss.mCurrent->mFileNo;
    gGameInfoBlock.mSequence = mbss.mNextSequence++;
    gGameInfoBlock.mChecksum = 0;
    gGameInfoBlock.mChecksum = MBi_calc_cksum(&gGameInfoBlock.mChecksum, 0x68);
    mbss.mFlagmentNo++;
    if (mbss.mFlagmentNo < mbss.mFlagmentMaxNum) {
        mbss.mSrcp += 0x62;
    } else {
        mbss.mState = 4;
    }
    WM_SetGameInfo(NULL, &gGameInfoBlock, 0x70, ggid, tgid, attr | 3);
}

void MBi_InitSendVolatBeacon(void) {
    mbss.mCurrent->mBroadcastedPlayerFlag = 1;
    mbss.mUnk_0e = mbss.mCurrent->mSeqNoVolat;
    mbss.mState = 5;
}
