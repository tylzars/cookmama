#include "code_02012770.h"
#include "code_0200ee24.h"

void MBi_ClearParentPieceBuffer(s32 child);
s32 WM_Disconnect(void (*callback)(void *), u32 aid);
extern Unk0200ff24 *mbc;
void MI_CpuFill8(void *dstp, u32 data, u32 size);
void MBi_ParentCallback(WirelessMessage *a);
extern ScanParam gScanParams;
void MBi_CheckWmErrcode(u16 a, s32 b);
s32 WM_SetMPDataToPortEx(void (*a)(void *), void *b, void *c, s32 d, u16 e, u16 f, u16 g);

void MB_DisconnectChild(u32 childIndex) {
    u32 b;
    s32 d;
    s32 c;
    u16 e;
    u32 f;
    WM_Disconnect((void (*)(void *))(MBi_ParentCallback), childIndex);
    if (childIndex == 0) {
        return;
    }
    if (childIndex >= 16) {
        return;
    }
    mbc->mUnk_148a[(s32) (childIndex - 1)] = 0;
    MI_CpuFill8(&mbc->mUnk_14a8[(s32) (childIndex - 1)], 0, 4);
    MI_CpuFill8(&mbc->mUnk_1340[(s32) (childIndex - 1)], 0, 22);
    MBi_ClearParentPieceBuffer(childIndex);
    mbc->mUnk_1754[(s32) (childIndex - 1)] = 0;
    d = mbc->mEntryOfChild[(s32) (childIndex - 1)];
    if (d != -1) {
        c = (u8) d;
        e = mbc->mEntries[c].mUnk_5c6;
        mbc->mEntries[(u8) d].mUnk_5c6 = e & ~(1 << childIndex);
        mbc->mEntries[(u8) d].mUnk_5c8 =
            mbc->mEntries[SetMPData_inline(d)].mUnk_5c8 | 1 << childIndex;
        mbc->mEntryOfChild[childIndex - 1] = -1;
        f = mbc->mEntries[(u8) d].mUnk_5c4;
        mbc->mEntries[c].mUnk_5c4 = f & ~(1 << childIndex);
    }
    b = 1 << childIndex;
    if (mbc->mAssignedChildMask & b) {
        mbc->mAssignedChildCount--;
        mbc->mAssignedChildMask &= ~b;
    }
    mbc->mChildState[(s32) (childIndex - 1)] = 0;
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
