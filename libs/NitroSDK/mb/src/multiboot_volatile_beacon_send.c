#include "multiboot_volatile_beacon_send.h"
#include "halfword_copy_clear_and_dma_transfers.h"
#include "multiboot_packet_send_and_checksum.h"
#include "multiboot_beacon_and_game_info.h"
#include "wireless_beacon_lifetime_and_channel_measure.h"

s32 sSendVolatCallbackTimming;

s32 (*sSendVolatCallback)();
GameInfoList mbss;
GameInfoBlock gGameInfoBlock __attribute__((aligned(32)));

void MBi_SendVolatBeacon(u32 ggid, u16 tgid, u32 attr) {
    u32 count;
    MBUserInfo *dest;
    s32 offset;
    u32 changed;
    u32 bit;
    s32 i;

    if (mbss.mSeqNoVolat != mbss.mCurrent->mSeqNoVolat) {
        MBi_InitSendVolatBeacon();
    }
    gGameInfoBlock.mDataAttr = MULTIBOOT_DATA_ATTR_VOLATILE;
    gGameInfoBlock.mSeqNoFixed = mbss.mCurrent->mSeqNoFixed;
    gGameInfoBlock.mSeqNoVolat = mbss.mSeqNoVolat;
    gGameInfoBlock.mGgid = mbss.mCurrent->mGgid;
    gGameInfoBlock.mFileNo = mbss.mCurrent->mFileNo;
    gGameInfoBlock.mSequence = mbss.mNextSequence++;
    gGameInfoBlock.mFlagmentNoOrPlayerNum = mbss.mCurrent->mNowPlayerNum;
    gGameInfoBlock.mSizeOrPlayerFlag.mH = mbss.mCurrent->mNowPlayerFlag;
    gGameInfoBlock.mDataOrChangeFlag = mbss.mCurrent->mChangePlayerFlag;
    if (sSendVolatCallbackTimming == 0 && sSendVolatCallback != NULL) {
        sSendVolatCallback(mbss.mCurrent->mGgid);
    }
    for (i = 0; i < 8; i++) {
        gGameInfoBlock.mUserVolatData[i] = mbss.mCurrent->mUserVolatData[i];
    }
    MIi_CpuClear16(0, gGameInfoBlock.mMember, 0x58);
    count = 0;
    dest = gGameInfoBlock.mMember;
    changed = (u16) (mbss.mCurrent->mBroadcastedPlayerFlag ^ mbss.mCurrent->mNowPlayerFlag);
    i = 0;
    offset = 0;
    for (; i < 15; i++) {
        bit = 2 << i;
        if (changed & bit) {
            MIi_CpuCopy16(&mbss.mCurrent->mMember[offset], dest, 22);
            dest++;
            count++;
            mbss.mCurrent->mBroadcastedPlayerFlag |= bit;
            if (count == 4) {
                break;
            }
        }
        offset += 22;
    }
    if (count < 4) {
        gGameInfoBlock.mMember[count].mChildNo = 0;
    }
    gGameInfoBlock.mChecksum = 0;
    gGameInfoBlock.mChecksum = MBi_calc_cksum(&gGameInfoBlock.mChecksum, 0x68);
    if (mbss.mCurrent->mBroadcastedPlayerFlag == mbss.mCurrent->mNowPlayerFlag) {
        mbss.mState = GAME_INFO_SEND_STATE_PICK_ENTRY;
    }
    WM_SetGameInfo(NULL, &gGameInfoBlock, 0x70, ggid, tgid, attr | 3);
    if (sSendVolatCallbackTimming == 1 && sSendVolatCallback != NULL) {
        sSendVolatCallback(mbss.mCurrent->mGgid);
    }
}
