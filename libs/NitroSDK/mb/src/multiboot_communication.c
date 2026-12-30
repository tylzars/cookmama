#include "multiboot_communication.h"
#include "wireless_port_data_send.h"
#include "multiboot_cache_init.h"
#include "wireless_allowed_channels.h"
#include "wireless_library_init_and_messaging.h"
#include "terminate_by_endless_halt.h"
#include "card_request_and_task_thread.h"
#include "wireless_callback_registration.h"
#include "wireless_parent_start_with_options.h"
#include "wireless_power_and_parent_setup.h"
#include "wireless_parallel_start.h"
#include "wireless_beacon_lifetime_and_channel_measure.h"
#include "halfword_copy_clear_and_dma_transfers.h"
#include "card_init_rom_read_and_backup_commands.h"
#include "wireless_connect_and_disconnect.h"
#include "wireless_scan_start.h"
#include "reset_owner_info_and_mac_address.h"
#include "console_type_detection.h"
#include "thread_scheduler.h"
#include "file_path_and_open_close_commands.h"
#include "wireless_next_group_id.h"
#include "frame_heap_head_and_tail_alloc.h"
#include "arm_fifo_messaging.h"
#include "archive_register_load_and_async_end.h"
#include "multiboot_parent_events_and_receive.h"
#include "multiboot_game_info_send_status.h"
#include "multiboot_parent_callback_and_block_info.h"
#include "multiboot_message_headers_and_request_pieces.h"
#include "multiboot_task_queue_and_shutdown.h"
#include "multiboot_task_info_and_state.h"
#include "wireless_scan_end.h"

void MBi_AttachCacheBuffer(MBiCacheList *table, u32 offset, u32 size, u8 *data, u32 value) {
    u32 savedInterrupts;
    MBiCacheInfo *range;
    MBiCacheInfo *rangeEnd;

    savedInterrupts = OS_DisableInterrupts();
    range = table->mList;
    rangeEnd = table->mList + 4;
    for (;; range++) {
        if (range >= rangeEnd) {
            OS_Terminate();
        }
        if (range->mState == 0) {
            range->mSrc = offset;
            range->mLen = size;
            range->mPtr = data;
            range->mState = value;
            break;
        }
    }
    OS_RestoreInterrupts(savedInterrupts);
}

u32 MBi_ReadFromCache(MBiCacheList *table, s32 offset, void *destination, u32 byteCount) {
    u32 found;
    u32 savedInterrupts;
    s32 offsetInRange;
    MBiCacheInfo *range;
    MBiCacheInfo *rangeEnd;

    found = 0;
    savedInterrupts = OS_DisableInterrupts();
    range = table->mList;
    rangeEnd = table->mList + 4;
    for (; range < rangeEnd; range++) {
        if (range->mState >= MULTIBOOT_CACHE_LOADED && (offsetInRange = offset - range->mSrc) >= 0 &&
            offsetInRange + byteCount <= range->mLen) {
            MI_CpuCopy8(range->mPtr + offsetInRange, destination, byteCount);
            table->mLifetime = 0;
            found = 1;
            break;
        }
    }
    OS_RestoreInterrupts(savedInterrupts);
    return found;
}

u32 changeScanChannel(ScanParam *scanParams) {
    u16 allowedMask;
    u16 candidate;
    u16 channelIndex;
    u16 currentChannel;

    allowedMask = WM_GetAllowedChannel();
    if (allowedMask == 0) {
        return FALSE;
    }
    currentChannel = scanParams->mChannel;
    candidate = currentChannel;
    channelIndex = 0;
    do {
        if (allowedMask & (1 << (candidate - 1))) {
            if (currentChannel != candidate) {
                scanParams->mChannel = candidate;
                break;
            }
        }
        channelIndex++;
        candidate = candidate == 16 ? 1 : candidate + 1;
    } while (channelIndex < 16);
    return TRUE;
}

u32 MBi_IsSendEnabled(void) {
    u32 result;
    u32 secondCheck;
    u32 firstCheck;
    MBiParam *work;
    result = 0;
    secondCheck = 0;
    firstCheck = 0;
    work = p_mbi_param;
    if (work->mMPStarted == 1) {
        if (work->mDataQueued == 0) {
            firstCheck = 1;
        }
    }
    if (firstCheck != 0) {
        if (work->mResetting == 0) {
            secondCheck = 1;
        }
    }
    if (secondCheck != 0) {
        if (work->mConnectedAids != 0) {
            result = 1;
        }
    }
    return result;
}

