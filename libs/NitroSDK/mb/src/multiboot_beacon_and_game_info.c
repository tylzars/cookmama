#include "multiboot_beacon_and_game_info.h"
#include "code_020066a0.h"

extern Unk020c6090 mbss;
void MBi_SendVolatBeacon(u32 ggid, u16 tgid, u32 attr);
s32 MBi_GetGgid(void);
extern GameInfoBlock gGameInfoBlock;
u16 MBi_GetTgid(void);
s32 WM_SetGameInfo(void (*callback)(void *), void *userGameInfo, u32 userGameInfoSize, u32 ggid, u16 tgid, u8 attr);
u16 MBi_calc_cksum(const u16 *data, s32 byteCount);

void MBi_ClearSendStatus(void) {
    mbss.mUnk_0d = 0;
    mbss.mUnk_0e = 0;
    mbss.mUnk_0f = 0;
    mbss.mUnk_10 = 0;
    mbss.mUnk_11 = 0;
}

void MB_SendGameInfoBeacon(s32 ggid, u16 tgid, s32 attr) {
    while (1) {
        switch (mbss.mUnk_0c) {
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
    GameInfoEntry *a;
    GameInfoEntry *b;
    u32 c;

    a = mbss.mUnk_00;
    if (a == 0) {
        c = MBi_GetGgid();
        WM_SetGameInfo(0, &gGameInfoBlock, 0x70, c, MBi_GetTgid(), 8);
        return 0;
    }
    b = mbss.mUnk_04;
    if (b == 0 || b->mNext == 0) {
        b = a;
    } else {
        b = b->mNext;
    }
    mbss.mUnk_04 = b;
    MBi_ClearSendStatus();
    mbss.mUnk_0e = mbss.mUnk_04->mSeqNoVolat;
    mbss.mUnk_0c = 2;
    return 1;
}

void MBi_InitSendFixedBeacon(void) {
    GameInfoEntry *a;

    if (mbss.mUnk_0c != 2) {
        return;
    }
    a = mbss.mUnk_04;
    if (a->mDataAttr == 0) {
        mbss.mUnk_10 = 9;
        mbss.mUnk_08 = (u8 *) a;
    } else {
        mbss.mUnk_10 = 4;
        mbss.mUnk_08 = a->mParent;
    }
    mbss.mUnk_0c = 3;
}

void MBi_SendFixedBeacon(u32 ggid, u16 tgid, u32 attr) {
    u8 *d;
    u8 *e;

    d = &mbss.mUnk_04->mNowPlayerNum;
    e = mbss.mUnk_08;
    if (e + 0x62 <= d) {
        gGameInfoBlock.mUnk_0c.mB = 0x62;
    } else {
        gGameInfoBlock.mUnk_0c.mB = d - e;
        MIi_CpuClear16(0, (u8 *) &gGameInfoBlock.mUnk_0e + gGameInfoBlock.mUnk_0c.mB, 0x62 - gGameInfoBlock.mUnk_0c.mB);
    }
    MIi_CpuCopy16(mbss.mUnk_08, &gGameInfoBlock.mUnk_0e, gGameInfoBlock.mUnk_0c.mB);
    gGameInfoBlock.mUnk_0a = mbss.mUnk_0f;
    gGameInfoBlock.mUnk_0b = mbss.mUnk_10;
    gGameInfoBlock.mUnk_04a = mbss.mUnk_04->mDataAttr;
    gGameInfoBlock.mUnk_05 = mbss.mUnk_04->mSeqNoFixed;
    gGameInfoBlock.mUnk_06 = mbss.mUnk_0e;
    gGameInfoBlock.mUnk_00 = mbss.mUnk_04->mGgid;
    gGameInfoBlock.mUnk_04b = mbss.mUnk_04->mFileNo;
    gGameInfoBlock.mUnk_07 = mbss.mUnk_11++;
    gGameInfoBlock.mUnk_08 = 0;
    gGameInfoBlock.mUnk_08 = MBi_calc_cksum(&gGameInfoBlock.mUnk_08, 0x68);
    mbss.mUnk_0f++;
    if (mbss.mUnk_0f < mbss.mUnk_10) {
        mbss.mUnk_08 += 0x62;
    } else {
        mbss.mUnk_0c = 4;
    }
    WM_SetGameInfo(0, &gGameInfoBlock, 0x70, ggid, tgid, attr | 3);
}

void MBi_InitSendVolatBeacon(void) {
    mbss.mUnk_04->mBroadcastedPlayerFlag = 1;
    mbss.mUnk_0e = mbss.mUnk_04->mSeqNoVolat;
    mbss.mUnk_0c = 5;
}
