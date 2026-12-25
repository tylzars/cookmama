#include "code_0200f9a4.h"
#include "code_020066a0.h"
#include "multiboot_communication.h"

s32 MBi_CommParentSendDLFileInfo(void);
s32 MBi_CommParentSendMsg(u32 messageKind, u16 childMask);
s32 MBi_CommParentSendBlock(void);
extern u32 gNextSendBlockSetMask;

s32 MBi_CommParentSendData(void) {
    u16 f[5];
    u16 i;
    MB_CommPWork *p;
    s32 r;

    MIi_CpuClear16(0, f, 10);
    p = mbc;
    for (i = 1; i <= 15; i++) {
        switch (p->mPCommState[i - 1]) {
        case 2:
            f[0] |= 1 << i;
            break;
        case 5:
            f[1] |= 1 << i;
            break;
        case 4:
            f[2] |= 1 << i;
            break;
        case 8:
            f[3] |= 1 << i;
            break;
        case 11:
            f[4] |= 1 << i;
            break;
        }
    }
    if (f[3] != 0) {
        r = MBi_CommParentSendMsg(5, f[3]);
    } else if (f[0] != 0) {
        r = MBi_CommParentSendMsg(1, f[0]);
    } else if (f[4] != 0) {
        r = MBi_CommParentSendMsg(6, f[4]);
    } else if (f[2] != 0) {
        r = MBi_CommParentSendMsg(2, f[2]);
    } else if (f[1] != 0) {
        r = MBi_CommParentSendDLFileInfo();
    } else {
        r = MBi_CommParentSendBlock();
    }
    if (r != 21) {
        return r;
    }
    return MBi_CommParentSendMsg(0, 0xffff);
}

void MBi_calc_sendblock(u32 a) {
    u16 t;
    u16 s;
    MB_CommPWork *e;

    if (!(gNextSendBlockSetMask & (1 << a))) {
        return;
    }
    e = (MB_CommPWork *) ((u8 *) mbc + a * 0x5d4);
    if (e->mFileInfo[0].mEntryUsed == 0) {
        return;
    }
    if (e->mFileInfo[0].mPollbmp == 0) {
        return;
    }
    s = e->mFileInfo[0].mCurrentb;
    t = e->mFileInfo[0].mNextb;
    if (t <= s) {
        if (s <= t + 2) {
            e->mFileInfo[0].mCurrentb = s + 1;
            return;
        }
    }
    e->mFileInfo[0].mCurrentb = t;
}

u32 MBi_calc_nextsendblock(u32 first, u32 second) {
    if (second <= first) {
        second = first;
    }
    return second;
}