void MBi_OnInitializeDone(void) {
    s32 result;

    result = WM_SetIndCallback((void (*)(void *)) MBi_ParentCallback);
    MBi_CheckWmErrcode(WIRELESS_REQUEST_ID_EVENT_REPORT, result);
    result = WM_SetLifeTime(MBi_ParentCallback, mbi_life_table_no, mbi_life_cam, mbi_life_frame, mbi_life_mp);
    MBi_CheckWmErrcode(WIRELESS_REQUEST_ID_SET_TIMEOUT, result);
}

u32 mbi_power_save_mode = 1;

void MBi_ParentCallback(WirelessMessage *result) {
    u32 nonZeroCount;
    u32 childIndex;
    MB_CommPWork *parentWork;
    u32 flag;

    switch (result->mCommand) {
        case WIRELESS_REQUEST_ID_POWER_UP_STACK:
            if (result->mResultCode != 0) {
                p_mbi_param->mCallback(MULTIBOOT_PARENT_EVENT_REQUEST_FAILED, result);
                return;
            }
            MBi_OnInitializeDone();
            return;
        case WIRELESS_REQUEST_ID_SET_TIMEOUT:
            if (result->mResultCode != 0) {
                p_mbi_param->mCallback(MULTIBOOT_PARENT_EVENT_REQUEST_FAILED, result);
                return;
            }
            MBi_CheckWmErrcode(WIRELESS_REQUEST_ID_CONFIGURE_HOST,
                               WM_SetParentParameter(MBi_ParentCallback, (ParentParameter *) p_mbi_param));
            return;
        case WIRELESS_REQUEST_ID_CONFIGURE_HOST:
            p_mbi_param->mCallback(MULTIBOOT_PARENT_EVENT_PARENT_STARTED, result);
            MBi_CheckWmErrcode(WIRELESS_REQUEST_ID_WATCH_BEACONS, WM_SetBeaconIndication(MBi_ParentCallback, 1));
            return;
        case WIRELESS_REQUEST_ID_WATCH_BEACONS:
            if (result->mResultCode != 0) {
                p_mbi_param->mCallback(MULTIBOOT_PARENT_EVENT_REQUEST_FAILED, result);
                return;
            }
            MBi_CheckWmErrcode(WIRELESS_REQUEST_ID_OPEN_HOST,
                               WMi_StartParentEx(MBi_ParentCallback, mbi_power_save_mode));
            return;
        case WIRELESS_REQUEST_ID_OPEN_HOST:
            if (result->mResultCode != 0) {
                p_mbi_param->mCallback(MULTIBOOT_PARENT_EVENT_REQUEST_FAILED, result);
                return;
            }
            switch (result->mReplyState) {
                case WIRELESS_STATE_SESSION_START:
                    p_mbi_param->mConnectedAids = 0;
                    p_mbi_param->mMPStarted = 0;
                    return;
                case WIRELESS_STATE_LINKED:
                    if (p_mbi_param->mResetting == 1) {
                        return;
                    }
                    p_mbi_param->mConnectedAids |= 1 << result->mLength;
                    p_mbi_param->mCallback(MULTIBOOT_PARENT_EVENT_CHILD_CONNECTED, result);
                    if (p_mbi_param->mMPStarted == 0 && mbc->mStartMpBusy == 0) {
                        mbc->mStartMpBusy = 1;
                        flag = 1;
                        if (p_mbi_param->mContSend != 0) {
                            flag = 0;
                        }
                        MBi_CheckWmErrcode(WIRELESS_REQUEST_ID_BEGIN_EXCHANGE,
                                           WM_StartMPEx(MBi_ParentCallback, p_mbi_param->mReceiveBuffer,
                                                        p_mbi_param->mReceiveBufferSize, p_mbi_param->mSendBuffer,
                                                        p_mbi_param->mSendBufferSize, flag, 0, 0, 0, 1, 1));
                        return;
                    }
                    if (MBi_IsSendEnabled() == 0) {
                        return;
                    }
                    p_mbi_param->mCallback(MULTIBOOT_PARENT_EVENT_MP_SEND_READY, NULL);
                    return;
                case WIRELESS_STATE_UNLINKED:
                    p_mbi_param->mConnectedAids &= ~(1 << result->mLength);
                    p_mbi_param->mCallback(MULTIBOOT_PARENT_EVENT_CHILD_DISCONNECTED, result);
                    return;
                case WIRELESS_STATE_FORWARD_UNLESS_RESETTING:
                    if (p_mbi_param->mResetting == 1) {
                        return;
                    }
                    p_mbi_param->mCallback(MULTIBOOT_PARENT_EVENT_BEACON_INDICATION, result);
                    return;
                case 0x1a:
                    return;
                default:
                    p_mbi_param->mCallback(MULTIBOOT_PARENT_EVENT_REQUEST_FAILED, result);
                    return;
            }
        case WIRELESS_REQUEST_ID_BEGIN_EXCHANGE:
            mbc->mStartMpBusy = 0;
            switch (result->mState) {
                case WIRELESS_STATE_EXCHANGE_BEGUN:
                    p_mbi_param->mMPStarted = 1;
                    p_mbi_param->mCallback(MULTIBOOT_PARENT_EVENT_MP_SEND_READY, NULL);
                    return;
                case WIRELESS_STATE_EXCHANGE_PASS_RECV_BUFFER:
                    p_mbi_param->mCallback(MULTIBOOT_PARENT_EVENT_MP_DATA_RECEIVED, result->mRecvBuf);
                    return;
                default:
                    p_mbi_param->mCallback(MULTIBOOT_PARENT_EVENT_REQUEST_FAILED, result);
                    return;
            }
        case WIRELESS_REQUEST_ID_QUEUE_EXCHANGE_DATA:
            parentWork = mbc;
            if (parentWork->mUseWvrFlag != 0) {
                nonZeroCount = 0;
                for (childIndex = 0; childIndex < 15; childIndex++) {
                    if (parentWork->mPCommState[childIndex] != 0) {
                        nonZeroCount++;
                        if (nonZeroCount >= 2) {
                            break;
                        }
                    }
                }
                if (nonZeroCount == 1) {
                    OS_SpinWait(0x32c8);
                }
            }
            p_mbi_param->mDataQueued = 0;
            if (result->mResultCode == 0) {
                p_mbi_param->mCallback(2, result);
                p_mbi_param->mCallback(MULTIBOOT_PARENT_EVENT_MP_SEND_READY, NULL);
                return;
            }
            if (result->mResultCode == WIRELESS_RESULT_SEND_BACKLOG) {
                p_mbi_param->mCallback(0x2a, result);
                return;
            }
            p_mbi_param->mCallback(0x13, result);
            p_mbi_param->mCallback(MULTIBOOT_PARENT_EVENT_MP_SEND_READY, NULL);
            return;
        case WIRELESS_REQUEST_ID_RESTART:
            if (mbc->mIsStartedEx == 0) {
                if (result->mResultCode != 0) {
                    p_mbi_param->mResetting = 0;
                    p_mbi_param->mCallback(MULTIBOOT_PARENT_EVENT_REQUEST_FAILED, result);
                    return;
                }
                p_mbi_param->mConnectedAids = 0;
                p_mbi_param->mMPStarted = 0;
                MBi_CheckWmErrcode(WIRELESS_REQUEST_ID_CLOSE_STACK, WM_End(MBi_ParentCallback));
                return;
            }
            WM_SetPortCallback(1, NULL, NULL);
            WM_SetIndCallback(NULL);
        case WIRELESS_REQUEST_ID_CLOSE_STACK:
            if (result->mResultCode != 0) {
                p_mbi_param->mResetting = 0;
                p_mbi_param->mCallback(MULTIBOOT_PARENT_EVENT_REQUEST_FAILED, result);
                return;
            }
            p_mbi_param->mMbIsStarted = 0;
            mbc->mIsMbInitialized = 0;
            p_mbi_param->mCallback(MULTIBOOT_PARENT_EVENT_ENDED, result);
            return;
        case WIRELESS_REQUEST_ID_LEAVE:
            if (result->mResultCode != 0) {
                return;
            }
            p_mbi_param->mConnectedAids &= ~result->mAidBitmap;
            return;
        case WIRELESS_REQUEST_ID_EVENT_REPORT:
            switch (result->mState) {
                case WIRELESS_STATE_EVENT_FORWARD_FIRST:
                    p_mbi_param->mCallback(0x1d, result);
                    return;
                case WIRELESS_STATE_EVENT_FORWARD_SECOND:
                    p_mbi_param->mCallback(0x1f, result);
                    return;
                case WIRELESS_STATE_EVENT_FORWARD_THIRD:
                    p_mbi_param->mCallback(0x20, result);
                    return;
                case WIRELESS_STATE_EVENT_FORWARD_FOURTH:
                    p_mbi_param->mCallback(0x21, result);
                    return;
                case WIRELESS_STATE_EVENT_FATAL:
                    OS_Terminate();
                    return;
                case WIRELESS_STATE_EVENT_IGNORED:
                    break;
            }
            break;
        default:
            p_mbi_param->mCallback(MULTIBOOT_PARENT_EVENT_REQUEST_FAILED, result);
            return;
    }
}

