#include "code_02011c88.h"
#include "code_020066a0.h"
#include "code_02011c04.h"
#include "multiboot_beacon_and_game_info.h"
#include "wireless_beacon_wep_settings.h"

s32 data_020c6088;

s32 (*data_020c608c)();
Unk020c6090 mbss;
GameInfoBlock gGameInfoBlock __attribute__((aligned(32)));

void MBi_SendVolatBeacon(u32 ggid, u16 tgid, u32 attr) {
    u32 count;
    Unk02011f2c *dest;
    s32 offset;
    u32 changed;
    u32 bit;
    s32 i;

    if (mbss.mUnk_0e != mbss.mUnk_04->mSeqNoVolat) {
        MBi_InitSendVolatBeacon();
    }
    gGameInfoBlock.mUnk_04a = 2;
    gGameInfoBlock.mUnk_05 = mbss.mUnk_04->mSeqNoFixed;
    gGameInfoBlock.mUnk_06 = mbss.mUnk_0e;
    gGameInfoBlock.mUnk_00 = mbss.mUnk_04->mGgid;
    gGameInfoBlock.mUnk_04b = mbss.mUnk_04->mFileNo;
    gGameInfoBlock.mUnk_07 = mbss.mUnk_11++;
    gGameInfoBlock.mUnk_0a = mbss.mUnk_04->mNowPlayerNum;
    gGameInfoBlock.mUnk_0c.mH = mbss.mUnk_04->mNowPlayerFlag;
    gGameInfoBlock.mUnk_0e = mbss.mUnk_04->mChangePlayerFlag;
    if (data_020c6088 == 0 && data_020c608c != 0) {
        data_020c608c(mbss.mUnk_04->mGgid);
    }
    for (i = 0; i < 8; i++) {
        gGameInfoBlock.mUnk_68[i] = mbss.mUnk_04->mUserVolatData[i];
    }
    MIi_CpuClear16(0, gGameInfoBlock.mUnk_10, 0x58);
    count = 0;
    dest = gGameInfoBlock.mUnk_10;
    changed = (u16) (mbss.mUnk_04->mBroadcastedPlayerFlag ^ mbss.mUnk_04->mNowPlayerFlag);
    i = 0;
    offset = 0;
    for (; i < 15; i++) {
        bit = 2 << i;
        if (changed & bit) {
            MIi_CpuCopy16(&mbss.mUnk_04->mMember[offset], dest, 22);
            dest++;
            count++;
            mbss.mUnk_04->mBroadcastedPlayerFlag |= bit;
            if (count == 4) {
                break;
            }
        }
        offset += 22;
    }
    if (count < 4) {
        gGameInfoBlock.mUnk_10[count].mUnk_00b = 0;
    }
    gGameInfoBlock.mUnk_08 = 0;
    gGameInfoBlock.mUnk_08 = MBi_calc_cksum(&gGameInfoBlock.mUnk_08, 0x68);
    if (mbss.mUnk_04->mBroadcastedPlayerFlag == mbss.mUnk_04->mNowPlayerFlag) {
        mbss.mUnk_0c = 1;
    }
    WM_SetGameInfo(0, &gGameInfoBlock, 0x70, ggid, tgid, attr | 3);
    if (data_020c6088 == 1 && data_020c608c != 0) {
        data_020c608c(mbss.mUnk_04->mGgid);
    }
}
