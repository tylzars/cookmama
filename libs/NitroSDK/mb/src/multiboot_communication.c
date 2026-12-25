#include "multiboot_communication.h"
#include "code_0200f330.h"
#include "code_02014594.h"
#include "wireless_link_level_and_channels.h"
#include "wireless_library_init_and_messaging.h"
#include "code_02006440.h"
#include "code_0200d82c.h"
#include "code_0200eacc.h"
#include "code_0200ef34.h"
#include "code_0200efa4.h"
#include "code_0200f518.h"
#include "wireless_beacon_wep_settings.h"
#include "code_020066a0.h"
#include "code_0200ca98.h"
#include "code_0200ebf8.h"
#include "code_0200ee24.h"
#include "code_0200622c.h"
#include "console_type_detection.h"
#include "thread_scheduler_2.h"
#include "code_02004b18.h"
#include "code_020084c8.h"
#include "code_0200e5d4.h"
#include "frame_heap_alloc_and_archive_files.h"
#include "code_02007f70.h"
#include "code_02008ea4.h"
#include "code_020100d4.h"
#include "code_02012298.h"
#include "multiboot_parent_callback_and_block_info.h"
#include "multiboot_request_data_pieces.h"
#include "code_020145a8.h"
#include "code_0201478c.h"

void MBi_AttachCacheBuffer(MBiCacheList *table, u32 offset, u32 size, u8 *data, u32 value) {
    u32 f;
    MBiCacheInfo *g;
    MBiCacheInfo *h;

    f = OS_DisableInterrupts();
    g = table->mList;
    h = table->mList + 4;
    for (;; g++) {
        if (g >= h) {
            OS_Terminate();
        }
        if (g->mState == 0) {
            g->mSrc = offset;
            g->mLen = size;
            g->mPtr = data;
            g->mState = value;
            break;
        }
    }
    OS_RestoreInterrupts(f);
}

u32 MBi_ReadFromCache(MBiCacheList *table, s32 offset, void *destination, u32 byteCount) {
    u32 f;
    u32 e;
    s32 g;
    MBiCacheInfo *h;
    MBiCacheInfo *i;

    f = 0;
    e = OS_DisableInterrupts();
    h = table->mList;
    i = table->mList + 4;
    for (; h < i; h++) {
        if (h->mState >= 2 && (g = offset - h->mSrc) >= 0 && g + byteCount <= h->mLen) {
            MI_CpuCopy8(h->mPtr + g, destination, byteCount);
            table->mLifetime = 0;
            f = 1;
            break;
        }
    }
    OS_RestoreInterrupts(e);
    return f;
}

u32 changeScanChannel(ScanParam *scanParams) {
    u16 b;
    u16 e;
    u16 d;
    u16 c;

    b = WM_GetAllowedChannel();
    if (b == 0) {
        return 0;
    }
    c = scanParams->mChannel;
    e = c;
    d = 0;
    do {
        if (b & (1 << (e - 1))) {
            if (c != e) {
                scanParams->mChannel = e;
                break;
            }
        }
        d++;
        e = e == 16 ? 1 : e + 1;
    } while (d < 16);
    return 1;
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
    s32 a;

    a = WM_SetIndCallback((void (*)(void *)) MBi_ParentCallback);
    MBi_CheckWmErrcode(0x80, a);
    a = WM_SetLifeTime(MBi_ParentCallback, mbi_life_table_no, mbi_life_cam, mbi_life_frame, mbi_life_mp);
    MBi_CheckWmErrcode(0x1d, a);
}

u32 data_02084ec8 = 1;

