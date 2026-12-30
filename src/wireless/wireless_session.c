#include "wireless/wireless_session.h"
#include "wireless/multiboot.h"
#include "thread_scheduler.h"
#include "terminate_by_endless_halt.h"
#include "file_path_and_open_close_commands.h"
#include "archive_register_load_and_async_end.h"
#include "wireless_library_init_and_messaging.h"
#include "wireless_callback_registration.h"
#include "dma_busy_and_transfer_wait.h"
#include "wireless/wireless_link_level_and_static_init.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "reset_owner_info_and_mac_address.h"
#include "wireless_beacon_and_scan_periods.h"
#include "wireless_parent_start.h"
#include "wireless_power_and_parent_setup.h"
#include "wireless_parallel_start_with_defaults.h"
#include "registers.h"
#include "wireless_beacon_wep_settings.h"
#include "wireless_link_level_and_channels.h"
#include "wireless_connect_and_disconnect.h"
#include "card_init_rom_read_and_backup_commands.h"
#include "multiboot_communication.h"
#include "wireless_scan_end.h"
#include "wireless_scan_start.h"
#include "system/touch.h"
#include "wireless_next_group_id.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"

u16 gLowestBusyChannelMask;
struct AidDataBuffer gAidDataBuffers[5] __attribute__((aligned(32)));

u8 gMpSendBuffer[512] __attribute__((aligned(32)));
u8 gMpReceiveBuffer[512] __attribute__((aligned(32)));
ParentParameter gParentParameter __attribute__((aligned(32)));
s32 gSavedInterrupts;
u16 gLowestBusyRatio;

void SaveAndDisableInterrupts(void) {
    gSavedInterrupts = OS_DisableInterrupts();
}

void RestoreSavedInterrupts(void) {
    OS_RestoreInterrupts(gSavedInterrupts);
}

void CopyBytes(void *dest, u8 *source, s32 size) {
    MI_CpuCopy8(source, dest, size);
}

s32 CompareBytes(u8 *first, u8 *second, s32 size) {
    u32 secondByte;
    u32 firstByte;

    while (size != 0) {
        secondByte = *second;
        firstByte = *first;
        if (firstByte > secondByte) {
            return 1;
        }
        if (firstByte < secondByte) {
            return -1;
        }
        size = (u16) (size - 1);
        first++;
        second++;
    }
    return 0;
}

void InitWirelessWork(void) {
    u16 i;

    gWireless = &gWirelessStorage;
    MI_CpuFill8(&gWirelessStorage, 0, sizeof(struct WirelessWork));
    MI_CpuFill8(gScannedParents, 0, 4 * sizeof(struct ScannedParent));
    gWireless->mState = WIRELESS_SESSION_NONE;
    gWireless->mUnk_08 = 0;
    gWireless->mChosenParentIndex = WIRELESS_NO_PARENT;
    gWireless->mMpStarted = FALSE;
    gWireless->mSendBufferSize = 0xe0;
    gWireless->mReceiveBufferSize = 0x240;
    for (i = 0; i < 4; i++) {
        gScannedParentUsed[i] = FALSE;
    }
    for (i = 0; i < 5; i++) {
        gAidDataSizes[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        data_020c628c[i] = 0;
        data_020c627c[i] = 0;
    }
    gWireless->mAidBits = 0;
    if (MI_IsDmaBusy(2) != 0) {
        OS_Terminate();
    }
    WM_Init(gWmSystemBuffer, 2);
}

void FinishWireless(void) {
    s32 state;

    if (!gWireless) {
        return;
    }
    WM_SetPortCallback(0xc, NULL, NULL);
    state = gWireless->mState;
    switch (state) {
        case WIRELESS_SESSION_IDLE:
        case WIRELESS_SESSION_ERROR:
            switch (WM_Finish()) {
                case WIRELESS_RESULT_SUCCEEDED:
                    gWireless = NULL;
                    return;
            }
            return;
        default:
            return;
    }
}

u16 gDecidedChannel;
struct ScannedParent gScannedParents[4];

struct WirelessWork *gWireless;
u16 gNextTgid;
struct ScanBssDesc gScanBssDesc __attribute__((aligned(32)));

ScanParam gScanParam __attribute__((aligned(32)));
u8 gWmSystemBuffer[3840] __attribute__((aligned(32)));
struct WirelessWork gWirelessStorage;
u16 data_020c628c[4];
u16 data_020c627c[4];
u32 gChannelRandomSeed;
u16 gAidDataSizes[6];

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
    return (u16) WM_MeasureChannel(MeasureChannelCallback, 3, 0x11, channel, 0x1e);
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
    seed = macAddress.mHalfwords[0] + seed + macAddress.mHalfwords[1] + macAddress.mHalfwords[2];
    gChannelRandomSeed = seed;
    gChannelRandomSeed = gChannelRandomSeed * 0x10dcd + 0x3039;
    gDecidedChannel = 0;
    gLowestBusyRatio = 0x65;
    gWireless->mState = WIRELESS_SESSION_BUSY;
    result = MeasureNextChannel(1);
    if (result == 0xffff) {
        gWireless->mState = WIRELESS_SESSION_ERROR;
        WM_Reset(WirelessResetCallback);
        return FALSE;
    }
    if (result == WIRELESS_RESULT_OCCUPIED) {
        return TRUE;
    }
    gWireless->mState = WIRELESS_SESSION_ERROR;
    WM_Reset(WirelessResetCallback);
    return FALSE;
}