void MBi_ChildPortCallback(WirelessMessage *portMessage) {
    if (portMessage->mResultCode != 0) {
        return;
    }
    switch (portMessage->mState) {
        case WIRELESS_STATE_LINKED:
            break;
        case WIRELESS_STATE_UNLINKED:
            break;
        case WIRELESS_STATE_PORT_DATA_ARRIVED:
            p_mbi_param->mCallback(9, portMessage);
            break;
        case WIRELESS_STATE_PORT_CALLBACK_SET:
            break;
        case 26:
            break;
    }
}

u16 mbi_life_mp = 40;
u16 mbi_life_frame = 0xffff;
u16 mbi_life_table_no = 0xffff;
u16 mbi_life_cam = 40;

ScanParam gScanParams;

void MBi_ChildCallback(WirelessMessage *result) {
    MBiParam *work;
    ScanEntry *entries;
    s32 entryIndex;
    ScanEntry *entry;

    work = p_mbi_param;
    switch (result->mCommand) {
        case WIRELESS_REQUEST_ID_POWER_UP_STACK:
            if (result->mResultCode != 0) {
                work->mCallback(0x100, result);
                return;
            }
            work->mCallback(0x15, result);
            MBi_CheckWmErrcode(
                0x1d, WM_SetLifeTime(MBi_ChildCallback, mbi_life_table_no, mbi_life_cam, mbi_life_frame, mbi_life_mp));
            return;
        case WIRELESS_REQUEST_ID_SET_TIMEOUT:
            if (result->mResultCode != 0) {
                work->mCallback(0x100, result);
                return;
            }
            gScanParams.mScanBuf = work->mScanBuffer;
            if (gScanParams.mChannel == 0) {
                gScanParams.mChannel = 1;
            }
            if (gScanParams.mMaxChannelTime == 0) {
                gScanParams.mMaxChannelTime = 0xc8;
            }
            gScanParams.mBssid0 = 0xff;
            gScanParams.mBssid1 = 0xff;
            gScanParams.mBssid2 = 0xff;
            gScanParams.mBssid3 = 0xff;
            gScanParams.mBssid4 = 0xff;
            gScanParams.mBssid5 = 0xff;
            work->mRepeatScan = TRUE;
            work->mScanChannelFlag = TRUE;
            MBi_CheckWmErrcode(WIRELESS_REQUEST_ID_BEGIN_SEARCH, WM_StartScan(MBi_ChildCallback, &gScanParams));
            return;
        case WIRELESS_REQUEST_ID_BEGIN_SEARCH:
            if (result->mResultCode != 0) {
                work->mCallback(0x100, result);
                return;
            }
            switch (result->mReplyState) {
                case WIRELESS_STATE_SEARCH_NO_ACTION:
                    return;
                case WIRELESS_STATE_HOST_SIGHTED:
                    entries = work->mScanEntries;
                    for (entryIndex = 0; entryIndex < work->mScanEntryCount; entryIndex++) {
                        if (result->mMacAddress[0] == entries[entryIndex].mMessage.mMacAddress[0] &&
                            result->mMacAddress[1] == entries[entryIndex].mMessage.mMacAddress[1] &&
                            result->mMacAddress[2] == entries[entryIndex].mMessage.mMacAddress[2] &&
                            result->mMacAddress[3] == entries[entryIndex].mMessage.mMacAddress[3] &&
                            result->mMacAddress[4] == entries[entryIndex].mMessage.mMacAddress[4] &&
                            result->mMacAddress[5] == entries[entryIndex].mMessage.mMacAddress[5]) {
                            entries[entryIndex].mMessage.mGameInfoLength = result->mGameInfoLength;
                            entries[entryIndex].mMessage.mGameInfo = result->mGameInfo;
                            entry = &work->mScanEntries[entryIndex];
                            DC_InvalidateRange(entry, 0xc0);
                            MI_DmaCopy16(gDmaNo, work->mScanBuffer, entry, 0xc0);
                            work->mLastScanEntry = entryIndex;
                            goto done;
                        }
                    }
                    if (entryIndex < 16) {
                        entry = &entries[entryIndex];
                        work->mScanEntryCount = entryIndex + 1;
                        MIi_CpuCopy16(result, &entry->mMessage, 0xb8);
                        entry = &work->mScanEntries[entryIndex];
                        DC_InvalidateRange(entry, 0xc0);
                        MI_DmaCopy16(gDmaNo, work->mScanBuffer, entry, 0xc0);
                        work->mLastScanEntry = entryIndex;
                    }
                done:
                    work->mCallback(4, result);
                    if (work->mRepeatScan == 0) {
                        return;
                    }
                    if (work->mScanChannelFlag != 0) {
                        if (changeScanChannel(&gScanParams) == 0) {
                            MBi_CommEnd();
                        }
                    }
                    MBi_CheckWmErrcode(WIRELESS_REQUEST_ID_BEGIN_SEARCH, WM_StartScan(MBi_ChildCallback, &gScanParams));
                    return;
                case WIRELESS_STATE_SEARCH_EMPTY:
                    work->mCallback(5, result);
                    if (work->mRepeatScan == 0) {
                        return;
                    }
                    if (work->mScanChannelFlag != 0) {
                        if (changeScanChannel(&gScanParams) == 0) {
                            MBi_CommEnd();
                        }
                    }
                    MBi_CheckWmErrcode(WIRELESS_REQUEST_ID_BEGIN_SEARCH, WM_StartScan(MBi_ChildCallback, &gScanParams));
                    return;
                default:
                    work->mCallback(0x100, result);
                    return;
            }
        case WIRELESS_REQUEST_ID_STOP_SEARCH:
            if (result->mResultCode != 0) {
                work->mCallback(0x100, result);
                return;
            }
            MBi_CheckWmErrcode(WIRELESS_REQUEST_ID_ENTER_HOST,
                               WM_StartConnectEx(MBi_ChildCallback, &work->mPInfo->mLength, NULL, 1, 0));
            return;
        case WIRELESS_REQUEST_ID_ENTER_HOST:
            if (result->mResultCode != 0) {
                work->mScanEntryCount = 0;
                work->mCallback(0xb, result);
                return;
            }
            switch (result->mReplyState) {
                case WIRELESS_STATE_CHILD_SESSION_START:
                    work->mConnectedAids = 0;
                    work->mMPStarted = 1;
                    return;
                case WIRELESS_STATE_LINKED:
                    work->mMyAid = result->mOwnAid;
                    work->mCallback(6, result);
                    work->mConnectedAids = 1;
                    if (WM_SetPortCallback(1, MBi_ChildPortCallback, NULL) != 0) {
                        return;
                    }
                    MBi_CheckWmErrcode(WIRELESS_REQUEST_ID_BEGIN_EXCHANGE,
                                       WM_StartMPEx(MBi_ChildCallback, work->mReceiveBuffer, work->mReceiveBufferSize,
                                                    work->mSendBuffer, work->mSendBufferSize, work->mContSend == 0, 0,
                                                    0, 0, 1, 1));
                    return;
                case WIRELESS_STATE_UNLINKED:
                    work->mCallback(0xa, result);
                    work->mConnectedAids = 0;
                    work->mMPStarted = 0;
                    return;
                case 0x1a:
                    return;
                default:
                    work->mCallback(0x100, result);
                    return;
            }
        case WIRELESS_REQUEST_ID_BEGIN_EXCHANGE:
            switch (result->mState) {
                case WIRELESS_STATE_EXCHANGE_BEGUN:
                    work->mMPStarted = 1;
                    if (MBi_IsSendEnabled() == 0) {
                        return;
                    }
                    work->mCallback(0x19, NULL);
                    return;
                case WIRELESS_STATE_EXCHANGE_IGNORED_FIRST:
                    return;
                case WIRELESS_STATE_EXCHANGE_IGNORED_SECOND:
                    return;
                default:
                    work->mCallback(0x100, result);
                    return;
            }
        case WIRELESS_REQUEST_ID_QUEUE_EXCHANGE_DATA:
            work->mDataQueued = 0;
            if (result->mResultCode == 0) {
                work->mCallback(8, result);
            } else if (result->mResultCode == WIRELESS_RESULT_NO_ANSWER) {
                work->mCallback(0x29, result);
            } else {
                work->mCallback(0x12, result);
            }
            work->mCallback(0x19, NULL);
            return;
        case WIRELESS_REQUEST_ID_RESTART:
            if (result->mResultCode != 0) {
                work->mResetting = 0;
                work->mCallback(0x100, result);
                return;
            }
            work->mConnectedAids = 0;
            p_mbi_param->mMPStarted = 0;
            MBi_CheckWmErrcode(WIRELESS_REQUEST_ID_CLOSE_STACK, WM_End(MBi_ChildCallback));
            return;
        case WIRELESS_REQUEST_ID_CLOSE_STACK:
            if (result->mResultCode != 0) {
                work->mResetting = 0;
                work->mCallback(0x100, result);
                return;
            }
            work->mMbIsStarted = 0;
            mbc->mIsMbInitialized = 0;
            work->mCallback(0x11, result);
            return;
        case WIRELESS_REQUEST_ID_BEGIN_KEY_SHARE:
            if (MBi_IsSendEnabled() == 0) {
                return;
            }
            work->mCallback(0x19, NULL);
            return;
        case WIRELESS_REQUEST_ID_EVENT_REPORT:
            switch (result->mState) {
                case WIRELESS_STATE_EVENT_FATAL:
                    OS_Terminate();
                    break;
                case WIRELESS_STATE_EVENT_IGNORED:
                    break;
            }
            return;
        default:
            work->mCallback(0x100, result);
            return;
    }
}