void MBi_ParentCallback(WirelessMessage *a0) {
    u32 b;
    u32 c;
    MB_CommPWork *d;
    u32 e;

    switch (a0->mCommand) {
        case 0:
            if (a0->mResultCode != 0) {
                p_mbi_param->mCallback(0x100, a0);
                return;
            }
            MBi_OnInitializeDone();
            return;
        case 0x1d:
            if (a0->mResultCode != 0) {
                p_mbi_param->mCallback(0x100, a0);
                return;
            }
            MBi_CheckWmErrcode(7, WM_SetParentParameter(MBi_ParentCallback, (ParentParameter *) p_mbi_param));
            return;
        case 7:
            p_mbi_param->mCallback(0x15, a0);
            MBi_CheckWmErrcode(0x19, WM_SetBeaconIndication(MBi_ParentCallback, 1));
            return;
        case 0x19:
            if (a0->mResultCode != 0) {
                p_mbi_param->mCallback(0x100, a0);
                return;
            }
            MBi_CheckWmErrcode(8, WMi_StartParentEx(MBi_ParentCallback, data_02084ec8));
            return;
        case 8:
            if (a0->mResultCode != 0) {
                p_mbi_param->mCallback(0x100, a0);
                return;
            }
            switch (a0->mReplyState) {
                case 0:
                    p_mbi_param->mConnectedAids = 0;
                    p_mbi_param->mMPStarted = 0;
                    return;
                case 7:
                    if (p_mbi_param->mResetting == 1) {
                        return;
                    }
                    p_mbi_param->mConnectedAids |= 1 << a0->mLength;
                    p_mbi_param->mCallback(0, a0);
                    if (p_mbi_param->mMPStarted == 0 && mbc->mStartMpBusy == 0) {
                        mbc->mStartMpBusy = 1;
                        e = 1;
                        if (p_mbi_param->mContSend != 0) {
                            e = 0;
                        }
                        MBi_CheckWmErrcode(0xe,
                                           WM_StartMPEx(MBi_ParentCallback, p_mbi_param->mReceiveBuffer,
                                                        p_mbi_param->mReceiveBufferSize, (u32) p_mbi_param->mSendBuffer,
                                                        p_mbi_param->mSendBufferSize, e, 0, 0, 0, 1, 1));
                        return;
                    }
                    if (MBi_IsSendEnabled() == 0) {
                        return;
                    }
                    p_mbi_param->mCallback(0x19, 0);
                    return;
                case 9:
                    p_mbi_param->mConnectedAids &= ~(1 << a0->mLength);
                    p_mbi_param->mCallback(1, a0);
                    return;
                case 2:
                    if (p_mbi_param->mResetting == 1) {
                        return;
                    }
                    p_mbi_param->mCallback(0x1c, a0);
                    return;
                case 0x1a:
                    return;
                default:
                    p_mbi_param->mCallback(0x100, a0);
                    return;
            }
        case 0xe:
            mbc->mStartMpBusy = 0;
            switch (a0->mState) {
                case 0xa:
                    p_mbi_param->mMPStarted = 1;
                    p_mbi_param->mCallback(0x19, 0);
                    return;
                case 0xb:
                    p_mbi_param->mCallback(3, a0->mRecvBuf);
                    return;
                default:
                    p_mbi_param->mCallback(0x100, a0);
                    return;
            }
        case 0xf:
            d = mbc;
            if (d->mUseWvrFlag != 0) {
                b = 0;
                for (c = 0; c < 15; c++) {
                    if (d->mPCommState[c] != 0) {
                        b++;
                        if (b >= 2) {
                            break;
                        }
                    }
                }
                if (b == 1) {
                    OS_SpinWait(0x32c8);
                }
            }
            p_mbi_param->mDataQueued = 0;
            if (a0->mResultCode == 0) {
                p_mbi_param->mCallback(2, a0);
                p_mbi_param->mCallback(0x19, 0);
                return;
            }
            if (a0->mResultCode == 0xa) {
                p_mbi_param->mCallback(0x2a, a0);
                return;
            }
            p_mbi_param->mCallback(0x13, a0);
            p_mbi_param->mCallback(0x19, 0);
            return;
        case 1:
            if (mbc->mIsStartedEx == 0) {
                if (a0->mResultCode != 0) {
                    p_mbi_param->mResetting = 0;
                    p_mbi_param->mCallback(0x100, a0);
                    return;
                }
                p_mbi_param->mConnectedAids = 0;
                p_mbi_param->mMPStarted = 0;
                MBi_CheckWmErrcode(2, WM_End(MBi_ParentCallback));
                return;
            }
            WM_SetPortCallback(1, NULL, 0);
            WM_SetIndCallback(NULL);
        case 2:
            if (a0->mResultCode != 0) {
                p_mbi_param->mResetting = 0;
                p_mbi_param->mCallback(0x100, a0);
                return;
            }
            p_mbi_param->mMbIsStarted = 0;
            mbc->mIsMbInitialized = 0;
            p_mbi_param->mCallback(0x11, a0);
            return;
        case 0xd:
            if (a0->mResultCode != 0) {
                return;
            }
            p_mbi_param->mConnectedAids &= ~a0->mAidBitmap;
            return;
        case 0x80:
            switch (a0->mState) {
                case 0x10:
                    p_mbi_param->mCallback(0x1d, a0);
                    return;
                case 0x11:
                    p_mbi_param->mCallback(0x1f, a0);
                    return;
                case 0x12:
                    p_mbi_param->mCallback(0x20, a0);
                    return;
                case 0x13:
                    p_mbi_param->mCallback(0x21, a0);
                    return;
                case 0x16:
                    OS_Terminate();
                    return;
                case 0x17:
                    break;
            }
            break;
        default:
            p_mbi_param->mCallback(0x100, a0);
            return;
    }
}

