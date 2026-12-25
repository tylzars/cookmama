#include "code_0200dc68.h"
#include "code_02006440.h"
#include "code_020066a0.h"
#include "code_020084c8.h"
#include "code_02008ea4.h"
#include "code_0200ca98.h"
#include "code_0200d360.h"
#include "code_0200dbe4.h"
#include "code_0200e04c.h"
#include "code_0200e320.h"
#include "wireless_library_init_and_messaging.h"

struct Unk0200dc68Z data_020c55b8;

void WmReceiveFifo(u32 tag, WirelessMessage *message, s32 err) {
    u32 l;
    WMArm9Buf *p = wm9buf;
    u32 i;
    u32 j;
    u32 m;
    u32 k;
    u16 d;
    void (*e)();
    u8 *g;
    u8 *f;
    u32 h;
    struct Unk0200dc68Z *n;

    if (err != 0) {
        return;
    }
    DC_InvalidateRange(p->mMessageArea, 0x100);
    if (p->mScanOnlyFlag == 0) {
        DC_InvalidateRange(p->mStatusArea, 0x800);
    }
    if (message != p->mMessageArea) {
        DC_InvalidateRange(message, 0x100);
    }
    d = message->mCommand;
    if (d >= 0x2c) {
        if (d == 0x80) {
            if (message->mResultCode == 0x13) {
                OS_Terminate();
            }
            e = p->mIndicationCallback;
            if (e != 0) {
                e(message);
            }
        } else if (d == 0x82) {
            if (p->mPortCallbacks[message->mPort] != 0) {
                message->mArg = p->mPortCallbackArgs[message->mPort];
                message->mUnk_22 = p->mUnk_14c;
                DC_InvalidateRange(message->mRecvBuf, p->mStatusArea->mUnk_72);
                p->mPortCallbacks[message->mPort](message);
            }
        } else if (d == 0x81) {
            message->mCommand = 0xf;
            if (message->mArg != 0) {
                ((void (*)(void *)) message->mArg)(message);
            }
        }
    } else {
        if (d == 14) {
            if ((u16) (message->mState + 0xfff5) <= 1) {
                if (message->mResultCode == 0) {
                    DC_InvalidateRange(message->mRecvBuf, p->mStatusArea->mUnk_72);
                }
            }
        }
        d = message->mCommand;
        if (d == 2 && message->mResultCode == 0) {
            e = p->mCommandCallbacks[d];
            WM_Finish();
            if (e == 0) {
                return;
            }
            e(message);
            return;
        }
        e = p->mCommandCallbacks[d];
        if (e != 0) {
            e(message);
            if (wmInitialized == 0) {
                return;
            }
        }
        d = message->mCommand;
        if (d == 8 || d == 12) {
            if (d == 8) {
                g = message->mMacAddress;
                f = message->mPeerBytes;
                i = message->mReplyState;
                j = message->mLength;
                k = message->mAid;
                h = message->mUnk_2c;
                l = message->mUnk_2e;
                m = 0;
            } else if (d == 12) {
                h = message->mUnk_16;
                j = 0;
                i = message->mReplyState;
                m = message->mBusyRatio;
                k = message->mUnk_0c;
                l = message->mUnk_18;
                f = 0;
                g = (u8 *) &message->mLength;
            }
            if (i == 7 || i == 9 || i == 0x1a) {
                if (i == 7) {
                    p->mUnk_14c |= 1 << j;
                } else {
                    p->mUnk_14c &= ~(1 << j);
                }
                p->mUnk_150 = m;
                MI_CpuFill8(&data_020c55b8, 0, 0x44);
                data_020c55b8.mUnk_00 = 0x82;
                data_020c55b8.mUnk_04 = i;
                data_020c55b8.mUnk_12 = j;
                data_020c55b8.mUnk_20 = m;
                data_020c55b8.mUnk_02 = 0;
                data_020c55b8.mUnk_08 = 0;
                data_020c55b8.mUnk_0c = 0;
                data_020c55b8.mUnk_10 = 0;
                data_020c55b8.mUnk_22 = p->mUnk_14c;
                data_020c55b8.mUnk_1a = 0xffff;
                data_020c55b8.mUnk_3c = k;
                MI_CpuCopy8(g, data_020c55b8.mUnk_14, 6);
                if (f != 0) {
                    MIi_CpuCopy16(f, data_020c55b8.mUnk_24, 24);
                } else {
                    MIi_CpuClear16(0, data_020c55b8.mUnk_24, 24);
                }
                data_020c55b8.mUnk_40 = m == 0 ? h : l;
                data_020c55b8.mUnk_42 = m == 0 ? l : h;
                n = &data_020c55b8;
                for (d = 0; d < 16; d++) {
                    n->mUnk_06 = d;
                    if (p->mPortCallbacks[d] != 0) {
                        n->mUnk_1c = p->mPortCallbackArgs[d];
                        p->mPortCallbacks[d](&data_020c55b8);
                    }
                }
            }
        }
    }
    DC_InvalidateRange(p->mMessageArea, 0x100);
    WmClearFifoRecvFlag();
    if (message == p->mMessageArea) {
        return;
    }
    message->mCommand |= 0x8000;
    DC_StoreRange(message, 0x100);
}