void IndicationCallback(WirelessMessage *message) {
    s32 code;

    code = message->mResultCode;
    if (code == WIRELESS_RESULT_SUCCEEDED) {
        return;
    }
    if (code != WIRELESS_RESULT_PIPE_ERROR) {
        return;
    }
    gWireless->mMode = WIRELESS_MODE_ERROR;
    gWireless->mState = WIRELESS_SESSION_ERROR;
}

void MeasureChannelCallback(WirelessMessage *received) {
    struct MeasureChannelMessage *message = (struct MeasureChannelMessage *) received;
    s32 result;
    s32 channel;
    u32 lowest;
    u32 ratio;
    struct OwnerInfoStart ownerStart;
    struct OwnerNickName nickName;

    if (message->mResultCode != WIRELESS_RESULT_SUCCEEDED) {
        gWireless->mState = WIRELESS_SESSION_ERROR;
        WM_Reset(WirelessResetCallback);
        return;
    }
    ratio = message->mBusyRatio;
    lowest = gLowestBusyRatio;
    channel = message->mChannel;
    if (lowest > ratio) {
        gLowestBusyRatio = ratio;
        gLowestBusyChannelMask = 1 << channel - 1;
    } else if (lowest == ratio) {
        gLowestBusyChannelMask = gLowestBusyChannelMask | (1 << channel - 1);
    }
    result = MeasureNextChannel((u16) (channel + 1));
    if (result == 0xffff) {
        gWireless->mState = WIRELESS_SESSION_CHANNEL_DECIDED;
        gDecidedChannel = PickRandomChannel(gLowestBusyChannelMask);
        switch (gWireless->mMode) {
            case WIRELESS_MODE_DOWNLOAD_PARENT:
                gWireless->mState = WIRELESS_SESSION_MULTIBOOT_INIT;
                OS_GetOwnerInfo((OwnerInfo *) (&ownerStart));
                InitMultiBootParentComm(&nickName, nickName.mNickNameLength & 0xff, ownerStart.mFavoriteColor);
                break;
            case WIRELESS_MODE_MP_PARENT:
                if (WM_SetIndCallback((void (*)(void *)) IndicationCallback) != 0) {
                    gWireless->mState = WIRELESS_SESSION_ERROR;
                    WM_Reset(WirelessResetCallback);
                    return;
                }
                InitParentParameter(WIRELESS_GGID);
                if (WM_SetParentParameter(SetParentParameterCallback, &gParentParameter) == WIRELESS_RESULT_OCCUPIED) {
                    return;
                }
                gWireless->mMode = WIRELESS_MODE_STOP;
                gWireless->mState = WIRELESS_SESSION_BUSY;
                if (WM_Reset(WirelessResetCallback) != WIRELESS_RESULT_OCCUPIED) {
                    gWireless->mState = WIRELESS_SESSION_ERROR;
                }
                break;
        }
    } else {
        if (result == WIRELESS_RESULT_OCCUPIED) {
            return;
        }
        gWireless->mState = WIRELESS_SESSION_ERROR;
        WM_Reset(WirelessResetCallback);
    }
}

