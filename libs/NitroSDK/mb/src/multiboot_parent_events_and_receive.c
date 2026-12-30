#include "thread_scheduler.h"
#include "file_path_and_open_close_commands.h"
#include "archive_register_load_and_async_end.h"
#include "card_common_init_and_resource_lock.h"
#include "wireless_parallel_receive_data.h"
#include "child_id_validity_check.h"
#include "multiboot_parent_block_send.h"
#include "multiboot_parent_events_and_receive.h"
#include "multiboot_file_register_and_segment_copy.h"
#include "multiboot_packet_send_and_checksum.h"
#include "multiboot_game_info_add_and_update.h"
#include "multiboot_beacon_and_game_info.h"
#include "multiboot_communication.h"
#include "multiboot_parent_error_report.h"
#include "multiboot_message_headers_and_request_pieces.h"
#include "wireless_scan_end.h"

BOOL MB_CommResponseRequest(s32 child, s32 pairIndex) {
    s32 newValue;
    s32 expectedValue;
    u32 savedInterrupts;

    savedInterrupts = OS_DisableInterrupts();
    switch (pairIndex) {
        case MULTIBOOT_RESPONSE_REFUSE:
            expectedValue = MULTIBOOT_PARENT_CHILD_REQUESTED;
            newValue = MULTIBOOT_CHILD_REQUEST_REFUSE;
            break;
        case MULTIBOOT_RESPONSE_ACCEPT:
            expectedValue = MULTIBOOT_PARENT_CHILD_REQUESTED;
            newValue = MULTIBOOT_CHILD_REQUEST_ACCEPT;
            break;
        case MULTIBOOT_RESPONSE_SEND:
            expectedValue = MULTIBOOT_PARENT_CHILD_WAITING;
            newValue = MULTIBOOT_CHILD_REQUEST_DOWNLOAD;
            break;
        case MULTIBOOT_RESPONSE_BOOT:
            expectedValue = MULTIBOOT_PARENT_DOWNLOAD_DONE;
            newValue = MULTIBOOT_CHILD_REQUEST_BOOT;
            break;
        default:
            OS_RestoreInterrupts(savedInterrupts);
            return FALSE;
    }
    if (mbc != NULL) {
        if (IsChildAidValid(child) != 0) {
            if (expectedValue == mbc->mPCommState[child - 1]) {
                mbc->mReq2child[child - 1] = newValue;
                OS_RestoreInterrupts(savedInterrupts);
                return TRUE;
            }
        }
    }
    OS_RestoreInterrupts(savedInterrupts);
    return FALSE;
}

void MBi_CommChangeParentState(s32 child, s32 value, s32 data) {
    if (IsChildAidValid(child) != 0) {
        mbc->mPCommState[child - 1] = value;
    }
    MBi_CommChangeParentStateCallbackOnly(child, value, data);
}

s32 MBi_CommChangeParentStateCallbackOnly(s32 child, s32 value, s32 data) {
    if (mbc->mParentCallback != NULL) {
        mbc->mParentCallback(child, value, data);
    }
}

