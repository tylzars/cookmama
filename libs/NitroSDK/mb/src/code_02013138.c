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

void func_02013138(WirelessMessage *a0) {
    struct Unk020c6138 *b;
    ScanEntry *f;
    s32 e;
    ScanEntry *c;

    b = p_mbi_param;
    switch (a0->mCommand) {
        case 0:
            if (a0->mResultCode != 0) {
                b->mUnk_51c(0x100, a0);
                return;
            }
            b->mUnk_51c(0x15, a0);
            MBi_CheckWmErrcode(
                0x1d, WM_SetLifeTime(func_02013138, mbi_life_table_no, mbi_life_cam, mbi_life_frame, mbi_life_mp));
            return;
        case 0x1d:
            if (a0->mResultCode != 0) {
                b->mUnk_51c(0x100, a0);
                return;
            }
            gScanParams.mScanBuf = b->mUnk_440;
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
            b->mUnk_5e4 = 1;
            b->mUnk_5e8 = 1;
            MBi_CheckWmErrcode(0xa, WM_StartScan((void (*)(void *)) func_02013138, &gScanParams));
            return;
        case 0xa:
            if (a0->mResultCode != 0) {
                b->mUnk_51c(0x100, a0);
                return;
            }
            switch (a0->mReplyState) {
                case 3:
                    return;
                case 5:
                    f = b->mUnk_600;
                    for (e = 0; e < b->mUnk_5e0; e++) {
                        if (a0->mMacAddress[0] == f[e].mMessage.mMacAddress[0] &&
                            a0->mMacAddress[1] == f[e].mMessage.mMacAddress[1] &&
                            a0->mMacAddress[2] == f[e].mMessage.mMacAddress[2] &&
                            a0->mMacAddress[3] == f[e].mMessage.mMacAddress[3] &&
                            a0->mMacAddress[4] == f[e].mMessage.mMacAddress[4] &&
                            a0->mMacAddress[5] == f[e].mMessage.mMacAddress[5]) {
                            f[e].mMessage.mGameInfoLength = a0->mGameInfoLength;
                            f[e].mMessage.mGameInfo = a0->mGameInfo;
                            c = &b->mUnk_600[e];
                            DC_InvalidateRange(c, 0xc0);
                            MI_DmaCopy16(data_020c6130, b->mUnk_440, c, 0xc0);
                            b->mUnk_5ec = e;
                            goto done;
                        }
                    }
                    if (e < 16) {
                        c = &f[e];
                        b->mUnk_5e0 = e + 1;
                        MIi_CpuCopy16(a0, &c->mMessage, 0xb8);
                        c = &b->mUnk_600[e];
                        DC_InvalidateRange(c, 0xc0);
                        MI_DmaCopy16(data_020c6130, b->mUnk_440, c, 0xc0);
                        b->mUnk_5ec = e;
                    }
                done:
                    b->mUnk_51c(4, a0);
                    if (b->mUnk_5e4 == 0) {
                        return;
                    }
                    if (b->mUnk_5e8 != 0) {
                        if (changeScanChannel((WMscanParam *) &gScanParams) == 0) {
                            func_020129bc();
                        }
                    }
                    MBi_CheckWmErrcode(0xa, WM_StartScan((void (*)(void *)) func_02013138, &gScanParams));
                    return;
                case 4:
                    b->mUnk_51c(5, a0);
                    if (b->mUnk_5e4 == 0) {
                        return;
                    }
                    if (b->mUnk_5e8 != 0) {
                        if (changeScanChannel((WMscanParam *) &gScanParams) == 0) {
                            func_020129bc();
                        }
                    }
                    MBi_CheckWmErrcode(0xa, WM_StartScan((void (*)(void *)) func_02013138, &gScanParams));
                    return;
                default:
                    b->mUnk_51c(0x100, a0);
                    return;
            }
        case 0xb:
            if (a0->mResultCode != 0) {
                b->mUnk_51c(0x100, a0);
                return;
            }
            MBi_CheckWmErrcode(0xc, func_0200ed00(func_02013138, b->mUnk_520, NULL, 1, 0));
            return;
        case 0xc:
            if (a0->mResultCode != 0) {
                b->mUnk_5e0 = 0;
                b->mUnk_51c(0xb, a0);
                return;
            }
            switch (a0->mReplyState) {
                case 6:
                    b->mUnk_52a = 0;
                    b->mUnk_528 = 1;
                    return;
                case 7:
                    b->mUnk_5e2 = a0->mOwnAid;
                    b->mUnk_51c(6, a0);
                    b->mUnk_52a = 1;
                    if (func_0200eacc(1, (s32(*)()) func_020139d4, 0) != 0) {
                        return;
                    }
                    MBi_CheckWmErrcode(0xe,
                                       WM_StartMPEx((void (*)(void *)) func_02013138, b->mUnk_504, b->mUnk_51a,
                                                    (u32) b->mUnk_40, b->mUnk_518, b->mUnk_52c == 0, 0, 0, 0, 1, 1));
                    return;
                case 9:
                    b->mUnk_51c(0xa, a0);
                    b->mUnk_52a = 0;
                    b->mUnk_528 = 0;
                    return;
                case 0x1a:
                    return;
                default:
                    b->mUnk_51c(0x100, a0);
                    return;
            }
        case 0xe:
            switch (a0->mState) {
                case 0xa:
                    b->mUnk_528 = 1;
                    if (MBi_IsSendEnabled() == 0) {
                        return;
                    }
                    b->mUnk_51c(0x19, 0);
                    return;
                case 0xc:
                    return;
                case 0xd:
                    return;
                default:
                    b->mUnk_51c(0x100, a0);
                    return;
            }
        case 0xf:
            b->mUnk_50c = 0;
            if (a0->mResultCode == 0) {
                b->mUnk_51c(8, a0);
            } else if (a0->mResultCode == 9) {
                b->mUnk_51c(0x29, a0);
            } else {
                b->mUnk_51c(0x12, a0);
            }
            b->mUnk_51c(0x19, 0);
            return;
        case 1:
            if (a0->mResultCode != 0) {
                b->mUnk_526 = 0;
                b->mUnk_51c(0x100, a0);
                return;
            }
            b->mUnk_52a = 0;
            p_mbi_param->mUnk_528 = 0;
            MBi_CheckWmErrcode(2, WM_End(func_02013138));
            return;
        case 2:
            if (a0->mResultCode != 0) {
                b->mUnk_526 = 0;
                b->mUnk_51c(0x100, a0);
                return;
            }
            b->mUnk_50d = 0;
            mbc->mUnk_1316 = 0;
            b->mUnk_51c(0x11, a0);
            return;
        case 0x15:
            if (MBi_IsSendEnabled() == 0) {
                return;
            }
            b->mUnk_51c(0x19, 0);
            return;
        case 0x80:
            switch (a0->mState) {
                case 0x16:
                    func_02006440();
                    break;
                case 0x17:
                    break;
            }
            return;
        default:
            b->mUnk_51c(0x100, a0);
            return;
    }
}