void StartMpCallback(WirelessMessage *message) {
    switch (message->mResultCode) {
        case WIRELESS_RESULT_NO_ANSWER:
            break;
        case WIRELESS_RESULT_EMPTY_STATION_MASK:
            break;
        case WIRELESS_RESULT_TRANSMIT_ERROR:
            break;
        case WIRELESS_RESULT_SUCCEEDED:
            switch (message->mState) {
                case WIRELESS_STATE_EXCHANGE_BEGUN:
                    switch (gWireless->mMode) {
                        case WIRELESS_MODE_STOP:
                            gWireless->mState = WIRELESS_SESSION_BUSY;
                            if (WM_Reset(WirelessResetCallback) != WIRELESS_RESULT_OCCUPIED) {
                                gWireless->mState = WIRELESS_SESSION_ERROR;
                            }
                            break;
                        case WIRELESS_MODE_MP_PARENT:
                        case WIRELESS_MODE_SCAN_CHILD:
                        case WIRELESS_MODE_DOWNLOAD_PARENT:
                        case WIRELESS_MODE_CONNECT_CHILD:
                            gWireless->mMpStarted = TRUE;
                            gWireless->mState = gWireless->mMode;
                            break;
                    }
                    break;
                case WIRELESS_STATE_EXCHANGE_PASS_RECV_BUFFER:
                    break;
                case WIRELESS_STATE_EXCHANGE_IGNORED_FIRST:
                    break;
            }
            break;
        default:
            gWireless->mState = WIRELESS_SESSION_BUSY;
            gWireless->mMode = WIRELESS_MODE_STOP;
            if (WM_Reset(WirelessResetCallback) != WIRELESS_RESULT_OCCUPIED) {
                gWireless->mState = WIRELESS_SESSION_ERROR;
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
        if (mode != WIRELESS_MODE_SCAN_CHILD && mode != WIRELESS_MODE_CONNECT_CHILD) {
            return;
        }
        work->mMode = WIRELESS_MODE_STOP;
        gWireless->mState = WIRELESS_SESSION_BUSY;
        if (WM_Reset(WirelessResetCallback) != WIRELESS_RESULT_OCCUPIED) {
            gWireless->mState = WIRELESS_SESSION_ERROR;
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

void PortReceiveCallback(struct PortReceiveMessage *message) {
    s32 aid;
    s32 data;
    s32 state;

    aid = message->mAid;
    data = message->mData;
    if (message->mResultCode != WIRELESS_RESULT_SUCCEEDED) {
        return;
    }
    state = message->mState;
    switch (state) {
        case WIRELESS_STATE_PORT_DATA_ARRIVED:
            break;
        default:
            return;
        case WIRELESS_STATE_LINKED:
            data = 1;
            break;
        case WIRELESS_STATE_UNLINKED:
            data = 0;
            break;
    }
    StoreAidData(aid, data, message->mLength);
}

void StartParentCallback(WirelessMessage *received) {
    struct StartParentMessage *message = (struct StartParentMessage *) received;
    if (message->mResultCode != WIRELESS_RESULT_SUCCEEDED) {
        gWireless->mMode = WIRELESS_MODE_STOP;
        gWireless->mState = WIRELESS_SESSION_BUSY;
        if (WM_Reset(WirelessResetCallback) != WIRELESS_RESULT_OCCUPIED) {
            gWireless->mState = WIRELESS_SESSION_ERROR;
        }
        return;
    }
    switch (message->mReplyState) {
        case WIRELESS_STATE_SESSION_START:
            gWireless->mUnk_08 = 0;
            if (gWireless->mMode != WIRELESS_MODE_MP_PARENT && gWireless->mMode != WIRELESS_MODE_DOWNLOAD_PARENT) {
                return;
            }
            if (WM_SetPortCallback(0xc, (void (*)()) PortReceiveCallback, NULL) != 0) {
                gWireless->mMode = WIRELESS_MODE_STOP;
                if (WM_Reset(WirelessResetCallback) != WIRELESS_RESULT_OCCUPIED) {
                    gWireless->mState = WIRELESS_SESSION_ERROR;
                }
                return;
            }
            if (StartMpWithDefaultOptions(StartMpCallback, gMpReceiveBuffer, gWireless->mReceiveBufferSize,
                                          gMpSendBuffer, gWireless->mSendBufferSize, 1) == WIRELESS_RESULT_OCCUPIED) {
                return;
            }
            gWireless->mMode = WIRELESS_MODE_STOP;
            if (WM_Reset(WirelessResetCallback) != WIRELESS_RESULT_OCCUPIED) {
                gWireless->mState = WIRELESS_SESSION_ERROR;
            }
            break;
        case WIRELESS_STATE_FORWARD_UNLESS_RESETTING:
            break;
        case WIRELESS_STATE_LINKED:
            break;
        case WIRELESS_STATE_UNLINKED:
            break;
    }
}

void SetParentParameterCallback(WirelessMessage *message) {
    if (message->mResultCode != WIRELESS_RESULT_SUCCEEDED) {
        gWireless->mMode = WIRELESS_MODE_STOP;
        gWireless->mState = WIRELESS_SESSION_BUSY;
        if (WM_Reset(WirelessResetCallback) != WIRELESS_RESULT_OCCUPIED) {
            gWireless->mState = WIRELESS_SESSION_ERROR;
        }
        return;
    }
    if (gWireless->mMode != WIRELESS_MODE_MP_PARENT && gWireless->mMode != WIRELESS_MODE_DOWNLOAD_PARENT) {
        return;
    }
    if (WM_StartParent(StartParentCallback) == WIRELESS_RESULT_OCCUPIED) {
        return;
    }
    gWireless->mMode = WIRELESS_MODE_STOP;
    gWireless->mState = WIRELESS_SESSION_BUSY;
    if (WM_Reset(WirelessResetCallback) != WIRELESS_RESULT_OCCUPIED) {
        gWireless->mState = WIRELESS_SESSION_ERROR;
    }
}

BOOL IsOwnGameParent(void) {
    if (gScanBssDesc.mGameInfoLength >= 8 && gScanBssDesc.mGgid == WIRELESS_GGID) {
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
        if (CompareBytes(entry->mBssid, gScanBssDesc.mBssid, 6) == 0) {
            gScannedParentUsed[i] = TRUE;
            CopyBytes(entry, gScanBssDesc.mUserGameInfo, 0x20);
            return i;
        }
    }
    for (j = 0; j < 4; j++) {
        freeEntry = &gScannedParents[j];
        if (freeEntry->mBssid[0] == 0 && freeEntry->mBssid[1] == 0 && freeEntry->mBssid[2] == 0 &&
            freeEntry->mBssid[3] == 0 && freeEntry->mBssid[4] == 0 && freeEntry->mBssid[5] == 0) {
            CopyBytes(freeEntry->mBssid, gScanBssDesc.mBssid, 6);
            CopyBytes(freeEntry, gScanBssDesc.mUserGameInfo, 0x20);
            gScannedParentUsed[j] = TRUE;
            return j;
        }
    }
    return 4;
}

u16 gScannedParentUsed[4];

void StartScanCallback(WirelessMessage *received) {
    struct StartScanMessage *message = (struct StartScanMessage *) received;
    s32 slot;

    if (message->mResultCode != WIRELESS_RESULT_SUCCEEDED) {
        gWireless->mMode = WIRELESS_MODE_STOP;
        gWireless->mState = WIRELESS_SESSION_BUSY;
        if (WM_Reset(WirelessResetCallback) != WIRELESS_RESULT_OCCUPIED) {
            gWireless->mState = WIRELESS_SESSION_ERROR;
        }
        return;
    }
    if (gWireless->mMode != WIRELESS_MODE_SCAN_CHILD) {
        return;
    }
    switch (message->mReplyState) {
        case WIRELESS_STATE_HOST_SIGHTED:
            DC_InvalidateRange(&gScanBssDesc, 0xc0);
            if (IsOwnGameParent() != FALSE) {
                slot = FindOrAddScannedParent();
                if (gWireless->mChosenParentIndex == slot) {
                    gWireless->mChosenParentIndex = WIRELESS_NO_PARENT;
                    if (WM_EndScan(EndScanCallback) == WIRELESS_RESULT_OCCUPIED) {
                        return;
                    }
                    gWireless->mMode = WIRELESS_MODE_STOP;
                    if (WM_Reset(WirelessResetCallback) != WIRELESS_RESULT_OCCUPIED) {
                        gWireless->mState = WIRELESS_SESSION_ERROR;
                    }
                    return;
                }
            }
        case WIRELESS_STATE_SEARCH_EMPTY:
            AdvanceScanChannel();
            if (WM_StartScan(StartScanCallback, (ScanParam *) (&gScanParam)) == WIRELESS_RESULT_OCCUPIED) {
                return;
            }
            gWireless->mMode = WIRELESS_MODE_STOP;
            gWireless->mState = WIRELESS_SESSION_BUSY;
            if (WM_Reset(WirelessResetCallback) != WIRELESS_RESULT_OCCUPIED) {
                gWireless->mState = WIRELESS_SESSION_ERROR;
            }
            break;
        default:
            gWireless->mState = WIRELESS_SESSION_BUSY;
            gWireless->mMode = WIRELESS_MODE_STOP;
            if (WM_Reset(WirelessResetCallback) != WIRELESS_RESULT_OCCUPIED) {
                gWireless->mState = WIRELESS_SESSION_ERROR;
            }
            break;
    }
}

void EnableCallback(WirelessMessage *message) {
    s32 modeOffset;

    if (message->mResultCode != WIRELESS_RESULT_SUCCEEDED) {
        gWireless->mState = WIRELESS_SESSION_ERROR;
        return;
    }
    modeOffset = gWireless->mMode - WIRELESS_MODE_MP_PARENT;
    switch (modeOffset) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (WM_PowerOn(PowerOnCallback) != WIRELESS_RESULT_OCCUPIED) {
                gWireless->mState = WIRELESS_SESSION_ERROR;
            }
            break;
    }
}

void DisableCallback(WirelessMessage *message) {
    if (message->mResultCode != WIRELESS_RESULT_SUCCEEDED) {
        gWireless->mState = WIRELESS_SESSION_ERROR;
        return;
    }
    gWireless->mState = WIRELESS_SESSION_IDLE;
    FinishWireless();
}

void InitScanParam(void) {
    gScanParam.mScanBuf = (u8 *) &gScanBssDesc;
    gScanParam.mChannel = 1;
    gScanParam.mMaxChannelTime = WM_GetDispersionScanPeriod();
    gScanParam.mBssid0 = 0xff;
    gScanParam.mBssid1 = 0xff;
    gScanParam.mBssid2 = 0xff;
    gScanParam.mBssid3 = 0xff;
    gScanParam.mBssid4 = 0xff;
    gScanParam.mBssid5 = 0xff;
}

void PowerOnCallback(WirelessMessage *message) {
    if (message->mResultCode != WIRELESS_RESULT_SUCCEEDED) {
        gWireless->mState = WIRELESS_SESSION_ERROR;
        return;
    }
    switch (gWireless->mMode) {
        case WIRELESS_MODE_MP_PARENT:
        case WIRELESS_MODE_DOWNLOAD_PARENT:
            TryStartChannelMeasure();
            break;
        case WIRELESS_MODE_SCAN_CHILD:
            if (WM_SetIndCallback((void (*)(void *)) IndicationCallback) != 0) {
                gWireless->mState = WIRELESS_SESSION_ERROR;
                return;
            }
            InitScanParam();
            if (WM_StartScan(StartScanCallback, (ScanParam *) (&gScanParam)) == WIRELESS_RESULT_OCCUPIED) {
                gWireless->mState = WIRELESS_SESSION_SCANNING;
                return;
            }
            gWireless->mMode = WIRELESS_MODE_STOP;
            gWireless->mState = WIRELESS_SESSION_BUSY;
            if (WM_Reset(WirelessResetCallback) != WIRELESS_RESULT_OCCUPIED) {
                gWireless->mState = WIRELESS_SESSION_ERROR;
            }
            break;
        case WIRELESS_MODE_CONNECT_CHILD:
            if (WM_SetIndCallback((void (*)(void *)) IndicationCallback) != 0) {
                gWireless->mState = WIRELESS_SESSION_ERROR;
                return;
            }
            if (WM_StartConnectEx(StartConnectCallback, (u16 *) (&gScanBssDesc), NULL, 1, 0) ==
                WIRELESS_RESULT_OCCUPIED) {
                return;
            }
            gWireless->mMode = WIRELESS_MODE_STOP;
            gWireless->mState = WIRELESS_SESSION_BUSY;
            if (WM_Reset(WirelessResetCallback) != WIRELESS_RESULT_OCCUPIED) {
                gWireless->mState = WIRELESS_SESSION_ERROR;
            }
            break;
    }
}

void PowerOffCallback(WirelessMessage *message) {
    if (message->mResultCode != WIRELESS_RESULT_SUCCEEDED) {
        gWireless->mState = WIRELESS_SESSION_ERROR;
        return;
    }
    if (WM_Disable(DisableCallback) != WIRELESS_RESULT_OCCUPIED) {
        gWireless->mState = WIRELESS_SESSION_ERROR;
    }
}

void WirelessResetCallback(WirelessMessage *message) {
    if (message->mResultCode != WIRELESS_RESULT_SUCCEEDED) {
        gWireless->mState = WIRELESS_SESSION_ERROR;
        return;
    }
    gWireless->mUnk_08 = 0;
    if (WM_PowerOff(PowerOffCallback) != WIRELESS_RESULT_OCCUPIED) {
        gWireless->mState = WIRELESS_SESSION_ERROR;
    }
}

void ClearScannedParents(void) {
    s32 index;
    struct ScannedParent *parent;

    parent = gScannedParents;
    index = 0;
    do {
        if (gScannedParentUsed[index] != FALSE) {
            MI_CpuFill8(parent, 0, sizeof(struct ScannedParent));
            gScannedParentUsed[index] = FALSE;
        }
        index++;
        parent++;
    } while (index < 4);
}

void StartConnectCallback(WirelessMessage *received) {
    struct StartConnectMessage *message = (struct StartConnectMessage *) received;
    struct WirelessWork *work;
    s32 state;

    if (message->mResultCode != WIRELESS_RESULT_SUCCEEDED) {
        gWireless->mMode = WIRELESS_MODE_STOP;
        gWireless->mState = WIRELESS_SESSION_BUSY;
        if (WM_Reset(WirelessResetCallback) != WIRELESS_RESULT_OCCUPIED) {
            gWireless->mState = WIRELESS_SESSION_ERROR;
        }
        return;
    }
    work = gWireless;
    if (work->mMode != WIRELESS_MODE_SCAN_CHILD && work->mMode != WIRELESS_MODE_CONNECT_CHILD) {
        return;
    }
    switch (message->mReplyState) {
        case WIRELESS_STATE_LINKED:
            work->mUnk_08 = message->mOwnAid;
            state = gWireless->mState;
            if (state == WIRELESS_MODE_SCAN_CHILD) {
                return;
            }
            if (state == WIRELESS_MODE_CONNECT_CHILD) {
                return;
            }
            if (WM_SetPortCallback(0xc, (void (*)()) PortReceiveCallback, NULL) != 0) {
                gWireless->mMode = WIRELESS_MODE_STOP;
                gWireless->mState = WIRELESS_SESSION_BUSY;
                if (WM_Reset(WirelessResetCallback) != WIRELESS_RESULT_OCCUPIED) {
                    gWireless->mState = WIRELESS_SESSION_ERROR;
                }
                return;
            }
            if (StartMpWithDefaultOptions(StartMpCallback, gMpReceiveBuffer, gWireless->mReceiveBufferSize,
                                          gMpSendBuffer, gWireless->mSendBufferSize, 1) == WIRELESS_RESULT_OCCUPIED) {
                ClearScannedParents();
                return;
            }
            gWireless->mMode = WIRELESS_MODE_STOP;
            gWireless->mState = WIRELESS_SESSION_BUSY;
            if (WM_Reset(WirelessResetCallback) != WIRELESS_RESULT_OCCUPIED) {
                gWireless->mState = WIRELESS_SESSION_ERROR;
            }
            break;
        case WIRELESS_STATE_UNLINKED:
            work->mMode = WIRELESS_MODE_STOP;
            if (gWireless->mState == WIRELESS_SESSION_BUSY) {
                return;
            }
            gWireless->mState = WIRELESS_SESSION_BUSY;
            if (WM_Reset(WirelessResetCallback) != WIRELESS_RESULT_OCCUPIED) {
                gWireless->mState = WIRELESS_SESSION_ERROR;
            }
            break;
        case WIRELESS_STATE_CHILD_SESSION_START:
        case 8:
            break;
        default:
            gWireless->mState = WIRELESS_SESSION_BUSY;
            gWireless->mMode = WIRELESS_MODE_STOP;
            if (WM_Reset(WirelessResetCallback) != WIRELESS_RESULT_OCCUPIED) {
                gWireless->mState = WIRELESS_SESSION_ERROR;
            }
            break;
    }
}

void EndScanCallback(WirelessMessage *message) {
    if (message->mResultCode != WIRELESS_RESULT_SUCCEEDED) {
        gWireless->mMode = WIRELESS_MODE_STOP;
        gWireless->mState = WIRELESS_SESSION_BUSY;
        if (WM_Reset(WirelessResetCallback) != WIRELESS_RESULT_OCCUPIED) {
            gWireless->mState = WIRELESS_SESSION_ERROR;
        }
        return;
    }
    if (gWireless->mMode != WIRELESS_MODE_SCAN_CHILD) {
        return;
    }
    if (WM_StartConnectEx(StartConnectCallback, (u16 *) (&gScanBssDesc), NULL, 1, 0) == WIRELESS_RESULT_OCCUPIED) {
        return;
    }
    gWireless->mMode = WIRELESS_MODE_STOP;
    gWireless->mState = WIRELESS_SESSION_BUSY;
    if (WM_Reset(WirelessResetCallback) != WIRELESS_RESULT_OCCUPIED) {
        gWireless->mState = WIRELESS_SESSION_ERROR;
    }
}

s32 GetNextTgid(void) {
    s32 vcount;
    struct RandomState *random;
    u16 limit;
    u16 seed;

    if (gNextTgid == 0) {
        vcount = *HW_VBLANK_COUNT_BUF;
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        limit = vcount;
        if (limit == 0) {
            seed = random->mValue >> 0x10;
        } else {
            seed = (u32) ((random->mValue >> 0x10) * limit) >> 0x10;
        }
        gNextTgid = seed;
    }
    gNextTgid = gNextTgid + 1;
    return gNextTgid;
}

s32 StartWireless(s32 mode, s32 state) {
    InitWirelessWork();
    gWireless->mState = state;
    gWireless->mMode = mode;
    if (WM_Enable(EnableCallback) != WIRELESS_RESULT_OCCUPIED) {
        gWireless->mState = WIRELESS_SESSION_ERROR;
        return 1;
    }
    return 0;
}

s32 SetWirelessState(s32 state) {
    struct WirelessWork *work;

    work = gWireless;
    if (work) {
        work->mState = state;
    }
    return state;
}

s32 StartMultiBootParent(u8 *registry) {
    s32 failed;

    if (MB_StartParentFromIdle(gDecidedChannel) != 0) {
        gWireless->mState = WIRELESS_SESSION_ERROR;
        return -1;
    }
    failed = RegisterMultiBootFile(registry) == FALSE;
    return -failed;
}

void StopWireless(void) {
    struct WirelessWork *work;

    work = gWireless;
    if (!work) {
        return;
    }
    work->mState = WIRELESS_SESSION_BUSY;
    gWireless->mMode = WIRELESS_MODE_STOP;
    if (WM_Reset(WirelessResetCallback) != WIRELESS_RESULT_OCCUPIED) {
        gWireless->mState = WIRELESS_SESSION_ERROR;
    }
}
