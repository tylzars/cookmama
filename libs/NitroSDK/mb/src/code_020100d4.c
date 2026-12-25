#include "code_020100d4.h"
#include "multiboot_beacon_and_game_info.h"

extern Unk0200ff24 *mbc;
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
u32 IsChildAidValid(u32 a);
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
void *MBi_SetRecvBufferFromChild(u8 *bytes, Unk020100d4E *message, s32 child);
extern u32 gNextSendBlockSetMask;
void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);
u32 MBi_calc_nextsendblock(u32 first, u32 second);
WMMpRecvData *WM_ReadMPData(WMMpRecvHeader *header, u32 aid);
s32 MBi_BlockHeaderEnd(s32 a, u16 b, void *c);
u8 *MBi_MakeParentSendBuffer(MBCommParentBlockHeader *message, u8 *output);

s32 MB_CommResponseRequest(s32 child, s32 pairIndex) {
    s32 y;
    s32 c;
    u32 intr;

    intr = OS_DisableInterrupts();
    switch (pairIndex) {
        case 0:
            c = 10;
            y = 4;
            break;
        case 1:
            c = 10;
            y = 3;
            break;
        case 2:
            c = 14;
            y = 2;
            break;
        case 3:
            c = 7;
            y = 5;
            break;
        default:
            OS_RestoreInterrupts(intr);
            return 0;
    }
    if (mbc != 0) {
        if (IsChildAidValid(child) != 0) {
            if (c == mbc->mChildState[child - 1]) {
                mbc->mUnk_1754[child - 1] = y;
                OS_RestoreInterrupts(intr);
                return 1;
            }
        }
    }
    OS_RestoreInterrupts(intr);
    return 0;
}

void MBi_CommChangeParentState(s32 child, s32 value, s32 data) {
    if (IsChildAidValid(child) != 0) {
        mbc->mChildState[child - 1] = value;
    }
    MBi_CommChangeParentStateCallbackOnly(child, value, data);
}

s32 MBi_CommChangeParentStateCallbackOnly(s32 a, s32 b, s32 c) {
    if (mbc->mStateCallback != 0) {
        mbc->mStateCallback(a, b, c);
    }
}

void MBi_CommParentCallback(s32 eventCode, WirelessMessage *eventData) {
    s32 i;
    u8 k;
    s32 id;
    s32 id1;
    s8 slot;
    void (*cb)(s32 eventCode, s32 eventData, s32 c);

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
                mbc->mUnk_148a[eventData->mLength - 1] = 0;
                MI_CpuFill8(&mbc->mUnk_14a8[eventData->mLength - 1], 0, 4);
                MI_CpuFill8(&mbc->mUnk_1340[eventData->mLength - 1], 0, 22);
                MBi_ClearParentPieceBuffer(eventData->mLength);
                mbc->mUnk_1754[eventData->mLength - 1] = 0;
                id = eventData->mLength;
                id1 = id - 1;
                slot = mbc->mEntryOfChild[id1];
                if (slot != -1) {
                    k = slot;
                    UNK_ENTRY(k).mUnk_5c6 &= ~(1 << id);
                    UNK_ENTRY(k).mUnk_5c8 |= 1 << id;
                    mbc->mEntryOfChild[id1] = -1;
                    UNK_ENTRY(k).mUnk_5c4 &= ~(1 << id);
                }
                if (mbc->mAssignedChildMask & (1 << eventData->mLength)) {
                    mbc->mAssignedChildCount--;
                    mbc->mAssignedChildMask &= ~(1 << eventData->mLength);
                }
                if (mbc->mChildState[eventData->mLength - 1] == 8) {
                    MBi_CommChangeParentState(eventData->mLength, 9, 0);
                }
                MBi_CommChangeParentState(eventData->mLength, 3, (s32) eventData);
                mbc->mChildState[eventData->mLength - 1] = 0;
            }
            break;
        case 3:
            MBi_CommParentRecvData(eventData);
            break;
        case 25:
            MBi_CommParentSendData();
            break;
        case 28:
            for (k = 0; k < 16; k++) {
                if (mbc->mEntries[k].mUnk_5ca != 0 && mbc->mEntries[k].mUnk_5c8 != 0) {
                    MB_UpdateGameInfoMember((struct GameInfoEntry *) mbc->mEntries[k].mUnk_0e4,
                                            mbc->mUnk_1340, mbc->mEntries[k].mUnk_5c6,
                                            mbc->mEntries[k].mUnk_5c8);
                    mbc->mEntries[k].mUnk_5c8 = 0;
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
        cb = mbc->mStateCallback;
        MIi_CpuClearFast(0, mbc, 32000);
        mbc = 0;
        if (cb != 0) {
            cb(0, 12, 0);
        }
    }
}