void MBi_ChildPortCallback(struct Unk020139d4 *portMessage) {
    if (portMessage->mUnk_02 != 0) {
        return;
    }
    switch (portMessage->mUnk_04) {
        case 7:
            break;
        case 9:
            break;
        case 21:
            p_mbi_param->mCallback(9, portMessage);
            break;
        case 25:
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
    MBiParam *b;
    ScanEntry *f;
    s32 e;
    ScanEntry *c;

    b = p_mbi_param;
    switch (result->mCommand) {
        case 0:
            if (result->mResultCode != 0) {
                b->mCallback(0x100, result);
                return;
            }
            b->mCallback(0x15, result);
            MBi_CheckWmErrcode(
                0x1d, WM_SetLifeTime(MBi_ChildCallback, mbi_life_table_no, mbi_life_cam, mbi_life_frame, mbi_life_mp));
            return;
        case 0x1d:
            if (result->mResultCode != 0) {
                b->mCallback(0x100, result);
                return;
            }
            gScanParams.mScanBuf = b->mScanBuffer;
            if (gScanParams.mChannel == 0) {
                gScanParams.mChannel = 1;
            }
            if (gScanParams.mMaxChannelTime == 0) {
                gScanParams.mMaxChannelTime = 0xc8;
            }
            gScanParams.mUnk_08 = 0xff;
            gScanParams.mUnk_09 = 0xff;
            gScanParams.mUnk_0a = 0xff;
            gScanParams.mUnk_0b = 0xff;
            gScanParams.mUnk_0c = 0xff;
            gScanParams.mUnk_0d = 0xff;
            b->mRepeatScan = 1;
            b->mScanChannelFlag = 1;
            MBi_CheckWmErrcode(0xa, WM_StartScan(MBi_ChildCallback, &gScanParams));
            return;
        case 0xa:
            if (result->mResultCode != 0) {
                b->mCallback(0x100, result);
                return;
            }
            switch (result->mReplyState) {
                case 3:
                    return;
                case 5:
                    f = b->mScanEntries;
                    for (e = 0; e < b->mScanEntryCount; e++) {
                        if (result->mMacAddress[0] == f[e].mMessage.mMacAddress[0] &&
                            result->mMacAddress[1] == f[e].mMessage.mMacAddress[1] &&
                            result->mMacAddress[2] == f[e].mMessage.mMacAddress[2] &&
                            result->mMacAddress[3] == f[e].mMessage.mMacAddress[3] &&
                            result->mMacAddress[4] == f[e].mMessage.mMacAddress[4] &&
                            result->mMacAddress[5] == f[e].mMessage.mMacAddress[5]) {
                            f[e].mMessage.mGameInfoLength = result->mGameInfoLength;
                            f[e].mMessage.mGameInfo = result->mGameInfo;
                            c = &b->mScanEntries[e];
                            DC_InvalidateRange(c, 0xc0);
                            MI_DmaCopy16(data_020c6130, b->mScanBuffer, c, 0xc0);
                            b->mLastScanEntry = e;
                            goto done;
                        }
                    }
                    if (e < 16) {
                        c = &f[e];
                        b->mScanEntryCount = e + 1;
                        MIi_CpuCopy16(result, &c->mMessage, 0xb8);
                        c = &b->mScanEntries[e];
                        DC_InvalidateRange(c, 0xc0);
                        MI_DmaCopy16(data_020c6130, b->mScanBuffer, c, 0xc0);
                        b->mLastScanEntry = e;
                    }
                done:
                    b->mCallback(4, result);
                    if (b->mRepeatScan == 0) {
                        return;
                    }
                    if (b->mScanChannelFlag != 0) {
                        if (changeScanChannel(&gScanParams) == 0) {
                            MBi_CommEnd();
                        }
                    }
                    MBi_CheckWmErrcode(0xa, WM_StartScan(MBi_ChildCallback, &gScanParams));
                    return;
                case 4:
                    b->mCallback(5, result);
                    if (b->mRepeatScan == 0) {
                        return;
                    }
                    if (b->mScanChannelFlag != 0) {
                        if (changeScanChannel(&gScanParams) == 0) {
                            MBi_CommEnd();
                        }
                    }
                    MBi_CheckWmErrcode(0xa, WM_StartScan(MBi_ChildCallback, &gScanParams));
                    return;
                default:
                    b->mCallback(0x100, result);
                    return;
            }
        case 0xb:
            if (result->mResultCode != 0) {
                b->mCallback(0x100, result);
                return;
            }
            MBi_CheckWmErrcode(0xc, WM_StartConnectEx(MBi_ChildCallback, &b->mPInfo->mUnk_00, NULL, 1, 0));
            return;
        case 0xc:
            if (result->mResultCode != 0) {
                b->mScanEntryCount = 0;
                b->mCallback(0xb, result);
                return;
            }
            switch (result->mReplyState) {
                case 6:
                    b->mConnectedAids = 0;
                    b->mMPStarted = 1;
                    return;
                case 7:
                    b->mMyAid = result->mOwnAid;
                    b->mCallback(6, result);
                    b->mConnectedAids = 1;
                    if (WM_SetPortCallback(1, MBi_ChildPortCallback, 0) != 0) {
                        return;
                    }
                    MBi_CheckWmErrcode(0xe, WM_StartMPEx(MBi_ChildCallback, b->mReceiveBuffer, b->mReceiveBufferSize,
                                                         (u32) b->mSendBuffer, b->mSendBufferSize, b->mContSend == 0, 0,
                                                         0, 0, 1, 1));
                    return;
                case 9:
                    b->mCallback(0xa, result);
                    b->mConnectedAids = 0;
                    b->mMPStarted = 0;
                    return;
                case 0x1a:
                    return;
                default:
                    b->mCallback(0x100, result);
                    return;
            }
        case 0xe:
            switch (result->mState) {
                case 0xa:
                    b->mMPStarted = 1;
                    if (MBi_IsSendEnabled() == 0) {
                        return;
                    }
                    b->mCallback(0x19, 0);
                    return;
                case 0xc:
                    return;
                case 0xd:
                    return;
                default:
                    b->mCallback(0x100, result);
                    return;
            }
        case 0xf:
            b->mDataQueued = 0;
            if (result->mResultCode == 0) {
                b->mCallback(8, result);
            } else if (result->mResultCode == 9) {
                b->mCallback(0x29, result);
            } else {
                b->mCallback(0x12, result);
            }
            b->mCallback(0x19, 0);
            return;
        case 1:
            if (result->mResultCode != 0) {
                b->mResetting = 0;
                b->mCallback(0x100, result);
                return;
            }
            b->mConnectedAids = 0;
            p_mbi_param->mMPStarted = 0;
            MBi_CheckWmErrcode(2, WM_End(MBi_ChildCallback));
            return;
        case 2:
            if (result->mResultCode != 0) {
                b->mResetting = 0;
                b->mCallback(0x100, result);
                return;
            }
            b->mMbIsStarted = 0;
            mbc->mIsMbInitialized = 0;
            b->mCallback(0x11, result);
            return;
        case 0x15:
            if (MBi_IsSendEnabled() == 0) {
                return;
            }
            b->mCallback(0x19, 0);
            return;
        case 0x80:
            switch (result->mState) {
                case 0x16:
                    OS_Terminate();
                    break;
                case 0x17:
                    break;
            }
            return;
        default:
            b->mCallback(0x100, result);
            return;
    }
}

u32 MBi_GetBeaconPeriodDispersion(void) {
    u8 a[6];
    u32 b;
    s32 i;

    OS_GetMacAddress(a);
    i = 0;
    b = 0;
    for (; i < 6; i++) {
        b += a[i];
    }
    b = (b + SYSTEM_WORK_PTR->mVblankCount) * 7;
    return b % 20;
}

u16 *data_02084ec4 = (u16 *) L"multiboot";

s32 MB_Init(u32 buffer, MBUserInfo *user, u32 ggid, u32 tgid, u32 dmaNo) {
    MBiParam *v6;
    MB_CommPWork *v7;
    u32 v8;
    s32 i;
    u16 *v9;
    u16 *v10;

    if (mbc != 0 && mbc->mIsMbInitialized != 0) {
        return 2;
    }
    v6 = (MBiParam *) (buffer + 31 & ~31);
    v7 = (MB_CommPWork *) ((u32) v6 + 0x1e1f & ~31);
    if (tgid == 0x10000) {
        tgid = WM_GetNextTgid();
    }
    v8 = OS_DisableInterrupts();
    data_020c6130 = dmaNo;
    p_mbi_param = v6;
    mbc = v7;
    MIi_CpuClear32(0, v6, 0x1e00);
    MIi_CpuClear16(0, v7, 0x1340);
    v10 = v6->mUname;
    for (i = 0; i < user->mNameLength; i++) {
        *(v10++) = user->mName[i];
    }

    v9 = v6->mGname;
    for (i = 0; i < 16; i++) {
        if (*data_02084ec4 == 0) {
            break;
        }
        *(v9++) = *(data_02084ec4++);
    }

    MI_CpuCopy8(user, &v7->mUser, 22);
    if (user->mNameLength < 10) {
        v7->mUser.mName[user->mNameLength] = 0;
    }
    v6->mSendDataSize = 0x100;
    v6->mReceiveDataSize = 8;
    v6->mSendBufferSize = 0;
    v6->mReceiveBufferSize = 0;
    v6->mContSend = 1;
    v6->mReceiveBuffer = v7->mRecvBuffer;
    v6->mEntryFlag = 0;
    v6->mMultiBootFlag = 0;
    v6->mCsFlag = 1;
    v6->mKsFlag = 0;
    v6->mGgid = ggid;
    v6->mTgid = tgid;
    v6->mBeaconPeriod = MBi_GetBeaconPeriodDispersion() + 200;
    v6->mMaxChildren = 15;
    v6->mDataQueued = 0;
    v6->mMbIsStarted = 0;
    v7->mIsMbInitialized = 1;
    v7->mStartMpBusy = 0;
    OS_RestoreInterrupts(v8);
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
        return 0;
    }
    if (MBi_IsCommSizeValid(sendDataSize, MULTIBOOT_PARENT_RECEIVE_DATA_SIZE, maxChildren) == 0) {
        OS_RestoreInterrupts(savedInterrupts);
        return 0;
    }
    p_mbi_param->mMaxChildren = maxChildren;
    p_mbi_param->mSendDataSize = sendDataSize;
    p_mbi_param->mReceiveDataSize = MULTIBOOT_PARENT_RECEIVE_DATA_SIZE;
    OS_RestoreInterrupts(savedInterrupts);
    return 1;
}

