#include "code_02013138.h"
#include "code_020066a0.h"
#include "code_0200ca98.h"
#include "code_0200eacc.h"
#include "code_0200ebf8.h"
#include "code_0200ee24.h"
#include "code_0200efa4.h"
#include "code_0200f518.h"
#include "code_02006440.h"
#include "code_02012770.h"
#include "code_020129bc.h"
#include "code_02012ab0.h"
#include "code_020139d4.h"
#include "code_02014398.h"
#include "code_02014400.h"
#include "multiboot_cache_and_task_info.h"
#include "multiboot_communication.h"
#include "wireless_beacon_wep_settings.h"

u16 mbi_life_frame = 0xffff;
u16 mbi_life_cam = 40;
u16 mbi_life_mp = 40;
u16 mbi_life_table_no = 0xffff;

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
            mbc->mUnk_1316 = 0;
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