void MBi_CommParentRecvDataPerChild(u8 *childData, u32 child) {
    Unk020100d4B c;
    s32 f;
    s32 e;
    u8 *d;
    u8 g;
    u8 h;
    u8 i;
    u16 j;
    Unk0200fbc4H *l;

    if (child == 0) {
        return;
    }
    if (child > 15) {
        return;
    }
    d = MBi_SetRecvBufferFromChild(childData + 10, (Unk020100d4E *) &c, child);
    e = child - 1;
    f = mbc->mChildState[e];
    g = c.mUnk_00;
    switch (g) {
    case 7:
        if (f == 2) {
            if (d == 0) {
                return;
            }
            MI_CpuCopy8(d, &c.mUnk_14, 29);
            mbc->mUnk_14a8[child - 1] = c.mUnk_14;
            mbc->mUnk_148a[child - 1] = c.mUnk_2e;
            MI_CpuCopy8(c.mUnk_18, &mbc->mUnk_1340[child - 1], 22);
            mbc->mUnk_1340[child - 1].mUnk_0_4 = child;
            MBi_CommChangeParentState(child, 10, (s32) c.mUnk_18);
        }
        if (f != 10) {
            return;
        }
        g = d[28];
        h = 0;
        if (g >= 16 || mbc->mEntries[g].mUnk_5ca == 0 ||
            mbc->mUnk_14a8[e] !=
                (l = (Unk0200fbc4H *) mbc->mEntries[g].mUnk_5a4.mUnk_14)->mUnk_14) {
            mbc->mUnk_1754[e] = 4;
        } else {
            j = mbc->mEntries[g].mUnk_5c6;
            i = h;
            do {
                if ((1 << i) & j) {
                    h++;
                }
                i++;
            } while (i < 16);
            if (h >= l->mUnk_18) {
                mbc->mUnk_1754[e] = 0;
                MBi_CommChangeParentState(child, 11, 0);
                return;
            }
        }
        switch (mbc->mUnk_1754[e]) {
        case 3: {
            u32 m = 1 << child;
            if (mbc->mAssignedChildMask & m) {
                return;
            }
            mbc->mAssignedChildCount++;
            mbc->mAssignedChildMask |= m;
            mbc->mEntryOfChild[child - 1] = g;
            UNK_ENTRY(g).mUnk_5c6 |= m;
            UNK_ENTRY(g).mUnk_5c8 |= m;
            mbc->mUnk_1754[child - 1] = 0;
            MBi_CommChangeParentState(child, 5, 0);
            break;
        }
        case 4:
            mbc->mUnk_1754[e] = 0;
            MBi_CommChangeParentState(child, 4, 0);
            break;
        }
        break;
    case 8:
        if (f == 5) {
            MBi_CommChangeParentState(child, 14, 0);
            return;
        }
        if (f != 14) {
            return;
        }
        if (mbc->mUnk_1754[e] != 2) {
            return;
        }
        g = mbc->mEntryOfChild[e];
        UNK_ENTRY(g).mUnk_5c4 |= 1 << child;
        UNK_ENTRY(g).mUnk_5c0 = 0;
        mbc->mUnk_1754[e] = 0;
        MBi_CommChangeParentState(child, 6, 0);
        break;
    case 9:
        if (f != 6) {
            return;
        }
        g = mbc->mEntryOfChild[e];
        if (g == 0xff) {
            return;
        }
        UNK_ENTRY(g).mUnk_5c2 = MBi_calc_nextsendblock(UNK_ENTRY(g).mUnk_5c2, c.mUnk_02);
        gNextSendBlockSetMask |= 1 << g;
        break;
    case 10:
        if (f == 6) {
            g = mbc->mEntryOfChild[e];
            if (g == 0xff) {
                return;
            }
            UNK_ENTRY(g).mUnk_5c4 &= ~(1 << child);
            MBi_CommChangeParentState(child, 7, 0);
            return;
        }
        if (f != 7) {
            return;
        }
        if (mbc->mUnk_1754[e] != 5) {
            return;
        }
        mbc->mUnk_1754[e] = 0;
        MBi_CommChangeParentState(child, 8, 0);
        break;
    case 11:
        break;
    }
}

void MBi_CommParentRecvData(void *header) {
    u16 i;
    u16 *p;
    for (i = 0; i < 16; i++) {
        if (mbc->mEntries[i].mUnk_5ca != 0) {
            mbc->mEntries[i].mUnk_5c2 = 0;
        }
    }
    gNextSendBlockSetMask = 0;
    for (i = 1; i <= 15; i++) {
        p = (u16 *) WM_ReadMPData(header, i);
        if (p != 0 && *p != 0xffff && *p != 0) {
            MBi_CommParentRecvDataPerChild((u8 *) p, i);
        }
    }
}

s32 MBi_CommParentSendMsg(u32 messageKind, u16 childMask) {
    Unk0200ff24B m;
    m.mUnk_00 = messageKind;
    MBi_MakeParentSendBuffer((MBCommParentBlockHeader *) &m, (u8 *) mbc);
    return MBi_BlockHeaderEnd(6, childMask, mbc);
}
