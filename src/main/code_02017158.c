#include "main/code_02017158.h"
#include "code_0200622c.h"
#include "wireless_library_init_and_messaging.h"
#include "code_0200e64c.h"
#include "code_0200eacc.h"
#include "code_0200ef24.h"
#include "code_0200efa4.h"
#include "code_0200f4ac.h"
#include "main/code_0201662c.h"
#include "main/code_020166d8.h"
#include "main/code_02017df0.h"
#include "main/code_02018088.h"
#include "registers.h"
#include "wireless_beacon_wep_settings.h"
#include "wireless_link_level_and_channels.h"

ScanParam gScanParam;
struct ScanBssDesc gScanBssDesc;

u16 gDecidedChannel;
struct WirelessWork *gWireless;
struct ScannedParent gScannedParents[4];

u16 gLowestBusyRatio;
u16 gLowestBusyChannelMask;
u32 gChannelRandomSeed;
ParentParameter gParentParameter;
u8 gMpSendBuffer[512];
u8 gMpReceiveBuffer[512];
struct AidDataBuffer gAidDataBuffers[5];

s32 MeasureNextChannel(s32 first) {
    u32 channel;
    s32 allowed;

    channel = first;
    allowed = WM_GetAllowedChannel();
    if (allowed == 0x8000) {
        return 3;
    }
    if (allowed == 0) {
        return 0xffff;
    }
    while (((1 << channel - 1) & allowed) == 0) {
        channel = (u16) (channel + 1);
        if (channel > 0x10) {
            return 0xffff;
        }
    }
    return (u16) WM_MeasureChannel((void (*)()) MeasureChannelCallback, 3, 0x11, channel, 0x1e);
}

s32 PickRandomChannel(u16 mask) {
    s16 bit;
    s16 last;
    u16 count;
    u16 skip;
    s16 channel;

    last = 0;
    count = 0;
    for (bit = 0; bit < 0x10; bit++) {
        if ((mask & (1 << bit)) != 0) {
            last = bit + 1;
            count++;
        }
    }
    if (count <= 1) {
        return last;
    }
    gChannelRandomSeed = gChannelRandomSeed * 0x10dcd + 0x3039;
    skip = count * (gChannelRandomSeed & 0xff) >> 8;
    for (channel = 0; channel < 0x10; channel++) {
        if ((mask & 1) != 0) {
            if (skip == 0) {
                return (s16) (channel + 1);
            }
            skip--;
        }
        mask = mask >> 1;
    }
    return 0;
}

void InitParentParameter(s32 ggid) {
    s32 channel;

    gParentParameter.mBeaconPeriod = WM_GetDispersionBeaconPeriod();
    channel = gDecidedChannel;
    gParentParameter.mGgid = ggid;
    gParentParameter.mChannel = channel;
    gParentParameter.mTgid = GetNextTgid();
}

BOOL TryStartChannelMeasure(void) {
    s32 seed;
    s32 result;
    struct MacAddress macAddress;

    OS_GetMacAddress(&macAddress);
    seed = *HW_VBLANK_COUNT_BUF;
    seed = macAddress.mUnk_00 + seed + macAddress.mUnk_02 + macAddress.mUnk_04;
    gChannelRandomSeed = seed;
    gChannelRandomSeed = gChannelRandomSeed * 0x10dcd + 0x3039;
    gDecidedChannel = 0;
    gLowestBusyRatio = 0x65;
    gWireless->mState = 5;
    result = MeasureNextChannel(1);
    if (result == 0xffff) {
        gWireless->mState = 4;
        WM_Reset((WirelessMessageCallback) WirelessResetCallback);
        return FALSE;
    }
    if (result == 2) {
        return TRUE;
    }
    gWireless->mState = 4;
    WM_Reset((WirelessMessageCallback) WirelessResetCallback);
    return FALSE;
}

void IndicationCallback(struct Unk02017b00 *message) {
    s32 code;

    code = message->mUnk_02;
    if (code == 0) {
        return;
    }
    if (code != 8) {
        return;
    }
    gWireless->mMode = 4;
    gWireless->mState = 4;
}