u32 MBi_GetBeaconPeriodDispersion(void) {
    u8 macAddress[6];
    u32 byteSum;
    s32 byteIndex;

    OS_GetMacAddress(macAddress);
    byteIndex = 0;
    byteSum = 0;
    for (; byteIndex < 6; byteIndex++) {
        byteSum += macAddress[byteIndex];
    }
    byteSum = (byteSum + SYSTEM_WORK_PTR->mVblankCount) * 7;
    return byteSum % 20;
}

u16 *gMultiBootGameNameCursor = (u16 *) L"multiboot";

s32 MB_Init(u32 buffer, MBUserInfo *user, u32 ggid, u32 tgid, u32 dmaNo) {
    MBiParam *wirelessWork;
    MB_CommPWork *parentWork;
    u32 savedInterrupts;
    s32 index;
    u16 *gameNameCursor;
    u16 *userNameCursor;

    if (mbc != NULL && mbc->mIsMbInitialized != 0) {
        return 2;
    }
    wirelessWork = (MBiParam *) (buffer + 31 & ~31);
    parentWork = (MB_CommPWork *) ((u32) wirelessWork + 0x1e1f & ~31);
    if (tgid == 0x10000) {
        tgid = WM_GetNextTgid();
    }
    savedInterrupts = OS_DisableInterrupts();
    gDmaNo = dmaNo;
    p_mbi_param = wirelessWork;
    mbc = parentWork;
    MIi_CpuClear32(0, wirelessWork, 0x1e00);
    MIi_CpuClear16(0, parentWork, 0x1340);
    userNameCursor = wirelessWork->mUname;
    for (index = 0; index < user->mNameLength; index++) {
        *(userNameCursor++) = user->mName[index];
    }

    gameNameCursor = wirelessWork->mGname;
    for (index = 0; index < 16; index++) {
        if (*gMultiBootGameNameCursor == 0) {
            break;
        }
        *(gameNameCursor++) = *(gMultiBootGameNameCursor++);
    }

    MI_CpuCopy8(user, &parentWork->mUser, 22);
    if (user->mNameLength < 10) {
        parentWork->mUser.mName[user->mNameLength] = 0;
    }
    wirelessWork->mSendDataSize = 0x100;
    wirelessWork->mReceiveDataSize = 8;
    wirelessWork->mSendBufferSize = 0;
    wirelessWork->mReceiveBufferSize = 0;
    wirelessWork->mContSend = 1;
    wirelessWork->mReceiveBuffer = parentWork->mRecvBuffer;
    wirelessWork->mEntryFlag = FALSE;
    wirelessWork->mMultiBootFlag = FALSE;
    wirelessWork->mCsFlag = TRUE;
    wirelessWork->mKsFlag = FALSE;
    wirelessWork->mGgid = ggid;
    wirelessWork->mTgid = tgid;
    wirelessWork->mBeaconPeriod = MBi_GetBeaconPeriodDispersion() + 200;
    wirelessWork->mMaxChildren = 15;
    wirelessWork->mDataQueued = 0;
    wirelessWork->mMbIsStarted = 0;
    parentWork->mIsMbInitialized = 1;
    parentWork->mStartMpBusy = 0;
    OS_RestoreInterrupts(savedInterrupts);
    return 0;
}

