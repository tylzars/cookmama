#include "code_02013aac.h"
#include "code_02006440.h"
#include "code_0200d82c.h"
#include "code_0200eacc.h"
#include "code_0200ef34.h"
#include "code_0200efa4.h"
#include "code_0200f518.h"
#include "code_020129bc.h"
#include "code_02012ab0.h"
#include "code_02014398.h"
#include "multiboot_cache_and_task_info.h"
#include "multiboot_communication.h"
#include "wireless_beacon_wep_settings.h"

u32 data_02084ec8 = 1;

void MBi_ParentCallback(WirelessMessage *a0) {
    u32 b;
    u32 c;
    struct Unk020c613cB *d;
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
                    if (p_mbi_param->mMPStarted == 0 && mbc->mUnk_131c == 0) {
                        mbc->mUnk_131c = 1;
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
            mbc->mUnk_131c = 0;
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
            if (d->mUnk_74c8 != 0) {
                b = 0;
                for (c = 0; c < 15; c++) {
                    if (d->mUnk_14e8[c] != 0) {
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
            if (mbc->mUnk_1320 == 0) {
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
            mbc->mUnk_1316 = 0;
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