void MeasureChannelCallback(struct Unk0201790c *message) {
    s32 result;
    s32 channel;
    u32 lowest;
    u32 ratio;
    struct OwnerInfoStart ownerStart;
    struct OwnerNickName nickName;

    if (message->mUnk_02 != 0) {
        gWireless->mState = 4;
        WM_Reset((WirelessMessageCallback) WirelessResetCallback);
        return;
    }
    ratio = message->mUnk_0a;
    lowest = gLowestBusyRatio;
    channel = message->mUnk_08;
    if (lowest > ratio) {
        gLowestBusyRatio = ratio;
        gLowestBusyChannelMask = 1 << channel - 1;
    } else if (lowest == ratio) {
        gLowestBusyChannelMask = gLowestBusyChannelMask | (1 << channel - 1);
    }
    result = MeasureNextChannel((u16) (channel + 1));
    if (result == 0xffff) {
        gWireless->mState = 2;
        gDecidedChannel = PickRandomChannel(gLowestBusyChannelMask);
        switch (gWireless->mMode) {
            case 0xf:
                gWireless->mState = 3;
                OS_GetOwnerInfo((OwnerInfo *) (&ownerStart));
                InitMultiBootParentComm(&nickName, nickName.mNickNameLength & 0xff, ownerStart.mFavoriteColor);
                break;
            case 0xd:
                if (WM_SetIndCallback((void (*)(void *)) IndicationCallback) != 0) {
                    gWireless->mState = 4;
                    WM_Reset((WirelessMessageCallback) WirelessResetCallback);
                    return;
                }
                InitParentParameter(0x218);
                if (WM_SetParentParameter((WirelessMessageCallback) SetParentParameterCallback, &gParentParameter) ==
                    2) {
                    return;
                }
                gWireless->mMode = 1;
                gWireless->mState = 5;
                if (WM_Reset((WirelessMessageCallback) WirelessResetCallback) != 2) {
                    gWireless->mState = 4;
                }
                break;
        }
    } else {
        if (result == 2) {
            return;
        }
        gWireless->mState = 4;
        WM_Reset((WirelessMessageCallback) WirelessResetCallback);
    }
}

void StartMpCallback(struct Unk020177bc *message) {
    switch (message->mUnk_02) {
        case 9:
            break;
        case 0xd:
            break;
        case 0xf:
            break;
        case 0:
            switch (message->mUnk_04) {
                case 0xa:
                    switch (gWireless->mMode) {
                        case 1:
                            gWireless->mState = 5;
                            if (WM_Reset((WirelessMessageCallback) WirelessResetCallback) != 2) {
                                gWireless->mState = 4;
                            }
                            break;
                        case 0xd:
                        case 0xe:
                        case 0xf:
                        case 0x10:
                            gWireless->mMpStarted = TRUE;
                            gWireless->mState = gWireless->mMode;
                            break;
                    }
                    break;
                case 0xb:
                    break;
                case 0xc:
                    break;
            }
            break;
        default:
            gWireless->mState = 5;
            gWireless->mMode = 1;
            if (WM_Reset((WirelessMessageCallback) WirelessResetCallback) != 2) {
                gWireless->mState = 4;
            }
            break;
    }
}

void StoreAidData(u32 aid, s32 data, s32 size) {
    u16 i;
    struct WirelessWork *sizeWork;
    s32 offset;
    struct WirelessWork *joinedWork;
    s32 mode;
    struct WirelessWork *work;
    struct WirelessWork *lostWork;
    u16 *source;

    source = (u16 *) data;
    if (aid > 4) {
        return;
    }
    if (size % 4 != 0) {
        return;
    }
    if (!source) {
        SaveAndDisableInterrupts();
        lostWork = gWireless;
        lostWork->mAidBits = lostWork->mAidBits & ~(1 << aid);
        ClearAidDataSize(aid);
        RestoreSavedInterrupts();
        work = gWireless;
        if (work->mAidBits != 0) {
            return;
        }
        mode = work->mMode;
        if (mode != 0xe && mode != 0x10) {
            return;
        }
        work->mMode = 1;
        gWireless->mState = 5;
        if (WM_Reset((WirelessMessageCallback) WirelessResetCallback) != 2) {
            gWireless->mState = 4;
        }
        return;
    }
    SaveAndDisableInterrupts();
    joinedWork = gWireless;
    joinedWork->mAidBits = joinedWork->mAidBits | (1 << aid);
    if (size == 0) {
        RestoreSavedInterrupts();
        return;
    }
    offset = gAidDataSizes[aid] / 2;
    sizeWork = gWireless;
    for (i = 0; i < (u16) ((u32) size >> 1) && offset < sizeWork->mReceiveBufferSize / 2; i++) {
        gAidDataBuffers[aid].mHalfwords[offset] = *source;
        source++;
        offset++;
    }
    gAidDataSizes[aid] = offset << 1;
    RestoreSavedInterrupts();
}