void MBi_CommParentCallback(s32 eventCode, WirelessMessage *eventData) {
    s32 i;
    u8 entryIndex;
    s32 aid;
    s32 aidIndex;
    s8 childEntryIndex;
    void (*callback)(s32 eventCode, s32 eventData, s32 data);

    switch (eventCode) {
        case MULTIBOOT_PARENT_EVENT_PARENT_STARTED:
            MBi_CommChangeParentState(0, MULTIBOOT_PARENT_STARTED, (s32) eventData);
            break;
        case MULTIBOOT_PARENT_EVENT_CHILD_CONNECTED:
            if (eventData->mLength != 0 && eventData->mLength < 16) {
                MBi_CommChangeParentState(eventData->mLength, MULTIBOOT_PARENT_CHILD_CONNECTED, (s32) eventData);
            }
            break;
        case MULTIBOOT_PARENT_EVENT_CHILD_DISCONNECTED:
            if (eventData->mLength != 0 && eventData->mLength < 16) {
                mbc->mChildversion[eventData->mLength - 1] = 0;
                MI_CpuFill8(&mbc->mChildggid[eventData->mLength - 1], 0, 4);
                MI_CpuFill8(&mbc->mChildUser[eventData->mLength - 1], 0, 22);
                MBi_ClearParentPieceBuffer(eventData->mLength);
                mbc->mReq2child[eventData->mLength - 1] = 0;
                aid = eventData->mLength;
                aidIndex = aid - 1;
                childEntryIndex = mbc->mChildEntryIndex[aidIndex];
                if (childEntryIndex != -1) {
                    entryIndex = childEntryIndex;
                    ((MB_CommPWork *) ((u8 *) mbc + entryIndex * sizeof(DownloadFileEntry)))
                        ->mFileInfo[0]
                        .mGameinfoChildBmp &= ~(1 << aid);
                    ((MB_CommPWork *) ((u8 *) mbc + entryIndex * sizeof(DownloadFileEntry)))
                        ->mFileInfo[0]
                        .mGameinfoChangedBmp |= 1 << aid;
                    mbc->mChildEntryIndex[aidIndex] = -1;
                    ((MB_CommPWork *) ((u8 *) mbc + entryIndex * sizeof(DownloadFileEntry)))->mFileInfo[0].mPollbmp &=
                        ~(1 << aid);
                }
                if (mbc->mChildEntryBmp & (1 << eventData->mLength)) {
                    mbc->mChildNum--;
                    mbc->mChildEntryBmp &= ~(1 << eventData->mLength);
                }
                if (mbc->mPCommState[eventData->mLength - 1] == MULTIBOOT_PARENT_BOOT_ACKED) {
                    MBi_CommChangeParentState(eventData->mLength, MULTIBOOT_PARENT_CHILD_BOOTED, 0);
                }
                MBi_CommChangeParentState(eventData->mLength, MULTIBOOT_PARENT_CHILD_DISCONNECTED, (s32) eventData);
                mbc->mPCommState[eventData->mLength - 1] = 0;
            }
            break;
        case MULTIBOOT_PARENT_EVENT_MP_DATA_RECEIVED:
            MBi_CommParentRecvData(eventData);
            break;
        case MULTIBOOT_PARENT_EVENT_MP_SEND_READY:
            MBi_CommParentSendData();
            break;
        case MULTIBOOT_PARENT_EVENT_BEACON_INDICATION:
            for (entryIndex = 0; entryIndex < 16; entryIndex++) {
                if (mbc->mFileInfo[entryIndex].mEntryUsed != 0 && mbc->mFileInfo[entryIndex].mGameinfoChangedBmp != 0) {
                    MB_UpdateGameInfoMember((struct GameInfoEntry *) mbc->mFileInfo[entryIndex].mGameInfo,
                                            mbc->mChildUser, mbc->mFileInfo[entryIndex].mGameinfoChildBmp,
                                            mbc->mFileInfo[entryIndex].mGameinfoChangedBmp);
                    mbc->mFileInfo[entryIndex].mGameinfoChangedBmp = 0;
                }
            }
            MB_SendGameInfoBeacon(MBi_GetGgid(), MBi_GetTgid(), MBi_GetAttribute());
            break;
        case MULTIBOOT_PARENT_EVENT_ENDED:
            break;
        case MULTIBOOT_PARENT_EVENT_CALL_ERROR:
            switch (eventData->mResultCode) {
                case WIRELESS_RESULT_REFUSED:
                case WIRELESS_RESULT_SWITCHED_OFF:
                case WIRELESS_RESULT_NOT_SET_UP:
                case WIRELESS_RESULT_BAD_INPUT:
                case WIRELESS_RESULT_PIPE_ERROR:
                case WIRELESS_RESULT_NO_ANSWER:
                    MBi_CommCallParentError(0, MULTIBOOT_ERROR_FATAL);
                    break;
                case WIRELESS_RESULT_SUCCEEDED:
                case WIRELESS_RESULT_OCCUPIED:
                case WIRELESS_RESULT_BAD_PHASE:
                case WIRELESS_RESULT_NO_REMOTE:
                case WIRELESS_RESULT_SEND_BACKLOG:
                case WIRELESS_RESULT_NOT_LISTED:
                case WIRELESS_RESULT_LIST_FULL:
                case WIRELESS_RESULT_EMPTY_STATION_MASK:
                case 14:
                case WIRELESS_RESULT_TRANSMIT_ERROR:
                default:
                    MBi_CommCallParentError(0, MULTIBOOT_ERROR_RECOVERABLE);
                    break;
            }
            break;
        case MULTIBOOT_PARENT_EVENT_REQUEST_FAILED:
            switch (eventData->mCommand) {
                case WIRELESS_REQUEST_ID_POWER_UP_STACK:
                case WIRELESS_REQUEST_ID_CONFIGURE_HOST:
                case WIRELESS_REQUEST_ID_OPEN_HOST:
                case WIRELESS_REQUEST_ID_LEAVE:
                case WIRELESS_REQUEST_ID_BEGIN_EXCHANGE:
                case WIRELESS_REQUEST_ID_QUEUE_EXCHANGE_DATA:
                case WIRELESS_REQUEST_ID_BEGIN_FRAME_MODE:
                case WIRELESS_REQUEST_ID_QUEUE_FRAME_DATA:
                case WIRELESS_REQUEST_ID_BEGIN_KEY_SHARE:
                case WIRELESS_REQUEST_ID_WATCH_BEACONS:
                case WIRELESS_REQUEST_ID_SET_TIMEOUT:
                    MBi_CommCallParentError(0, MULTIBOOT_ERROR_FATAL);
                    break;
                case WIRELESS_REQUEST_ID_RESTART:
                case WIRELESS_REQUEST_ID_CLOSE_STACK:
                case WIRELESS_REQUEST_ID_ACTIVATE:
                case WIRELESS_REQUEST_ID_DEACTIVATE:
                case WIRELESS_REQUEST_ID_RADIO_ON:
                case WIRELESS_REQUEST_ID_RADIO_OFF:
                case WIRELESS_REQUEST_ID_CLOSE_HOST:
                case WIRELESS_REQUEST_ID_BEGIN_SEARCH:
                case WIRELESS_REQUEST_ID_STOP_SEARCH:
                case WIRELESS_REQUEST_ID_ENTER_HOST:
                case WIRELESS_REQUEST_ID_STOP_EXCHANGE:
                case WIRELESS_REQUEST_ID_STOP_FRAME_MODE:
                case WIRELESS_REQUEST_ID_SET_BASIC_CIPHER_KEY:
                case WIRELESS_REQUEST_ID_STOP_KEY_SHARE:
                case 23:
                case WIRELESS_REQUEST_ID_SET_HOST_ADVERT:
                case 26:
                case 27:
                case 28:
                default:
                    MBi_CommCallParentError(0, MULTIBOOT_ERROR_RECOVERABLE);
                    break;
            }
            break;
    }
    if (eventCode == MULTIBOOT_PARENT_EVENT_ENDED) {
        callback = mbc->mParentCallback;
        MIi_CpuClearFast(0, mbc, 32000);
        mbc = NULL;
        if (callback != NULL) {
            callback(0, MULTIBOOT_PARENT_ENDED, 0);
        }
    }
}