u32 MBi_IsCommSizeValid(u32 sendDataSize, u32 receiveDataSize, u32 maxChildren) {
    if (sendDataSize > 0x1fe || sendDataSize < 0xe4) {
        return 0;
    }
    if (receiveDataSize > 16 || receiveDataSize < 8) {
        return 0;
    }
    return (s32) (0x14a + (sendDataSize + 38) * 4 + maxChildren * (((receiveDataSize + 32) << 2) + 0x70)) < 0x15e0;
}

// Sets the send size and child limit before the parent starts; returns 0 when the start-up already ran or they do not
// fit.
u32 MB_SetParentCommParam(u32 sendDataSize, u32 maxChildren) {
    u32 savedInterrupts;
    savedInterrupts = OS_DisableInterrupts();
    if (p_mbi_param->mMbIsStarted != 0) {
        OS_RestoreInterrupts(savedInterrupts);
        return FALSE;
    }
    if (MBi_IsCommSizeValid(sendDataSize, MULTIBOOT_PARENT_RECEIVE_DATA_SIZE, maxChildren) == 0) {
        OS_RestoreInterrupts(savedInterrupts);
        return FALSE;
    }
    p_mbi_param->mMaxChildren = maxChildren;
    p_mbi_param->mSendDataSize = sendDataSize;
    p_mbi_param->mReceiveDataSize = MULTIBOOT_PARENT_RECEIVE_DATA_SIZE;
    OS_RestoreInterrupts(savedInterrupts);
    return TRUE;
}