u16 data_020c6130;
void *data_020c6134;
MB_CommPWork *mbc;

MBiParam *p_mbi_param;

s32 MBi_StartCommon(void) {
    s32 v1;

    p_mbi_param->mMPStarted = 0;
    p_mbi_param->mConnectedAids = 0;
    p_mbi_param->mResetting = 0;
    p_mbi_param->mGname[8] = 0;
    MBi_SetMaxScanTime(0xa);
    if (mbc->mIsStartedEx == 0) {
        do {
            v1 = WM_Initialize(data_020c6134, p_mbi_param->mCommandCallback, data_020c6130);
        } while (v1 == 4);
        if (v1 != 2) {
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
    s32 v1;
    void (*v3)(s32, s32, s32);
    s32 v10;
    s32 i;

    v1 = OS_DisableInterrupts();
    p_mbi_param->mChannel = channel;
    data_020c6134 = (void *) (((u32) mbc + 0x7d1f) & ~0x1f);
    v3 = mbc->mParentCallback;
    MIi_CpuClear16(0, mbc->mChildUser, 0x69c0);
    MB_CommSetParentStateCallback(v3);
    mbc->mBlockSizeMax = p_mbi_param->mSendDataSize - 6;
    MBi_SetChildMPMaxSize(p_mbi_param->mReceiveDataSize);
    MBi_SetParentPieceBuffer(&mbc->mReqDataBuf);
    for (i = 0; i < 0xf; i++) {
        mbc->mPCommState[i] = 0;
        mbc->mChildEntryIndex[i] = -1;
    }
    mbc->mEntryCount = 0;
    MIi_CpuClear16(0, mbc->mFileInfo, 0x5d40);
    MI_CpuFill8(mbc->mReq2child, 0, 0x1e);
    p_mbi_param->mMode = 1;
    p_mbi_param->mCallback = (void (*)(s32, void *)) MBi_CommParentCallback;
    p_mbi_param->mCommandCallback = MBi_ParentCallback;
    p_mbi_param->mParentMaxSize = p_mbi_param->mSendDataSize;
    p_mbi_param->mSendBufferSize = (p_mbi_param->mParentMaxSize + 0x23) & ~0x1f;
    p_mbi_param->mChildMaxSize = p_mbi_param->mReceiveDataSize;
    p_mbi_param->mReceiveBufferSize = ((p_mbi_param->mChildMaxSize + 0xe) * 0xf + 0x29 & ~0x1f) << 1;
    MB_InitSendGameInfoStatus();
    v10 = MBi_StartCommon();
    OS_RestoreInterrupts(v1);
    mbc->mUseWvrFlag = PXI_IsCallbackReady(0xf, 1);
    return v10;
}

s32 MB_StartParentFromIdle(u16 channel) {
    mbc->mIsStartedEx = 1;
    return MBi_StartParentCore(channel);
}

s32 MBi_CallReset(void) {
    s32 v1;

    v1 = WM_Reset(p_mbi_param->mCommandCallback);
    MBi_CheckWmErrcode(1, v1);
    if (v1 == 2) {
        v1 = 0;
    }
    return v1;
}

void MBi_OnReset(void) {
    MBi_CallReset();
}

u32 MBi_CommEnd(void) {
    s32 v1;
    s32 v2;
    MBiParam *v3;

    v1 = 1;
    v2 = OS_DisableInterrupts();
    v3 = p_mbi_param;
    if (v3->mResetting == 0) {
        v3->mRepeatScan = 0;
        p_mbi_param->mResetting = v1;
        if (MBi_IsTaskAvailable() != 0) {
            MBi_EndTaskThread(MBi_OnReset);
            v1 = 0;
        } else {
            v1 = MBi_CallReset();
        }
    }
    OS_RestoreInterrupts(v2);
    return v1;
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
    u32 b;
    s32 d;
    s32 c;
    u16 e;
    u32 f;
    WM_Disconnect((WirelessMessageCallback) MBi_ParentCallback, childIndex);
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
    d = mbc->mChildEntryIndex[(s32) (childIndex - 1)];
    if (d != -1) {
        c = (u8) d;
        e = mbc->mFileInfo[c].mGameinfoChildBmp;
        mbc->mFileInfo[(u8) d].mGameinfoChildBmp = e & ~(1 << childIndex);
        mbc->mFileInfo[(u8) d].mGameinfoChangedBmp =
            mbc->mFileInfo[SetMPData_inline(d)].mGameinfoChangedBmp | 1 << childIndex;
        mbc->mChildEntryIndex[childIndex - 1] = -1;
        f = mbc->mFileInfo[(u8) d].mPollbmp;
        mbc->mFileInfo[c].mPollbmp = f & ~(1 << childIndex);
    }
    b = 1 << childIndex;
    if (mbc->mChildEntryBmp & b) {
        mbc->mChildNum--;
        mbc->mChildEntryBmp &= ~b;
    }
    mbc->mPCommState[(s32) (childIndex - 1)] = 0;
}

void MBi_SetMaxScanTime(u16 a) {
    gScanParams.mMaxChannelTime = a;
}

s32 MBi_SetMPData(WirelessMessageCallback callback, u32 data, u16 dataSize, u16 unusedValue, u16 childMask) {
    s32 f;

    f = WM_SetMPDataToPortEx((void (*)(void *)) callback, NULL, (void *) data, dataSize, childMask, 1, 3);
    MBi_CheckWmErrcode(15, f);
    return f;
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
    MBiParam *a;

    a = p_mbi_param;
    return (a->mEntryFlag != 0 ? 1 : 0) | (a->mMultiBootFlag != 0 ? 2 : 0) | (a->mKsFlag != 0 ? 4 : 0) |
           (a->mCsFlag != 0 ? 8 : 0);
}

u32 MBi_IsStarted(void) {
    if (p_mbi_param->mMbIsStarted == 1) {
        return 1;
    }
    return 0;
}

void MBi_CheckWmErrcode(u16 command, s32 resultCode) {
    u16 report[2];
    if (resultCode != 2 && resultCode != 0) {
        report[0] = command;
        report[1] = resultCode;
        p_mbi_param->mCallback(MULTIBOOT_PARENT_EVENT_CALL_ERROR, report);
    }
}