void MBi_CommParentRecvDataPerChild(u8 *childData, u32 child) {
    ChildMessageBuffer message;
    s32 childValue;
    s32 arrayIndex;
    u8 *payload;
    u8 value;
    u8 bitCount;
    u8 bitIndex;
    u16 childBmp;
    MBGameRegistry *registry;

    if (child == 0) {
        return;
    }
    if (child > 15) {
        return;
    }
    payload = MBi_SetRecvBufferFromChild(childData + 10, (ChildMessage *) &message, child);
    arrayIndex = child - 1;
    childValue = mbc->mPCommState[arrayIndex];
    value = message.mKind;
    switch (value) {
        case CHILD_MESSAGE_REQUEST:
            if (childValue == MULTIBOOT_PARENT_CHILD_CONNECTED) {
                if (payload == NULL) {
                    return;
                }
                MI_CpuCopy8(payload, &message.mGgid, 29);
                mbc->mChildggid[child - 1] = message.mGgid;
                mbc->mChildversion[child - 1] = message.mVersion;
                MI_CpuCopy8(message.mUserInfo, &mbc->mChildUser[child - 1], 22);
                mbc->mChildUser[child - 1].mChildNo = child;
                MBi_CommChangeParentState(child, MULTIBOOT_PARENT_CHILD_REQUESTED, (s32) message.mUserInfo);
            }
            if (childValue != 10) {
                return;
            }
            value = payload[28];
            bitCount = 0;
            if (value >= 16 || mbc->mFileInfo[value].mEntryUsed == 0 ||
                mbc->mChildggid[arrayIndex] != (registry = (MBGameRegistry *) mbc->mFileInfo[value].mGameReg)->mGgid) {
                mbc->mReq2child[arrayIndex] = MULTIBOOT_CHILD_REQUEST_REFUSE;
            } else {
                childBmp = mbc->mFileInfo[value].mGameinfoChildBmp;
                bitIndex = bitCount;
                do {
                    if ((1 << bitIndex) & childBmp) {
                        bitCount++;
                    }
                    bitIndex++;
                } while (bitIndex < 16);
                if (bitCount >= registry->mMaxPlayerNum) {
                    mbc->mReq2child[arrayIndex] = 0;
                    MBi_CommChangeParentState(child, MULTIBOOT_PARENT_ENTRY_FULL, 0);
                    return;
                }
            }
            switch (mbc->mReq2child[arrayIndex]) {
                case MULTIBOOT_CHILD_REQUEST_ACCEPT: {
                    u32 childBit = 1 << child;
                    if (mbc->mChildEntryBmp & childBit) {
                        return;
                    }
                    mbc->mChildNum++;
                    mbc->mChildEntryBmp |= childBit;
                    mbc->mChildEntryIndex[child - 1] = value;
                    ((MB_CommPWork *) ((u8 *) mbc + value * sizeof(DownloadFileEntry)))
                        ->mFileInfo[0]
                        .mGameinfoChildBmp |= childBit;
                    ((MB_CommPWork *) ((u8 *) mbc + value * sizeof(DownloadFileEntry)))
                        ->mFileInfo[0]
                        .mGameinfoChangedBmp |= childBit;
                    mbc->mReq2child[child - 1] = 0;
                    MBi_CommChangeParentState(child, MULTIBOOT_PARENT_CHILD_ENTERED, 0);
                    break;
                }
                case MULTIBOOT_CHILD_REQUEST_REFUSE:
                    mbc->mReq2child[arrayIndex] = 0;
                    MBi_CommChangeParentState(child, MULTIBOOT_PARENT_CHILD_REFUSED, 0);
                    break;
            }
            break;
        case CHILD_MESSAGE_ACCEPT_ACK:
            if (childValue == MULTIBOOT_PARENT_CHILD_ENTERED) {
                MBi_CommChangeParentState(child, MULTIBOOT_PARENT_CHILD_WAITING, 0);
                return;
            }
            if (childValue != 14) {
                return;
            }
            if (mbc->mReq2child[arrayIndex] != MULTIBOOT_CHILD_REQUEST_DOWNLOAD) {
                return;
            }
            value = mbc->mChildEntryIndex[arrayIndex];
            ((MB_CommPWork *) ((u8 *) mbc + value * sizeof(DownloadFileEntry)))->mFileInfo[0].mPollbmp |= 1 << child;
            ((MB_CommPWork *) ((u8 *) mbc + value * sizeof(DownloadFileEntry)))->mFileInfo[0].mCurrentb = 0;
            mbc->mReq2child[arrayIndex] = 0;
            MBi_CommChangeParentState(child, MULTIBOOT_PARENT_DOWNLOAD_STARTED, 0);
            break;
        case CHILD_MESSAGE_ACK_WITH_DATA:
            if (childValue != 6) {
                return;
            }
            value = mbc->mChildEntryIndex[arrayIndex];
            if (value == 0xff) {
                return;
            }
            ((MB_CommPWork *) ((u8 *) mbc + value * sizeof(DownloadFileEntry)))->mFileInfo[0].mNextb =
                MBi_calc_nextsendblock(
                    ((MB_CommPWork *) ((u8 *) mbc + value * sizeof(DownloadFileEntry)))->mFileInfo[0].mNextb,
                    message.mPieceRequest);
            gNextSendBlockSetMask |= 1 << value;
            break;
        case CHILD_MESSAGE_START_ACK:
            if (childValue == MULTIBOOT_PARENT_DOWNLOAD_STARTED) {
                value = mbc->mChildEntryIndex[arrayIndex];
                if (value == 0xff) {
                    return;
                }
                ((MB_CommPWork *) ((u8 *) mbc + value * sizeof(DownloadFileEntry)))->mFileInfo[0].mPollbmp &=
                    ~(1 << child);
                MBi_CommChangeParentState(child, MULTIBOOT_PARENT_DOWNLOAD_DONE, 0);
                return;
            }
            if (childValue != MULTIBOOT_PARENT_DOWNLOAD_DONE) {
                return;
            }
            if (mbc->mReq2child[arrayIndex] != MULTIBOOT_CHILD_REQUEST_BOOT) {
                return;
            }
            mbc->mReq2child[arrayIndex] = 0;
            MBi_CommChangeParentState(child, MULTIBOOT_PARENT_BOOT_ACKED, 0);
            break;
        case CHILD_MESSAGE_DONE_ACK:
            break;
    }
}

void MBi_CommParentRecvData(void *header) {
    u16 index;
    u16 *childData;
    for (index = 0; index < 16; index++) {
        if (mbc->mFileInfo[index].mEntryUsed != 0) {
            mbc->mFileInfo[index].mNextb = 0;
        }
    }
    gNextSendBlockSetMask = 0;
    for (index = 1; index <= 15; index++) {
        childData = (u16 *) WM_ReadMPData(header, index);
        if (childData != NULL && *childData != 0xffff && *childData != 0) {
            MBi_CommParentRecvDataPerChild((u8 *) childData, index);
        }
    }
}

s32 MBi_CommParentSendMsg(u32 messageKind, u16 childMask) {
    MBCommParentBlockHeader message;
    message.mType = messageKind;
    MBi_MakeParentSendBuffer(&message, (u8 *) mbc);
    return MBi_BlockHeaderEnd(6, childMask, mbc);
}
