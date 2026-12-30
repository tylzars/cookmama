#include "multiboot_parent_events_and_receive.h"
#include "multiboot_file_register_and_segment_copy.h"
#include "multiboot_beacon_and_game_info.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 state);
u32 IsChildAidValid(u32 aid);
void MBi_ClearParentPieceBuffer(s32 child);
s32 MBi_CommParentSendData(void);
s32 MBi_GetGgid(void);
void MI_CpuFill8(void *dstp, u32 data, u32 size);
void MIi_CpuClearFast(u32 data, void *destp, u32 size);
u16 MBi_GetTgid(void);
void MB_UpdateGameInfoMember(GameInfoEntry *entry, const void *records, u32 recordMask, u16 value);
s32 MBi_CommCallParentError(u32 aid, u16 errcode);
u8 MBi_GetAttribute(void);
void MB_SendGameInfoBeacon(s32 ggid, u16 tgid, s32 attr);
void *MBi_SetRecvBufferFromChild(u8 *bytes, ChildMessage *message, s32 child);
extern u32 gNextSendBlockSetMask;
void MI_CpuCopy8(const void *srcp, void *dstp, u32 size);
u32 MBi_calc_nextsendblock(u32 first, u32 second);
WMMpRecvData *WM_ReadMPData(WMMpRecvHeader *header, u32 aid);
s32 MBi_BlockHeaderEnd(s32 size, u16 childMask, void *data);
u8 *MBi_MakeParentSendBuffer(MBCommParentBlockHeader *message, u8 *output);

BOOL MB_CommResponseRequest(s32 child, s32 pairIndex) {
    s32 newValue;
    s32 expectedValue;
    u32 savedInterrupts;

    savedInterrupts = OS_DisableInterrupts();
    switch (pairIndex) {
        case 0:
            expectedValue = 10;
            newValue = 4;
            break;
        case 1:
            expectedValue = 10;
            newValue = 3;
            break;
        case 2:
            expectedValue = 14;
            newValue = 2;
            break;
        case 3:
            expectedValue = 7;
            newValue = 5;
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
        case 21:
            MBi_CommChangeParentState(0, 1, (s32) eventData);
            break;
        case 0:
            if (eventData->mLength != 0 && eventData->mLength < 16) {
                MBi_CommChangeParentState(eventData->mLength, 2, (s32) eventData);
            }
            break;
        case 1:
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
                if (mbc->mPCommState[eventData->mLength - 1] == 8) {
                    MBi_CommChangeParentState(eventData->mLength, 9, 0);
                }
                MBi_CommChangeParentState(eventData->mLength, 3, (s32) eventData);
                mbc->mPCommState[eventData->mLength - 1] = 0;
            }
            break;
        case 3:
            MBi_CommParentRecvData(eventData);
            break;
        case 25:
            MBi_CommParentSendData();
            break;
        case 28:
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
        case 17:
            break;
        case 255:
            switch (eventData->mResultCode) {
                case 1:
                case 4:
                case 5:
                case 6:
                case 8:
                case 9:
                    MBi_CommCallParentError(0, 9);
                    break;
                case 0:
                case 2:
                case 3:
                case 7:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                default:
                    MBi_CommCallParentError(0, 8);
                    break;
            }
            break;
        case 256:
            switch (eventData->mCommand) {
                case 0:
                case 7:
                case 8:
                case 13:
                case 14:
                case 15:
                case 17:
                case 18:
                case 21:
                case 25:
                case 29:
                    MBi_CommCallParentError(0, 9);
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 9:
                case 10:
                case 11:
                case 12:
                case 16:
                case 19:
                case 20:
                case 22:
                case 23:
                case 24:
                case 26:
                case 27:
                case 28:
                default:
                    MBi_CommCallParentError(0, 8);
                    break;
            }
            break;
    }
    if (eventCode == 17) {
        callback = mbc->mParentCallback;
        MIi_CpuClearFast(0, mbc, 32000);
        mbc = NULL;
        if (callback != NULL) {
            callback(0, 12, 0);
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
        case 7:
            if (childValue == 2) {
                if (payload == NULL) {
                    return;
                }
                MI_CpuCopy8(payload, &message.mGgid, 29);
                mbc->mChildggid[child - 1] = message.mGgid;
                mbc->mChildversion[child - 1] = message.mVersion;
                MI_CpuCopy8(message.mUserInfo, &mbc->mChildUser[child - 1], 22);
                mbc->mChildUser[child - 1].mChildNo = child;
                MBi_CommChangeParentState(child, 10, (s32) message.mUserInfo);
            }
            if (childValue != 10) {
                return;
            }
            value = payload[28];
            bitCount = 0;
            if (value >= 16 || mbc->mFileInfo[value].mEntryUsed == 0 ||
                mbc->mChildggid[arrayIndex] != (registry = (MBGameRegistry *) mbc->mFileInfo[value].mGameReg)->mGgid) {
                mbc->mReq2child[arrayIndex] = 4;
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
                    MBi_CommChangeParentState(child, 11, 0);
                    return;
                }
            }
            switch (mbc->mReq2child[arrayIndex]) {
                case 3: {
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
                    MBi_CommChangeParentState(child, 5, 0);
                    break;
                }
                case 4:
                    mbc->mReq2child[arrayIndex] = 0;
                    MBi_CommChangeParentState(child, 4, 0);
                    break;
            }
            break;
        case 8:
            if (childValue == 5) {
                MBi_CommChangeParentState(child, 14, 0);
                return;
            }
            if (childValue != 14) {
                return;
            }
            if (mbc->mReq2child[arrayIndex] != 2) {
                return;
            }
            value = mbc->mChildEntryIndex[arrayIndex];
            ((MB_CommPWork *) ((u8 *) mbc + value * sizeof(DownloadFileEntry)))->mFileInfo[0].mPollbmp |= 1 << child;
            ((MB_CommPWork *) ((u8 *) mbc + value * sizeof(DownloadFileEntry)))->mFileInfo[0].mCurrentb = 0;
            mbc->mReq2child[arrayIndex] = 0;
            MBi_CommChangeParentState(child, 6, 0);
            break;
        case 9:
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
        case 10:
            if (childValue == 6) {
                value = mbc->mChildEntryIndex[arrayIndex];
                if (value == 0xff) {
                    return;
                }
                ((MB_CommPWork *) ((u8 *) mbc + value * sizeof(DownloadFileEntry)))->mFileInfo[0].mPollbmp &=
                    ~(1 << child);
                MBi_CommChangeParentState(child, 7, 0);
                return;
            }
            if (childValue != 7) {
                return;
            }
            if (mbc->mReq2child[arrayIndex] != 5) {
                return;
            }
            mbc->mReq2child[arrayIndex] = 0;
            MBi_CommChangeParentState(child, 8, 0);
            break;
        case 11:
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