void PortReceiveCallback(struct Unk020175e4 *message) {
    s32 aid;
    s32 data;
    s32 state;

    aid = message->mUnk_12;
    data = message->mUnk_0c;
    if (message->mUnk_02 != 0) {
        return;
    }
    state = message->mUnk_04;
    switch (state) {
        case 0x15:
            break;
        default:
            return;
        case 7:
            data = 1;
            break;
        case 9:
            data = 0;
            break;
    }
    StoreAidData(aid, data, message->mUnk_10);
}

void StartParentCallback(struct Unk02017434 *message) {
    if (message->mUnk_02 != 0) {
        gWireless->mMode = 1;
        gWireless->mState = 5;
        if (WM_Reset((WirelessMessageCallback) WirelessResetCallback) != 2) {
            gWireless->mState = 4;
        }
        return;
    }
    switch (message->mUnk_08) {
        case 0:
            gWireless->mUnk_08 = 0;
            if (gWireless->mMode != 0xd && gWireless->mMode != 0xf) {
                return;
            }
            if (WM_SetPortCallback(0xc, (void (*)()) PortReceiveCallback, 0) != 0) {
                gWireless->mMode = 1;
                if (WM_Reset((WirelessMessageCallback) WirelessResetCallback) != 2) {
                    gWireless->mState = 4;
                }
                return;
            }
            if (StartMpWithDefaultOptions((WirelessMessageCallback) StartMpCallback, gMpReceiveBuffer,
                                          gWireless->mReceiveBufferSize, (u32) gMpSendBuffer,
                                          gWireless->mSendBufferSize, 1) == 2) {
                return;
            }
            gWireless->mMode = 1;
            if (WM_Reset((WirelessMessageCallback) WirelessResetCallback) != 2) {
                gWireless->mState = 4;
            }
            break;
        case 2:
            break;
        case 7:
            break;
        case 9:
            break;
    }
}

void SetParentParameterCallback(struct Unk02017360 *message) {
    if (message->mUnk_02 != 0) {
        gWireless->mMode = 1;
        gWireless->mState = 5;
        if (WM_Reset((WirelessMessageCallback) WirelessResetCallback) != 2) {
            gWireless->mState = 4;
        }
        return;
    }
    if (gWireless->mMode != 0xd && gWireless->mMode != 0xf) {
        return;
    }
    if (WM_StartParent((WirelessMessageCallback) StartParentCallback) == 2) {
        return;
    }
    gWireless->mMode = 1;
    gWireless->mState = 5;
    if (WM_Reset((WirelessMessageCallback) WirelessResetCallback) != 2) {
        gWireless->mState = 4;
    }
}

BOOL IsOwnGameParent(void) {
    if (gScanBssDesc.mGameInfoLength >= 8 && gScanBssDesc.mGgid == 0x218) {
        return TRUE;
    }
    return FALSE;
}

void AdvanceScanChannel(void) {
    s32 allowed;
    s32 tried;
    s32 channel;
    u16 bit;

    allowed = WM_GetAllowedChannel();
    if (allowed == 0x8000) {
        gScanParam.mChannel = 1;
        return;
    }
    if (allowed == 0) {
        gScanParam.mChannel = 1;
        return;
    }
    tried = 0;
    channel = gScanParam.mChannel;
    do {
        bit = channel % 0x10;
        if ((allowed & (1 << bit)) != 0) {
            gScanParam.mChannel = bit + 1;
            return;
        }
        tried++;
        channel++;
    } while (tried < 0x10);
    gScanParam.mChannel = 1;
}

// Index of the scanned parent with the scan's address, a newly taken entry, or 4 when the list is full.
s32 FindOrAddScannedParent(void) {
    struct ScannedParent *freeEntry;
    u16 j;
    struct ScannedParent *entry;
    u16 i;

    for (i = 0; i < 4; i++) {
        entry = &gScannedParents[i];
        if (CompareBytes(&entry->mBssid, gScanBssDesc.mBssid, 6) == 0) {
            gScannedParentUsed[i] = TRUE;
            CopyBytes(entry, gScanBssDesc.mUserGameInfo, 0x20);
            return i;
        }
    }
    for (j = 0; j < 4; j++) {
        freeEntry = &gScannedParents[j];
        if (freeEntry->mBssid == 0 && freeEntry->mUnk_21 == 0 && freeEntry->mUnk_22 == 0 && freeEntry->mUnk_23 == 0 &&
            freeEntry->mUnk_24 == 0 && freeEntry->mUnk_25 == 0) {
            CopyBytes(&freeEntry->mBssid, gScanBssDesc.mBssid, 6);
            CopyBytes(freeEntry, gScanBssDesc.mUserGameInfo, 0x20);
            gScannedParentUsed[j] = TRUE;
            return j;
        }
    }
    return 4;
}
