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

void func_0200dc68(u32 v1, WirelessMessage *v2, s32 v3) {
    u32 l;
    struct Unk020c556cB *p = wm9buf;
    u32 i;
    u32 j;
    u32 m;
    u32 k;
    u16 d;
    s32 (*e)();
    u8 *g;
    u8 *f;
    u32 h;
    struct Unk0200dc68Z *n;

    if (v3 != 0) {
        return;
    }
    DC_InvalidateRange(p->mUnk_10, 0x100);
    if (p->mUnk_16 == 0) {
        DC_InvalidateRange(p->mUnk_04, 0x800);
    }
    if (v2 != (WirelessMessage *) p->mUnk_10) {
        DC_InvalidateRange(v2, 0x100);
    }
    d = v2->mCommand;
    if (d >= 0x2c) {
        if (d == 0x80) {
            if (v2->mResultCode == 0x13) {
                func_02006440();
            }
            e = p->mUnk_c8;
            if (e != 0) {
                e(v2);
            }
        } else if (d == 0x82) {
            if (p->mUnk_cc[v2->mPort] != 0) {
                ((struct Unk0200dc68Z *) v2)->mUnk_1c = (s32) p->mUnk_10c[v2->mPort];
                ((struct Unk0200dc68Z *) v2)->mUnk_22 = p->mUnk_14c;
                DC_InvalidateRange(v2->mRecvBuf, p->mUnk_04->mUnk_72);
                p->mUnk_cc[v2->mPort](v2);
            }
        } else if (d == 0x81) {
            v2->mCommand = 0xf;
            if (v2->mArg != 0) {
                ((void (*)(void *)) v2->mArg)(v2);
            }
        }
    } else {
        if (d == 14) {
            if ((u16) (v2->mState + 0xfff5) <= 1) {
                if (v2->mResultCode == 0) {
                    DC_InvalidateRange(v2->mRecvBuf, p->mUnk_04->mUnk_72);
                }
            }
        }
        d = v2->mCommand;
        if (d == 2 && v2->mResultCode == 0) {
            e = p->mUnk_18[d];
            WM_Finish();
            if (e == 0) {
                return;
            }
            e(v2);
            return;
        }
        e = p->mUnk_18[d];
        if (e != 0) {
            e(v2);
            if (wmInitialized == 0) {
                return;
            }
        }
        d = v2->mCommand;
        if (d == 8 || d == 12) {
            if (d == 8) {
                g = v2->mMacAddress;
                f = v2->mPeerBytes;
                i = v2->mReplyState;
                j = v2->mLength;
                k = v2->mAid;
                h = v2->mUnk_2c;
                l = v2->mUnk_2e;
                m = 0;
            } else if (d == 12) {
                h = v2->mUnk_16;
                j = 0;
                i = v2->mReplyState;
                m = v2->mBusyRatio;
                k = v2->mUnk_0c;
                l = v2->mUnk_18;
                f = 0;
                g = (u8 *) &v2->mLength;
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
                    if (p->mUnk_cc[d] != 0) {
                        n->mUnk_1c = (s32) p->mUnk_10c[d];
                        p->mUnk_cc[d](&data_020c55b8);
                    }
                }
            }
        }
    }
    DC_InvalidateRange(p->mUnk_10, 0x100);
    WmClearFifoRecvFlag();
    if (v2 == (WirelessMessage *) p->mUnk_10) {
        return;
    }
    v2->mCommand |= 0x8000;
    DC_StoreRange(v2, 0x100);
}