u16 gDmaNo;
void *wmBuf;
MB_CommPWork *mbc;

MBiParam *p_mbi_param;

s32 MBi_StartCommon(void) {
    s32 result;

    p_mbi_param->mMPStarted = 0;
    p_mbi_param->mConnectedAids = 0;
    p_mbi_param->mResetting = 0;
    p_mbi_param->mGname[8] = 0;
    MBi_SetMaxScanTime(0xa);
    if (mbc->mIsStartedEx == 0) {
        do {
            result = WM_Initialize(wmBuf, p_mbi_param->mCommandCallback, gDmaNo);
        } while (result == 4);
        if (result != 2) {
            return 8;
        }
        WM_SetIndCallback((void (*)(void *)) p_mbi_param->mCommandCallback);
        p_mbi_param->mMbIsStarted = 1;
        return 0;
    }
    WM_SetIndCallback((void (*)(void *)) p_mbi_param->mCommandCallback);
    p_mbi_param->mMbIsStarted = 1;
    MBi_OnInitializeDone();
    return 0;
}

s32 MBi_StartParentCore(u16 channel) {
    s32 savedInterrupts;
    void (*callback)(s32, s32, s32);
    s32 value;
    s32 childIndex;

    savedInterrupts = OS_DisableInterrupts();
    p_mbi_param->mChannel = channel;
    wmBuf = (void *) (((u32) mbc + 0x7d1f) & ~0x1f);
    callback = mbc->mParentCallback;
    MIi_CpuClear16(0, mbc->mChildUser, 0x69c0);
    MB_CommSetParentStateCallback(callback);
    mbc->mBlockSizeMax = p_mbi_param->mSendDataSize - 6;
    MBi_SetChildMPMaxSize(p_mbi_param->mReceiveDataSize);
    MBi_SetParentPieceBuffer(&mbc->mReqDataBuf);
    for (childIndex = 0; childIndex < 0xf; childIndex++) {
        mbc->mPCommState[childIndex] = 0;
        mbc->mChildEntryIndex[childIndex] = -1;
    }
    mbc->mEntryCount = 0;
    MIi_CpuClear16(0, mbc->mFileInfo, 0x5d40);
    MI_CpuFill8(mbc->mReq2child, 0, sizeof(mbc->mReq2child));
    p_mbi_param->mMode = 1;
    p_mbi_param->mCallback = (void (*)(s32, void *)) MBi_CommParentCallback;
    p_mbi_param->mCommandCallback = MBi_ParentCallback;
    p_mbi_param->mParentMaxSize = p_mbi_param->mSendDataSize;
    p_mbi_param->mSendBufferSize = (p_mbi_param->mParentMaxSize + 0x23) & ~0x1f;
    p_mbi_param->mChildMaxSize = p_mbi_param->mReceiveDataSize;
    p_mbi_param->mReceiveBufferSize = ((p_mbi_param->mChildMaxSize + 0xe) * 0xf + 0x29 & ~0x1f) << 1;
    MB_InitSendGameInfoStatus();
    value = MBi_StartCommon();
    OS_RestoreInterrupts(savedInterrupts);
    mbc->mUseWvrFlag = PXI_IsCallbackReady(0xf, 1);
    return value;
}

s32 MB_StartParentFromIdle(u16 channel) {
    mbc->mIsStartedEx = 1;
    return MBi_StartParentCore(channel);
}

s32 MBi_CallReset(void) {
    s32 result;

    result = WM_Reset(p_mbi_param->mCommandCallback);
    MBi_CheckWmErrcode(WIRELESS_REQUEST_ID_RESTART, result);
    if (result == 2) {
        result = 0;
    }
    return result;
}

void MBi_OnReset(void) {
    MBi_CallReset();
}

u32 MBi_CommEnd(void) {
    s32 result;
    s32 savedInterrupts;
    MBiParam *work;

    result = 1;
    savedInterrupts = OS_DisableInterrupts();
    work = p_mbi_param;
    if (work->mResetting == 0) {
        work->mRepeatScan = 0;
        p_mbi_param->mResetting = result;
        if (MBi_IsTaskAvailable() != 0) {
            MBi_EndTaskThread(MBi_OnReset);
            result = 0;
        } else {
            result = MBi_CallReset();
        }
    }
    OS_RestoreInterrupts(savedInterrupts);
    return result;
}

void MB_EndToIdle(void) {
    u32 savedInterrupts;
    savedInterrupts = ((s64) OS_DisableInterrupts());
    if (mbc->mIsStartedEx == 0) {
        OS_Terminate();
    }
    MBi_CommEnd();
    OS_RestoreInterrupts(savedInterrupts);
}

void MB_DisconnectChild(u32 childIndex) {
    u32 childBit;
    s32 entryIndex;
    s32 slotIndex;
    u16 childBmp;
    u32 pollBmp;
    WM_Disconnect(MBi_ParentCallback, childIndex);
    if (childIndex == 0) {
        return;
    }
    if (childIndex >= 16) {
        return;
    }
    mbc->mChildversion[(s32) (childIndex - 1)] = 0;
    MI_CpuFill8(&mbc->mChildggid[(s32) (childIndex - 1)], 0, 4);
    MI_CpuFill8(&mbc->mChildUser[(s32) (childIndex - 1)], 0, 22);
    MBi_ClearParentPieceBuffer(childIndex);
    mbc->mReq2child[(s32) (childIndex - 1)] = 0;
    entryIndex = mbc->mChildEntryIndex[(s32) (childIndex - 1)];
    if (entryIndex != -1) {
        slotIndex = (u8) entryIndex;
        childBmp = mbc->mFileInfo[slotIndex].mGameinfoChildBmp;
        mbc->mFileInfo[(u8) entryIndex].mGameinfoChildBmp = childBmp & ~(1 << childIndex);
        mbc->mFileInfo[(u8) entryIndex].mGameinfoChangedBmp =
            mbc->mFileInfo[SetMPData_inline(entryIndex)].mGameinfoChangedBmp | 1 << childIndex;
        mbc->mChildEntryIndex[childIndex - 1] = -1;
        pollBmp = mbc->mFileInfo[(u8) entryIndex].mPollbmp;
        mbc->mFileInfo[slotIndex].mPollbmp = pollBmp & ~(1 << childIndex);
    }
    childBit = 1 << childIndex;
    if (mbc->mChildEntryBmp & childBit) {
        mbc->mChildNum--;
        mbc->mChildEntryBmp &= ~childBit;
    }
    mbc->mPCommState[(s32) (childIndex - 1)] = 0;
}

void MBi_SetMaxScanTime(u16 maxChannelTime) {
    gScanParams.mMaxChannelTime = maxChannelTime;
}

s32 MBi_SetMPData(WirelessMessageCallback callback, u32 data, u16 dataSize, u16 unusedValue, u16 childMask) {
    s32 result;

    result = WM_SetMPDataToPortEx((void (*)(void *)) callback, NULL, (void *) data, dataSize, childMask, 1, 3);
    MBi_CheckWmErrcode(WIRELESS_REQUEST_ID_QUEUE_EXCHANGE_DATA, result);
    return result;
}

int MBi_SendMP(void *data, u32 size, u32 childMask) {
    MBiParam *work;
    u32 value;
    s32 result;
    u16 sizeHalfword;
    u16 childMaskHalfword;
    sizeHalfword = size;
    childMaskHalfword = childMask;
    work = p_mbi_param;
    if (work->mMPStarted == 0 || work->mResetting == 1) {
        return 1;
    }
    switch (work->mMode) {
        case MULTIBOOT_MODE_PARENT:
            if (work->mContSend == 0) {
                value = 0x3e8;
            } else {
                value = 0;
            }
            result = MBi_SetMPData(work->mCommandCallback, (u32) data, sizeHalfword, value, childMaskHalfword);
            if (result == 2) {
                p_mbi_param->mDataQueued = 1;
            }
            if (result == 2) {
                result = 0;
            }
            return result;
        case MULTIBOOT_MODE_CHILD:
            result = MBi_SetMPData(MBi_ChildCallback, (u32) data, sizeHalfword, 0, childMaskHalfword);
            if (result == 2) {
                p_mbi_param->mDataQueued = 1;
            }
            if (result == 2) {
                result = 0;
            }
            return result;
        default:
            return 1;
    }
}

s32 MBi_GetGgid(void) {
    return p_mbi_param->mGgid;
}

u16 MBi_GetTgid(void) {
    return p_mbi_param->mTgid;
}

u8 MBi_GetAttribute(void) {
    MBiParam *work;

    work = p_mbi_param;
    return (work->mEntryFlag != 0 ? 1 : 0) | (work->mMultiBootFlag != 0 ? 2 : 0) | (work->mKsFlag != 0 ? 4 : 0) |
           (work->mCsFlag != 0 ? 8 : 0);
}

u32 MBi_IsStarted(void) {
    if (p_mbi_param->mMbIsStarted == 1) {
        return TRUE;
    }
    return FALSE;
}

void MBi_CheckWmErrcode(u16 command, s32 resultCode) {
    u16 report[2];
    if (resultCode != 2 && resultCode != 0) {
        report[0] = command;
        report[1] = resultCode;
        p_mbi_param->mCallback(MULTIBOOT_PARENT_EVENT_CALL_ERROR, report);
    }
}
